// Lseg.Lse.Level2Mbo.Gtp.v26.2: main.cpp
// Lseg.Lse.Level2Mbo.Gtp.v26.2 benchmark, through the Advanced session layer: every value it reads from every message of the simulated
// sequence (tests/simulated/lseg/lse/level2mbo/gtp/v26.2.pcap), folded into a checksum and timed by executables/benchmark/Benchmark.hpp.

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
#include "cpp/binary/advanced/lseg/lse/level2mbo/gtp/v26.2/messages/session.hpp"

namespace protocol = ::lseg::lse::level2mbo::gtp::v26_2;

namespace {

// The handler the session layer hands each datagram's values to
struct Reader {
    std::uint64_t checksum = 0;
    std::size_t index = 0;

    protocol::seq_action on_transport_header(const protocol::unit_header& header, const packet::Frame&) {
        checksum += bench::digest(header.length.get().value());
        checksum += bench::digest(header.message_count.get().value());
        checksum += bench::digest(header.market_data_group.get().value());
        checksum += bench::digest(header.sequence_number.get().value());
        return protocol::seq_action::process;
    }

    // a message this test prints no values of still takes its entry
    template <typename Message>
    void on_message(const Message&, std::uint64_t, const protocol::unit_header&) {
        ++index;
    }

    void on_message(const protocol::system_event_message& message, std::uint64_t, const protocol::unit_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.message_length.get().value());
        checksum += bench::digest(message.header.message_type.get().value());
        checksum += bench::digest(message.fields.timestamp.get().value());
        checksum += bench::digest(message.fields.event_code.get().value());
        checksum += bench::digest(message.fields.source_venue.get().value());
    }

    void on_message(const protocol::instrument_directory_message& message, std::uint64_t, const protocol::unit_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.message_length.get().value());
        checksum += bench::digest(message.header.message_type.get().value());
        checksum += bench::digest(message.fields.timestamp.get().value());
        checksum += bench::digest(message.fields.instrument.get().value());
        checksum += bench::digest(message.fields.isin.get().value());
        checksum += bench::digest(message.fields.allowed_book_types.has_firm_quote_book());
        checksum += bench::digest(message.fields.allowed_book_types.has_off_book());
        checksum += bench::digest(message.fields.allowed_book_types.has_electronic_order_book());
        checksum += bench::digest(message.fields.allowed_book_types.has_private_rfq());
        checksum += bench::digest(message.fields.source_venue.get().value());
        checksum += bench::digest(message.fields.venue_instrument_id.get().value());
        checksum += bench::digest(message.fields.tick_id.get().value());
        checksum += bench::digest(message.fields.dynamic_circuit_breaker_tolerances.get().value());
        checksum += bench::digest(message.fields.static_circuit_breaker_tolerances.get().value());
        checksum += bench::digest(message.fields.segment.get().value());
        checksum += bench::digest(message.fields.currency.get().value());
        checksum += bench::digest(message.fields.partition_id.get().value());
        checksum += bench::digest(message.fields.average_daily_turnover_adt.get().value());
    }

    void on_message(const protocol::instrument_status_message& message, std::uint64_t, const protocol::unit_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.message_length.get().value());
        checksum += bench::digest(message.header.message_type.get().value());
        checksum += bench::digest(message.fields.timestamp.get().value());
        checksum += bench::digest(message.fields.instrument.get().value());
        checksum += bench::digest(message.fields.source_venue.get().value());
        checksum += bench::digest(message.fields.trading_status.get().value());
        checksum += bench::digest(message.fields.session_change_reason.get().value());
        checksum += bench::digest(message.fields.new_end_time.get().value());
        checksum += bench::digest(message.fields.order_book_type.get().value());
    }

    void on_message(const protocol::add_order_mbo_message& message, std::uint64_t, const protocol::unit_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.message_length.get().value());
        checksum += bench::digest(message.header.message_type.get().value());
        checksum += bench::digest(message.fields.timestamp.get().value());
        checksum += bench::digest(message.fields.order_id.get().value());
        checksum += bench::digest(message.fields.side.get().value());
        checksum += bench::digest(message.fields.size.get().value());
        checksum += bench::digest(message.fields.instrument.get().value());
        checksum += bench::digest(message.fields.price.get().value());
        checksum += bench::digest(message.fields.source_venue.get().value());
        checksum += bench::digest(message.fields.order_book_type.get().value());
        checksum += bench::digest(message.fields.participant.get().value());
        checksum += bench::digest(message.fields.depth.get().value());
    }

    void on_message(const protocol::add_order_short_mbo_message& message, std::uint64_t, const protocol::unit_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.message_length.get().value());
        checksum += bench::digest(message.header.message_type.get().value());
        checksum += bench::digest(message.fields.order_id.get().value());
        checksum += bench::digest(message.fields.size.get().value());
        checksum += bench::digest(message.fields.price.get().value());
        checksum += bench::digest(message.fields.participant.get().value());
    }

    void on_message(const protocol::order_book_clear_message& message, std::uint64_t, const protocol::unit_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.message_length.get().value());
        checksum += bench::digest(message.header.message_type.get().value());
        checksum += bench::digest(message.fields.timestamp.get().value());
        checksum += bench::digest(message.fields.source_venue.get().value());
        checksum += bench::digest(message.fields.instrument.get().value());
        checksum += bench::digest(message.fields.order_book_type.get().value());
    }

    void on_message(const protocol::trade_message& message, std::uint64_t, const protocol::unit_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.message_length.get().value());
        checksum += bench::digest(message.header.message_type.get().value());
        checksum += bench::digest(message.fields.timestamp.get().value());
        checksum += bench::digest(message.fields.transaction_time.get().value());
        checksum += bench::digest(message.fields.source_venue.get().value());
        checksum += bench::digest(message.fields.executed_size.get().value());
        checksum += bench::digest(message.fields.instrument.get().value());
        checksum += bench::digest(message.fields.price.get().value());
        checksum += bench::digest(message.fields.trade_id.get().value());
        checksum += bench::digest(message.fields.trade_type.get().value());
        checksum += bench::digest(message.fields.auction_type.get().value());
        checksum += bench::digest(message.fields.trade_flags.has_trade_cancellation());
        checksum += bench::digest(message.fields.trade_flags.has_trade_correction());
        checksum += bench::digest(message.fields.hidden_execution_indicator.get().value());
        checksum += bench::digest(message.fields.trade_qualifier.get().value());
    }

    void on_message(const protocol::statistics_message& message, std::uint64_t, const protocol::unit_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.message_length.get().value());
        checksum += bench::digest(message.header.message_type.get().value());
        checksum += bench::digest(message.fields.timestamp.get().value());
        checksum += bench::digest(message.fields.instrument.get().value());
        checksum += bench::digest(message.fields.source_venue.get().value());
        checksum += bench::digest(message.fields.volume.get().value());
        checksum += bench::digest(message.fields.volume_on_book_only.get().value());
        checksum += bench::digest(message.fields.vwap.get().value());
        checksum += bench::digest(message.fields.vwap_on_book_only.get().value());
        checksum += bench::digest(message.fields.number_of_trades.get().value());
        checksum += bench::digest(message.fields.number_of_trades_on_book_only.get().value());
        checksum += bench::digest(message.fields.turnover.get().value());
        checksum += bench::digest(message.fields.turnover_on_book_only.get().value());
    }

    void on_message(const protocol::statistics_update_message& message, std::uint64_t, const protocol::unit_header&) {
        checksum += index++;
        checksum += bench::digest(message.header.message_length.get().value());
        checksum += bench::digest(message.header.message_type.get().value());
        checksum += bench::digest(message.fields.timestamp.get().value());
        checksum += bench::digest(message.fields.instrument.get().value());
        checksum += bench::digest(message.fields.source_venue.get().value());
        checksum += bench::digest(message.fields.statistic_type.get().value());
        checksum += bench::digest(message.fields.statistic_price.get().value());
        checksum += bench::digest(message.fields.statistic_size.get().value());
        checksum += bench::digest(message.fields.auction_type.get().value());
        checksum += bench::digest(message.fields.imbalance_quantity.get().value());
        checksum += bench::digest(message.fields.auction_info.get().value());
        checksum += bench::digest(message.fields.opening_closing_price_indicator.get().value());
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
    return bench::run("Lseg.Lse.Level2Mbo.Gtp.v26.2", "advanced", argc, argv, [](const packet::Frame& frame) { return read(frame); });
}
