// B3.B3Derivatives.BinaryUmdf.Sbe.v1.8: statistics/Statistics.hpp
#pragma once

#include <cstdint>
#include <iostream>
#include <iomanip>

#include "Settings.hpp"
#include "../pcap/Parser.hpp"
#include "cpp/binary/advanced/b3/b3derivatives/binaryumdf/sbe/v1.8/messages/session.hpp"

namespace statistics {

// B3 Sbe C++ statistics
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
    uint64_t sequence_reset_message = 0;
    uint64_t sequence_message = 0;
    uint64_t empty_book_message = 0;
    uint64_t channel_reset_message = 0;
    uint64_t security_status_message = 0;
    uint64_t security_group_phase_message = 0;
    uint64_t deprecated_security_definition_message = 0;
    uint64_t security_definition_message = 0;
    uint64_t news_message = 0;
    uint64_t opening_price_message = 0;
    uint64_t theoretical_opening_price_message = 0;
    uint64_t closing_price_message = 0;
    uint64_t auction_imbalance_message = 0;
    uint64_t deprecated_price_band_message = 0;
    uint64_t quantity_band_message = 0;
    uint64_t price_band_message = 0;
    uint64_t high_price_message = 0;
    uint64_t low_price_message = 0;
    uint64_t last_trade_price_message = 0;
    uint64_t settlement_price_message = 0;
    uint64_t open_interest_message = 0;
    uint64_t snapshot_full_refresh_header_message = 0;
    uint64_t order_mbo_message = 0;
    uint64_t delete_order_mbo_message = 0;
    uint64_t mass_delete_orders_mbo_message = 0;
    uint64_t trade_message = 0;
    uint64_t forward_trade_message = 0;
    uint64_t execution_summary_message = 0;
    uint64_t execution_statistics_message = 0;
    uint64_t trade_bust_message = 0;
    uint64_t snapshot_full_refresh_orders_mbo_message = 0;

    explicit Statistics(const statistics::Options& options, packet::Parser& parser)
     : parser{ parser }, options{ options } {}

    // process udp packet: the session layer walks the segment and dispatches
    // each message back to this handler
    void udp() {
        const auto& frame = parser.frame();

        b3::b3derivatives::binaryumdf::sbe::v1_8::process_segment(*this, frame.payload, frame.payload_len, parser.source.timestamp_ns(), frame);

        // whatever dispatch did not recognise is unknown
        unknown_messages = total_messages - matched_messages;
    }

    // called once per segment, before any message is dispatched
    b3::b3derivatives::binaryumdf::sbe::v1_8::seq_action on_transport_header(const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&, const packet::Frame&) {
        // how many messages this segment holds is however many the walk finds; each is counted as it arrives

        return b3::b3derivatives::binaryumdf::sbe::v1_8::seq_action::process;
    }

    // one overload per dispatched message
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::sequence_reset_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++sequence_reset_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::sequence_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++sequence_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::empty_book_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++empty_book_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::channel_reset_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++channel_reset_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::security_status_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++security_status_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::security_group_phase_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++security_group_phase_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::deprecated_security_definition_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++deprecated_security_definition_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::security_definition_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++security_definition_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::news_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++news_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::opening_price_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++opening_price_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::theoretical_opening_price_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++theoretical_opening_price_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::closing_price_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++closing_price_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::auction_imbalance_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++auction_imbalance_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::deprecated_price_band_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++deprecated_price_band_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::quantity_band_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++quantity_band_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::price_band_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++price_band_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::high_price_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++high_price_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::low_price_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++low_price_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::last_trade_price_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++last_trade_price_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::settlement_price_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++settlement_price_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::open_interest_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++open_interest_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::snapshot_full_refresh_header_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++snapshot_full_refresh_header_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::order_mbo_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++order_mbo_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::delete_order_mbo_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++delete_order_mbo_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::mass_delete_orders_mbo_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++mass_delete_orders_mbo_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::trade_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++trade_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::forward_trade_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++forward_trade_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::execution_summary_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++execution_summary_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::execution_statistics_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++execution_statistics_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::trade_bust_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++trade_bust_message; ++matched_messages; ++total_messages; }
    void on_message(const b3::b3derivatives::binaryumdf::sbe::v1_8::snapshot_full_refresh_orders_mbo_message&, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
        { ++snapshot_full_refresh_orders_mbo_message; ++matched_messages; ++total_messages; }

    // a code none of the messages answer to: counted, so what the walk found adds up
    void on_unknown(const std::byte*, std::size_t, std::uint64_t, const b3::b3derivatives::binaryumdf::sbe::v1_8::packet_header&)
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
        std::cout << "  SequenceResetMessage                 " << sequence_reset_message << std::endl;
        std::cout << "  SequenceMessage                      " << sequence_message << std::endl;
        std::cout << "  EmptyBookMessage                     " << empty_book_message << std::endl;
        std::cout << "  ChannelResetMessage                  " << channel_reset_message << std::endl;
        std::cout << "  SecurityStatusMessage                " << security_status_message << std::endl;
        std::cout << "  SecurityGroupPhaseMessage            " << security_group_phase_message << std::endl;
        std::cout << "  DeprecatedSecurityDefinitionMessage  " << deprecated_security_definition_message << std::endl;
        std::cout << "  SecurityDefinitionMessage            " << security_definition_message << std::endl;
        std::cout << "  NewsMessage                          " << news_message << std::endl;
        std::cout << "  OpeningPriceMessage                  " << opening_price_message << std::endl;
        std::cout << "  TheoreticalOpeningPriceMessage       " << theoretical_opening_price_message << std::endl;
        std::cout << "  ClosingPriceMessage                  " << closing_price_message << std::endl;
        std::cout << "  AuctionImbalanceMessage              " << auction_imbalance_message << std::endl;
        std::cout << "  DeprecatedPriceBandMessage           " << deprecated_price_band_message << std::endl;
        std::cout << "  QuantityBandMessage                  " << quantity_band_message << std::endl;
        std::cout << "  PriceBandMessage                     " << price_band_message << std::endl;
        std::cout << "  HighPriceMessage                     " << high_price_message << std::endl;
        std::cout << "  LowPriceMessage                      " << low_price_message << std::endl;
        std::cout << "  LastTradePriceMessage                " << last_trade_price_message << std::endl;
        std::cout << "  SettlementPriceMessage               " << settlement_price_message << std::endl;
        std::cout << "  OpenInterestMessage                  " << open_interest_message << std::endl;
        std::cout << "  SnapshotFullRefreshHeaderMessage     " << snapshot_full_refresh_header_message << std::endl;
        std::cout << "  OrderMboMessage                      " << order_mbo_message << std::endl;
        std::cout << "  DeleteOrderMboMessage                " << delete_order_mbo_message << std::endl;
        std::cout << "  MassDeleteOrdersMboMessage           " << mass_delete_orders_mbo_message << std::endl;
        std::cout << "  TradeMessage                         " << trade_message << std::endl;
        std::cout << "  ForwardTradeMessage                  " << forward_trade_message << std::endl;
        std::cout << "  ExecutionSummaryMessage              " << execution_summary_message << std::endl;
        std::cout << "  ExecutionStatisticsMessage           " << execution_statistics_message << std::endl;
        std::cout << "  TradeBustMessage                     " << trade_bust_message << std::endl;
        std::cout << "  SnapshotFullRefreshOrdersMboMessage  " << snapshot_full_refresh_orders_mbo_message << std::endl;
    }
};
}
