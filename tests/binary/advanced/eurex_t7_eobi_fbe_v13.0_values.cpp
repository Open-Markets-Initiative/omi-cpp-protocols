// Eurex.T7.Eobi.Fbe.v13.0 canonical values, through the Advanced session layer: every value Advanced
// reads from each sample, at its address, held to what the model reads.

#include <cstdio>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <utility>
#include <vector>

#include "PcapIterator.hpp"
#include "Frame.hpp"
#include "tests/canonical/Canonical.hpp"
#include "cpp/binary/advanced/eurex/t7/eobi/fbe/v13.0/messages/session.hpp"

namespace protocol = ::eurex::t7::eobi::fbe::v13_0;

namespace {

// The handler the session layer hands each datagram's values to
struct Reader {
    canonical::Listing values;
    std::size_t index = 0;

    protocol::seq_action on_transport_header(const protocol::packet_header& header, const packet::Frame&) {
        values["packet.packetheader.eobiheader.bodylen"] = (header.eobi_header.body_len.get().has_value() ? canonical::number(header.eobi_header.body_len.get().value()) : canonical::absent());
        values["packet.packetheader.eobiheader.templateid"] = (header.eobi_header.template_id.get().has_value() ? canonical::number(header.eobi_header.template_id.get().value()) : canonical::absent());
        values["packet.packetheader.eobiheader.msgseqnum"] = (header.eobi_header.msg_seq_num.get().has_value() ? canonical::number(header.eobi_header.msg_seq_num.get().value()) : canonical::absent());
        values["packet.packetheader.applseqnum"] = (header.appl_seq_num.get().has_value() ? canonical::number(header.appl_seq_num.get().value()) : canonical::absent());
        values["packet.packetheader.marketsegmentid"] = (header.market_segment_id.get().has_value() ? canonical::number(header.market_segment_id.get().value()) : canonical::absent());
        values["packet.packetheader.partitionid"] = (header.partition_id.get().has_value() ? canonical::number(header.partition_id.get().value()) : canonical::absent());
        values["packet.packetheader.completionindicator"] = (header.completion_indicator.get().has_value() ? canonical::number(header.completion_indicator.get().value()) : canonical::absent());
        values["packet.packetheader.applseqresetindicator"] = (header.appl_seq_reset_indicator.get().has_value() ? canonical::number(header.appl_seq_reset_indicator.get().value()) : canonical::absent());
        values["packet.packetheader.dscp"] = (header.dscp.get().has_value() ? canonical::number(header.dscp.get().value()) : canonical::absent());
        values["packet.packetheader.transacttime"] = (header.transact_time.get().has_value() ? canonical::number(header.transact_time.get().value()) : canonical::absent());
        return protocol::seq_action::process;
    }

    // a message this test prints no values of still takes its entry
    template <typename Message>
    void on_message(const Message&, std::uint64_t, const protocol::packet_header&) {
        ++index;
    }

    void on_message(const protocol::add_complex_instrument& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.addcomplexinstrument";
        values[entry + ".payload.addcomplexinstrument.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.addcomplexinstrument.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
        values[entry + ".payload.addcomplexinstrument.securitydesc"] = canonical::opened(std::string(message.fields.security_desc.get().value()), '\0', true, canonical::text(std::string(message.fields.security_desc.get().value()), '\0', false));
        values[entry + ".payload.addcomplexinstrument.securitysubtype"] = (message.fields.security_sub_type.get().has_value() ? canonical::number(message.fields.security_sub_type.get().value()) : canonical::absent());
        values[entry + ".payload.addcomplexinstrument.productcomplex"] = (message.fields.product_complex.get().has_value() ? canonical::number(message.fields.product_complex.get().value()) : canonical::absent());
        values[entry + ".payload.addcomplexinstrument.impliedmarketindicator"] = (message.fields.implied_market_indicator.get().has_value() ? canonical::number(message.fields.implied_market_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.addcomplexinstrument.quantityscalingfactor"] = (message.fields.quantity_scaling_factor.get().has_value() ? canonical::number(message.fields.quantity_scaling_factor.get().value()) : canonical::absent());
        values[entry + ".payload.addcomplexinstrument.legratiomultiplier"] = (message.fields.leg_ratio_multiplier.get().has_value() ? canonical::number(message.fields.leg_ratio_multiplier.get().value()) : canonical::absent());
        values[entry + ".payload.addcomplexinstrument.nolegs"] = (message.fields.no_legs.get().has_value() ? canonical::number(message.fields.no_legs.get().value()) : canonical::absent());
        values[entry + ".payload.addcomplexinstrument.lastfragment"] = (message.fields.last_fragment.get().has_value() ? canonical::number(message.fields.last_fragment.get().value()) : canonical::absent());
    }

    void on_message(const protocol::add_flexible_instrument& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.addflexibleinstrument";
        values[entry + ".payload.addflexibleinstrument.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.addflexibleinstrument.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
        values[entry + ".payload.addflexibleinstrument.securitydesc"] = canonical::opened(std::string(message.fields.security_desc.get().value()), '\0', true, canonical::text(std::string(message.fields.security_desc.get().value()), '\0', false));
        values[entry + ".payload.addflexibleinstrument.securitytype"] = (message.fields.security_type.get().has_value() ? canonical::number(message.fields.security_type.get().value()) : canonical::absent());
        values[entry + ".payload.addflexibleinstrument.putorcall"] = (message.fields.put_or_call.get().has_value() ? canonical::number(message.fields.put_or_call.get().value()) : canonical::absent());
        values[entry + ".payload.addflexibleinstrument.exercisestyle"] = (message.fields.exercise_style.get().has_value() ? canonical::number(message.fields.exercise_style.get().value()) : canonical::absent());
        values[entry + ".payload.addflexibleinstrument.settlmethod"] = (message.fields.settl_method.get().has_value() ? canonical::number(message.fields.settl_method.get().value()) : canonical::absent());
        values[entry + ".payload.addflexibleinstrument.maturitydate"] = (message.fields.maturity_date.get().has_value() ? canonical::number(message.fields.maturity_date.get().value()) : canonical::absent());
        values[entry + ".payload.addflexibleinstrument.strikeprice"] = (message.fields.strike_price.get().has_value() ? canonical::scaled(message.fields.strike_price.get().value(), -8) : canonical::absent());
        values[entry + ".payload.addflexibleinstrument.optattribute"] = (message.fields.opt_attribute.get().has_value() ? canonical::number(message.fields.opt_attribute.get().value()) : canonical::absent());
        values[entry + ".payload.addflexibleinstrument.contractdate"] = (message.fields.contract_date.get().has_value() ? canonical::number(message.fields.contract_date.get().value()) : canonical::absent());
        values[entry + ".payload.addflexibleinstrument.securityreferencedatasupplement"] = (message.fields.security_reference_data_supplement.get().has_value() ? canonical::number(message.fields.security_reference_data_supplement.get().value()) : canonical::absent());
    }

    void on_message(const protocol::add_scaled_simple_instrument& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.addscaledsimpleinstrument";
        values[entry + ".payload.addscaledsimpleinstrument.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.addscaledsimpleinstrument.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
        values[entry + ".payload.addscaledsimpleinstrument.securitydesc"] = canonical::opened(std::string(message.fields.security_desc.get().value()), '\0', true, canonical::text(std::string(message.fields.security_desc.get().value()), '\0', false));
        values[entry + ".payload.addscaledsimpleinstrument.securitytype"] = (message.fields.security_type.get().has_value() ? canonical::number(message.fields.security_type.get().value()) : canonical::absent());
        values[entry + ".payload.addscaledsimpleinstrument.quantityscalingfactor"] = (message.fields.quantity_scaling_factor.get().has_value() ? canonical::number(message.fields.quantity_scaling_factor.get().value()) : canonical::absent());
        values[entry + ".payload.addscaledsimpleinstrument.relatedinstrumentgrpcomp.relatedsecurityid"] = (message.fields.related_instrument_grp_comp.related_security_id.get().has_value() ? canonical::number(message.fields.related_instrument_grp_comp.related_security_id.get().value()) : canonical::absent());
    }

    void on_message(const protocol::auction_bbo& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.auctionbbo";
        values[entry + ".payload.auctionbbo.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
        values[entry + ".payload.auctionbbo.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.auctionbbo.bidpx"] = (message.fields.bid_px.get().has_value() ? canonical::scaled(message.fields.bid_px.get().value(), -8) : canonical::absent());
        values[entry + ".payload.auctionbbo.offerpx"] = (message.fields.offer_px.get().has_value() ? canonical::scaled(message.fields.offer_px.get().value(), -8) : canonical::absent());
        values[entry + ".payload.auctionbbo.bidsize"] = (message.fields.bid_size.get().has_value() ? canonical::scaled(message.fields.bid_size.get().value(), -4) : canonical::absent());
        values[entry + ".payload.auctionbbo.offersize"] = (message.fields.offer_size.get().has_value() ? canonical::scaled(message.fields.offer_size.get().value(), -4) : canonical::absent());
        values[entry + ".payload.auctionbbo.potentialsecuritytradingevent"] = (message.fields.potential_security_trading_event.get().has_value() ? canonical::number(message.fields.potential_security_trading_event.get().value()) : canonical::absent());
        values[entry + ".payload.auctionbbo.bidordtype"] = (message.fields.bid_ord_type.get().has_value() ? canonical::number(message.fields.bid_ord_type.get().value()) : canonical::absent());
        values[entry + ".payload.auctionbbo.offerordtype"] = (message.fields.offer_ord_type.get().has_value() ? canonical::number(message.fields.offer_ord_type.get().value()) : canonical::absent());
    }

    void on_message(const protocol::auction_clearing_price& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.auctionclearingprice";
        values[entry + ".payload.auctionclearingprice.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
        values[entry + ".payload.auctionclearingprice.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.auctionclearingprice.lastpx"] = (message.fields.last_px.get().has_value() ? canonical::scaled(message.fields.last_px.get().value(), -8) : canonical::absent());
        values[entry + ".payload.auctionclearingprice.lastqty"] = (message.fields.last_qty.get().has_value() ? canonical::scaled(message.fields.last_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.auctionclearingprice.imbalanceqty"] = (message.fields.imbalance_qty.get().has_value() ? canonical::scaled(message.fields.imbalance_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.auctionclearingprice.securitytradingstatus"] = (message.fields.security_trading_status.get().has_value() ? canonical::number(message.fields.security_trading_status.get().value()) : canonical::absent());
        values[entry + ".payload.auctionclearingprice.potentialsecuritytradingevent"] = (message.fields.potential_security_trading_event.get().has_value() ? canonical::number(message.fields.potential_security_trading_event.get().value()) : canonical::absent());
    }

    void on_message(const protocol::cross_request& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.crossrequest";
        values[entry + ".payload.crossrequest.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.crossrequest.lastpx"] = (message.fields.last_px.get().has_value() ? canonical::scaled(message.fields.last_px.get().value(), -8) : canonical::absent());
        values[entry + ".payload.crossrequest.lastqty"] = (message.fields.last_qty.get().has_value() ? canonical::scaled(message.fields.last_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.crossrequest.side"] = (message.fields.side.get().has_value() ? canonical::number(message.fields.side.get().value()) : canonical::absent());
        values[entry + ".payload.crossrequest.crossrequesttype"] = (message.fields.cross_request_type.get().has_value() ? canonical::number(message.fields.cross_request_type.get().value()) : canonical::absent());
        values[entry + ".payload.crossrequest.inputsource"] = (message.fields.input_source.get().has_value() ? canonical::number(message.fields.input_source.get().value()) : canonical::absent());
        values[entry + ".payload.crossrequest.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
    }

    void on_message(const protocol::execution_summary& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.executionsummary";
        values[entry + ".payload.executionsummary.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.executionsummary.requesttime"] = (message.fields.request_time.get().has_value() ? canonical::number(message.fields.request_time.get().value()) : canonical::absent());
        values[entry + ".payload.executionsummary.execid"] = (message.fields.exec_id.get().has_value() ? canonical::number(message.fields.exec_id.get().value()) : canonical::absent());
        values[entry + ".payload.executionsummary.lastqty"] = (message.fields.last_qty.get().has_value() ? canonical::scaled(message.fields.last_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.executionsummary.aggressorside"] = (message.fields.aggressor_side.get().has_value() ? canonical::number(message.fields.aggressor_side.get().value()) : canonical::absent());
        values[entry + ".payload.executionsummary.tradecondition"] = (message.fields.trade_condition.get().has_value() ? canonical::number(message.fields.trade_condition.get().value()) : canonical::absent());
        values[entry + ".payload.executionsummary.tradinghhiindicator"] = (message.fields.trading_hhi_indicator.get().has_value() ? canonical::number(message.fields.trading_hhi_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.executionsummary.lastpx"] = (message.fields.last_px.get().has_value() ? canonical::scaled(message.fields.last_px.get().value(), -8) : canonical::absent());
        values[entry + ".payload.executionsummary.remainingorderdetailscomp.trdregtsprevtimepriority"] = (message.fields.remaining_order_details_comp.trd_reg_ts_prev_time_priority.get().has_value() ? canonical::number(message.fields.remaining_order_details_comp.trd_reg_ts_prev_time_priority.get().value()) : canonical::absent());
        values[entry + ".payload.executionsummary.remainingorderdetailscomp.displayqty"] = (message.fields.remaining_order_details_comp.display_qty.get().has_value() ? canonical::scaled(message.fields.remaining_order_details_comp.display_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.executionsummary.remainingorderdetailscomp.price"] = (message.fields.remaining_order_details_comp.price.get().has_value() ? canonical::scaled(message.fields.remaining_order_details_comp.price.get().value(), -8) : canonical::absent());
        values[entry + ".payload.executionsummary.restinghiddenqty"] = (message.fields.resting_hidden_qty.get().has_value() ? canonical::scaled(message.fields.resting_hidden_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.executionsummary.restingcxlqty"] = (message.fields.resting_cxl_qty.get().has_value() ? canonical::scaled(message.fields.resting_cxl_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.executionsummary.aggressortime"] = (message.fields.aggressor_time.get().has_value() ? canonical::number(message.fields.aggressor_time.get().value()) : canonical::absent());
    }

    void on_message(const protocol::full_order_execution& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.fullorderexecution";
        values[entry + ".payload.fullorderexecution.side"] = (message.fields.side.get().has_value() ? canonical::number(message.fields.side.get().value()) : canonical::absent());
        values[entry + ".payload.fullorderexecution.ordtype"] = (message.fields.ord_type.get().has_value() ? canonical::number(message.fields.ord_type.get().value()) : canonical::absent());
        values[entry + ".payload.fullorderexecution.algorithmictradeindicator"] = (message.fields.algorithmic_trade_indicator.get().has_value() ? canonical::number(message.fields.algorithmic_trade_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.fullorderexecution.hhiindicator"] = (message.fields.hhi_indicator.get().has_value() ? canonical::number(message.fields.hhi_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.fullorderexecution.trdmatchid"] = (message.fields.trd_match_id.get().has_value() ? canonical::number(message.fields.trd_match_id.get().value()) : canonical::absent());
        values[entry + ".payload.fullorderexecution.price"] = (message.fields.price.get().has_value() ? canonical::scaled(message.fields.price.get().value(), -8) : canonical::absent());
        values[entry + ".payload.fullorderexecution.trdregtstimepriority"] = (message.fields.trd_reg_ts_time_priority.get().has_value() ? canonical::number(message.fields.trd_reg_ts_time_priority.get().value()) : canonical::absent());
        values[entry + ".payload.fullorderexecution.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.fullorderexecution.lastqty"] = (message.fields.last_qty.get().has_value() ? canonical::scaled(message.fields.last_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.fullorderexecution.lastpx"] = (message.fields.last_px.get().has_value() ? canonical::scaled(message.fields.last_px.get().value(), -8) : canonical::absent());
    }

    void on_message(const protocol::heartbeat& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.heartbeat";
        values[entry + ".payload.heartbeat.lastmsgseqnumprocessed"] = (message.fields.last_msg_seq_num_processed.get().has_value() ? canonical::number(message.fields.last_msg_seq_num_processed.get().value()) : canonical::absent());
    }

    void on_message(const protocol::instrument_state_change& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.instrumentstatechange";
        values[entry + ".payload.instrumentstatechange.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentstatechange.securitystatus"] = (message.fields.security_status.get().has_value() ? canonical::number(message.fields.security_status.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentstatechange.securitytradingstatus"] = (message.fields.security_trading_status.get().has_value() ? canonical::number(message.fields.security_trading_status.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentstatechange.marketcondition"] = (message.fields.market_condition.get().has_value() ? canonical::number(message.fields.market_condition.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentstatechange.fastmarketindicator"] = (message.fields.fast_market_indicator.get().has_value() ? canonical::number(message.fields.fast_market_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentstatechange.securitytradingevent"] = (message.fields.security_trading_event.get().has_value() ? canonical::number(message.fields.security_trading_event.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentstatechange.soldoutindicator"] = (message.fields.sold_out_indicator.get().has_value() ? canonical::number(message.fields.sold_out_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentstatechange.highpx"] = (message.fields.high_px.get().has_value() ? canonical::scaled(message.fields.high_px.get().value(), -8) : canonical::absent());
        values[entry + ".payload.instrumentstatechange.lowpx"] = (message.fields.low_px.get().has_value() ? canonical::scaled(message.fields.low_px.get().value(), -8) : canonical::absent());
        values[entry + ".payload.instrumentstatechange.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentstatechange.tessecuritystatus"] = (message.fields.tes_security_status.get().has_value() ? canonical::number(message.fields.tes_security_status.get().value()) : canonical::absent());
    }

    void on_message(const protocol::instrument_summary& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.instrumentsummary";
        values[entry + ".payload.instrumentsummary.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentsummary.lastupdatetime"] = (message.fields.last_update_time.get().has_value() ? canonical::number(message.fields.last_update_time.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentsummary.trdregtsexecutiontime"] = (message.fields.trd_reg_ts_execution_time.get().has_value() ? canonical::number(message.fields.trd_reg_ts_execution_time.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentsummary.totnoorders"] = (message.fields.tot_no_orders.get().has_value() ? canonical::number(message.fields.tot_no_orders.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentsummary.securitystatus"] = (message.fields.security_status.get().has_value() ? canonical::number(message.fields.security_status.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentsummary.securitytradingstatus"] = (message.fields.security_trading_status.get().has_value() ? canonical::number(message.fields.security_trading_status.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentsummary.marketcondition"] = (message.fields.market_condition.get().has_value() ? canonical::number(message.fields.market_condition.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentsummary.fastmarketindicator"] = (message.fields.fast_market_indicator.get().has_value() ? canonical::number(message.fields.fast_market_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentsummary.securitytradingevent"] = (message.fields.security_trading_event.get().has_value() ? canonical::number(message.fields.security_trading_event.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentsummary.soldoutindicator"] = (message.fields.sold_out_indicator.get().has_value() ? canonical::number(message.fields.sold_out_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentsummary.highpx"] = (message.fields.high_px.get().has_value() ? canonical::scaled(message.fields.high_px.get().value(), -8) : canonical::absent());
        values[entry + ".payload.instrumentsummary.lowpx"] = (message.fields.low_px.get().has_value() ? canonical::scaled(message.fields.low_px.get().value(), -8) : canonical::absent());
        values[entry + ".payload.instrumentsummary.productcomplex"] = (message.fields.product_complex.get().has_value() ? canonical::number(message.fields.product_complex.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentsummary.nomdentries"] = (message.fields.no_md_entries.get().has_value() ? canonical::number(message.fields.no_md_entries.get().value()) : canonical::absent());
        values[entry + ".payload.instrumentsummary.tessecuritystatus"] = (message.fields.tes_security_status.get().has_value() ? canonical::number(message.fields.tes_security_status.get().value()) : canonical::absent());
    }

    void on_message(const protocol::mass_instrument_state_change& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.massinstrumentstatechange";
        values[entry + ".payload.massinstrumentstatechange.instrumentscopeproductcomplex"] = (message.fields.instrument_scope_product_complex.get().has_value() ? canonical::number(message.fields.instrument_scope_product_complex.get().value()) : canonical::absent());
        values[entry + ".payload.massinstrumentstatechange.securitymassstatus"] = (message.fields.security_mass_status.get().has_value() ? canonical::number(message.fields.security_mass_status.get().value()) : canonical::absent());
        values[entry + ".payload.massinstrumentstatechange.securitymasstradingstatus"] = (message.fields.security_mass_trading_status.get().has_value() ? canonical::number(message.fields.security_mass_trading_status.get().value()) : canonical::absent());
        values[entry + ".payload.massinstrumentstatechange.massmarketcondition"] = (message.fields.mass_market_condition.get().has_value() ? canonical::number(message.fields.mass_market_condition.get().value()) : canonical::absent());
        values[entry + ".payload.massinstrumentstatechange.fastmarketindicator"] = (message.fields.fast_market_indicator.get().has_value() ? canonical::number(message.fields.fast_market_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.massinstrumentstatechange.securitymasstradingevent"] = (message.fields.security_mass_trading_event.get().has_value() ? canonical::number(message.fields.security_mass_trading_event.get().value()) : canonical::absent());
        values[entry + ".payload.massinstrumentstatechange.masssoldoutindicator"] = (message.fields.mass_sold_out_indicator.get().has_value() ? canonical::number(message.fields.mass_sold_out_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.massinstrumentstatechange.tessecuritymassstatus"] = (message.fields.tes_security_mass_status.get().has_value() ? canonical::number(message.fields.tes_security_mass_status.get().value()) : canonical::absent());
        values[entry + ".payload.massinstrumentstatechange.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
        values[entry + ".payload.massinstrumentstatechange.lastfragment"] = (message.fields.last_fragment.get().has_value() ? canonical::number(message.fields.last_fragment.get().value()) : canonical::absent());
        values[entry + ".payload.massinstrumentstatechange.norelatedsym"] = (message.fields.no_related_sym.get().has_value() ? canonical::number(message.fields.no_related_sym.get().value()) : canonical::absent());
    }

    void on_message(const protocol::order_add& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.orderadd";
        values[entry + ".payload.orderadd.requesttime"] = (message.fields.request_time.get().has_value() ? canonical::number(message.fields.request_time.get().value()) : canonical::absent());
        values[entry + ".payload.orderadd.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.orderadd.orderdetailscomp.trdregtstimepriority"] = (message.fields.order_details_comp.trd_reg_ts_time_priority.get().has_value() ? canonical::number(message.fields.order_details_comp.trd_reg_ts_time_priority.get().value()) : canonical::absent());
        values[entry + ".payload.orderadd.orderdetailscomp.displayqty"] = (message.fields.order_details_comp.display_qty.get().has_value() ? canonical::scaled(message.fields.order_details_comp.display_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.orderadd.orderdetailscomp.side"] = (message.fields.order_details_comp.side.get().has_value() ? canonical::number(message.fields.order_details_comp.side.get().value()) : canonical::absent());
        values[entry + ".payload.orderadd.orderdetailscomp.ordtype"] = (message.fields.order_details_comp.ord_type.get().has_value() ? canonical::number(message.fields.order_details_comp.ord_type.get().value()) : canonical::absent());
        values[entry + ".payload.orderadd.orderdetailscomp.hhiindicator"] = (message.fields.order_details_comp.hhi_indicator.get().has_value() ? canonical::number(message.fields.order_details_comp.hhi_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.orderadd.orderdetailscomp.price"] = (message.fields.order_details_comp.price.get().has_value() ? canonical::scaled(message.fields.order_details_comp.price.get().value(), -8) : canonical::absent());
    }

    void on_message(const protocol::order_delete& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.orderdelete";
        values[entry + ".payload.orderdelete.requesttime"] = (message.fields.request_time.get().has_value() ? canonical::number(message.fields.request_time.get().value()) : canonical::absent());
        values[entry + ".payload.orderdelete.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
        values[entry + ".payload.orderdelete.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.orderdelete.orderdetailscomp.trdregtstimepriority"] = (message.fields.order_details_comp.trd_reg_ts_time_priority.get().has_value() ? canonical::number(message.fields.order_details_comp.trd_reg_ts_time_priority.get().value()) : canonical::absent());
        values[entry + ".payload.orderdelete.orderdetailscomp.displayqty"] = (message.fields.order_details_comp.display_qty.get().has_value() ? canonical::scaled(message.fields.order_details_comp.display_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.orderdelete.orderdetailscomp.side"] = (message.fields.order_details_comp.side.get().has_value() ? canonical::number(message.fields.order_details_comp.side.get().value()) : canonical::absent());
        values[entry + ".payload.orderdelete.orderdetailscomp.ordtype"] = (message.fields.order_details_comp.ord_type.get().has_value() ? canonical::number(message.fields.order_details_comp.ord_type.get().value()) : canonical::absent());
        values[entry + ".payload.orderdelete.orderdetailscomp.hhiindicator"] = (message.fields.order_details_comp.hhi_indicator.get().has_value() ? canonical::number(message.fields.order_details_comp.hhi_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.orderdelete.orderdetailscomp.price"] = (message.fields.order_details_comp.price.get().has_value() ? canonical::scaled(message.fields.order_details_comp.price.get().value(), -8) : canonical::absent());
    }

    void on_message(const protocol::order_mass_delete& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.ordermassdelete";
        values[entry + ".payload.ordermassdelete.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.ordermassdelete.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
    }

    void on_message(const protocol::order_modify& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.ordermodify";
        values[entry + ".payload.ordermodify.requesttime"] = (message.fields.request_time.get().has_value() ? canonical::number(message.fields.request_time.get().value()) : canonical::absent());
        values[entry + ".payload.ordermodify.trdregtsprevtimepriority"] = (message.fields.trd_reg_ts_prev_time_priority.get().has_value() ? canonical::number(message.fields.trd_reg_ts_prev_time_priority.get().value()) : canonical::absent());
        values[entry + ".payload.ordermodify.prevprice"] = (message.fields.prev_price.get().has_value() ? canonical::scaled(message.fields.prev_price.get().value(), -8) : canonical::absent());
        values[entry + ".payload.ordermodify.prevdisplayqty"] = (message.fields.prev_display_qty.get().has_value() ? canonical::scaled(message.fields.prev_display_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.ordermodify.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.ordermodify.orderdetailscomp.trdregtstimepriority"] = (message.fields.order_details_comp.trd_reg_ts_time_priority.get().has_value() ? canonical::number(message.fields.order_details_comp.trd_reg_ts_time_priority.get().value()) : canonical::absent());
        values[entry + ".payload.ordermodify.orderdetailscomp.displayqty"] = (message.fields.order_details_comp.display_qty.get().has_value() ? canonical::scaled(message.fields.order_details_comp.display_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.ordermodify.orderdetailscomp.side"] = (message.fields.order_details_comp.side.get().has_value() ? canonical::number(message.fields.order_details_comp.side.get().value()) : canonical::absent());
        values[entry + ".payload.ordermodify.orderdetailscomp.ordtype"] = (message.fields.order_details_comp.ord_type.get().has_value() ? canonical::number(message.fields.order_details_comp.ord_type.get().value()) : canonical::absent());
        values[entry + ".payload.ordermodify.orderdetailscomp.hhiindicator"] = (message.fields.order_details_comp.hhi_indicator.get().has_value() ? canonical::number(message.fields.order_details_comp.hhi_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.ordermodify.orderdetailscomp.price"] = (message.fields.order_details_comp.price.get().has_value() ? canonical::scaled(message.fields.order_details_comp.price.get().value(), -8) : canonical::absent());
        values[entry + ".payload.ordermodify.prevpricehhiindicator"] = (message.fields.prev_price_hhi_indicator.get().has_value() ? canonical::number(message.fields.prev_price_hhi_indicator.get().value()) : canonical::absent());
    }

    void on_message(const protocol::order_modify_same_prio& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.ordermodifysameprio";
        values[entry + ".payload.ordermodifysameprio.requesttime"] = (message.fields.request_time.get().has_value() ? canonical::number(message.fields.request_time.get().value()) : canonical::absent());
        values[entry + ".payload.ordermodifysameprio.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
        values[entry + ".payload.ordermodifysameprio.prevdisplayqty"] = (message.fields.prev_display_qty.get().has_value() ? canonical::scaled(message.fields.prev_display_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.ordermodifysameprio.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.ordermodifysameprio.orderdetailscomp.trdregtstimepriority"] = (message.fields.order_details_comp.trd_reg_ts_time_priority.get().has_value() ? canonical::number(message.fields.order_details_comp.trd_reg_ts_time_priority.get().value()) : canonical::absent());
        values[entry + ".payload.ordermodifysameprio.orderdetailscomp.displayqty"] = (message.fields.order_details_comp.display_qty.get().has_value() ? canonical::scaled(message.fields.order_details_comp.display_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.ordermodifysameprio.orderdetailscomp.side"] = (message.fields.order_details_comp.side.get().has_value() ? canonical::number(message.fields.order_details_comp.side.get().value()) : canonical::absent());
        values[entry + ".payload.ordermodifysameprio.orderdetailscomp.ordtype"] = (message.fields.order_details_comp.ord_type.get().has_value() ? canonical::number(message.fields.order_details_comp.ord_type.get().value()) : canonical::absent());
        values[entry + ".payload.ordermodifysameprio.orderdetailscomp.hhiindicator"] = (message.fields.order_details_comp.hhi_indicator.get().has_value() ? canonical::number(message.fields.order_details_comp.hhi_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.ordermodifysameprio.orderdetailscomp.price"] = (message.fields.order_details_comp.price.get().has_value() ? canonical::scaled(message.fields.order_details_comp.price.get().value(), -8) : canonical::absent());
    }

    void on_message(const protocol::partial_order_execution& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.partialorderexecution";
        values[entry + ".payload.partialorderexecution.side"] = (message.fields.side.get().has_value() ? canonical::number(message.fields.side.get().value()) : canonical::absent());
        values[entry + ".payload.partialorderexecution.ordtype"] = (message.fields.ord_type.get().has_value() ? canonical::number(message.fields.ord_type.get().value()) : canonical::absent());
        values[entry + ".payload.partialorderexecution.algorithmictradeindicator"] = (message.fields.algorithmic_trade_indicator.get().has_value() ? canonical::number(message.fields.algorithmic_trade_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.partialorderexecution.hhiindicator"] = (message.fields.hhi_indicator.get().has_value() ? canonical::number(message.fields.hhi_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.partialorderexecution.trdmatchid"] = (message.fields.trd_match_id.get().has_value() ? canonical::number(message.fields.trd_match_id.get().value()) : canonical::absent());
        values[entry + ".payload.partialorderexecution.price"] = (message.fields.price.get().has_value() ? canonical::scaled(message.fields.price.get().value(), -8) : canonical::absent());
        values[entry + ".payload.partialorderexecution.trdregtstimepriority"] = (message.fields.trd_reg_ts_time_priority.get().has_value() ? canonical::number(message.fields.trd_reg_ts_time_priority.get().value()) : canonical::absent());
        values[entry + ".payload.partialorderexecution.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.partialorderexecution.lastqty"] = (message.fields.last_qty.get().has_value() ? canonical::scaled(message.fields.last_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.partialorderexecution.lastpx"] = (message.fields.last_px.get().has_value() ? canonical::scaled(message.fields.last_px.get().value(), -8) : canonical::absent());
    }

    void on_message(const protocol::product_state_change& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.productstatechange";
        values[entry + ".payload.productstatechange.tradingsessionid"] = (message.fields.trading_session_id.get().has_value() ? canonical::number(message.fields.trading_session_id.get().value()) : canonical::absent());
        values[entry + ".payload.productstatechange.tradingsessionsubid"] = (message.fields.trading_session_sub_id.get().has_value() ? canonical::number(message.fields.trading_session_sub_id.get().value()) : canonical::absent());
        values[entry + ".payload.productstatechange.tradsesstatus"] = (message.fields.trad_ses_status.get().has_value() ? canonical::number(message.fields.trad_ses_status.get().value()) : canonical::absent());
        values[entry + ".payload.productstatechange.marketcondition"] = (message.fields.market_condition.get().has_value() ? canonical::number(message.fields.market_condition.get().value()) : canonical::absent());
        values[entry + ".payload.productstatechange.fastmarketindicator"] = (message.fields.fast_market_indicator.get().has_value() ? canonical::number(message.fields.fast_market_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.productstatechange.testradsesstatus"] = (message.fields.tes_trad_ses_status.get().has_value() ? canonical::number(message.fields.tes_trad_ses_status.get().value()) : canonical::absent());
        values[entry + ".payload.productstatechange.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
    }

    void on_message(const protocol::product_summary& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.productsummary";
        values[entry + ".payload.productsummary.lastmsgseqnumprocessed"] = (message.fields.last_msg_seq_num_processed.get().has_value() ? canonical::number(message.fields.last_msg_seq_num_processed.get().value()) : canonical::absent());
        values[entry + ".payload.productsummary.tradingsessionid"] = (message.fields.trading_session_id.get().has_value() ? canonical::number(message.fields.trading_session_id.get().value()) : canonical::absent());
        values[entry + ".payload.productsummary.tradingsessionsubid"] = (message.fields.trading_session_sub_id.get().has_value() ? canonical::number(message.fields.trading_session_sub_id.get().value()) : canonical::absent());
        values[entry + ".payload.productsummary.tradsesstatus"] = (message.fields.trad_ses_status.get().has_value() ? canonical::number(message.fields.trad_ses_status.get().value()) : canonical::absent());
        values[entry + ".payload.productsummary.marketcondition"] = (message.fields.market_condition.get().has_value() ? canonical::number(message.fields.market_condition.get().value()) : canonical::absent());
        values[entry + ".payload.productsummary.fastmarketindicator"] = (message.fields.fast_market_indicator.get().has_value() ? canonical::number(message.fields.fast_market_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.productsummary.testradsesstatus"] = (message.fields.tes_trad_ses_status.get().has_value() ? canonical::number(message.fields.tes_trad_ses_status.get().value()) : canonical::absent());
    }

    void on_message(const protocol::quote_request& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.quoterequest";
        values[entry + ".payload.quoterequest.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.quoterequest.lastqty"] = (message.fields.last_qty.get().has_value() ? canonical::scaled(message.fields.last_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.quoterequest.side"] = (message.fields.side.get().has_value() ? canonical::number(message.fields.side.get().value()) : canonical::absent());
        values[entry + ".payload.quoterequest.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
    }

    void on_message(const protocol::snapshot_order& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.snapshotorder";
        values[entry + ".payload.snapshotorder.orderdetailscomp.trdregtstimepriority"] = (message.fields.order_details_comp.trd_reg_ts_time_priority.get().has_value() ? canonical::number(message.fields.order_details_comp.trd_reg_ts_time_priority.get().value()) : canonical::absent());
        values[entry + ".payload.snapshotorder.orderdetailscomp.displayqty"] = (message.fields.order_details_comp.display_qty.get().has_value() ? canonical::scaled(message.fields.order_details_comp.display_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.snapshotorder.orderdetailscomp.side"] = (message.fields.order_details_comp.side.get().has_value() ? canonical::number(message.fields.order_details_comp.side.get().value()) : canonical::absent());
        values[entry + ".payload.snapshotorder.orderdetailscomp.ordtype"] = (message.fields.order_details_comp.ord_type.get().has_value() ? canonical::number(message.fields.order_details_comp.ord_type.get().value()) : canonical::absent());
        values[entry + ".payload.snapshotorder.orderdetailscomp.hhiindicator"] = (message.fields.order_details_comp.hhi_indicator.get().has_value() ? canonical::number(message.fields.order_details_comp.hhi_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.snapshotorder.orderdetailscomp.price"] = (message.fields.order_details_comp.price.get().has_value() ? canonical::scaled(message.fields.order_details_comp.price.get().value(), -8) : canonical::absent());
    }

    void on_message(const protocol::tes_trade_report& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.testradereport";
        values[entry + ".payload.testradereport.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.testradereport.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
        values[entry + ".payload.testradereport.lastqty"] = (message.fields.last_qty.get().has_value() ? canonical::scaled(message.fields.last_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.testradereport.lastpx"] = (message.fields.last_px.get().has_value() ? canonical::scaled(message.fields.last_px.get().value(), -8) : canonical::absent());
        values[entry + ".payload.testradereport.trdmatchid"] = (message.fields.trd_match_id.get().has_value() ? canonical::number(message.fields.trd_match_id.get().value()) : canonical::absent());
        values[entry + ".payload.testradereport.trdtype"] = (message.fields.trd_type.get().has_value() ? canonical::number(message.fields.trd_type.get().value()) : canonical::absent());
        values[entry + ".payload.testradereport.tradecondition"] = (message.fields.trade_condition.get().has_value() ? canonical::number(message.fields.trade_condition.get().value()) : canonical::absent());
        values[entry + ".payload.testradereport.multilegreportingtype"] = (message.fields.multi_leg_reporting_type.get().has_value() ? canonical::number(message.fields.multi_leg_reporting_type.get().value()) : canonical::absent());
        values[entry + ".payload.testradereport.multilegpricemodel"] = (message.fields.multi_leg_price_model.get().has_value() ? canonical::number(message.fields.multi_leg_price_model.get().value()) : canonical::absent());
        values[entry + ".payload.testradereport.nondisclosedtradevolume"] = (message.fields.non_disclosed_trade_volume.get().has_value() ? canonical::scaled(message.fields.non_disclosed_trade_volume.get().value(), -4) : canonical::absent());
        values[entry + ".payload.testradereport.transbkdtime"] = (message.fields.trans_bkd_time.get().has_value() ? canonical::number(message.fields.trans_bkd_time.get().value()) : canonical::absent());
        values[entry + ".payload.testradereport.numberofbuysides"] = (message.fields.number_of_buy_sides.get().has_value() ? canonical::number(message.fields.number_of_buy_sides.get().value()) : canonical::absent());
        values[entry + ".payload.testradereport.numberofsellsides"] = (message.fields.number_of_sell_sides.get().has_value() ? canonical::number(message.fields.number_of_sell_sides.get().value()) : canonical::absent());
    }

    void on_message(const protocol::top_of_book& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.topofbook";
        values[entry + ".payload.topofbook.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
        values[entry + ".payload.topofbook.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.topofbook.bidpx"] = (message.fields.bid_px.get().has_value() ? canonical::scaled(message.fields.bid_px.get().value(), -8) : canonical::absent());
        values[entry + ".payload.topofbook.offerpx"] = (message.fields.offer_px.get().has_value() ? canonical::scaled(message.fields.offer_px.get().value(), -8) : canonical::absent());
        values[entry + ".payload.topofbook.bidsize"] = (message.fields.bid_size.get().has_value() ? canonical::scaled(message.fields.bid_size.get().value(), -4) : canonical::absent());
        values[entry + ".payload.topofbook.offersize"] = (message.fields.offer_size.get().has_value() ? canonical::scaled(message.fields.offer_size.get().value(), -4) : canonical::absent());
        values[entry + ".payload.topofbook.numberofbuyorders"] = (message.fields.number_of_buy_orders.get().has_value() ? canonical::number(message.fields.number_of_buy_orders.get().value()) : canonical::absent());
        values[entry + ".payload.topofbook.numberofsellorders"] = (message.fields.number_of_sell_orders.get().has_value() ? canonical::number(message.fields.number_of_sell_orders.get().value()) : canonical::absent());
    }

    void on_message(const protocol::trade_report& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.tradereport";
        values[entry + ".payload.tradereport.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.tradereport.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
        values[entry + ".payload.tradereport.lastqty"] = (message.fields.last_qty.get().has_value() ? canonical::scaled(message.fields.last_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.tradereport.lastpx"] = (message.fields.last_px.get().has_value() ? canonical::scaled(message.fields.last_px.get().value(), -8) : canonical::absent());
        values[entry + ".payload.tradereport.trdmatchid"] = (message.fields.trd_match_id.get().has_value() ? canonical::number(message.fields.trd_match_id.get().value()) : canonical::absent());
        values[entry + ".payload.tradereport.matchtype"] = (message.fields.match_type.get().has_value() ? canonical::number(message.fields.match_type.get().value()) : canonical::absent());
        values[entry + ".payload.tradereport.matchsubtype"] = (message.fields.match_sub_type.get().has_value() ? canonical::number(message.fields.match_sub_type.get().value()) : canonical::absent());
        values[entry + ".payload.tradereport.algorithmictradeindicator"] = (message.fields.algorithmic_trade_indicator.get().has_value() ? canonical::number(message.fields.algorithmic_trade_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.tradereport.tradecondition"] = (message.fields.trade_condition.get().has_value() ? canonical::number(message.fields.trade_condition.get().value()) : canonical::absent());
    }

    void on_message(const protocol::trade_reversal& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheadercomp.bodylen"] = (message.header.body_len.get().has_value() ? canonical::number(message.header.body_len.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.templateid"] = (message.header.template_id.get().has_value() ? canonical::number(message.header.template_id.get().value()) : canonical::absent());
        values[entry + ".messageheadercomp.msgseqnum"] = (message.header.msg_seq_num.get().has_value() ? canonical::number(message.header.msg_seq_num.get().value()) : canonical::absent());
        values[entry + ".payload"] = "packet.message.payload.tradereversal";
        values[entry + ".payload.tradereversal.securityid"] = (message.fields.security_id.get().has_value() ? canonical::number(message.fields.security_id.get().value()) : canonical::absent());
        values[entry + ".payload.tradereversal.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
        values[entry + ".payload.tradereversal.lastqty"] = (message.fields.last_qty.get().has_value() ? canonical::scaled(message.fields.last_qty.get().value(), -4) : canonical::absent());
        values[entry + ".payload.tradereversal.lastpx"] = (message.fields.last_px.get().has_value() ? canonical::scaled(message.fields.last_px.get().value(), -8) : canonical::absent());
        values[entry + ".payload.tradereversal.trdregtsexecutiontime"] = (message.fields.trd_reg_ts_execution_time.get().has_value() ? canonical::number(message.fields.trd_reg_ts_execution_time.get().value()) : canonical::absent());
        values[entry + ".payload.tradereversal.trdmatchid"] = (message.fields.trd_match_id.get().has_value() ? canonical::number(message.fields.trd_match_id.get().value()) : canonical::absent());
        values[entry + ".payload.tradereversal.tradecondition"] = (message.fields.trade_condition.get().has_value() ? canonical::number(message.fields.trade_condition.get().value()) : canonical::absent());
        values[entry + ".payload.tradereversal.mdorigintype"] = (message.fields.md_origin_type.get().has_value() ? canonical::number(message.fields.md_origin_type.get().value()) : canonical::absent());
        values[entry + ".payload.tradereversal.nomdentries"] = (message.fields.no_md_entries.get().has_value() ? canonical::number(message.fields.no_md_entries.get().value()) : canonical::absent());
    }
};

// The values Advanced reads from one datagram, by indexed address
canonical::Listing read(const packet::Frame& frame) {
    Reader reader;
    protocol::process_segment(reader, frame.payload, frame.payload_len, 0, frame);
    return reader.values;
}

// Read each datagram of a sample with Advanced and hold it to the model's values
int check(const char* name, const char* capture, const char* expected) {
    const char* packets = std::getenv("OMI_PACKETS_DIR");

    if (packets == nullptr) {
        std::printf("FAIL: OMI_PACKETS_DIR is not set\n");
        return 1;
    }

    const auto model = canonical::load(canonical::root() + "/" + expected);
    std::vector<std::pair<std::string, std::int64_t>> sources;
    sources.emplace_back(std::string{packets} + "/" + capture, 0);

    packet::PcapIterator captures(sources);
    std::size_t datagram = 0;
    int differences = 0;

    while (captures.advance()) {
        const packet::Frame frame(captures.data(), captures.length());

        if (!frame.valid() || !frame.is_udp()) { continue; }

        if (datagram >= model.size()) {
            std::printf("FAIL %s: more datagrams than the model read\n", name);
            return 1;
        }

        differences += canonical::compare(name, datagram, model[datagram], read(frame));
        ++datagram;
    }

    if (datagram != model.size()) {
        std::printf("FAIL %s: %zu datagrams, the model read %zu\n", name, datagram, model.size());
        return 1;
    }

    if (differences == 0) {
        std::printf("ok   %s: %zu datagrams\n", name, datagram);
    }

    return differences == 0 ? 0 : 1;
}

}

int main() {
    std::printf("== Eurex.T7.Eobi.Fbe.v13.0 (advanced values)\n");
    int failures = 0;
    failures += check("AddComplexInstrument", "Eurex/T7.Eobi.Fbe.v13.0/AddComplexInstrument.pcap", "eurex/t7/eobi/fbe/v13.0/AddComplexInstrument.values");
    failures += check("AddFlexibleInstrument", "Eurex/T7.Eobi.Fbe.v13.0/AddFlexibleInstrument.pcap", "eurex/t7/eobi/fbe/v13.0/AddFlexibleInstrument.values");
    failures += check("AuctionBbo", "Eurex/T7.Eobi.Fbe.v13.0/AuctionBbo.pcap", "eurex/t7/eobi/fbe/v13.0/AuctionBbo.values");
    failures += check("AuctionClearingPrice", "Eurex/T7.Eobi.Fbe.v13.0/AuctionClearingPrice.pcap", "eurex/t7/eobi/fbe/v13.0/AuctionClearingPrice.values");
    failures += check("CrossRequest", "Eurex/T7.Eobi.Fbe.v13.0/CrossRequest.pcap", "eurex/t7/eobi/fbe/v13.0/CrossRequest.values");
    failures += check("ExecutionSummary", "Eurex/T7.Eobi.Fbe.v13.0/ExecutionSummary.pcap", "eurex/t7/eobi/fbe/v13.0/ExecutionSummary.values");
    failures += check("FullOrderExecution", "Eurex/T7.Eobi.Fbe.v13.0/FullOrderExecution.pcap", "eurex/t7/eobi/fbe/v13.0/FullOrderExecution.values");
    failures += check("Heartbeat", "Eurex/T7.Eobi.Fbe.v13.0/Heartbeat.pcap", "eurex/t7/eobi/fbe/v13.0/Heartbeat.values");
    failures += check("InstrumentStateChange", "Eurex/T7.Eobi.Fbe.v13.0/InstrumentStateChange.pcap", "eurex/t7/eobi/fbe/v13.0/InstrumentStateChange.values");
    failures += check("InstrumentSummary", "Eurex/T7.Eobi.Fbe.v13.0/InstrumentSummary.pcap", "eurex/t7/eobi/fbe/v13.0/InstrumentSummary.values");
    failures += check("MassInstrumentStateChange", "Eurex/T7.Eobi.Fbe.v13.0/MassInstrumentStateChange.pcap", "eurex/t7/eobi/fbe/v13.0/MassInstrumentStateChange.values");
    failures += check("OrderAdd", "Eurex/T7.Eobi.Fbe.v13.0/OrderAdd.pcap", "eurex/t7/eobi/fbe/v13.0/OrderAdd.values");
    failures += check("OrderDelete", "Eurex/T7.Eobi.Fbe.v13.0/OrderDelete.pcap", "eurex/t7/eobi/fbe/v13.0/OrderDelete.values");
    failures += check("OrderMassDelete", "Eurex/T7.Eobi.Fbe.v13.0/OrderMassDelete.pcap", "eurex/t7/eobi/fbe/v13.0/OrderMassDelete.values");
    failures += check("OrderModify", "Eurex/T7.Eobi.Fbe.v13.0/OrderModify.pcap", "eurex/t7/eobi/fbe/v13.0/OrderModify.values");
    failures += check("OrderModifySamePrio", "Eurex/T7.Eobi.Fbe.v13.0/OrderModifySamePrio.pcap", "eurex/t7/eobi/fbe/v13.0/OrderModifySamePrio.values");
    failures += check("PartialOrderExecution", "Eurex/T7.Eobi.Fbe.v13.0/PartialOrderExecution.pcap", "eurex/t7/eobi/fbe/v13.0/PartialOrderExecution.values");
    failures += check("ProductStateChange", "Eurex/T7.Eobi.Fbe.v13.0/ProductStateChange.pcap", "eurex/t7/eobi/fbe/v13.0/ProductStateChange.values");
    failures += check("ProductSummary", "Eurex/T7.Eobi.Fbe.v13.0/ProductSummary.pcap", "eurex/t7/eobi/fbe/v13.0/ProductSummary.values");
    failures += check("QuoteRequest", "Eurex/T7.Eobi.Fbe.v13.0/QuoteRequest.pcap", "eurex/t7/eobi/fbe/v13.0/QuoteRequest.values");
    failures += check("SnapshotOrder", "Eurex/T7.Eobi.Fbe.v13.0/SnapshotOrder.pcap", "eurex/t7/eobi/fbe/v13.0/SnapshotOrder.values");
    failures += check("TesTradeReport", "Eurex/T7.Eobi.Fbe.v13.0/TesTradeReport.pcap", "eurex/t7/eobi/fbe/v13.0/TesTradeReport.values");
    failures += check("TopOfBook", "Eurex/T7.Eobi.Fbe.v13.0/TopOfBook.pcap", "eurex/t7/eobi/fbe/v13.0/TopOfBook.values");
    failures += check("TradeReport", "Eurex/T7.Eobi.Fbe.v13.0/TradeReport.pcap", "eurex/t7/eobi/fbe/v13.0/TradeReport.values");
    failures += check("TradeReversal", "Eurex/T7.Eobi.Fbe.v13.0/TradeReversal.pcap", "eurex/t7/eobi/fbe/v13.0/TradeReversal.values");
    return failures == 0 ? 0 : 1;
}
