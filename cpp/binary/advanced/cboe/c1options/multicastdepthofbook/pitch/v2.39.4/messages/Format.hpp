// Cboe.C1Options.MulticastDepthOfBook.Pitch.v2.39.4: messages/Format.hpp
#pragma once

#include <ostream>
#include <string_view>

#include "TimeMessage.hpp"
#include "UnitClearMessage.hpp"
#include "AddOrderLongMessage.hpp"
#include "AddOrderShortMessage.hpp"
#include "AddOrderExpandedMessage.hpp"
#include "OrderExecutedMessage.hpp"
#include "OrderExecutedAtPriceSizeMessage.hpp"
#include "ReduceSizeLongMessage.hpp"
#include "ReduceSizeShortMessage.hpp"
#include "ModifyOrderLongMessage.hpp"
#include "ModifyOrderShortMessage.hpp"
#include "DeleteOrderMessage.hpp"
#include "TradeLongMessage.hpp"
#include "TradeShortMessage.hpp"
#include "TradeExpandedMessage.hpp"
#include "TradeBreakMessage.hpp"
#include "EndOfSessionMessage.hpp"
#include "SymbolMappingMessage.hpp"
#include "TradingStatusMessage.hpp"
#include "AuctionUpdateMessage.hpp"
#include "AuctionSummaryMessage.hpp"
#include "AuctionNotificationMessage.hpp"
#include "AuctionCancelMessage.hpp"
#include "AuctionTradeMessage.hpp"
#include "RetailPriceImprovementMessage.hpp"
#include "../structs/PacketHeader.hpp"
#include "../structs/MessageHeader.hpp"

namespace cboe::c1options::multicastdepthofbook::pitch::v2_39_4 {

namespace pitch_multicastdepthofbook = ::cboe::c1options::multicastdepthofbook::pitch::v2_39_4;

inline std::ostream& operator<<(std::ostream& os, const packet_header& value) {
    os << "length=" << value.length.get().value()
       << ",message_count=" << static_cast<unsigned>(value.message_count.get().value())
       << ",unit=" << static_cast<unsigned>(value.unit.get().value())
       << ",sequence=" << value.sequence.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const message_header& value) {
    os << "message_length=" << static_cast<unsigned>(value.message_length.get().value())
       << ",message_type=\"" << pitch_multicastdepthofbook::message_type::to_string(value.message_type.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const time_message& msg) {
    os << "time=" << msg.fields.time.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const unit_clear_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const add_order_long_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",side_indicator=\"" << pitch_multicastdepthofbook::side_indicator::to_string(msg.fields.side_indicator.get().value()) << '"'
       << ",long_quantity=" << msg.fields.long_quantity.get().value()
       << ",symbol=\"" << msg.fields.symbol.get_trimmed().value() << '"'
       << ",long_price=" << msg.fields.long_price.get().value()
       << ",add_flags=" << static_cast<unsigned>(msg.fields.add_flags.get().value())
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const add_order_short_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",side_indicator=\"" << pitch_multicastdepthofbook::side_indicator::to_string(msg.fields.side_indicator.get().value()) << '"'
       << ",short_quantity=" << msg.fields.short_quantity.get().value()
       << ",symbol=\"" << msg.fields.symbol.get_trimmed().value() << '"'
       << ",short_price=" << msg.fields.short_price.get().value()
       << ",add_flags=" << static_cast<unsigned>(msg.fields.add_flags.get().value())
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const add_order_expanded_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",side_indicator=\"" << pitch_multicastdepthofbook::side_indicator::to_string(msg.fields.side_indicator.get().value()) << '"'
       << ",long_quantity=" << msg.fields.long_quantity.get().value()
       << ",expanded_symbol=\"" << msg.fields.expanded_symbol.get_trimmed().value() << '"'
       << ",long_price=" << msg.fields.long_price.get().value()
       << ",add_flags=" << static_cast<unsigned>(msg.fields.add_flags.get().value())
       << ",participant_id=\"" << (msg.fields.participant_id.get_trimmed().has_value() ? msg.fields.participant_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",customer_indicator=\"" << (msg.fields.customer_indicator.get().has_value() ? pitch_multicastdepthofbook::customer_indicator::to_string(msg.fields.customer_indicator.get().value()) : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_executed_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",executed_quantity=" << msg.fields.executed_quantity.get().value()
       << ",execution_id=" << msg.fields.execution_id.get().value()
       << ",trade_condition=\"" << pitch_multicastdepthofbook::trade_condition::to_string(msg.fields.trade_condition.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_executed_at_price_size_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",executed_quantity=" << msg.fields.executed_quantity.get().value()
       << ",remaining_quantity=" << msg.fields.remaining_quantity.get().value()
       << ",execution_id=" << msg.fields.execution_id.get().value()
       << ",long_price=" << msg.fields.long_price.get().value()
       << ",trade_condition=\"" << pitch_multicastdepthofbook::trade_condition::to_string(msg.fields.trade_condition.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const reduce_size_long_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",canceled_long_quantity=" << msg.fields.canceled_long_quantity.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const reduce_size_short_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",canceled_short_quantity=" << msg.fields.canceled_short_quantity.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const modify_order_long_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",long_quantity=" << msg.fields.long_quantity.get().value()
       << ",long_price=" << msg.fields.long_price.get().value()
       << ",modify_flags=" << static_cast<unsigned>(msg.fields.modify_flags.get().value())
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const modify_order_short_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",short_quantity=" << msg.fields.short_quantity.get().value()
       << ",short_price=" << msg.fields.short_price.get().value()
       << ",modify_flags=" << static_cast<unsigned>(msg.fields.modify_flags.get().value())
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const delete_order_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const trade_long_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",side_indicator=\"" << pitch_multicastdepthofbook::side_indicator::to_string(msg.fields.side_indicator.get().value()) << '"'
       << ",long_quantity=" << msg.fields.long_quantity.get().value()
       << ",symbol=\"" << msg.fields.symbol.get_trimmed().value() << '"'
       << ",long_price=" << msg.fields.long_price.get().value()
       << ",execution_id=" << msg.fields.execution_id.get().value()
       << ",trade_condition=\"" << pitch_multicastdepthofbook::trade_condition::to_string(msg.fields.trade_condition.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const trade_short_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",side_indicator=\"" << pitch_multicastdepthofbook::side_indicator::to_string(msg.fields.side_indicator.get().value()) << '"'
       << ",short_quantity=" << msg.fields.short_quantity.get().value()
       << ",symbol=\"" << msg.fields.symbol.get_trimmed().value() << '"'
       << ",short_price=" << msg.fields.short_price.get().value()
       << ",execution_id=" << msg.fields.execution_id.get().value()
       << ",trade_condition=\"" << pitch_multicastdepthofbook::trade_condition::to_string(msg.fields.trade_condition.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const trade_expanded_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",side_indicator=\"" << pitch_multicastdepthofbook::side_indicator::to_string(msg.fields.side_indicator.get().value()) << '"'
       << ",long_quantity=" << msg.fields.long_quantity.get().value()
       << ",expanded_symbol=\"" << msg.fields.expanded_symbol.get_trimmed().value() << '"'
       << ",long_price=" << msg.fields.long_price.get().value()
       << ",execution_id=" << msg.fields.execution_id.get().value()
       << ",trade_condition=\"" << pitch_multicastdepthofbook::trade_condition::to_string(msg.fields.trade_condition.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const trade_break_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",execution_id=" << msg.fields.execution_id.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const end_of_session_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const symbol_mapping_message& msg) {
    os << "feed_symbol=\"" << msg.fields.feed_symbol.get_trimmed().value() << '"'
       << ",osi_symbol=\"" << msg.fields.osi_symbol.get_trimmed().value() << '"'
       << ",symbol_condition=\"" << pitch_multicastdepthofbook::symbol_condition::to_string(msg.fields.symbol_condition.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const trading_status_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",expanded_symbol=\"" << msg.fields.expanded_symbol.get_trimmed().value() << '"'
       << ",trading_status=\"" << pitch_multicastdepthofbook::trading_status::to_string(msg.fields.trading_status.get().value()) << '"'
       << ",reg_sho_action=\"" << pitch_multicastdepthofbook::reg_sho_action::to_string(msg.fields.reg_sho_action.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const auction_update_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",stock_symbol=\"" << msg.fields.stock_symbol.get_trimmed().value() << '"'
       << ",auction_type=\"" << pitch_multicastdepthofbook::auction_type::to_string(msg.fields.auction_type.get().value()) << '"'
       << ",reference_price=" << msg.fields.reference_price.get().value()
       << ",buy_shares=" << msg.fields.buy_shares.get().value()
       << ",sell_shares=" << msg.fields.sell_shares.get().value()
       << ",indicative_price=" << msg.fields.indicative_price.get().value()
       << ",auction_only_price=" << msg.fields.auction_only_price.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const auction_summary_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",stock_symbol=\"" << msg.fields.stock_symbol.get_trimmed().value() << '"'
       << ",auction_type=\"" << pitch_multicastdepthofbook::auction_type::to_string(msg.fields.auction_type.get().value()) << '"'
       << ",long_price=" << msg.fields.long_price.get().value()
       << ",shares=" << msg.fields.shares.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const auction_notification_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",symbol=\"" << msg.fields.symbol.get_trimmed().value() << '"'
       << ",auction_id=" << msg.fields.auction_id.get().value()
       << ",auction_type=\"" << pitch_multicastdepthofbook::auction_type::to_string(msg.fields.auction_type.get().value()) << '"'
       << ",side_indicator=\"" << pitch_multicastdepthofbook::side_indicator::to_string(msg.fields.side_indicator.get().value()) << '"'
       << ",long_price=" << msg.fields.long_price.get().value()
       << ",contracts=" << msg.fields.contracts.get().value()
       << ",customer_indicator=\"" << (msg.fields.customer_indicator.get().has_value() ? pitch_multicastdepthofbook::customer_indicator::to_string(msg.fields.customer_indicator.get().value()) : std::string_view("null")) << '"'
       << ",participant_id=\"" << (msg.fields.participant_id.get_trimmed().has_value() ? msg.fields.participant_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",auction_end_offset=" << msg.fields.auction_end_offset.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const auction_cancel_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",auction_id=" << msg.fields.auction_id.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const auction_trade_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",auction_id=" << msg.fields.auction_id.get().value()
       << ",execution_id=" << msg.fields.execution_id.get().value()
       << ",long_price=" << msg.fields.long_price.get().value()
       << ",contracts=" << msg.fields.contracts.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const retail_price_improvement_message& msg) {
    os << "time_offset=" << msg.fields.time_offset.get().value()
       << ",expanded_symbol=\"" << msg.fields.expanded_symbol.get_trimmed().value() << '"'
       << ",retail_price_improvement=\"" << pitch_multicastdepthofbook::retail_price_improvement::to_string(msg.fields.retail_price_improvement.get().value()) << '"'
       ;
    return os;
}

}
