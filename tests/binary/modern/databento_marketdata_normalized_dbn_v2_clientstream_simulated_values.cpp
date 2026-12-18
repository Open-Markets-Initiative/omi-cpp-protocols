// Databento.MarketData.Normalized.Dbn.v2 canonical values of 'clientstream', through the Modern iterator: every value
// Modern reads from each side of each connection the tree is sent from, at its address, held to what the model reads.

#include <cstdio>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <exception>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "PcapIterator.hpp"
#include "Frame.hpp"
#include "TcpReassembler.hpp"
#include "tests/canonical/Canonical.hpp"
#include "cpp/binary/modern/databento/marketdata/normalized/dbn/v2/definitions.hpp"

namespace protocol = ::databento::marketdata::normalized::dbn::v2;

namespace {

// The values the Modern iterator reads from one stream of 'clientstream', by indexed address
canonical::Listing read(const std::byte* data, std::size_t length) {
    canonical::Listing values;
    protocol::ControlMessageIterator iterator;
    iterator.initialize(data, length);

    std::size_t index = 0;

    while (iterator.next()) {
        const std::string entry = "clientstream.controlmessage[" + std::to_string(index++) + "]";

        std::size_t offset = 0;
        const std::size_t available = static_cast<std::size_t>(iterator.current - iterator.message);

        const protocol::ControlFields control_fields(iterator.message, offset, available);
        values[entry + ".controlfields"] = canonical::text(std::string(control_fields.get()));
    }

    return values;
}

// Reassemble each side of a sample's connections, read each side the client sends with Modern and hold it to the model's values
int check(const char* name, const char* capture, const char* expected) {
    const char* packets = std::getenv("OMI_PACKETS_DIR");

    if (packets == nullptr) {
        std::printf("FAIL: OMI_PACKETS_DIR is not set\n");
        return 1;
    }

    const auto model = canonical::load(canonical::root() + "/" + expected);

    std::vector<packet::TcpFlowKey> order;
    std::unordered_map<packet::TcpFlowKey, std::vector<std::byte>, packet::TcpFlowKey::hash> sides;
    packet::TcpReassembler reassembler;
    bool dialled = false;
    std::uint32_t client_ip = 0;
    std::uint16_t client_port = 0;

    reassembler.on_data = [&](const packet::TcpFlowKey& key, const std::byte* data, std::size_t length) {
        auto& side = sides[key];
        side.insert(side.end(), data, data + length);
    };

    std::vector<std::pair<std::string, std::int64_t>> sources;
    sources.emplace_back(std::string{packets} + "/" + capture, 0);
    packet::PcapIterator captures(sources);

    while (captures.advance()) {
        const packet::Frame frame(captures.data(), captures.length());

        if (!frame.valid() || !frame.is_tcp()) { continue; }

        const packet::TcpFlowKey key{ frame.src_ip, frame.dst_ip, frame.src_port, frame.dst_port };

        if (sides.find(key) == sides.end()) {
            sides[key];
            order.push_back(key);
        }

        if (!dialled && (frame.tcp_flags & 0x02) != 0 && (frame.tcp_flags & 0x10) == 0) {
            dialled = true;
            client_ip = frame.src_ip;
            client_port = frame.src_port;
        }

        reassembler.process(frame);
    }

    std::size_t stream = 0;
    std::size_t read_values = 0;
    int differences = 0;

    for (const auto& key : order) {
        [[maybe_unused]] const bool from_client = dialled && key.src_ip == client_ip && key.src_port == client_port;
        [[maybe_unused]] const bool to_client = dialled && key.dst_ip == client_ip && key.dst_port == client_port;

        if (!(from_client)) { continue; }

        if (stream >= model.size()) {
            std::printf("FAIL %s: more streams than the model read\n", name);
            return 1;
        }

        const auto& bytes = sides[key];
        const auto values = read(bytes.data(), bytes.size());

        if (values.empty() && !model[stream].empty()) {
            std::printf("FAIL %s: no value read from stream %zu, %zu bytes\n", name, stream, bytes.size());
            return 1;
        }

        read_values += values.size();
        differences += canonical::compare(name, stream, model[stream], values);
        ++stream;
    }

    if (stream != model.size()) {
        std::printf("FAIL %s: %zu streams, the model read %zu\n", name, stream, model.size());
        return 1;
    }

    if (differences == 0) {
        std::printf("ok   %s: %zu values of %zu streams\n", name, read_values, stream);
    }

    return differences == 0 ? 0 : 1;
}

}

int main() {
    std::printf("== Databento.MarketData.Normalized.Dbn.v2 (modern 'clientstream' values)\n");
    int failures = 0;
    failures += check("Simulated", "tests/simulated/databento/marketdata/normalized/dbn/v2.pcap", "databento/marketdata/normalized/dbn/v2/clientstream/Simulated.values");
    return failures == 0 ? 0 : 1;
}
