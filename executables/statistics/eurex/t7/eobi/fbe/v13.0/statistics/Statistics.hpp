// Eurex.T7.Eobi.Fbe.v13.0: statistics/Statistics.hpp
#pragma once

#include <cstdint>
#include <iostream>
#include <iomanip>

#include "Settings.hpp"
#include "../pcap/Parser.hpp"
#include "cpp/binary/advanced/eurex/t7/eobi/fbe/v13.0/messages/session.hpp"

namespace statistics {

// Eurex Fbe C++ statistics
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
    uint64_t add_complex_instrument = 0;
    uint64_t add_flexible_instrument = 0;
    uint64_t add_scaled_simple_instrument = 0;
    uint64_t auction_bbo = 0;
    uint64_t auction_clearing_price = 0;
    uint64_t cross_request = 0;
    uint64_t execution_summary = 0;
    uint64_t full_order_execution = 0;
    uint64_t heartbeat = 0;
    uint64_t instrument_state_change = 0;
    uint64_t instrument_summary = 0;
    uint64_t mass_instrument_state_change = 0;
    uint64_t order_add = 0;
    uint64_t order_delete = 0;
    uint64_t order_mass_delete = 0;
    uint64_t order_modify = 0;
    uint64_t order_modify_same_prio = 0;
    uint64_t partial_order_execution = 0;
    uint64_t product_state_change = 0;
    uint64_t product_summary = 0;
    uint64_t quote_request = 0;
    uint64_t snapshot_order = 0;
    uint64_t tes_trade_report = 0;
    uint64_t top_of_book = 0;
    uint64_t trade_report = 0;
    uint64_t trade_reversal = 0;

    explicit Statistics(const statistics::Options& options, packet::Parser& parser)
     : parser{ parser }, options{ options } {}

    // process udp packet: the session layer walks the segment and dispatches
    // each message back to this handler
    void udp() {
        const auto& frame = parser.frame();

        eurex::t7::eobi::fbe::v13_0::process_segment(*this, frame.payload, frame.payload_len, parser.source.timestamp_ns(), frame);

        // whatever dispatch did not recognise is unknown
        unknown_messages = total_messages - matched_messages;
    }

    // called once per segment, before any message is dispatched
    eurex::t7::eobi::fbe::v13_0::seq_action on_transport_header(const eurex::t7::eobi::fbe::v13_0::packet_header&, const packet::Frame&) {
        // how many messages this segment holds is however many the walk finds; each is counted as it arrives

        return eurex::t7::eobi::fbe::v13_0::seq_action::process;
    }

    // one overload per dispatched message
    void on_message(const eurex::t7::eobi::fbe::v13_0::add_complex_instrument&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++add_complex_instrument; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::add_flexible_instrument&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++add_flexible_instrument; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::add_scaled_simple_instrument&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++add_scaled_simple_instrument; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::auction_bbo&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++auction_bbo; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::auction_clearing_price&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++auction_clearing_price; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::cross_request&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++cross_request; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::execution_summary&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++execution_summary; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::full_order_execution&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++full_order_execution; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::heartbeat&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++heartbeat; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::instrument_state_change&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++instrument_state_change; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::instrument_summary&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++instrument_summary; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::mass_instrument_state_change&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++mass_instrument_state_change; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::order_add&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++order_add; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::order_delete&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++order_delete; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::order_mass_delete&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++order_mass_delete; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::order_modify&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++order_modify; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::order_modify_same_prio&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++order_modify_same_prio; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::partial_order_execution&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++partial_order_execution; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::product_state_change&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++product_state_change; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::product_summary&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++product_summary; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::quote_request&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++quote_request; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::snapshot_order&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++snapshot_order; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::tes_trade_report&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++tes_trade_report; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::top_of_book&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++top_of_book; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::trade_report&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++trade_report; ++matched_messages; ++total_messages; }
    void on_message(const eurex::t7::eobi::fbe::v13_0::trade_reversal&, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++trade_reversal; ++matched_messages; ++total_messages; }

    // a code none of the messages answer to: counted, so what the walk found adds up
    void on_unknown(const std::byte*, std::size_t, std::uint64_t, const eurex::t7::eobi::fbe::v13_0::packet_header&)
        { ++total_messages; }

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
        std::cout << "  AddComplexInstrument (13400)       " << add_complex_instrument << std::endl;
        std::cout << "  AddFlexibleInstrument (13401)      " << add_flexible_instrument << std::endl;
        std::cout << "  AddScaledSimpleInstrument (13402)  " << add_scaled_simple_instrument << std::endl;
        std::cout << "  AuctionBbo (13500)                 " << auction_bbo << std::endl;
        std::cout << "  AuctionClearingPrice (13501)       " << auction_clearing_price << std::endl;
        std::cout << "  CrossRequest (13502)               " << cross_request << std::endl;
        std::cout << "  ExecutionSummary (13202)           " << execution_summary << std::endl;
        std::cout << "  FullOrderExecution (13104)         " << full_order_execution << std::endl;
        std::cout << "  Heartbeat (13001)                  " << heartbeat << std::endl;
        std::cout << "  InstrumentStateChange (13301)      " << instrument_state_change << std::endl;
        std::cout << "  InstrumentSummary (13601)          " << instrument_summary << std::endl;
        std::cout << "  MassInstrumentStateChange (13302)  " << mass_instrument_state_change << std::endl;
        std::cout << "  OrderAdd (13100)                   " << order_add << std::endl;
        std::cout << "  OrderDelete (13102)                " << order_delete << std::endl;
        std::cout << "  OrderMassDelete (13103)            " << order_mass_delete << std::endl;
        std::cout << "  OrderModify (13101)                " << order_modify << std::endl;
        std::cout << "  OrderModifySamePrio (13106)        " << order_modify_same_prio << std::endl;
        std::cout << "  PartialOrderExecution (13105)      " << partial_order_execution << std::endl;
        std::cout << "  ProductStateChange (13300)         " << product_state_change << std::endl;
        std::cout << "  ProductSummary (13600)             " << product_summary << std::endl;
        std::cout << "  QuoteRequest (13503)               " << quote_request << std::endl;
        std::cout << "  SnapshotOrder (13602)              " << snapshot_order << std::endl;
        std::cout << "  TesTradeReport (13203)             " << tes_trade_report << std::endl;
        std::cout << "  TopOfBook (13504)                  " << top_of_book << std::endl;
        std::cout << "  TradeReport (13201)                " << trade_report << std::endl;
        std::cout << "  TradeReversal (13200)              " << trade_reversal << std::endl;
    }
};
}
