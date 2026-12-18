// Miax.PearlEquities.DepthOfMarket.Mach.v1.3.d: main.cpp
// Miax.PearlEquities.DepthOfMarket.Mach.v1.3.d benchmark, through the Advanced session layer: every value it reads from every message of the simulated
// sequence (tests/simulated/miax/pearlequities/depthofmarket/mach/v1.3.d.pcap), folded into a checksum and timed by executables/benchmark/Benchmark.hpp.

#include <cstdio>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <utility>
#include <vector>

#include "PcapIterator.hpp"
#include "Frame.hpp"
#include "executables/benchmark/Benchmark.hpp"
#include "cpp/binary/advanced/miax/pearlequities/depthofmarket/mach/v1.3.d/messages/session.hpp"

namespace protocol = ::miax::pearlequities::depthofmarket::mach::v1_3_d;

namespace {

// The handler the session layer hands each datagram's values to
struct Reader {
    std::uint64_t checksum = 0;
    std::size_t index = 0;

    // the messages lay the transport header: each keeps its values at the message's own address
    protocol::seq_action on_transport_header(const protocol::mach_packet_header&, const packet::Frame&) {
        return protocol::seq_action::process;
    }

    // a message this test prints no values of still takes its entry
    template <typename Message>
    void on_message(const Message&, std::uint64_t, const protocol::mach_packet_header&) {
        ++index;
    }

    void on_message(const protocol::system_time_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.sequence_number.get().value());
        checksum += bench::digest(message.header.mach_packet_length.get().value());
        checksum += bench::digest(message.header.mach_packet_type.get().value());
        checksum += bench::digest(message.header.session_number.get().value());
        checksum += bench::digest(message.message_type.get().value());
        checksum += bench::digest(message.fields.seconds.get().value());
    }

    void on_message(const protocol::symbol_update_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.sequence_number.get().value());
        checksum += bench::digest(message.header.mach_packet_length.get().value());
        checksum += bench::digest(message.header.mach_packet_type.get().value());
        checksum += bench::digest(message.header.session_number.get().value());
        checksum += bench::digest(message.message_type.get().value());
        checksum += bench::digest(message.fields.nanoseconds.get().value());
        checksum += bench::digest(message.fields.symbol_id.get().value());
        checksum += bench::digest(message.fields.ticker_symbol.get().value());
        checksum += bench::digest(message.fields.test_security_indicator.get().value());
        checksum += bench::digest(message.fields.lot_size.get().value());
        checksum += bench::digest(message.fields.opening_time.get().value());
        checksum += bench::digest(message.fields.closing_time.get().value());
        checksum += bench::digest(message.fields.primary_market_code.get().value());
    }

    void on_message(const protocol::system_state_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.sequence_number.get().value());
        checksum += bench::digest(message.header.mach_packet_length.get().value());
        checksum += bench::digest(message.header.mach_packet_type.get().value());
        checksum += bench::digest(message.header.session_number.get().value());
        checksum += bench::digest(message.message_type.get().value());
        checksum += bench::digest(message.fields.nanoseconds.get().value());
        checksum += bench::digest(message.fields.do_m_version.get().value());
        checksum += bench::digest(message.fields.session_id.get().value());
        checksum += bench::digest(message.fields.system_status.get().value());
    }

    void on_message(const protocol::security_trading_status_notification_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.sequence_number.get().value());
        checksum += bench::digest(message.header.mach_packet_length.get().value());
        checksum += bench::digest(message.header.mach_packet_type.get().value());
        checksum += bench::digest(message.header.session_number.get().value());
        checksum += bench::digest(message.message_type.get().value());
        checksum += bench::digest(message.fields.nanoseconds.get().value());
        checksum += bench::digest(message.fields.symbol_id.get().value());
        checksum += bench::digest(message.fields.trading_status.get().value());
        checksum += bench::digest(message.fields.market_state.get().value());
        checksum += bench::digest(message.fields.short_sale_restriction.get().value());
    }

    void on_message(const protocol::symbol_clear_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.sequence_number.get().value());
        checksum += bench::digest(message.header.mach_packet_length.get().value());
        checksum += bench::digest(message.header.mach_packet_type.get().value());
        checksum += bench::digest(message.header.session_number.get().value());
        checksum += bench::digest(message.message_type.get().value());
        checksum += bench::digest(message.fields.nanoseconds.get().value());
        checksum += bench::digest(message.fields.symbol_id.get().value());
    }

    void on_message(const protocol::add_order_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.sequence_number.get().value());
        checksum += bench::digest(message.header.mach_packet_length.get().value());
        checksum += bench::digest(message.header.mach_packet_type.get().value());
        checksum += bench::digest(message.header.session_number.get().value());
        checksum += bench::digest(message.message_type.get().value());
        checksum += bench::digest(message.fields.nanoseconds.get().value());
        checksum += bench::digest(message.fields.symbol_id.get().value());
        checksum += bench::digest(message.fields.order_id.get().value());
        checksum += bench::digest(message.fields.order_side.get().value());
        checksum += bench::digest(message.fields.price.get().value());
        checksum += bench::digest(message.fields.size.get().value());
        checksum += bench::digest(message.fields.attributable_id.get().value());
    }

    void on_message(const protocol::modify_order_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.sequence_number.get().value());
        checksum += bench::digest(message.header.mach_packet_length.get().value());
        checksum += bench::digest(message.header.mach_packet_type.get().value());
        checksum += bench::digest(message.header.session_number.get().value());
        checksum += bench::digest(message.message_type.get().value());
        checksum += bench::digest(message.fields.nanoseconds.get().value());
        checksum += bench::digest(message.fields.symbol_id.get().value());
        checksum += bench::digest(message.fields.order_id.get().value());
        checksum += bench::digest(message.fields.price.get().value());
        checksum += bench::digest(message.fields.size.get().value());
        checksum += bench::digest(message.fields.modify_order_flags.has_order_position());
    }

    void on_message(const protocol::delete_order_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.sequence_number.get().value());
        checksum += bench::digest(message.header.mach_packet_length.get().value());
        checksum += bench::digest(message.header.mach_packet_type.get().value());
        checksum += bench::digest(message.header.session_number.get().value());
        checksum += bench::digest(message.message_type.get().value());
        checksum += bench::digest(message.fields.nanoseconds.get().value());
        checksum += bench::digest(message.fields.symbol_id.get().value());
        checksum += bench::digest(message.fields.order_id.get().value());
    }

    void on_message(const protocol::order_execution_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.sequence_number.get().value());
        checksum += bench::digest(message.header.mach_packet_length.get().value());
        checksum += bench::digest(message.header.mach_packet_type.get().value());
        checksum += bench::digest(message.header.session_number.get().value());
        checksum += bench::digest(message.message_type.get().value());
        checksum += bench::digest(message.fields.nanoseconds.get().value());
        checksum += bench::digest(message.fields.symbol_id.get().value());
        checksum += bench::digest(message.fields.order_id.get().value());
        checksum += bench::digest(message.fields.trade_id.get().value());
        checksum += bench::digest(message.fields.price.get().value());
        checksum += bench::digest(message.fields.size.get().value());
        checksum += bench::digest(message.fields.order_execution_flags.has_sip_reporting());
        checksum += bench::digest(message.fields.order_execution_flags.has_traded_against_retail());
    }

    void on_message(const protocol::trade_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.sequence_number.get().value());
        checksum += bench::digest(message.header.mach_packet_length.get().value());
        checksum += bench::digest(message.header.mach_packet_type.get().value());
        checksum += bench::digest(message.header.session_number.get().value());
        checksum += bench::digest(message.message_type.get().value());
        checksum += bench::digest(message.fields.nanoseconds.get().value());
        checksum += bench::digest(message.fields.symbol_id.get().value());
        checksum += bench::digest(message.fields.trade_id.get().value());
        checksum += bench::digest(message.fields.correction_number.get().value());
        checksum += bench::digest(message.fields.price.get().value());
        checksum += bench::digest(message.fields.size.get().value());
        checksum += bench::digest(message.fields.trade_flags.has_sip_reporting());
        checksum += bench::digest(message.fields.trade_flags.has_retail_trade_indicator());
    }

    void on_message(const protocol::trade_cancel_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.sequence_number.get().value());
        checksum += bench::digest(message.header.mach_packet_length.get().value());
        checksum += bench::digest(message.header.mach_packet_type.get().value());
        checksum += bench::digest(message.header.session_number.get().value());
        checksum += bench::digest(message.message_type.get().value());
        checksum += bench::digest(message.fields.nanoseconds.get().value());
        checksum += bench::digest(message.fields.symbol_id.get().value());
        checksum += bench::digest(message.fields.trade_id.get().value());
        checksum += bench::digest(message.fields.correction_number.get().value());
        checksum += bench::digest(message.fields.price.get().value());
        checksum += bench::digest(message.fields.size.get().value());
    }
};

// The values Advanced reads from one datagram, folded into a checksum
std::uint64_t read(const packet::Frame& frame) {
    Reader reader;
    protocol::process_segment(reader, frame.payload, frame.payload_len, 0, frame);
    return reader.checksum;
}

}

int main(int argc, char** argv) {
    // read named through a call, as POSIX declares a read of its own
    return bench::run("Miax.PearlEquities.DepthOfMarket.Mach.v1.3.d", "advanced", argc, argv, [](const packet::Frame& frame) { return read(frame); });
}
