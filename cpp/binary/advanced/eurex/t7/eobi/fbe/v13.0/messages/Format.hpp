// Eurex.T7.Eobi.Fbe.v13.0: messages/Format.hpp
#pragma once

#include <ostream>
#include <string_view>

#include "AddComplexInstrument.hpp"
#include "AddFlexibleInstrument.hpp"
#include "AddScaledSimpleInstrument.hpp"
#include "AuctionBbo.hpp"
#include "AuctionClearingPrice.hpp"
#include "CrossRequest.hpp"
#include "ExecutionSummary.hpp"
#include "FullOrderExecution.hpp"
#include "Heartbeat.hpp"
#include "InstrumentStateChange.hpp"
#include "InstrumentSummary.hpp"
#include "MassInstrumentStateChange.hpp"
#include "OrderAdd.hpp"
#include "OrderDelete.hpp"
#include "OrderMassDelete.hpp"
#include "OrderModify.hpp"
#include "OrderModifySamePrio.hpp"
#include "PartialOrderExecution.hpp"
#include "ProductStateChange.hpp"
#include "ProductSummary.hpp"
#include "QuoteRequest.hpp"
#include "SnapshotOrder.hpp"
#include "TesTradeReport.hpp"
#include "TopOfBook.hpp"
#include "TradeReport.hpp"
#include "TradeReversal.hpp"
#include "../structs/PacketHeader.hpp"
#include "../structs/MessageHeaderComp.hpp"

namespace eurex::t7::eobi::fbe::v13_0 {

namespace fbe_eobi = ::eurex::t7::eobi::fbe::v13_0;

inline std::ostream& operator<<(std::ostream& os, const packet_header& value) {
    os << "eobi_header.body_len=" << (value.eobi_header.body_len.get().has_value() ? std::to_string(value.eobi_header.body_len.get().value()) : std::string_view("null"))
       << ",eobi_header.template_id=\"" << (value.eobi_header.template_id.get().has_value() ? fbe_eobi::template_id::to_string(value.eobi_header.template_id.get().value()) : std::string_view("null")) << '"'
       << ",eobi_header.msg_seq_num=" << (value.eobi_header.msg_seq_num.get().has_value() ? std::to_string(value.eobi_header.msg_seq_num.get().value()) : std::string_view("null"))
       << ",appl_seq_num=" << (value.appl_seq_num.get().has_value() ? std::to_string(value.appl_seq_num.get().value()) : std::string_view("null"))
       << ",market_segment_id=" << (value.market_segment_id.get().has_value() ? std::to_string(value.market_segment_id.get().value()) : std::string_view("null"))
       << ",partition_id=" << (value.partition_id.get().has_value() ? std::to_string(value.partition_id.get().value()) : std::string_view("null"))
       << ",completion_indicator=\"" << (value.completion_indicator.get().has_value() ? fbe_eobi::completion_indicator::to_string(value.completion_indicator.get().value()) : std::string_view("null")) << '"'
       << ",appl_seq_reset_indicator=\"" << (value.appl_seq_reset_indicator.get().has_value() ? fbe_eobi::appl_seq_reset_indicator::to_string(value.appl_seq_reset_indicator.get().value()) : std::string_view("null")) << '"'
       << ",dscp=" << (value.dscp.get().has_value() ? std::to_string(value.dscp.get().value()) : std::string_view("null"))
       << ",transact_time=" << (value.transact_time.get().has_value() ? std::to_string(value.transact_time.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const message_header_comp& value) {
    os << "body_len=" << (value.body_len.get().has_value() ? std::to_string(value.body_len.get().value()) : std::string_view("null"))
       << ",template_id=\"" << (value.template_id.get().has_value() ? fbe_eobi::template_id::to_string(value.template_id.get().value()) : std::string_view("null")) << '"'
       << ",msg_seq_num=" << (value.msg_seq_num.get().has_value() ? std::to_string(value.msg_seq_num.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const add_complex_instrument& msg) {
    os << "security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",transact_time=" << (msg.fields.transact_time.get().has_value() ? std::to_string(msg.fields.transact_time.get().value()) : std::string_view("null"))
       << ",security_desc=\"" << (msg.fields.security_desc.get_trimmed().has_value() ? msg.fields.security_desc.get_trimmed().value() : std::string_view("null")) << '"'
       << ",security_sub_type=" << (msg.fields.security_sub_type.get().has_value() ? std::to_string(msg.fields.security_sub_type.get().value()) : std::string_view("null"))
       << ",product_complex=\"" << (msg.fields.product_complex.get().has_value() ? fbe_eobi::product_complex::to_string(msg.fields.product_complex.get().value()) : std::string_view("null")) << '"'
       << ",implied_market_indicator=\"" << (msg.fields.implied_market_indicator.get().has_value() ? fbe_eobi::implied_market_indicator::to_string(msg.fields.implied_market_indicator.get().value()) : std::string_view("null")) << '"'
       << ",quantity_scaling_factor=" << (msg.fields.quantity_scaling_factor.get().has_value() ? std::to_string(msg.fields.quantity_scaling_factor.get().value()) : std::string_view("null"))
       << ",leg_ratio_multiplier=" << (msg.fields.leg_ratio_multiplier.get().has_value() ? std::to_string(msg.fields.leg_ratio_multiplier.get().value()) : std::string_view("null"))
       << ",no_legs=" << (msg.fields.no_legs.get().has_value() ? std::to_string(msg.fields.no_legs.get().value()) : std::string_view("null"))
       << ",last_fragment=\"" << (msg.fields.last_fragment.get().has_value() ? fbe_eobi::last_fragment::to_string(msg.fields.last_fragment.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[0].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[0].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[0].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[1].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[1].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[1].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[2].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[2].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[2].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[3].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[3].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[3].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[4].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[4].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[4].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[5].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[5].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[5].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[6].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[6].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[6].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[7].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[7].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[7].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[8].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[8].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[8].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[9].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[9].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[9].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[10].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[10].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[10].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[11].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[11].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[11].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[12].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[12].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[12].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[13].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[13].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[13].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[14].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[14].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[14].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[15].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[15].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[15].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[16].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[16].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[16].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[17].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[17].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[17].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[18].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[18].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[18].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[19].leg_symbol=" << (msg.fields.instrmt_leg_grp_comp[19].leg_symbol.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[19].leg_symbol.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[0].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[0].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[0].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[1].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[1].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[1].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[2].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[2].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[2].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[3].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[3].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[3].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[4].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[4].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[4].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[5].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[5].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[5].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[6].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[6].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[6].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[7].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[7].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[7].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[8].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[8].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[8].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[9].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[9].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[9].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[10].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[10].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[10].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[11].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[11].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[11].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[12].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[12].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[12].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[13].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[13].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[13].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[14].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[14].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[14].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[15].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[15].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[15].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[16].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[16].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[16].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[17].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[17].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[17].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[18].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[18].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[18].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[19].leg_security_id=" << (msg.fields.instrmt_leg_grp_comp[19].leg_security_id.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[19].leg_security_id.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[0].leg_price=" << (msg.fields.instrmt_leg_grp_comp[0].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[0].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[1].leg_price=" << (msg.fields.instrmt_leg_grp_comp[1].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[1].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[2].leg_price=" << (msg.fields.instrmt_leg_grp_comp[2].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[2].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[3].leg_price=" << (msg.fields.instrmt_leg_grp_comp[3].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[3].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[4].leg_price=" << (msg.fields.instrmt_leg_grp_comp[4].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[4].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[5].leg_price=" << (msg.fields.instrmt_leg_grp_comp[5].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[5].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[6].leg_price=" << (msg.fields.instrmt_leg_grp_comp[6].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[6].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[7].leg_price=" << (msg.fields.instrmt_leg_grp_comp[7].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[7].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[8].leg_price=" << (msg.fields.instrmt_leg_grp_comp[8].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[8].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[9].leg_price=" << (msg.fields.instrmt_leg_grp_comp[9].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[9].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[10].leg_price=" << (msg.fields.instrmt_leg_grp_comp[10].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[10].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[11].leg_price=" << (msg.fields.instrmt_leg_grp_comp[11].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[11].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[12].leg_price=" << (msg.fields.instrmt_leg_grp_comp[12].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[12].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[13].leg_price=" << (msg.fields.instrmt_leg_grp_comp[13].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[13].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[14].leg_price=" << (msg.fields.instrmt_leg_grp_comp[14].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[14].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[15].leg_price=" << (msg.fields.instrmt_leg_grp_comp[15].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[15].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[16].leg_price=" << (msg.fields.instrmt_leg_grp_comp[16].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[16].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[17].leg_price=" << (msg.fields.instrmt_leg_grp_comp[17].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[17].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[18].leg_price=" << (msg.fields.instrmt_leg_grp_comp[18].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[18].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[19].leg_price=" << (msg.fields.instrmt_leg_grp_comp[19].leg_price.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[19].leg_price.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[0].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[0].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[0].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[1].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[1].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[1].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[2].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[2].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[2].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[3].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[3].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[3].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[4].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[4].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[4].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[5].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[5].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[5].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[6].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[6].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[6].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[7].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[7].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[7].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[8].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[8].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[8].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[9].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[9].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[9].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[10].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[10].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[10].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[11].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[11].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[11].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[12].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[12].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[12].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[13].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[13].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[13].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[14].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[14].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[14].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[15].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[15].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[15].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[16].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[16].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[16].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[17].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[17].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[17].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[18].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[18].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[18].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[19].leg_ratio_qty=" << (msg.fields.instrmt_leg_grp_comp[19].leg_ratio_qty.get().has_value() ? std::to_string(msg.fields.instrmt_leg_grp_comp[19].leg_ratio_qty.get().value()) : std::string_view("null"))
       << ",instrmt_leg_grp_comp[0].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[0].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[0].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[1].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[1].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[1].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[2].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[2].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[2].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[3].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[3].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[3].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[4].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[4].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[4].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[5].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[5].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[5].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[6].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[6].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[6].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[7].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[7].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[7].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[8].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[8].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[8].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[9].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[9].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[9].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[10].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[10].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[10].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[11].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[11].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[11].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[12].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[12].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[12].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[13].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[13].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[13].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[14].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[14].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[14].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[15].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[15].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[15].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[16].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[16].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[16].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[17].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[17].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[17].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[18].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[18].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[18].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[19].leg_security_type=\"" << (msg.fields.instrmt_leg_grp_comp[19].leg_security_type.get().has_value() ? fbe_eobi::leg_security_type::to_string(msg.fields.instrmt_leg_grp_comp[19].leg_security_type.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[0].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[0].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[0].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[1].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[1].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[1].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[2].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[2].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[2].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[3].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[3].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[3].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[4].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[4].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[4].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[5].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[5].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[5].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[6].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[6].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[6].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[7].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[7].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[7].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[8].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[8].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[8].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[9].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[9].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[9].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[10].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[10].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[10].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[11].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[11].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[11].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[12].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[12].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[12].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[13].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[13].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[13].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[14].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[14].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[14].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[15].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[15].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[15].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[16].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[16].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[16].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[17].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[17].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[17].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[18].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[18].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[18].leg_side.get().value()) : std::string_view("null")) << '"'
       << ",instrmt_leg_grp_comp[19].leg_side=\"" << (msg.fields.instrmt_leg_grp_comp[19].leg_side.get().has_value() ? fbe_eobi::leg_side::to_string(msg.fields.instrmt_leg_grp_comp[19].leg_side.get().value()) : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const add_flexible_instrument& msg) {
    os << "security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",transact_time=" << (msg.fields.transact_time.get().has_value() ? std::to_string(msg.fields.transact_time.get().value()) : std::string_view("null"))
       << ",security_desc=\"" << (msg.fields.security_desc.get_trimmed().has_value() ? msg.fields.security_desc.get_trimmed().value() : std::string_view("null")) << '"'
       << ",security_type=\"" << (msg.fields.security_type.get().has_value() ? fbe_eobi::security_type::to_string(msg.fields.security_type.get().value()) : std::string_view("null")) << '"'
       << ",put_or_call=\"" << (msg.fields.put_or_call.get().has_value() ? fbe_eobi::put_or_call::to_string(msg.fields.put_or_call.get().value()) : std::string_view("null")) << '"'
       << ",exercise_style=\"" << (msg.fields.exercise_style.get().has_value() ? fbe_eobi::exercise_style::to_string(msg.fields.exercise_style.get().value()) : std::string_view("null")) << '"'
       << ",settl_method=\"" << (msg.fields.settl_method.get().has_value() ? fbe_eobi::settl_method::to_string(msg.fields.settl_method.get().value()) : std::string_view("null")) << '"'
       << ",maturity_date=" << (msg.fields.maturity_date.get().has_value() ? std::to_string(msg.fields.maturity_date.get().value()) : std::string_view("null"))
       << ",strike_price=" << (msg.fields.strike_price.get().has_value() ? std::to_string(msg.fields.strike_price.get().value()) : std::string_view("null"))
       << ",opt_attribute=" << (msg.fields.opt_attribute.get().has_value() ? std::to_string(msg.fields.opt_attribute.get().value()) : std::string_view("null"))
       << ",contract_date=" << (msg.fields.contract_date.get().has_value() ? std::to_string(msg.fields.contract_date.get().value()) : std::string_view("null"))
       << ",security_reference_data_supplement=" << (msg.fields.security_reference_data_supplement.get().has_value() ? std::to_string(msg.fields.security_reference_data_supplement.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const add_scaled_simple_instrument& msg) {
    os << "security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",transact_time=" << (msg.fields.transact_time.get().has_value() ? std::to_string(msg.fields.transact_time.get().value()) : std::string_view("null"))
       << ",security_desc=\"" << (msg.fields.security_desc.get_trimmed().has_value() ? msg.fields.security_desc.get_trimmed().value() : std::string_view("null")) << '"'
       << ",security_type=\"" << (msg.fields.security_type.get().has_value() ? fbe_eobi::security_type::to_string(msg.fields.security_type.get().value()) : std::string_view("null")) << '"'
       << ",quantity_scaling_factor=" << (msg.fields.quantity_scaling_factor.get().has_value() ? std::to_string(msg.fields.quantity_scaling_factor.get().value()) : std::string_view("null"))
       << ",related_instrument_grp_comp.related_security_id=" << (msg.fields.related_instrument_grp_comp.related_security_id.get().has_value() ? std::to_string(msg.fields.related_instrument_grp_comp.related_security_id.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const auction_bbo& msg) {
    os << "transact_time=" << (msg.fields.transact_time.get().has_value() ? std::to_string(msg.fields.transact_time.get().value()) : std::string_view("null"))
       << ",security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",bid_px=" << (msg.fields.bid_px.get().has_value() ? std::to_string(msg.fields.bid_px.get().value()) : std::string_view("null"))
       << ",offer_px=" << (msg.fields.offer_px.get().has_value() ? std::to_string(msg.fields.offer_px.get().value()) : std::string_view("null"))
       << ",bid_size=" << (msg.fields.bid_size.get().has_value() ? std::to_string(msg.fields.bid_size.get().value()) : std::string_view("null"))
       << ",offer_size=" << (msg.fields.offer_size.get().has_value() ? std::to_string(msg.fields.offer_size.get().value()) : std::string_view("null"))
       << ",potential_security_trading_event=\"" << (msg.fields.potential_security_trading_event.get().has_value() ? fbe_eobi::potential_security_trading_event::to_string(msg.fields.potential_security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",bid_ord_type=\"" << (msg.fields.bid_ord_type.get().has_value() ? fbe_eobi::bid_ord_type::to_string(msg.fields.bid_ord_type.get().value()) : std::string_view("null")) << '"'
       << ",offer_ord_type=\"" << (msg.fields.offer_ord_type.get().has_value() ? fbe_eobi::offer_ord_type::to_string(msg.fields.offer_ord_type.get().value()) : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const auction_clearing_price& msg) {
    os << "transact_time=" << (msg.fields.transact_time.get().has_value() ? std::to_string(msg.fields.transact_time.get().value()) : std::string_view("null"))
       << ",security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",last_px=" << (msg.fields.last_px.get().has_value() ? std::to_string(msg.fields.last_px.get().value()) : std::string_view("null"))
       << ",last_qty=" << (msg.fields.last_qty.get().has_value() ? std::to_string(msg.fields.last_qty.get().value()) : std::string_view("null"))
       << ",imbalance_qty=" << (msg.fields.imbalance_qty.get().has_value() ? std::to_string(msg.fields.imbalance_qty.get().value()) : std::string_view("null"))
       << ",security_trading_status=\"" << (msg.fields.security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",potential_security_trading_event=\"" << (msg.fields.potential_security_trading_event.get().has_value() ? fbe_eobi::potential_security_trading_event::to_string(msg.fields.potential_security_trading_event.get().value()) : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const cross_request& msg) {
    os << "security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",last_px=" << (msg.fields.last_px.get().has_value() ? std::to_string(msg.fields.last_px.get().value()) : std::string_view("null"))
       << ",last_qty=" << (msg.fields.last_qty.get().has_value() ? std::to_string(msg.fields.last_qty.get().value()) : std::string_view("null"))
       << ",side=\"" << (msg.fields.side.get().has_value() ? fbe_eobi::side::to_string(msg.fields.side.get().value()) : std::string_view("null")) << '"'
       << ",cross_request_type=\"" << (msg.fields.cross_request_type.get().has_value() ? fbe_eobi::cross_request_type::to_string(msg.fields.cross_request_type.get().value()) : std::string_view("null")) << '"'
       << ",input_source=\"" << (msg.fields.input_source.get().has_value() ? fbe_eobi::input_source::to_string(msg.fields.input_source.get().value()) : std::string_view("null")) << '"'
       << ",transact_time=" << (msg.fields.transact_time.get().has_value() ? std::to_string(msg.fields.transact_time.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const execution_summary& msg) {
    os << "security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",request_time=" << (msg.fields.request_time.get().has_value() ? std::to_string(msg.fields.request_time.get().value()) : std::string_view("null"))
       << ",exec_id=" << (msg.fields.exec_id.get().has_value() ? std::to_string(msg.fields.exec_id.get().value()) : std::string_view("null"))
       << ",last_qty=" << (msg.fields.last_qty.get().has_value() ? std::to_string(msg.fields.last_qty.get().value()) : std::string_view("null"))
       << ",aggressor_side=\"" << (msg.fields.aggressor_side.get().has_value() ? fbe_eobi::aggressor_side::to_string(msg.fields.aggressor_side.get().value()) : std::string_view("null")) << '"'
       << ",trade_condition=\"" << (msg.fields.trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.trade_condition.get().value()) : std::string_view("null")) << '"'
       << ",trading_hhi_indicator=" << (msg.fields.trading_hhi_indicator.get().has_value() ? std::to_string(msg.fields.trading_hhi_indicator.get().value()) : std::string_view("null"))
       << ",last_px=" << (msg.fields.last_px.get().has_value() ? std::to_string(msg.fields.last_px.get().value()) : std::string_view("null"))
       << ",remaining_order_details_comp.trd_reg_ts_prev_time_priority=" << (msg.fields.remaining_order_details_comp.trd_reg_ts_prev_time_priority.get().has_value() ? std::to_string(msg.fields.remaining_order_details_comp.trd_reg_ts_prev_time_priority.get().value()) : std::string_view("null"))
       << ",remaining_order_details_comp.display_qty=" << (msg.fields.remaining_order_details_comp.display_qty.get().has_value() ? std::to_string(msg.fields.remaining_order_details_comp.display_qty.get().value()) : std::string_view("null"))
       << ",remaining_order_details_comp.price=" << (msg.fields.remaining_order_details_comp.price.get().has_value() ? std::to_string(msg.fields.remaining_order_details_comp.price.get().value()) : std::string_view("null"))
       << ",resting_hidden_qty=" << (msg.fields.resting_hidden_qty.get().has_value() ? std::to_string(msg.fields.resting_hidden_qty.get().value()) : std::string_view("null"))
       << ",resting_cxl_qty=" << (msg.fields.resting_cxl_qty.get().has_value() ? std::to_string(msg.fields.resting_cxl_qty.get().value()) : std::string_view("null"))
       << ",aggressor_time=" << (msg.fields.aggressor_time.get().has_value() ? std::to_string(msg.fields.aggressor_time.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const full_order_execution& msg) {
    os << "side=\"" << (msg.fields.side.get().has_value() ? fbe_eobi::side::to_string(msg.fields.side.get().value()) : std::string_view("null")) << '"'
       << ",ord_type=\"" << (msg.fields.ord_type.get().has_value() ? fbe_eobi::ord_type::to_string(msg.fields.ord_type.get().value()) : std::string_view("null")) << '"'
       << ",algorithmic_trade_indicator=\"" << (msg.fields.algorithmic_trade_indicator.get().has_value() ? fbe_eobi::algorithmic_trade_indicator::to_string(msg.fields.algorithmic_trade_indicator.get().value()) : std::string_view("null")) << '"'
       << ",hhi_indicator=\"" << (msg.fields.hhi_indicator.get().has_value() ? fbe_eobi::hhi_indicator::to_string(msg.fields.hhi_indicator.get().value()) : std::string_view("null")) << '"'
       << ",trd_match_id=" << (msg.fields.trd_match_id.get().has_value() ? std::to_string(msg.fields.trd_match_id.get().value()) : std::string_view("null"))
       << ",price=" << (msg.fields.price.get().has_value() ? std::to_string(msg.fields.price.get().value()) : std::string_view("null"))
       << ",trd_reg_ts_time_priority=" << (msg.fields.trd_reg_ts_time_priority.get().has_value() ? std::to_string(msg.fields.trd_reg_ts_time_priority.get().value()) : std::string_view("null"))
       << ",security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",last_qty=" << (msg.fields.last_qty.get().has_value() ? std::to_string(msg.fields.last_qty.get().value()) : std::string_view("null"))
       << ",last_px=" << (msg.fields.last_px.get().has_value() ? std::to_string(msg.fields.last_px.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const heartbeat& msg) {
    os << "last_msg_seq_num_processed=" << (msg.fields.last_msg_seq_num_processed.get().has_value() ? std::to_string(msg.fields.last_msg_seq_num_processed.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const instrument_state_change& msg) {
    os << "security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",security_status=\"" << (msg.fields.security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.security_status.get().value()) : std::string_view("null")) << '"'
       << ",security_trading_status=\"" << (msg.fields.security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",market_condition=\"" << (msg.fields.market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.market_condition.get().value()) : std::string_view("null")) << '"'
       << ",fast_market_indicator=\"" << (msg.fields.fast_market_indicator.get().has_value() ? fbe_eobi::fast_market_indicator::to_string(msg.fields.fast_market_indicator.get().value()) : std::string_view("null")) << '"'
       << ",security_trading_event=\"" << (msg.fields.security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sold_out_indicator=\"" << (msg.fields.sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",high_px=" << (msg.fields.high_px.get().has_value() ? std::to_string(msg.fields.high_px.get().value()) : std::string_view("null"))
       << ",low_px=" << (msg.fields.low_px.get().has_value() ? std::to_string(msg.fields.low_px.get().value()) : std::string_view("null"))
       << ",transact_time=" << (msg.fields.transact_time.get().has_value() ? std::to_string(msg.fields.transact_time.get().value()) : std::string_view("null"))
       << ",tes_security_status=\"" << (msg.fields.tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.tes_security_status.get().value()) : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const instrument_summary& msg) {
    os << "security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",last_update_time=" << (msg.fields.last_update_time.get().has_value() ? std::to_string(msg.fields.last_update_time.get().value()) : std::string_view("null"))
       << ",trd_reg_ts_execution_time=" << (msg.fields.trd_reg_ts_execution_time.get().has_value() ? std::to_string(msg.fields.trd_reg_ts_execution_time.get().value()) : std::string_view("null"))
       << ",tot_no_orders=" << (msg.fields.tot_no_orders.get().has_value() ? std::to_string(msg.fields.tot_no_orders.get().value()) : std::string_view("null"))
       << ",security_status=\"" << (msg.fields.security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.security_status.get().value()) : std::string_view("null")) << '"'
       << ",security_trading_status=\"" << (msg.fields.security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",market_condition=\"" << (msg.fields.market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.market_condition.get().value()) : std::string_view("null")) << '"'
       << ",fast_market_indicator=\"" << (msg.fields.fast_market_indicator.get().has_value() ? fbe_eobi::fast_market_indicator::to_string(msg.fields.fast_market_indicator.get().value()) : std::string_view("null")) << '"'
       << ",security_trading_event=\"" << (msg.fields.security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sold_out_indicator=\"" << (msg.fields.sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",high_px=" << (msg.fields.high_px.get().has_value() ? std::to_string(msg.fields.high_px.get().value()) : std::string_view("null"))
       << ",low_px=" << (msg.fields.low_px.get().has_value() ? std::to_string(msg.fields.low_px.get().value()) : std::string_view("null"))
       << ",product_complex=\"" << (msg.fields.product_complex.get().has_value() ? fbe_eobi::product_complex::to_string(msg.fields.product_complex.get().value()) : std::string_view("null")) << '"'
       << ",no_md_entries=" << (msg.fields.no_md_entries.get().has_value() ? std::to_string(msg.fields.no_md_entries.get().value()) : std::string_view("null"))
       << ",tes_security_status=\"" << (msg.fields.tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[0].md_entry_px=" << (msg.fields.md_instrument_entry_grp_comp[0].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[0].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[1].md_entry_px=" << (msg.fields.md_instrument_entry_grp_comp[1].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[1].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[2].md_entry_px=" << (msg.fields.md_instrument_entry_grp_comp[2].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[2].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[3].md_entry_px=" << (msg.fields.md_instrument_entry_grp_comp[3].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[3].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[4].md_entry_px=" << (msg.fields.md_instrument_entry_grp_comp[4].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[4].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[5].md_entry_px=" << (msg.fields.md_instrument_entry_grp_comp[5].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[5].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[6].md_entry_px=" << (msg.fields.md_instrument_entry_grp_comp[6].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[6].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[7].md_entry_px=" << (msg.fields.md_instrument_entry_grp_comp[7].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[7].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[8].md_entry_px=" << (msg.fields.md_instrument_entry_grp_comp[8].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[8].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[9].md_entry_px=" << (msg.fields.md_instrument_entry_grp_comp[9].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[9].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[10].md_entry_px=" << (msg.fields.md_instrument_entry_grp_comp[10].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[10].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[11].md_entry_px=" << (msg.fields.md_instrument_entry_grp_comp[11].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[11].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[12].md_entry_px=" << (msg.fields.md_instrument_entry_grp_comp[12].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[12].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[13].md_entry_px=" << (msg.fields.md_instrument_entry_grp_comp[13].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[13].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[14].md_entry_px=" << (msg.fields.md_instrument_entry_grp_comp[14].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[14].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[0].md_entry_size=" << (msg.fields.md_instrument_entry_grp_comp[0].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[0].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[1].md_entry_size=" << (msg.fields.md_instrument_entry_grp_comp[1].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[1].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[2].md_entry_size=" << (msg.fields.md_instrument_entry_grp_comp[2].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[2].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[3].md_entry_size=" << (msg.fields.md_instrument_entry_grp_comp[3].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[3].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[4].md_entry_size=" << (msg.fields.md_instrument_entry_grp_comp[4].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[4].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[5].md_entry_size=" << (msg.fields.md_instrument_entry_grp_comp[5].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[5].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[6].md_entry_size=" << (msg.fields.md_instrument_entry_grp_comp[6].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[6].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[7].md_entry_size=" << (msg.fields.md_instrument_entry_grp_comp[7].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[7].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[8].md_entry_size=" << (msg.fields.md_instrument_entry_grp_comp[8].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[8].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[9].md_entry_size=" << (msg.fields.md_instrument_entry_grp_comp[9].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[9].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[10].md_entry_size=" << (msg.fields.md_instrument_entry_grp_comp[10].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[10].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[11].md_entry_size=" << (msg.fields.md_instrument_entry_grp_comp[11].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[11].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[12].md_entry_size=" << (msg.fields.md_instrument_entry_grp_comp[12].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[12].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[13].md_entry_size=" << (msg.fields.md_instrument_entry_grp_comp[13].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[13].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[14].md_entry_size=" << (msg.fields.md_instrument_entry_grp_comp[14].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[14].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[0].md_origin_type=\"" << (msg.fields.md_instrument_entry_grp_comp[0].md_origin_type.get().has_value() ? fbe_eobi::md_origin_type::to_string(msg.fields.md_instrument_entry_grp_comp[0].md_origin_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[1].md_origin_type=\"" << (msg.fields.md_instrument_entry_grp_comp[1].md_origin_type.get().has_value() ? fbe_eobi::md_origin_type::to_string(msg.fields.md_instrument_entry_grp_comp[1].md_origin_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[2].md_origin_type=\"" << (msg.fields.md_instrument_entry_grp_comp[2].md_origin_type.get().has_value() ? fbe_eobi::md_origin_type::to_string(msg.fields.md_instrument_entry_grp_comp[2].md_origin_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[3].md_origin_type=\"" << (msg.fields.md_instrument_entry_grp_comp[3].md_origin_type.get().has_value() ? fbe_eobi::md_origin_type::to_string(msg.fields.md_instrument_entry_grp_comp[3].md_origin_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[4].md_origin_type=\"" << (msg.fields.md_instrument_entry_grp_comp[4].md_origin_type.get().has_value() ? fbe_eobi::md_origin_type::to_string(msg.fields.md_instrument_entry_grp_comp[4].md_origin_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[5].md_origin_type=\"" << (msg.fields.md_instrument_entry_grp_comp[5].md_origin_type.get().has_value() ? fbe_eobi::md_origin_type::to_string(msg.fields.md_instrument_entry_grp_comp[5].md_origin_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[6].md_origin_type=\"" << (msg.fields.md_instrument_entry_grp_comp[6].md_origin_type.get().has_value() ? fbe_eobi::md_origin_type::to_string(msg.fields.md_instrument_entry_grp_comp[6].md_origin_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[7].md_origin_type=\"" << (msg.fields.md_instrument_entry_grp_comp[7].md_origin_type.get().has_value() ? fbe_eobi::md_origin_type::to_string(msg.fields.md_instrument_entry_grp_comp[7].md_origin_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[8].md_origin_type=\"" << (msg.fields.md_instrument_entry_grp_comp[8].md_origin_type.get().has_value() ? fbe_eobi::md_origin_type::to_string(msg.fields.md_instrument_entry_grp_comp[8].md_origin_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[9].md_origin_type=\"" << (msg.fields.md_instrument_entry_grp_comp[9].md_origin_type.get().has_value() ? fbe_eobi::md_origin_type::to_string(msg.fields.md_instrument_entry_grp_comp[9].md_origin_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[10].md_origin_type=\"" << (msg.fields.md_instrument_entry_grp_comp[10].md_origin_type.get().has_value() ? fbe_eobi::md_origin_type::to_string(msg.fields.md_instrument_entry_grp_comp[10].md_origin_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[11].md_origin_type=\"" << (msg.fields.md_instrument_entry_grp_comp[11].md_origin_type.get().has_value() ? fbe_eobi::md_origin_type::to_string(msg.fields.md_instrument_entry_grp_comp[11].md_origin_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[12].md_origin_type=\"" << (msg.fields.md_instrument_entry_grp_comp[12].md_origin_type.get().has_value() ? fbe_eobi::md_origin_type::to_string(msg.fields.md_instrument_entry_grp_comp[12].md_origin_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[13].md_origin_type=\"" << (msg.fields.md_instrument_entry_grp_comp[13].md_origin_type.get().has_value() ? fbe_eobi::md_origin_type::to_string(msg.fields.md_instrument_entry_grp_comp[13].md_origin_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[14].md_origin_type=\"" << (msg.fields.md_instrument_entry_grp_comp[14].md_origin_type.get().has_value() ? fbe_eobi::md_origin_type::to_string(msg.fields.md_instrument_entry_grp_comp[14].md_origin_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[0].md_entry_type=\"" << (msg.fields.md_instrument_entry_grp_comp[0].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_instrument_entry_grp_comp[0].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[1].md_entry_type=\"" << (msg.fields.md_instrument_entry_grp_comp[1].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_instrument_entry_grp_comp[1].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[2].md_entry_type=\"" << (msg.fields.md_instrument_entry_grp_comp[2].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_instrument_entry_grp_comp[2].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[3].md_entry_type=\"" << (msg.fields.md_instrument_entry_grp_comp[3].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_instrument_entry_grp_comp[3].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[4].md_entry_type=\"" << (msg.fields.md_instrument_entry_grp_comp[4].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_instrument_entry_grp_comp[4].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[5].md_entry_type=\"" << (msg.fields.md_instrument_entry_grp_comp[5].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_instrument_entry_grp_comp[5].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[6].md_entry_type=\"" << (msg.fields.md_instrument_entry_grp_comp[6].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_instrument_entry_grp_comp[6].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[7].md_entry_type=\"" << (msg.fields.md_instrument_entry_grp_comp[7].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_instrument_entry_grp_comp[7].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[8].md_entry_type=\"" << (msg.fields.md_instrument_entry_grp_comp[8].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_instrument_entry_grp_comp[8].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[9].md_entry_type=\"" << (msg.fields.md_instrument_entry_grp_comp[9].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_instrument_entry_grp_comp[9].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[10].md_entry_type=\"" << (msg.fields.md_instrument_entry_grp_comp[10].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_instrument_entry_grp_comp[10].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[11].md_entry_type=\"" << (msg.fields.md_instrument_entry_grp_comp[11].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_instrument_entry_grp_comp[11].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[12].md_entry_type=\"" << (msg.fields.md_instrument_entry_grp_comp[12].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_instrument_entry_grp_comp[12].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[13].md_entry_type=\"" << (msg.fields.md_instrument_entry_grp_comp[13].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_instrument_entry_grp_comp[13].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[14].md_entry_type=\"" << (msg.fields.md_instrument_entry_grp_comp[14].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_instrument_entry_grp_comp[14].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[0].trade_condition=\"" << (msg.fields.md_instrument_entry_grp_comp[0].trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.md_instrument_entry_grp_comp[0].trade_condition.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[1].trade_condition=\"" << (msg.fields.md_instrument_entry_grp_comp[1].trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.md_instrument_entry_grp_comp[1].trade_condition.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[2].trade_condition=\"" << (msg.fields.md_instrument_entry_grp_comp[2].trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.md_instrument_entry_grp_comp[2].trade_condition.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[3].trade_condition=\"" << (msg.fields.md_instrument_entry_grp_comp[3].trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.md_instrument_entry_grp_comp[3].trade_condition.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[4].trade_condition=\"" << (msg.fields.md_instrument_entry_grp_comp[4].trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.md_instrument_entry_grp_comp[4].trade_condition.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[5].trade_condition=\"" << (msg.fields.md_instrument_entry_grp_comp[5].trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.md_instrument_entry_grp_comp[5].trade_condition.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[6].trade_condition=\"" << (msg.fields.md_instrument_entry_grp_comp[6].trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.md_instrument_entry_grp_comp[6].trade_condition.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[7].trade_condition=\"" << (msg.fields.md_instrument_entry_grp_comp[7].trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.md_instrument_entry_grp_comp[7].trade_condition.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[8].trade_condition=\"" << (msg.fields.md_instrument_entry_grp_comp[8].trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.md_instrument_entry_grp_comp[8].trade_condition.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[9].trade_condition=\"" << (msg.fields.md_instrument_entry_grp_comp[9].trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.md_instrument_entry_grp_comp[9].trade_condition.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[10].trade_condition=\"" << (msg.fields.md_instrument_entry_grp_comp[10].trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.md_instrument_entry_grp_comp[10].trade_condition.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[11].trade_condition=\"" << (msg.fields.md_instrument_entry_grp_comp[11].trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.md_instrument_entry_grp_comp[11].trade_condition.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[12].trade_condition=\"" << (msg.fields.md_instrument_entry_grp_comp[12].trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.md_instrument_entry_grp_comp[12].trade_condition.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[13].trade_condition=\"" << (msg.fields.md_instrument_entry_grp_comp[13].trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.md_instrument_entry_grp_comp[13].trade_condition.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[14].trade_condition=\"" << (msg.fields.md_instrument_entry_grp_comp[14].trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.md_instrument_entry_grp_comp[14].trade_condition.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[0].trd_type=\"" << (msg.fields.md_instrument_entry_grp_comp[0].trd_type.get().has_value() ? fbe_eobi::trd_type::to_string(msg.fields.md_instrument_entry_grp_comp[0].trd_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[1].trd_type=\"" << (msg.fields.md_instrument_entry_grp_comp[1].trd_type.get().has_value() ? fbe_eobi::trd_type::to_string(msg.fields.md_instrument_entry_grp_comp[1].trd_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[2].trd_type=\"" << (msg.fields.md_instrument_entry_grp_comp[2].trd_type.get().has_value() ? fbe_eobi::trd_type::to_string(msg.fields.md_instrument_entry_grp_comp[2].trd_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[3].trd_type=\"" << (msg.fields.md_instrument_entry_grp_comp[3].trd_type.get().has_value() ? fbe_eobi::trd_type::to_string(msg.fields.md_instrument_entry_grp_comp[3].trd_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[4].trd_type=\"" << (msg.fields.md_instrument_entry_grp_comp[4].trd_type.get().has_value() ? fbe_eobi::trd_type::to_string(msg.fields.md_instrument_entry_grp_comp[4].trd_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[5].trd_type=\"" << (msg.fields.md_instrument_entry_grp_comp[5].trd_type.get().has_value() ? fbe_eobi::trd_type::to_string(msg.fields.md_instrument_entry_grp_comp[5].trd_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[6].trd_type=\"" << (msg.fields.md_instrument_entry_grp_comp[6].trd_type.get().has_value() ? fbe_eobi::trd_type::to_string(msg.fields.md_instrument_entry_grp_comp[6].trd_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[7].trd_type=\"" << (msg.fields.md_instrument_entry_grp_comp[7].trd_type.get().has_value() ? fbe_eobi::trd_type::to_string(msg.fields.md_instrument_entry_grp_comp[7].trd_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[8].trd_type=\"" << (msg.fields.md_instrument_entry_grp_comp[8].trd_type.get().has_value() ? fbe_eobi::trd_type::to_string(msg.fields.md_instrument_entry_grp_comp[8].trd_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[9].trd_type=\"" << (msg.fields.md_instrument_entry_grp_comp[9].trd_type.get().has_value() ? fbe_eobi::trd_type::to_string(msg.fields.md_instrument_entry_grp_comp[9].trd_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[10].trd_type=\"" << (msg.fields.md_instrument_entry_grp_comp[10].trd_type.get().has_value() ? fbe_eobi::trd_type::to_string(msg.fields.md_instrument_entry_grp_comp[10].trd_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[11].trd_type=\"" << (msg.fields.md_instrument_entry_grp_comp[11].trd_type.get().has_value() ? fbe_eobi::trd_type::to_string(msg.fields.md_instrument_entry_grp_comp[11].trd_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[12].trd_type=\"" << (msg.fields.md_instrument_entry_grp_comp[12].trd_type.get().has_value() ? fbe_eobi::trd_type::to_string(msg.fields.md_instrument_entry_grp_comp[12].trd_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[13].trd_type=\"" << (msg.fields.md_instrument_entry_grp_comp[13].trd_type.get().has_value() ? fbe_eobi::trd_type::to_string(msg.fields.md_instrument_entry_grp_comp[13].trd_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[14].trd_type=\"" << (msg.fields.md_instrument_entry_grp_comp[14].trd_type.get().has_value() ? fbe_eobi::trd_type::to_string(msg.fields.md_instrument_entry_grp_comp[14].trd_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[0].multi_leg_reporting_type=\"" << (msg.fields.md_instrument_entry_grp_comp[0].multi_leg_reporting_type.get().has_value() ? fbe_eobi::multi_leg_reporting_type::to_string(msg.fields.md_instrument_entry_grp_comp[0].multi_leg_reporting_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[1].multi_leg_reporting_type=\"" << (msg.fields.md_instrument_entry_grp_comp[1].multi_leg_reporting_type.get().has_value() ? fbe_eobi::multi_leg_reporting_type::to_string(msg.fields.md_instrument_entry_grp_comp[1].multi_leg_reporting_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[2].multi_leg_reporting_type=\"" << (msg.fields.md_instrument_entry_grp_comp[2].multi_leg_reporting_type.get().has_value() ? fbe_eobi::multi_leg_reporting_type::to_string(msg.fields.md_instrument_entry_grp_comp[2].multi_leg_reporting_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[3].multi_leg_reporting_type=\"" << (msg.fields.md_instrument_entry_grp_comp[3].multi_leg_reporting_type.get().has_value() ? fbe_eobi::multi_leg_reporting_type::to_string(msg.fields.md_instrument_entry_grp_comp[3].multi_leg_reporting_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[4].multi_leg_reporting_type=\"" << (msg.fields.md_instrument_entry_grp_comp[4].multi_leg_reporting_type.get().has_value() ? fbe_eobi::multi_leg_reporting_type::to_string(msg.fields.md_instrument_entry_grp_comp[4].multi_leg_reporting_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[5].multi_leg_reporting_type=\"" << (msg.fields.md_instrument_entry_grp_comp[5].multi_leg_reporting_type.get().has_value() ? fbe_eobi::multi_leg_reporting_type::to_string(msg.fields.md_instrument_entry_grp_comp[5].multi_leg_reporting_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[6].multi_leg_reporting_type=\"" << (msg.fields.md_instrument_entry_grp_comp[6].multi_leg_reporting_type.get().has_value() ? fbe_eobi::multi_leg_reporting_type::to_string(msg.fields.md_instrument_entry_grp_comp[6].multi_leg_reporting_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[7].multi_leg_reporting_type=\"" << (msg.fields.md_instrument_entry_grp_comp[7].multi_leg_reporting_type.get().has_value() ? fbe_eobi::multi_leg_reporting_type::to_string(msg.fields.md_instrument_entry_grp_comp[7].multi_leg_reporting_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[8].multi_leg_reporting_type=\"" << (msg.fields.md_instrument_entry_grp_comp[8].multi_leg_reporting_type.get().has_value() ? fbe_eobi::multi_leg_reporting_type::to_string(msg.fields.md_instrument_entry_grp_comp[8].multi_leg_reporting_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[9].multi_leg_reporting_type=\"" << (msg.fields.md_instrument_entry_grp_comp[9].multi_leg_reporting_type.get().has_value() ? fbe_eobi::multi_leg_reporting_type::to_string(msg.fields.md_instrument_entry_grp_comp[9].multi_leg_reporting_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[10].multi_leg_reporting_type=\"" << (msg.fields.md_instrument_entry_grp_comp[10].multi_leg_reporting_type.get().has_value() ? fbe_eobi::multi_leg_reporting_type::to_string(msg.fields.md_instrument_entry_grp_comp[10].multi_leg_reporting_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[11].multi_leg_reporting_type=\"" << (msg.fields.md_instrument_entry_grp_comp[11].multi_leg_reporting_type.get().has_value() ? fbe_eobi::multi_leg_reporting_type::to_string(msg.fields.md_instrument_entry_grp_comp[11].multi_leg_reporting_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[12].multi_leg_reporting_type=\"" << (msg.fields.md_instrument_entry_grp_comp[12].multi_leg_reporting_type.get().has_value() ? fbe_eobi::multi_leg_reporting_type::to_string(msg.fields.md_instrument_entry_grp_comp[12].multi_leg_reporting_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[13].multi_leg_reporting_type=\"" << (msg.fields.md_instrument_entry_grp_comp[13].multi_leg_reporting_type.get().has_value() ? fbe_eobi::multi_leg_reporting_type::to_string(msg.fields.md_instrument_entry_grp_comp[13].multi_leg_reporting_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[14].multi_leg_reporting_type=\"" << (msg.fields.md_instrument_entry_grp_comp[14].multi_leg_reporting_type.get().has_value() ? fbe_eobi::multi_leg_reporting_type::to_string(msg.fields.md_instrument_entry_grp_comp[14].multi_leg_reporting_type.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[0].multi_leg_price_model=\"" << (msg.fields.md_instrument_entry_grp_comp[0].multi_leg_price_model.get().has_value() ? fbe_eobi::multi_leg_price_model::to_string(msg.fields.md_instrument_entry_grp_comp[0].multi_leg_price_model.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[1].multi_leg_price_model=\"" << (msg.fields.md_instrument_entry_grp_comp[1].multi_leg_price_model.get().has_value() ? fbe_eobi::multi_leg_price_model::to_string(msg.fields.md_instrument_entry_grp_comp[1].multi_leg_price_model.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[2].multi_leg_price_model=\"" << (msg.fields.md_instrument_entry_grp_comp[2].multi_leg_price_model.get().has_value() ? fbe_eobi::multi_leg_price_model::to_string(msg.fields.md_instrument_entry_grp_comp[2].multi_leg_price_model.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[3].multi_leg_price_model=\"" << (msg.fields.md_instrument_entry_grp_comp[3].multi_leg_price_model.get().has_value() ? fbe_eobi::multi_leg_price_model::to_string(msg.fields.md_instrument_entry_grp_comp[3].multi_leg_price_model.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[4].multi_leg_price_model=\"" << (msg.fields.md_instrument_entry_grp_comp[4].multi_leg_price_model.get().has_value() ? fbe_eobi::multi_leg_price_model::to_string(msg.fields.md_instrument_entry_grp_comp[4].multi_leg_price_model.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[5].multi_leg_price_model=\"" << (msg.fields.md_instrument_entry_grp_comp[5].multi_leg_price_model.get().has_value() ? fbe_eobi::multi_leg_price_model::to_string(msg.fields.md_instrument_entry_grp_comp[5].multi_leg_price_model.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[6].multi_leg_price_model=\"" << (msg.fields.md_instrument_entry_grp_comp[6].multi_leg_price_model.get().has_value() ? fbe_eobi::multi_leg_price_model::to_string(msg.fields.md_instrument_entry_grp_comp[6].multi_leg_price_model.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[7].multi_leg_price_model=\"" << (msg.fields.md_instrument_entry_grp_comp[7].multi_leg_price_model.get().has_value() ? fbe_eobi::multi_leg_price_model::to_string(msg.fields.md_instrument_entry_grp_comp[7].multi_leg_price_model.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[8].multi_leg_price_model=\"" << (msg.fields.md_instrument_entry_grp_comp[8].multi_leg_price_model.get().has_value() ? fbe_eobi::multi_leg_price_model::to_string(msg.fields.md_instrument_entry_grp_comp[8].multi_leg_price_model.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[9].multi_leg_price_model=\"" << (msg.fields.md_instrument_entry_grp_comp[9].multi_leg_price_model.get().has_value() ? fbe_eobi::multi_leg_price_model::to_string(msg.fields.md_instrument_entry_grp_comp[9].multi_leg_price_model.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[10].multi_leg_price_model=\"" << (msg.fields.md_instrument_entry_grp_comp[10].multi_leg_price_model.get().has_value() ? fbe_eobi::multi_leg_price_model::to_string(msg.fields.md_instrument_entry_grp_comp[10].multi_leg_price_model.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[11].multi_leg_price_model=\"" << (msg.fields.md_instrument_entry_grp_comp[11].multi_leg_price_model.get().has_value() ? fbe_eobi::multi_leg_price_model::to_string(msg.fields.md_instrument_entry_grp_comp[11].multi_leg_price_model.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[12].multi_leg_price_model=\"" << (msg.fields.md_instrument_entry_grp_comp[12].multi_leg_price_model.get().has_value() ? fbe_eobi::multi_leg_price_model::to_string(msg.fields.md_instrument_entry_grp_comp[12].multi_leg_price_model.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[13].multi_leg_price_model=\"" << (msg.fields.md_instrument_entry_grp_comp[13].multi_leg_price_model.get().has_value() ? fbe_eobi::multi_leg_price_model::to_string(msg.fields.md_instrument_entry_grp_comp[13].multi_leg_price_model.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[14].multi_leg_price_model=\"" << (msg.fields.md_instrument_entry_grp_comp[14].multi_leg_price_model.get().has_value() ? fbe_eobi::multi_leg_price_model::to_string(msg.fields.md_instrument_entry_grp_comp[14].multi_leg_price_model.get().value()) : std::string_view("null")) << '"'
       << ",md_instrument_entry_grp_comp[0].non_disclosed_trade_volume=" << (msg.fields.md_instrument_entry_grp_comp[0].non_disclosed_trade_volume.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[0].non_disclosed_trade_volume.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[1].non_disclosed_trade_volume=" << (msg.fields.md_instrument_entry_grp_comp[1].non_disclosed_trade_volume.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[1].non_disclosed_trade_volume.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[2].non_disclosed_trade_volume=" << (msg.fields.md_instrument_entry_grp_comp[2].non_disclosed_trade_volume.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[2].non_disclosed_trade_volume.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[3].non_disclosed_trade_volume=" << (msg.fields.md_instrument_entry_grp_comp[3].non_disclosed_trade_volume.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[3].non_disclosed_trade_volume.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[4].non_disclosed_trade_volume=" << (msg.fields.md_instrument_entry_grp_comp[4].non_disclosed_trade_volume.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[4].non_disclosed_trade_volume.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[5].non_disclosed_trade_volume=" << (msg.fields.md_instrument_entry_grp_comp[5].non_disclosed_trade_volume.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[5].non_disclosed_trade_volume.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[6].non_disclosed_trade_volume=" << (msg.fields.md_instrument_entry_grp_comp[6].non_disclosed_trade_volume.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[6].non_disclosed_trade_volume.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[7].non_disclosed_trade_volume=" << (msg.fields.md_instrument_entry_grp_comp[7].non_disclosed_trade_volume.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[7].non_disclosed_trade_volume.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[8].non_disclosed_trade_volume=" << (msg.fields.md_instrument_entry_grp_comp[8].non_disclosed_trade_volume.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[8].non_disclosed_trade_volume.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[9].non_disclosed_trade_volume=" << (msg.fields.md_instrument_entry_grp_comp[9].non_disclosed_trade_volume.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[9].non_disclosed_trade_volume.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[10].non_disclosed_trade_volume=" << (msg.fields.md_instrument_entry_grp_comp[10].non_disclosed_trade_volume.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[10].non_disclosed_trade_volume.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[11].non_disclosed_trade_volume=" << (msg.fields.md_instrument_entry_grp_comp[11].non_disclosed_trade_volume.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[11].non_disclosed_trade_volume.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[12].non_disclosed_trade_volume=" << (msg.fields.md_instrument_entry_grp_comp[12].non_disclosed_trade_volume.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[12].non_disclosed_trade_volume.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[13].non_disclosed_trade_volume=" << (msg.fields.md_instrument_entry_grp_comp[13].non_disclosed_trade_volume.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[13].non_disclosed_trade_volume.get().value()) : std::string_view("null"))
       << ",md_instrument_entry_grp_comp[14].non_disclosed_trade_volume=" << (msg.fields.md_instrument_entry_grp_comp[14].non_disclosed_trade_volume.get().has_value() ? std::to_string(msg.fields.md_instrument_entry_grp_comp[14].non_disclosed_trade_volume.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const mass_instrument_state_change& msg) {
    os << "instrument_scope_product_complex=\"" << (msg.fields.instrument_scope_product_complex.get().has_value() ? fbe_eobi::instrument_scope_product_complex::to_string(msg.fields.instrument_scope_product_complex.get().value()) : std::string_view("null")) << '"'
       << ",security_mass_status=\"" << (msg.fields.security_mass_status.get().has_value() ? fbe_eobi::security_mass_status::to_string(msg.fields.security_mass_status.get().value()) : std::string_view("null")) << '"'
       << ",security_mass_trading_status=\"" << (msg.fields.security_mass_trading_status.get().has_value() ? fbe_eobi::security_mass_trading_status::to_string(msg.fields.security_mass_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",mass_market_condition=\"" << (msg.fields.mass_market_condition.get().has_value() ? fbe_eobi::mass_market_condition::to_string(msg.fields.mass_market_condition.get().value()) : std::string_view("null")) << '"'
       << ",fast_market_indicator=\"" << (msg.fields.fast_market_indicator.get().has_value() ? fbe_eobi::fast_market_indicator::to_string(msg.fields.fast_market_indicator.get().value()) : std::string_view("null")) << '"'
       << ",security_mass_trading_event=\"" << (msg.fields.security_mass_trading_event.get().has_value() ? fbe_eobi::security_mass_trading_event::to_string(msg.fields.security_mass_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",mass_sold_out_indicator=\"" << (msg.fields.mass_sold_out_indicator.get().has_value() ? fbe_eobi::mass_sold_out_indicator::to_string(msg.fields.mass_sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",tes_security_mass_status=\"" << (msg.fields.tes_security_mass_status.get().has_value() ? fbe_eobi::tes_security_mass_status::to_string(msg.fields.tes_security_mass_status.get().value()) : std::string_view("null")) << '"'
       << ",transact_time=" << (msg.fields.transact_time.get().has_value() ? std::to_string(msg.fields.transact_time.get().value()) : std::string_view("null"))
       << ",last_fragment=\"" << (msg.fields.last_fragment.get().has_value() ? fbe_eobi::last_fragment::to_string(msg.fields.last_fragment.get().value()) : std::string_view("null")) << '"'
       << ",no_related_sym=" << (msg.fields.no_related_sym.get().has_value() ? std::to_string(msg.fields.no_related_sym.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[0].security_id=" << (msg.fields.sec_mass_stat_grp_comp[0].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[0].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[1].security_id=" << (msg.fields.sec_mass_stat_grp_comp[1].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[1].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[2].security_id=" << (msg.fields.sec_mass_stat_grp_comp[2].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[2].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[3].security_id=" << (msg.fields.sec_mass_stat_grp_comp[3].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[3].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[4].security_id=" << (msg.fields.sec_mass_stat_grp_comp[4].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[4].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[5].security_id=" << (msg.fields.sec_mass_stat_grp_comp[5].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[5].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[6].security_id=" << (msg.fields.sec_mass_stat_grp_comp[6].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[6].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[7].security_id=" << (msg.fields.sec_mass_stat_grp_comp[7].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[7].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[8].security_id=" << (msg.fields.sec_mass_stat_grp_comp[8].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[8].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[9].security_id=" << (msg.fields.sec_mass_stat_grp_comp[9].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[9].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[10].security_id=" << (msg.fields.sec_mass_stat_grp_comp[10].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[10].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[11].security_id=" << (msg.fields.sec_mass_stat_grp_comp[11].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[11].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[12].security_id=" << (msg.fields.sec_mass_stat_grp_comp[12].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[12].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[13].security_id=" << (msg.fields.sec_mass_stat_grp_comp[13].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[13].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[14].security_id=" << (msg.fields.sec_mass_stat_grp_comp[14].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[14].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[15].security_id=" << (msg.fields.sec_mass_stat_grp_comp[15].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[15].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[16].security_id=" << (msg.fields.sec_mass_stat_grp_comp[16].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[16].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[17].security_id=" << (msg.fields.sec_mass_stat_grp_comp[17].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[17].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[18].security_id=" << (msg.fields.sec_mass_stat_grp_comp[18].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[18].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[19].security_id=" << (msg.fields.sec_mass_stat_grp_comp[19].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[19].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[20].security_id=" << (msg.fields.sec_mass_stat_grp_comp[20].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[20].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[21].security_id=" << (msg.fields.sec_mass_stat_grp_comp[21].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[21].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[22].security_id=" << (msg.fields.sec_mass_stat_grp_comp[22].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[22].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[23].security_id=" << (msg.fields.sec_mass_stat_grp_comp[23].security_id.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[23].security_id.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[0].high_px=" << (msg.fields.sec_mass_stat_grp_comp[0].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[0].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[1].high_px=" << (msg.fields.sec_mass_stat_grp_comp[1].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[1].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[2].high_px=" << (msg.fields.sec_mass_stat_grp_comp[2].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[2].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[3].high_px=" << (msg.fields.sec_mass_stat_grp_comp[3].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[3].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[4].high_px=" << (msg.fields.sec_mass_stat_grp_comp[4].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[4].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[5].high_px=" << (msg.fields.sec_mass_stat_grp_comp[5].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[5].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[6].high_px=" << (msg.fields.sec_mass_stat_grp_comp[6].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[6].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[7].high_px=" << (msg.fields.sec_mass_stat_grp_comp[7].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[7].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[8].high_px=" << (msg.fields.sec_mass_stat_grp_comp[8].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[8].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[9].high_px=" << (msg.fields.sec_mass_stat_grp_comp[9].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[9].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[10].high_px=" << (msg.fields.sec_mass_stat_grp_comp[10].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[10].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[11].high_px=" << (msg.fields.sec_mass_stat_grp_comp[11].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[11].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[12].high_px=" << (msg.fields.sec_mass_stat_grp_comp[12].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[12].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[13].high_px=" << (msg.fields.sec_mass_stat_grp_comp[13].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[13].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[14].high_px=" << (msg.fields.sec_mass_stat_grp_comp[14].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[14].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[15].high_px=" << (msg.fields.sec_mass_stat_grp_comp[15].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[15].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[16].high_px=" << (msg.fields.sec_mass_stat_grp_comp[16].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[16].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[17].high_px=" << (msg.fields.sec_mass_stat_grp_comp[17].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[17].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[18].high_px=" << (msg.fields.sec_mass_stat_grp_comp[18].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[18].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[19].high_px=" << (msg.fields.sec_mass_stat_grp_comp[19].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[19].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[20].high_px=" << (msg.fields.sec_mass_stat_grp_comp[20].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[20].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[21].high_px=" << (msg.fields.sec_mass_stat_grp_comp[21].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[21].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[22].high_px=" << (msg.fields.sec_mass_stat_grp_comp[22].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[22].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[23].high_px=" << (msg.fields.sec_mass_stat_grp_comp[23].high_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[23].high_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[0].low_px=" << (msg.fields.sec_mass_stat_grp_comp[0].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[0].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[1].low_px=" << (msg.fields.sec_mass_stat_grp_comp[1].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[1].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[2].low_px=" << (msg.fields.sec_mass_stat_grp_comp[2].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[2].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[3].low_px=" << (msg.fields.sec_mass_stat_grp_comp[3].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[3].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[4].low_px=" << (msg.fields.sec_mass_stat_grp_comp[4].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[4].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[5].low_px=" << (msg.fields.sec_mass_stat_grp_comp[5].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[5].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[6].low_px=" << (msg.fields.sec_mass_stat_grp_comp[6].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[6].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[7].low_px=" << (msg.fields.sec_mass_stat_grp_comp[7].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[7].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[8].low_px=" << (msg.fields.sec_mass_stat_grp_comp[8].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[8].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[9].low_px=" << (msg.fields.sec_mass_stat_grp_comp[9].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[9].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[10].low_px=" << (msg.fields.sec_mass_stat_grp_comp[10].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[10].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[11].low_px=" << (msg.fields.sec_mass_stat_grp_comp[11].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[11].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[12].low_px=" << (msg.fields.sec_mass_stat_grp_comp[12].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[12].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[13].low_px=" << (msg.fields.sec_mass_stat_grp_comp[13].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[13].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[14].low_px=" << (msg.fields.sec_mass_stat_grp_comp[14].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[14].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[15].low_px=" << (msg.fields.sec_mass_stat_grp_comp[15].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[15].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[16].low_px=" << (msg.fields.sec_mass_stat_grp_comp[16].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[16].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[17].low_px=" << (msg.fields.sec_mass_stat_grp_comp[17].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[17].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[18].low_px=" << (msg.fields.sec_mass_stat_grp_comp[18].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[18].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[19].low_px=" << (msg.fields.sec_mass_stat_grp_comp[19].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[19].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[20].low_px=" << (msg.fields.sec_mass_stat_grp_comp[20].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[20].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[21].low_px=" << (msg.fields.sec_mass_stat_grp_comp[21].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[21].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[22].low_px=" << (msg.fields.sec_mass_stat_grp_comp[22].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[22].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[23].low_px=" << (msg.fields.sec_mass_stat_grp_comp[23].low_px.get().has_value() ? std::to_string(msg.fields.sec_mass_stat_grp_comp[23].low_px.get().value()) : std::string_view("null"))
       << ",sec_mass_stat_grp_comp[0].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[0].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[0].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[1].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[1].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[1].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[2].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[2].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[2].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[3].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[3].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[3].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[4].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[4].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[4].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[5].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[5].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[5].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[6].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[6].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[6].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[7].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[7].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[7].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[8].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[8].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[8].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[9].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[9].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[9].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[10].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[10].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[10].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[11].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[11].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[11].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[12].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[12].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[12].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[13].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[13].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[13].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[14].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[14].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[14].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[15].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[15].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[15].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[16].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[16].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[16].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[17].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[17].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[17].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[18].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[18].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[18].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[19].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[19].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[19].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[20].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[20].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[20].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[21].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[21].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[21].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[22].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[22].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[22].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[23].security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[23].security_status.get().has_value() ? fbe_eobi::security_status::to_string(msg.fields.sec_mass_stat_grp_comp[23].security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[0].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[0].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[0].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[1].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[1].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[1].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[2].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[2].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[2].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[3].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[3].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[3].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[4].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[4].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[4].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[5].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[5].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[5].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[6].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[6].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[6].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[7].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[7].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[7].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[8].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[8].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[8].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[9].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[9].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[9].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[10].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[10].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[10].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[11].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[11].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[11].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[12].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[12].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[12].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[13].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[13].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[13].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[14].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[14].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[14].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[15].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[15].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[15].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[16].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[16].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[16].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[17].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[17].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[17].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[18].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[18].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[18].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[19].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[19].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[19].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[20].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[20].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[20].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[21].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[21].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[21].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[22].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[22].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[22].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[23].security_trading_status=\"" << (msg.fields.sec_mass_stat_grp_comp[23].security_trading_status.get().has_value() ? fbe_eobi::security_trading_status::to_string(msg.fields.sec_mass_stat_grp_comp[23].security_trading_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[0].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[0].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[0].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[1].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[1].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[1].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[2].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[2].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[2].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[3].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[3].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[3].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[4].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[4].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[4].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[5].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[5].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[5].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[6].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[6].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[6].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[7].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[7].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[7].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[8].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[8].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[8].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[9].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[9].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[9].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[10].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[10].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[10].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[11].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[11].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[11].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[12].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[12].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[12].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[13].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[13].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[13].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[14].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[14].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[14].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[15].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[15].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[15].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[16].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[16].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[16].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[17].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[17].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[17].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[18].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[18].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[18].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[19].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[19].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[19].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[20].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[20].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[20].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[21].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[21].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[21].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[22].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[22].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[22].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[23].market_condition=\"" << (msg.fields.sec_mass_stat_grp_comp[23].market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.sec_mass_stat_grp_comp[23].market_condition.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[0].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[0].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[0].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[1].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[1].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[1].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[2].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[2].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[2].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[3].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[3].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[3].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[4].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[4].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[4].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[5].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[5].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[5].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[6].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[6].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[6].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[7].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[7].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[7].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[8].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[8].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[8].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[9].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[9].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[9].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[10].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[10].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[10].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[11].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[11].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[11].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[12].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[12].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[12].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[13].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[13].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[13].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[14].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[14].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[14].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[15].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[15].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[15].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[16].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[16].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[16].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[17].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[17].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[17].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[18].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[18].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[18].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[19].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[19].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[19].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[20].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[20].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[20].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[21].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[21].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[21].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[22].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[22].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[22].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[23].security_trading_event=\"" << (msg.fields.sec_mass_stat_grp_comp[23].security_trading_event.get().has_value() ? fbe_eobi::security_trading_event::to_string(msg.fields.sec_mass_stat_grp_comp[23].security_trading_event.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[0].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[0].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[0].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[1].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[1].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[1].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[2].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[2].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[2].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[3].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[3].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[3].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[4].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[4].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[4].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[5].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[5].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[5].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[6].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[6].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[6].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[7].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[7].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[7].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[8].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[8].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[8].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[9].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[9].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[9].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[10].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[10].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[10].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[11].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[11].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[11].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[12].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[12].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[12].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[13].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[13].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[13].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[14].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[14].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[14].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[15].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[15].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[15].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[16].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[16].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[16].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[17].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[17].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[17].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[18].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[18].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[18].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[19].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[19].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[19].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[20].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[20].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[20].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[21].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[21].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[21].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[22].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[22].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[22].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[23].sold_out_indicator=\"" << (msg.fields.sec_mass_stat_grp_comp[23].sold_out_indicator.get().has_value() ? fbe_eobi::sold_out_indicator::to_string(msg.fields.sec_mass_stat_grp_comp[23].sold_out_indicator.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[0].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[0].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[0].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[1].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[1].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[1].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[2].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[2].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[2].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[3].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[3].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[3].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[4].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[4].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[4].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[5].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[5].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[5].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[6].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[6].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[6].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[7].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[7].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[7].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[8].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[8].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[8].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[9].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[9].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[9].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[10].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[10].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[10].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[11].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[11].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[11].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[12].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[12].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[12].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[13].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[13].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[13].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[14].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[14].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[14].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[15].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[15].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[15].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[16].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[16].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[16].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[17].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[17].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[17].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[18].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[18].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[18].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[19].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[19].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[19].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[20].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[20].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[20].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[21].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[21].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[21].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[22].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[22].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[22].tes_security_status.get().value()) : std::string_view("null")) << '"'
       << ",sec_mass_stat_grp_comp[23].tes_security_status=\"" << (msg.fields.sec_mass_stat_grp_comp[23].tes_security_status.get().has_value() ? fbe_eobi::tes_security_status::to_string(msg.fields.sec_mass_stat_grp_comp[23].tes_security_status.get().value()) : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_add& msg) {
    os << "request_time=" << (msg.fields.request_time.get().has_value() ? std::to_string(msg.fields.request_time.get().value()) : std::string_view("null"))
       << ",security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",order_details_comp.trd_reg_ts_time_priority=" << (msg.fields.order_details_comp.trd_reg_ts_time_priority.get().has_value() ? std::to_string(msg.fields.order_details_comp.trd_reg_ts_time_priority.get().value()) : std::string_view("null"))
       << ",order_details_comp.display_qty=" << (msg.fields.order_details_comp.display_qty.get().has_value() ? std::to_string(msg.fields.order_details_comp.display_qty.get().value()) : std::string_view("null"))
       << ",order_details_comp.side=\"" << (msg.fields.order_details_comp.side.get().has_value() ? fbe_eobi::side::to_string(msg.fields.order_details_comp.side.get().value()) : std::string_view("null")) << '"'
       << ",order_details_comp.ord_type=\"" << (msg.fields.order_details_comp.ord_type.get().has_value() ? fbe_eobi::ord_type::to_string(msg.fields.order_details_comp.ord_type.get().value()) : std::string_view("null")) << '"'
       << ",order_details_comp.hhi_indicator=\"" << (msg.fields.order_details_comp.hhi_indicator.get().has_value() ? fbe_eobi::hhi_indicator::to_string(msg.fields.order_details_comp.hhi_indicator.get().value()) : std::string_view("null")) << '"'
       << ",order_details_comp.price=" << (msg.fields.order_details_comp.price.get().has_value() ? std::to_string(msg.fields.order_details_comp.price.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_delete& msg) {
    os << "request_time=" << (msg.fields.request_time.get().has_value() ? std::to_string(msg.fields.request_time.get().value()) : std::string_view("null"))
       << ",transact_time=" << (msg.fields.transact_time.get().has_value() ? std::to_string(msg.fields.transact_time.get().value()) : std::string_view("null"))
       << ",security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",order_details_comp.trd_reg_ts_time_priority=" << (msg.fields.order_details_comp.trd_reg_ts_time_priority.get().has_value() ? std::to_string(msg.fields.order_details_comp.trd_reg_ts_time_priority.get().value()) : std::string_view("null"))
       << ",order_details_comp.display_qty=" << (msg.fields.order_details_comp.display_qty.get().has_value() ? std::to_string(msg.fields.order_details_comp.display_qty.get().value()) : std::string_view("null"))
       << ",order_details_comp.side=\"" << (msg.fields.order_details_comp.side.get().has_value() ? fbe_eobi::side::to_string(msg.fields.order_details_comp.side.get().value()) : std::string_view("null")) << '"'
       << ",order_details_comp.ord_type=\"" << (msg.fields.order_details_comp.ord_type.get().has_value() ? fbe_eobi::ord_type::to_string(msg.fields.order_details_comp.ord_type.get().value()) : std::string_view("null")) << '"'
       << ",order_details_comp.hhi_indicator=\"" << (msg.fields.order_details_comp.hhi_indicator.get().has_value() ? fbe_eobi::hhi_indicator::to_string(msg.fields.order_details_comp.hhi_indicator.get().value()) : std::string_view("null")) << '"'
       << ",order_details_comp.price=" << (msg.fields.order_details_comp.price.get().has_value() ? std::to_string(msg.fields.order_details_comp.price.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_mass_delete& msg) {
    os << "security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",transact_time=" << (msg.fields.transact_time.get().has_value() ? std::to_string(msg.fields.transact_time.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_modify& msg) {
    os << "request_time=" << (msg.fields.request_time.get().has_value() ? std::to_string(msg.fields.request_time.get().value()) : std::string_view("null"))
       << ",trd_reg_ts_prev_time_priority=" << (msg.fields.trd_reg_ts_prev_time_priority.get().has_value() ? std::to_string(msg.fields.trd_reg_ts_prev_time_priority.get().value()) : std::string_view("null"))
       << ",prev_price=" << (msg.fields.prev_price.get().has_value() ? std::to_string(msg.fields.prev_price.get().value()) : std::string_view("null"))
       << ",prev_display_qty=" << (msg.fields.prev_display_qty.get().has_value() ? std::to_string(msg.fields.prev_display_qty.get().value()) : std::string_view("null"))
       << ",security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",order_details_comp.trd_reg_ts_time_priority=" << (msg.fields.order_details_comp.trd_reg_ts_time_priority.get().has_value() ? std::to_string(msg.fields.order_details_comp.trd_reg_ts_time_priority.get().value()) : std::string_view("null"))
       << ",order_details_comp.display_qty=" << (msg.fields.order_details_comp.display_qty.get().has_value() ? std::to_string(msg.fields.order_details_comp.display_qty.get().value()) : std::string_view("null"))
       << ",order_details_comp.side=\"" << (msg.fields.order_details_comp.side.get().has_value() ? fbe_eobi::side::to_string(msg.fields.order_details_comp.side.get().value()) : std::string_view("null")) << '"'
       << ",order_details_comp.ord_type=\"" << (msg.fields.order_details_comp.ord_type.get().has_value() ? fbe_eobi::ord_type::to_string(msg.fields.order_details_comp.ord_type.get().value()) : std::string_view("null")) << '"'
       << ",order_details_comp.hhi_indicator=\"" << (msg.fields.order_details_comp.hhi_indicator.get().has_value() ? fbe_eobi::hhi_indicator::to_string(msg.fields.order_details_comp.hhi_indicator.get().value()) : std::string_view("null")) << '"'
       << ",order_details_comp.price=" << (msg.fields.order_details_comp.price.get().has_value() ? std::to_string(msg.fields.order_details_comp.price.get().value()) : std::string_view("null"))
       << ",prev_price_hhi_indicator=\"" << (msg.fields.prev_price_hhi_indicator.get().has_value() ? fbe_eobi::prev_price_hhi_indicator::to_string(msg.fields.prev_price_hhi_indicator.get().value()) : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_modify_same_prio& msg) {
    os << "request_time=" << (msg.fields.request_time.get().has_value() ? std::to_string(msg.fields.request_time.get().value()) : std::string_view("null"))
       << ",transact_time=" << (msg.fields.transact_time.get().has_value() ? std::to_string(msg.fields.transact_time.get().value()) : std::string_view("null"))
       << ",prev_display_qty=" << (msg.fields.prev_display_qty.get().has_value() ? std::to_string(msg.fields.prev_display_qty.get().value()) : std::string_view("null"))
       << ",security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",order_details_comp.trd_reg_ts_time_priority=" << (msg.fields.order_details_comp.trd_reg_ts_time_priority.get().has_value() ? std::to_string(msg.fields.order_details_comp.trd_reg_ts_time_priority.get().value()) : std::string_view("null"))
       << ",order_details_comp.display_qty=" << (msg.fields.order_details_comp.display_qty.get().has_value() ? std::to_string(msg.fields.order_details_comp.display_qty.get().value()) : std::string_view("null"))
       << ",order_details_comp.side=\"" << (msg.fields.order_details_comp.side.get().has_value() ? fbe_eobi::side::to_string(msg.fields.order_details_comp.side.get().value()) : std::string_view("null")) << '"'
       << ",order_details_comp.ord_type=\"" << (msg.fields.order_details_comp.ord_type.get().has_value() ? fbe_eobi::ord_type::to_string(msg.fields.order_details_comp.ord_type.get().value()) : std::string_view("null")) << '"'
       << ",order_details_comp.hhi_indicator=\"" << (msg.fields.order_details_comp.hhi_indicator.get().has_value() ? fbe_eobi::hhi_indicator::to_string(msg.fields.order_details_comp.hhi_indicator.get().value()) : std::string_view("null")) << '"'
       << ",order_details_comp.price=" << (msg.fields.order_details_comp.price.get().has_value() ? std::to_string(msg.fields.order_details_comp.price.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const partial_order_execution& msg) {
    os << "side=\"" << (msg.fields.side.get().has_value() ? fbe_eobi::side::to_string(msg.fields.side.get().value()) : std::string_view("null")) << '"'
       << ",ord_type=\"" << (msg.fields.ord_type.get().has_value() ? fbe_eobi::ord_type::to_string(msg.fields.ord_type.get().value()) : std::string_view("null")) << '"'
       << ",algorithmic_trade_indicator=\"" << (msg.fields.algorithmic_trade_indicator.get().has_value() ? fbe_eobi::algorithmic_trade_indicator::to_string(msg.fields.algorithmic_trade_indicator.get().value()) : std::string_view("null")) << '"'
       << ",hhi_indicator=\"" << (msg.fields.hhi_indicator.get().has_value() ? fbe_eobi::hhi_indicator::to_string(msg.fields.hhi_indicator.get().value()) : std::string_view("null")) << '"'
       << ",trd_match_id=" << (msg.fields.trd_match_id.get().has_value() ? std::to_string(msg.fields.trd_match_id.get().value()) : std::string_view("null"))
       << ",price=" << (msg.fields.price.get().has_value() ? std::to_string(msg.fields.price.get().value()) : std::string_view("null"))
       << ",trd_reg_ts_time_priority=" << (msg.fields.trd_reg_ts_time_priority.get().has_value() ? std::to_string(msg.fields.trd_reg_ts_time_priority.get().value()) : std::string_view("null"))
       << ",security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",last_qty=" << (msg.fields.last_qty.get().has_value() ? std::to_string(msg.fields.last_qty.get().value()) : std::string_view("null"))
       << ",last_px=" << (msg.fields.last_px.get().has_value() ? std::to_string(msg.fields.last_px.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const product_state_change& msg) {
    os << "trading_session_id=\"" << (msg.fields.trading_session_id.get().has_value() ? fbe_eobi::trading_session_id::to_string(msg.fields.trading_session_id.get().value()) : std::string_view("null")) << '"'
       << ",trading_session_sub_id=\"" << (msg.fields.trading_session_sub_id.get().has_value() ? fbe_eobi::trading_session_sub_id::to_string(msg.fields.trading_session_sub_id.get().value()) : std::string_view("null")) << '"'
       << ",trad_ses_status=\"" << (msg.fields.trad_ses_status.get().has_value() ? fbe_eobi::trad_ses_status::to_string(msg.fields.trad_ses_status.get().value()) : std::string_view("null")) << '"'
       << ",market_condition=\"" << (msg.fields.market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.market_condition.get().value()) : std::string_view("null")) << '"'
       << ",fast_market_indicator=\"" << (msg.fields.fast_market_indicator.get().has_value() ? fbe_eobi::fast_market_indicator::to_string(msg.fields.fast_market_indicator.get().value()) : std::string_view("null")) << '"'
       << ",tes_trad_ses_status=\"" << (msg.fields.tes_trad_ses_status.get().has_value() ? fbe_eobi::tes_trad_ses_status::to_string(msg.fields.tes_trad_ses_status.get().value()) : std::string_view("null")) << '"'
       << ",transact_time=" << (msg.fields.transact_time.get().has_value() ? std::to_string(msg.fields.transact_time.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const product_summary& msg) {
    os << "last_msg_seq_num_processed=" << (msg.fields.last_msg_seq_num_processed.get().has_value() ? std::to_string(msg.fields.last_msg_seq_num_processed.get().value()) : std::string_view("null"))
       << ",trading_session_id=\"" << (msg.fields.trading_session_id.get().has_value() ? fbe_eobi::trading_session_id::to_string(msg.fields.trading_session_id.get().value()) : std::string_view("null")) << '"'
       << ",trading_session_sub_id=\"" << (msg.fields.trading_session_sub_id.get().has_value() ? fbe_eobi::trading_session_sub_id::to_string(msg.fields.trading_session_sub_id.get().value()) : std::string_view("null")) << '"'
       << ",trad_ses_status=\"" << (msg.fields.trad_ses_status.get().has_value() ? fbe_eobi::trad_ses_status::to_string(msg.fields.trad_ses_status.get().value()) : std::string_view("null")) << '"'
       << ",market_condition=\"" << (msg.fields.market_condition.get().has_value() ? fbe_eobi::market_condition::to_string(msg.fields.market_condition.get().value()) : std::string_view("null")) << '"'
       << ",fast_market_indicator=\"" << (msg.fields.fast_market_indicator.get().has_value() ? fbe_eobi::fast_market_indicator::to_string(msg.fields.fast_market_indicator.get().value()) : std::string_view("null")) << '"'
       << ",tes_trad_ses_status=\"" << (msg.fields.tes_trad_ses_status.get().has_value() ? fbe_eobi::tes_trad_ses_status::to_string(msg.fields.tes_trad_ses_status.get().value()) : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const quote_request& msg) {
    os << "security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",last_qty=" << (msg.fields.last_qty.get().has_value() ? std::to_string(msg.fields.last_qty.get().value()) : std::string_view("null"))
       << ",side=\"" << (msg.fields.side.get().has_value() ? fbe_eobi::side::to_string(msg.fields.side.get().value()) : std::string_view("null")) << '"'
       << ",transact_time=" << (msg.fields.transact_time.get().has_value() ? std::to_string(msg.fields.transact_time.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const snapshot_order& msg) {
    os << "order_details_comp.trd_reg_ts_time_priority=" << (msg.fields.order_details_comp.trd_reg_ts_time_priority.get().has_value() ? std::to_string(msg.fields.order_details_comp.trd_reg_ts_time_priority.get().value()) : std::string_view("null"))
       << ",order_details_comp.display_qty=" << (msg.fields.order_details_comp.display_qty.get().has_value() ? std::to_string(msg.fields.order_details_comp.display_qty.get().value()) : std::string_view("null"))
       << ",order_details_comp.side=\"" << (msg.fields.order_details_comp.side.get().has_value() ? fbe_eobi::side::to_string(msg.fields.order_details_comp.side.get().value()) : std::string_view("null")) << '"'
       << ",order_details_comp.ord_type=\"" << (msg.fields.order_details_comp.ord_type.get().has_value() ? fbe_eobi::ord_type::to_string(msg.fields.order_details_comp.ord_type.get().value()) : std::string_view("null")) << '"'
       << ",order_details_comp.hhi_indicator=\"" << (msg.fields.order_details_comp.hhi_indicator.get().has_value() ? fbe_eobi::hhi_indicator::to_string(msg.fields.order_details_comp.hhi_indicator.get().value()) : std::string_view("null")) << '"'
       << ",order_details_comp.price=" << (msg.fields.order_details_comp.price.get().has_value() ? std::to_string(msg.fields.order_details_comp.price.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const tes_trade_report& msg) {
    os << "security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",transact_time=" << (msg.fields.transact_time.get().has_value() ? std::to_string(msg.fields.transact_time.get().value()) : std::string_view("null"))
       << ",last_qty=" << (msg.fields.last_qty.get().has_value() ? std::to_string(msg.fields.last_qty.get().value()) : std::string_view("null"))
       << ",last_px=" << (msg.fields.last_px.get().has_value() ? std::to_string(msg.fields.last_px.get().value()) : std::string_view("null"))
       << ",trd_match_id=" << (msg.fields.trd_match_id.get().has_value() ? std::to_string(msg.fields.trd_match_id.get().value()) : std::string_view("null"))
       << ",trd_type=\"" << (msg.fields.trd_type.get().has_value() ? fbe_eobi::trd_type::to_string(msg.fields.trd_type.get().value()) : std::string_view("null")) << '"'
       << ",trade_condition=\"" << (msg.fields.trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.trade_condition.get().value()) : std::string_view("null")) << '"'
       << ",multi_leg_reporting_type=\"" << (msg.fields.multi_leg_reporting_type.get().has_value() ? fbe_eobi::multi_leg_reporting_type::to_string(msg.fields.multi_leg_reporting_type.get().value()) : std::string_view("null")) << '"'
       << ",multi_leg_price_model=\"" << (msg.fields.multi_leg_price_model.get().has_value() ? fbe_eobi::multi_leg_price_model::to_string(msg.fields.multi_leg_price_model.get().value()) : std::string_view("null")) << '"'
       << ",non_disclosed_trade_volume=" << (msg.fields.non_disclosed_trade_volume.get().has_value() ? std::to_string(msg.fields.non_disclosed_trade_volume.get().value()) : std::string_view("null"))
       << ",trans_bkd_time=" << (msg.fields.trans_bkd_time.get().has_value() ? std::to_string(msg.fields.trans_bkd_time.get().value()) : std::string_view("null"))
       << ",number_of_buy_sides=" << (msg.fields.number_of_buy_sides.get().has_value() ? std::to_string(msg.fields.number_of_buy_sides.get().value()) : std::string_view("null"))
       << ",number_of_sell_sides=" << (msg.fields.number_of_sell_sides.get().has_value() ? std::to_string(msg.fields.number_of_sell_sides.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const top_of_book& msg) {
    os << "transact_time=" << (msg.fields.transact_time.get().has_value() ? std::to_string(msg.fields.transact_time.get().value()) : std::string_view("null"))
       << ",security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",bid_px=" << (msg.fields.bid_px.get().has_value() ? std::to_string(msg.fields.bid_px.get().value()) : std::string_view("null"))
       << ",offer_px=" << (msg.fields.offer_px.get().has_value() ? std::to_string(msg.fields.offer_px.get().value()) : std::string_view("null"))
       << ",bid_size=" << (msg.fields.bid_size.get().has_value() ? std::to_string(msg.fields.bid_size.get().value()) : std::string_view("null"))
       << ",offer_size=" << (msg.fields.offer_size.get().has_value() ? std::to_string(msg.fields.offer_size.get().value()) : std::string_view("null"))
       << ",number_of_buy_orders=" << (msg.fields.number_of_buy_orders.get().has_value() ? std::to_string(msg.fields.number_of_buy_orders.get().value()) : std::string_view("null"))
       << ",number_of_sell_orders=" << (msg.fields.number_of_sell_orders.get().has_value() ? std::to_string(msg.fields.number_of_sell_orders.get().value()) : std::string_view("null"))
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const trade_report& msg) {
    os << "security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",transact_time=" << (msg.fields.transact_time.get().has_value() ? std::to_string(msg.fields.transact_time.get().value()) : std::string_view("null"))
       << ",last_qty=" << (msg.fields.last_qty.get().has_value() ? std::to_string(msg.fields.last_qty.get().value()) : std::string_view("null"))
       << ",last_px=" << (msg.fields.last_px.get().has_value() ? std::to_string(msg.fields.last_px.get().value()) : std::string_view("null"))
       << ",trd_match_id=" << (msg.fields.trd_match_id.get().has_value() ? std::to_string(msg.fields.trd_match_id.get().value()) : std::string_view("null"))
       << ",match_type=\"" << (msg.fields.match_type.get().has_value() ? fbe_eobi::match_type::to_string(msg.fields.match_type.get().value()) : std::string_view("null")) << '"'
       << ",match_sub_type=\"" << (msg.fields.match_sub_type.get().has_value() ? fbe_eobi::match_sub_type::to_string(msg.fields.match_sub_type.get().value()) : std::string_view("null")) << '"'
       << ",algorithmic_trade_indicator=\"" << (msg.fields.algorithmic_trade_indicator.get().has_value() ? fbe_eobi::algorithmic_trade_indicator::to_string(msg.fields.algorithmic_trade_indicator.get().value()) : std::string_view("null")) << '"'
       << ",trade_condition=\"" << (msg.fields.trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.trade_condition.get().value()) : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const trade_reversal& msg) {
    os << "security_id=" << (msg.fields.security_id.get().has_value() ? std::to_string(msg.fields.security_id.get().value()) : std::string_view("null"))
       << ",transact_time=" << (msg.fields.transact_time.get().has_value() ? std::to_string(msg.fields.transact_time.get().value()) : std::string_view("null"))
       << ",last_qty=" << (msg.fields.last_qty.get().has_value() ? std::to_string(msg.fields.last_qty.get().value()) : std::string_view("null"))
       << ",last_px=" << (msg.fields.last_px.get().has_value() ? std::to_string(msg.fields.last_px.get().value()) : std::string_view("null"))
       << ",trd_reg_ts_execution_time=" << (msg.fields.trd_reg_ts_execution_time.get().has_value() ? std::to_string(msg.fields.trd_reg_ts_execution_time.get().value()) : std::string_view("null"))
       << ",trd_match_id=" << (msg.fields.trd_match_id.get().has_value() ? std::to_string(msg.fields.trd_match_id.get().value()) : std::string_view("null"))
       << ",trade_condition=\"" << (msg.fields.trade_condition.get().has_value() ? fbe_eobi::trade_condition::to_string(msg.fields.trade_condition.get().value()) : std::string_view("null")) << '"'
       << ",md_origin_type=\"" << (msg.fields.md_origin_type.get().has_value() ? fbe_eobi::md_origin_type::to_string(msg.fields.md_origin_type.get().value()) : std::string_view("null")) << '"'
       << ",no_md_entries=" << (msg.fields.no_md_entries.get().has_value() ? std::to_string(msg.fields.no_md_entries.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[0].md_entry_px=" << (msg.fields.md_trade_entry_grp_comp[0].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[0].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[1].md_entry_px=" << (msg.fields.md_trade_entry_grp_comp[1].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[1].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[2].md_entry_px=" << (msg.fields.md_trade_entry_grp_comp[2].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[2].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[3].md_entry_px=" << (msg.fields.md_trade_entry_grp_comp[3].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[3].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[4].md_entry_px=" << (msg.fields.md_trade_entry_grp_comp[4].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[4].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[5].md_entry_px=" << (msg.fields.md_trade_entry_grp_comp[5].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[5].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[6].md_entry_px=" << (msg.fields.md_trade_entry_grp_comp[6].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[6].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[7].md_entry_px=" << (msg.fields.md_trade_entry_grp_comp[7].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[7].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[8].md_entry_px=" << (msg.fields.md_trade_entry_grp_comp[8].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[8].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[9].md_entry_px=" << (msg.fields.md_trade_entry_grp_comp[9].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[9].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[10].md_entry_px=" << (msg.fields.md_trade_entry_grp_comp[10].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[10].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[11].md_entry_px=" << (msg.fields.md_trade_entry_grp_comp[11].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[11].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[12].md_entry_px=" << (msg.fields.md_trade_entry_grp_comp[12].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[12].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[13].md_entry_px=" << (msg.fields.md_trade_entry_grp_comp[13].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[13].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[14].md_entry_px=" << (msg.fields.md_trade_entry_grp_comp[14].md_entry_px.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[14].md_entry_px.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[0].md_entry_size=" << (msg.fields.md_trade_entry_grp_comp[0].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[0].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[1].md_entry_size=" << (msg.fields.md_trade_entry_grp_comp[1].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[1].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[2].md_entry_size=" << (msg.fields.md_trade_entry_grp_comp[2].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[2].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[3].md_entry_size=" << (msg.fields.md_trade_entry_grp_comp[3].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[3].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[4].md_entry_size=" << (msg.fields.md_trade_entry_grp_comp[4].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[4].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[5].md_entry_size=" << (msg.fields.md_trade_entry_grp_comp[5].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[5].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[6].md_entry_size=" << (msg.fields.md_trade_entry_grp_comp[6].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[6].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[7].md_entry_size=" << (msg.fields.md_trade_entry_grp_comp[7].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[7].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[8].md_entry_size=" << (msg.fields.md_trade_entry_grp_comp[8].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[8].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[9].md_entry_size=" << (msg.fields.md_trade_entry_grp_comp[9].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[9].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[10].md_entry_size=" << (msg.fields.md_trade_entry_grp_comp[10].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[10].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[11].md_entry_size=" << (msg.fields.md_trade_entry_grp_comp[11].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[11].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[12].md_entry_size=" << (msg.fields.md_trade_entry_grp_comp[12].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[12].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[13].md_entry_size=" << (msg.fields.md_trade_entry_grp_comp[13].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[13].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[14].md_entry_size=" << (msg.fields.md_trade_entry_grp_comp[14].md_entry_size.get().has_value() ? std::to_string(msg.fields.md_trade_entry_grp_comp[14].md_entry_size.get().value()) : std::string_view("null"))
       << ",md_trade_entry_grp_comp[0].md_entry_type=\"" << (msg.fields.md_trade_entry_grp_comp[0].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_trade_entry_grp_comp[0].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_trade_entry_grp_comp[1].md_entry_type=\"" << (msg.fields.md_trade_entry_grp_comp[1].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_trade_entry_grp_comp[1].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_trade_entry_grp_comp[2].md_entry_type=\"" << (msg.fields.md_trade_entry_grp_comp[2].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_trade_entry_grp_comp[2].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_trade_entry_grp_comp[3].md_entry_type=\"" << (msg.fields.md_trade_entry_grp_comp[3].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_trade_entry_grp_comp[3].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_trade_entry_grp_comp[4].md_entry_type=\"" << (msg.fields.md_trade_entry_grp_comp[4].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_trade_entry_grp_comp[4].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_trade_entry_grp_comp[5].md_entry_type=\"" << (msg.fields.md_trade_entry_grp_comp[5].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_trade_entry_grp_comp[5].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_trade_entry_grp_comp[6].md_entry_type=\"" << (msg.fields.md_trade_entry_grp_comp[6].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_trade_entry_grp_comp[6].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_trade_entry_grp_comp[7].md_entry_type=\"" << (msg.fields.md_trade_entry_grp_comp[7].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_trade_entry_grp_comp[7].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_trade_entry_grp_comp[8].md_entry_type=\"" << (msg.fields.md_trade_entry_grp_comp[8].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_trade_entry_grp_comp[8].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_trade_entry_grp_comp[9].md_entry_type=\"" << (msg.fields.md_trade_entry_grp_comp[9].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_trade_entry_grp_comp[9].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_trade_entry_grp_comp[10].md_entry_type=\"" << (msg.fields.md_trade_entry_grp_comp[10].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_trade_entry_grp_comp[10].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_trade_entry_grp_comp[11].md_entry_type=\"" << (msg.fields.md_trade_entry_grp_comp[11].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_trade_entry_grp_comp[11].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_trade_entry_grp_comp[12].md_entry_type=\"" << (msg.fields.md_trade_entry_grp_comp[12].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_trade_entry_grp_comp[12].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_trade_entry_grp_comp[13].md_entry_type=\"" << (msg.fields.md_trade_entry_grp_comp[13].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_trade_entry_grp_comp[13].md_entry_type.get().value()) : std::string_view("null")) << '"'
       << ",md_trade_entry_grp_comp[14].md_entry_type=\"" << (msg.fields.md_trade_entry_grp_comp[14].md_entry_type.get().has_value() ? fbe_eobi::md_entry_type::to_string(msg.fields.md_trade_entry_grp_comp[14].md_entry_type.get().value()) : std::string_view("null")) << '"'
       ;
    return os;
}

}
