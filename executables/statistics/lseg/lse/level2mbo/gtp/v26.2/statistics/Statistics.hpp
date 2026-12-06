// Lseg.Lse.Level2Mbo.Gtp.v26.2: statistics/Statistics.hpp
#pragma once

#include <cstdint>
#include <iostream>
#include <iomanip>

#include "Settings.hpp"
#include "../pcap/Parser.hpp"
#include "cpp/binary/advanced/lseg/lse/level2mbo/gtp/v26.2/messages/session.hpp"

namespace statistics {

// Lseg Gtp C++ statistics
struct Statistics {

    packet::Parser& parser;
    const statistics::Options& options;

    // counters
    uint64_t total_packets = 0;
    uint64_t unknown_packets = 0;
    uint64_t total_messages = 0;
    uint64_t unknown_messages = 0;
    uint64_t heartbeats = 0;
    // messages dispatch recognised; the rest of total_messages is unknown
    uint64_t matched_messages = 0;

    // message counters
    uint64_t system_event_message = 0;
    uint64_t instrument_directory_message = 0;
    uint64_t instrument_status_message = 0;
    uint64_t add_order_mbo_message = 0;
    uint64_t add_order_short_mbo_message = 0;
    uint64_t order_book_clear_message = 0;
    uint64_t trade_message = 0;
    uint64_t statistics_message = 0;
    uint64_t statistics_update_message = 0;

    explicit Statistics(const statistics::Options& options, packet::Parser& parser)
     : parser{ parser }, options{ options } {}

    // process udp packet: the session layer walks the segment and dispatches
    // each message back to this handler
    void udp() {
        const auto& frame = parser.frame();

        lseg::lse::level2mbo::gtp::v26_2::process_segment(*this, frame.payload, frame.payload_len, parser.source.timestamp_ns(), frame);

        // whatever dispatch did not recognise is unknown
        unknown_messages = total_messages - matched_messages;
    }

    // called once per segment, before any message is dispatched
    lseg::lse::level2mbo::gtp::v26_2::seq_action on_transport_header(const lseg::lse::level2mbo::gtp::v26_2::unit_header& transport, const packet::Frame&) {
        total_messages += transport.message_count.get().value();

        return lseg::lse::level2mbo::gtp::v26_2::seq_action::process;
    }

    // one overload per dispatched message
    void on_message(const lseg::lse::level2mbo::gtp::v26_2::system_event_message&, std::uint64_t, const lseg::lse::level2mbo::gtp::v26_2::unit_header&)
        { ++system_event_message; ++matched_messages; }
    void on_message(const lseg::lse::level2mbo::gtp::v26_2::instrument_directory_message&, std::uint64_t, const lseg::lse::level2mbo::gtp::v26_2::unit_header&)
        { ++instrument_directory_message; ++matched_messages; }
    void on_message(const lseg::lse::level2mbo::gtp::v26_2::instrument_status_message&, std::uint64_t, const lseg::lse::level2mbo::gtp::v26_2::unit_header&)
        { ++instrument_status_message; ++matched_messages; }
    void on_message(const lseg::lse::level2mbo::gtp::v26_2::add_order_mbo_message&, std::uint64_t, const lseg::lse::level2mbo::gtp::v26_2::unit_header&)
        { ++add_order_mbo_message; ++matched_messages; }
    void on_message(const lseg::lse::level2mbo::gtp::v26_2::add_order_short_mbo_message&, std::uint64_t, const lseg::lse::level2mbo::gtp::v26_2::unit_header&)
        { ++add_order_short_mbo_message; ++matched_messages; }
    void on_message(const lseg::lse::level2mbo::gtp::v26_2::order_book_clear_message&, std::uint64_t, const lseg::lse::level2mbo::gtp::v26_2::unit_header&)
        { ++order_book_clear_message; ++matched_messages; }
    void on_message(const lseg::lse::level2mbo::gtp::v26_2::trade_message&, std::uint64_t, const lseg::lse::level2mbo::gtp::v26_2::unit_header&)
        { ++trade_message; ++matched_messages; }
    void on_message(const lseg::lse::level2mbo::gtp::v26_2::statistics_message&, std::uint64_t, const lseg::lse::level2mbo::gtp::v26_2::unit_header&)
        { ++statistics_message; ++matched_messages; }
    void on_message(const lseg::lse::level2mbo::gtp::v26_2::statistics_update_message&, std::uint64_t, const lseg::lse::level2mbo::gtp::v26_2::unit_header&)
        { ++statistics_update_message; ++matched_messages; }

    // report statistics
    void report() {
        std::cout << std::endl;
        std::cout << "Statistics Report" << std::endl;
        std::cout << "=================" << std::endl;
        std::cout << "Total packets:   " << total_packets << std::endl;
        std::cout << "Unknown packets: " << unknown_packets << std::endl;
        std::cout << "Total messages:  " << total_messages << std::endl;
        std::cout << "Unknown types:   " << unknown_messages << std::endl;
        std::cout << "Heartbeats:      " << heartbeats << std::endl;

        std::cout << std::endl;
        std::cout << "Message Counts:" << std::endl;
        std::cout << "--------------" << std::endl;
        std::cout << "  SystemEventMessage (0x53)          " << system_event_message << std::endl;
        std::cout << "  InstrumentDirectoryMessage (0x70)  " << instrument_directory_message << std::endl;
        std::cout << "  InstrumentStatusMessage (0x48)     " << instrument_status_message << std::endl;
        std::cout << "  AddOrderMboMessage (0x41)          " << add_order_mbo_message << std::endl;
        std::cout << "  AddOrderShortMboMessage (0x65)     " << add_order_short_mbo_message << std::endl;
        std::cout << "  OrderBookClearMessage (0x79)       " << order_book_clear_message << std::endl;
        std::cout << "  TradeMessage (0x50)                " << trade_message << std::endl;
        std::cout << "  StatisticsMessage (0x77)           " << statistics_message << std::endl;
        std::cout << "  StatisticsUpdateMessage (0x6A)     " << statistics_update_message << std::endl;
    }
};
}
