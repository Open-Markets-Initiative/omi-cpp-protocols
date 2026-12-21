// B3.B3Derivatives.BinaryUmdf.Sbe.v1.8: messages/dispatch.hpp
#pragma once

#include <cstdint>
#include <cstddef>

#include "Definitions.hpp"
#include "../structs/MessageHeader.hpp"
#include "../structs/PacketHeader.hpp"
#include "../types/MessageLength.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_8 {

// Template-based message dispatch
// Handler must implement on_message() for each message type

template<typename Handler>
void dispatch(Handler& handler, const std::byte* buffer, std::size_t length, std::uint64_t packet_receive_time, const packet_header& transport) {
    (void)length;
    const auto* header = message_header::parse(buffer + sizeof(sbe_binaryumdf::message_length) + sizeof(sbe_binaryumdf::encoding_type));

    switch (header->template_id.get().value()) {
        case template_id::enum_type::sequence_reset_message:
            handler.on_message(*sequence_reset_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::sequence_message:
            handler.on_message(*sequence_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::empty_book_message:
            handler.on_message(*empty_book_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::channel_reset_message:
            handler.on_message(*channel_reset_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::security_status_message:
            handler.on_message(*security_status_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::security_group_phase_message:
            handler.on_message(*security_group_phase_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::deprecated_security_definition_message:
            handler.on_message(*deprecated_security_definition_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::security_definition_message:
            handler.on_message(*security_definition_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::news_message:
            handler.on_message(*news_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::opening_price_message:
            handler.on_message(*opening_price_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::theoretical_opening_price_message:
            handler.on_message(*theoretical_opening_price_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::closing_price_message:
            handler.on_message(*closing_price_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::auction_imbalance_message:
            handler.on_message(*auction_imbalance_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::deprecated_price_band_message:
            handler.on_message(*deprecated_price_band_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::quantity_band_message:
            handler.on_message(*quantity_band_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::price_band_message:
            handler.on_message(*price_band_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::high_price_message:
            handler.on_message(*high_price_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::low_price_message:
            handler.on_message(*low_price_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::last_trade_price_message:
            handler.on_message(*last_trade_price_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::settlement_price_message:
            handler.on_message(*settlement_price_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::open_interest_message:
            handler.on_message(*open_interest_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::snapshot_full_refresh_header_message:
            handler.on_message(*snapshot_full_refresh_header_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::order_mbo_message:
            handler.on_message(*order_mbo_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::delete_order_mbo_message:
            handler.on_message(*delete_order_mbo_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::mass_delete_orders_mbo_message:
            handler.on_message(*mass_delete_orders_mbo_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::trade_message:
            handler.on_message(*trade_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::forward_trade_message:
            handler.on_message(*forward_trade_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::execution_summary_message:
            handler.on_message(*execution_summary_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::execution_statistics_message:
            handler.on_message(*execution_statistics_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::trade_bust_message:
            handler.on_message(*trade_bust_message::parse(buffer), packet_receive_time, transport);
            break;
        case template_id::enum_type::snapshot_full_refresh_orders_mbo_message:
            handler.on_message(*snapshot_full_refresh_orders_mbo_message::parse(buffer), packet_receive_time, transport);
            break;
        default:
            // a code none of the messages answer to: the handler is told when it wants to be
            if constexpr (requires { handler.on_unknown(buffer, length, packet_receive_time, transport); }) {
                handler.on_unknown(buffer, length, packet_receive_time, transport);
            }
            break;
    }
}

}
