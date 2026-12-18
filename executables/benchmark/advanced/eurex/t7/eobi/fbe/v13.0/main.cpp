// Eurex.T7.Eobi.Fbe.v13.0: main.cpp
// Eurex.T7.Eobi.Fbe.v13.0 benchmark, through the Advanced session layer: every value it reads from every message of the simulated
// sequence (tests/simulated/eurex/t7/eobi/fbe/v13.0.pcap), folded into a checksum and timed by executables/benchmark/Benchmark.hpp.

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
#include "cpp/binary/advanced/eurex/t7/eobi/fbe/v13.0/messages/session.hpp"

namespace protocol = ::eurex::t7::eobi::fbe::v13_0;

namespace {

// The handler the session layer hands each datagram's values to
struct Reader {
    std::uint64_t checksum = 0;
    std::size_t index = 0;

    protocol::seq_action on_transport_header(const protocol::packet_header& header, const packet::Frame&) {
        checksum += (header.eobi_header.body_len.get().has_value() ? bench::digest(header.eobi_header.body_len.get().value()) : std::uint64_t{0});
        checksum += (header.eobi_header.template_id.get().has_value() ? bench::digest(header.eobi_header.template_id.get().value()) : std::uint64_t{0});
        checksum += (header.eobi_header.msg_seq_num.get().has_value() ? bench::digest(header.eobi_header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (header.appl_seq_num.get().has_value() ? bench::digest(header.appl_seq_num.get().value()) : std::uint64_t{0});
        checksum += (header.market_segment_id.get().has_value() ? bench::digest(header.market_segment_id.get().value()) : std::uint64_t{0});
        checksum += (header.partition_id.get().has_value() ? bench::digest(header.partition_id.get().value()) : std::uint64_t{0});
        checksum += (header.completion_indicator.get().has_value() ? bench::digest(header.completion_indicator.get().value()) : std::uint64_t{0});
        checksum += (header.appl_seq_reset_indicator.get().has_value() ? bench::digest(header.appl_seq_reset_indicator.get().value()) : std::uint64_t{0});
        checksum += (header.dscp.get().has_value() ? bench::digest(header.dscp.get().value()) : std::uint64_t{0});
        checksum += (header.transact_time.get().has_value() ? bench::digest(header.transact_time.get().value()) : std::uint64_t{0});
        return protocol::seq_action::process;
    }

    // a message this test prints no values of still takes its entry
    template <typename Message>
    void on_message(const Message&, std::uint64_t, const protocol::packet_header&) {
        ++index;
    }

    void on_message(const protocol::add_complex_instrument& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.transact_time.get().has_value() ? bench::digest(message.fields.transact_time.get().value()) : std::uint64_t{0});
        checksum += bench::digest(message.fields.security_desc.get().value());
        checksum += (message.fields.security_sub_type.get().has_value() ? bench::digest(message.fields.security_sub_type.get().value()) : std::uint64_t{0});
        checksum += (message.fields.product_complex.get().has_value() ? bench::digest(message.fields.product_complex.get().value()) : std::uint64_t{0});
        checksum += (message.fields.implied_market_indicator.get().has_value() ? bench::digest(message.fields.implied_market_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.quantity_scaling_factor.get().has_value() ? bench::digest(message.fields.quantity_scaling_factor.get().value()) : std::uint64_t{0});
        checksum += (message.fields.leg_ratio_multiplier.get().has_value() ? bench::digest(message.fields.leg_ratio_multiplier.get().value()) : std::uint64_t{0});
        checksum += (message.fields.no_legs.get().has_value() ? bench::digest(message.fields.no_legs.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_fragment.get().has_value() ? bench::digest(message.fields.last_fragment.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::add_flexible_instrument& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.transact_time.get().has_value() ? bench::digest(message.fields.transact_time.get().value()) : std::uint64_t{0});
        checksum += bench::digest(message.fields.security_desc.get().value());
        checksum += (message.fields.security_type.get().has_value() ? bench::digest(message.fields.security_type.get().value()) : std::uint64_t{0});
        checksum += (message.fields.put_or_call.get().has_value() ? bench::digest(message.fields.put_or_call.get().value()) : std::uint64_t{0});
        checksum += (message.fields.exercise_style.get().has_value() ? bench::digest(message.fields.exercise_style.get().value()) : std::uint64_t{0});
        checksum += (message.fields.settl_method.get().has_value() ? bench::digest(message.fields.settl_method.get().value()) : std::uint64_t{0});
        checksum += (message.fields.maturity_date.get().has_value() ? bench::digest(message.fields.maturity_date.get().value()) : std::uint64_t{0});
        checksum += (message.fields.strike_price.get().has_value() ? bench::digest(message.fields.strike_price.get().value()) : std::uint64_t{0});
        checksum += (message.fields.opt_attribute.get().has_value() ? bench::digest(message.fields.opt_attribute.get().value()) : std::uint64_t{0});
        checksum += (message.fields.contract_date.get().has_value() ? bench::digest(message.fields.contract_date.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_reference_data_supplement.get().has_value() ? bench::digest(message.fields.security_reference_data_supplement.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::add_scaled_simple_instrument& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.transact_time.get().has_value() ? bench::digest(message.fields.transact_time.get().value()) : std::uint64_t{0});
        checksum += bench::digest(message.fields.security_desc.get().value());
        checksum += (message.fields.security_type.get().has_value() ? bench::digest(message.fields.security_type.get().value()) : std::uint64_t{0});
        checksum += (message.fields.quantity_scaling_factor.get().has_value() ? bench::digest(message.fields.quantity_scaling_factor.get().value()) : std::uint64_t{0});
        checksum += (message.fields.related_instrument_grp_comp.related_security_id.get().has_value() ? bench::digest(message.fields.related_instrument_grp_comp.related_security_id.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::auction_bbo& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.transact_time.get().has_value() ? bench::digest(message.fields.transact_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.bid_px.get().has_value() ? bench::digest(message.fields.bid_px.get().value()) : std::uint64_t{0});
        checksum += (message.fields.offer_px.get().has_value() ? bench::digest(message.fields.offer_px.get().value()) : std::uint64_t{0});
        checksum += (message.fields.bid_size.get().has_value() ? bench::digest(message.fields.bid_size.get().value()) : std::uint64_t{0});
        checksum += (message.fields.offer_size.get().has_value() ? bench::digest(message.fields.offer_size.get().value()) : std::uint64_t{0});
        checksum += (message.fields.potential_security_trading_event.get().has_value() ? bench::digest(message.fields.potential_security_trading_event.get().value()) : std::uint64_t{0});
        checksum += (message.fields.bid_ord_type.get().has_value() ? bench::digest(message.fields.bid_ord_type.get().value()) : std::uint64_t{0});
        checksum += (message.fields.offer_ord_type.get().has_value() ? bench::digest(message.fields.offer_ord_type.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::auction_clearing_price& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.transact_time.get().has_value() ? bench::digest(message.fields.transact_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_px.get().has_value() ? bench::digest(message.fields.last_px.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_qty.get().has_value() ? bench::digest(message.fields.last_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.imbalance_qty.get().has_value() ? bench::digest(message.fields.imbalance_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_trading_status.get().has_value() ? bench::digest(message.fields.security_trading_status.get().value()) : std::uint64_t{0});
        checksum += (message.fields.potential_security_trading_event.get().has_value() ? bench::digest(message.fields.potential_security_trading_event.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::cross_request& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_px.get().has_value() ? bench::digest(message.fields.last_px.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_qty.get().has_value() ? bench::digest(message.fields.last_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.side.get().has_value() ? bench::digest(message.fields.side.get().value()) : std::uint64_t{0});
        checksum += (message.fields.cross_request_type.get().has_value() ? bench::digest(message.fields.cross_request_type.get().value()) : std::uint64_t{0});
        checksum += (message.fields.input_source.get().has_value() ? bench::digest(message.fields.input_source.get().value()) : std::uint64_t{0});
        checksum += (message.fields.transact_time.get().has_value() ? bench::digest(message.fields.transact_time.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::execution_summary& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.request_time.get().has_value() ? bench::digest(message.fields.request_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.exec_id.get().has_value() ? bench::digest(message.fields.exec_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_qty.get().has_value() ? bench::digest(message.fields.last_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.aggressor_side.get().has_value() ? bench::digest(message.fields.aggressor_side.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trade_condition.get().has_value() ? bench::digest(message.fields.trade_condition.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trading_hhi_indicator.get().has_value() ? bench::digest(message.fields.trading_hhi_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_px.get().has_value() ? bench::digest(message.fields.last_px.get().value()) : std::uint64_t{0});
        checksum += (message.fields.remaining_order_details_comp.trd_reg_ts_prev_time_priority.get().has_value() ? bench::digest(message.fields.remaining_order_details_comp.trd_reg_ts_prev_time_priority.get().value()) : std::uint64_t{0});
        checksum += (message.fields.remaining_order_details_comp.display_qty.get().has_value() ? bench::digest(message.fields.remaining_order_details_comp.display_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.remaining_order_details_comp.price.get().has_value() ? bench::digest(message.fields.remaining_order_details_comp.price.get().value()) : std::uint64_t{0});
        checksum += (message.fields.resting_hidden_qty.get().has_value() ? bench::digest(message.fields.resting_hidden_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.resting_cxl_qty.get().has_value() ? bench::digest(message.fields.resting_cxl_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.aggressor_time.get().has_value() ? bench::digest(message.fields.aggressor_time.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::full_order_execution& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.side.get().has_value() ? bench::digest(message.fields.side.get().value()) : std::uint64_t{0});
        checksum += (message.fields.ord_type.get().has_value() ? bench::digest(message.fields.ord_type.get().value()) : std::uint64_t{0});
        checksum += (message.fields.algorithmic_trade_indicator.get().has_value() ? bench::digest(message.fields.algorithmic_trade_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.hhi_indicator.get().has_value() ? bench::digest(message.fields.hhi_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trd_match_id.get().has_value() ? bench::digest(message.fields.trd_match_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.price.get().has_value() ? bench::digest(message.fields.price.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trd_reg_ts_time_priority.get().has_value() ? bench::digest(message.fields.trd_reg_ts_time_priority.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_qty.get().has_value() ? bench::digest(message.fields.last_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_px.get().has_value() ? bench::digest(message.fields.last_px.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::heartbeat& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_msg_seq_num_processed.get().has_value() ? bench::digest(message.fields.last_msg_seq_num_processed.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::instrument_state_change& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_status.get().has_value() ? bench::digest(message.fields.security_status.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_trading_status.get().has_value() ? bench::digest(message.fields.security_trading_status.get().value()) : std::uint64_t{0});
        checksum += (message.fields.market_condition.get().has_value() ? bench::digest(message.fields.market_condition.get().value()) : std::uint64_t{0});
        checksum += (message.fields.fast_market_indicator.get().has_value() ? bench::digest(message.fields.fast_market_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_trading_event.get().has_value() ? bench::digest(message.fields.security_trading_event.get().value()) : std::uint64_t{0});
        checksum += (message.fields.sold_out_indicator.get().has_value() ? bench::digest(message.fields.sold_out_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.high_px.get().has_value() ? bench::digest(message.fields.high_px.get().value()) : std::uint64_t{0});
        checksum += (message.fields.low_px.get().has_value() ? bench::digest(message.fields.low_px.get().value()) : std::uint64_t{0});
        checksum += (message.fields.transact_time.get().has_value() ? bench::digest(message.fields.transact_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.tes_security_status.get().has_value() ? bench::digest(message.fields.tes_security_status.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::instrument_summary& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_update_time.get().has_value() ? bench::digest(message.fields.last_update_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trd_reg_ts_execution_time.get().has_value() ? bench::digest(message.fields.trd_reg_ts_execution_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.tot_no_orders.get().has_value() ? bench::digest(message.fields.tot_no_orders.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_status.get().has_value() ? bench::digest(message.fields.security_status.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_trading_status.get().has_value() ? bench::digest(message.fields.security_trading_status.get().value()) : std::uint64_t{0});
        checksum += (message.fields.market_condition.get().has_value() ? bench::digest(message.fields.market_condition.get().value()) : std::uint64_t{0});
        checksum += (message.fields.fast_market_indicator.get().has_value() ? bench::digest(message.fields.fast_market_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_trading_event.get().has_value() ? bench::digest(message.fields.security_trading_event.get().value()) : std::uint64_t{0});
        checksum += (message.fields.sold_out_indicator.get().has_value() ? bench::digest(message.fields.sold_out_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.high_px.get().has_value() ? bench::digest(message.fields.high_px.get().value()) : std::uint64_t{0});
        checksum += (message.fields.low_px.get().has_value() ? bench::digest(message.fields.low_px.get().value()) : std::uint64_t{0});
        checksum += (message.fields.product_complex.get().has_value() ? bench::digest(message.fields.product_complex.get().value()) : std::uint64_t{0});
        checksum += (message.fields.no_md_entries.get().has_value() ? bench::digest(message.fields.no_md_entries.get().value()) : std::uint64_t{0});
        checksum += (message.fields.tes_security_status.get().has_value() ? bench::digest(message.fields.tes_security_status.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::mass_instrument_state_change& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.instrument_scope_product_complex.get().has_value() ? bench::digest(message.fields.instrument_scope_product_complex.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_mass_status.get().has_value() ? bench::digest(message.fields.security_mass_status.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_mass_trading_status.get().has_value() ? bench::digest(message.fields.security_mass_trading_status.get().value()) : std::uint64_t{0});
        checksum += (message.fields.mass_market_condition.get().has_value() ? bench::digest(message.fields.mass_market_condition.get().value()) : std::uint64_t{0});
        checksum += (message.fields.fast_market_indicator.get().has_value() ? bench::digest(message.fields.fast_market_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_mass_trading_event.get().has_value() ? bench::digest(message.fields.security_mass_trading_event.get().value()) : std::uint64_t{0});
        checksum += (message.fields.mass_sold_out_indicator.get().has_value() ? bench::digest(message.fields.mass_sold_out_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.tes_security_mass_status.get().has_value() ? bench::digest(message.fields.tes_security_mass_status.get().value()) : std::uint64_t{0});
        checksum += (message.fields.transact_time.get().has_value() ? bench::digest(message.fields.transact_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_fragment.get().has_value() ? bench::digest(message.fields.last_fragment.get().value()) : std::uint64_t{0});
        checksum += (message.fields.no_related_sym.get().has_value() ? bench::digest(message.fields.no_related_sym.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::order_add& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.request_time.get().has_value() ? bench::digest(message.fields.request_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.trd_reg_ts_time_priority.get().has_value() ? bench::digest(message.fields.order_details_comp.trd_reg_ts_time_priority.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.display_qty.get().has_value() ? bench::digest(message.fields.order_details_comp.display_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.side.get().has_value() ? bench::digest(message.fields.order_details_comp.side.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.ord_type.get().has_value() ? bench::digest(message.fields.order_details_comp.ord_type.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.hhi_indicator.get().has_value() ? bench::digest(message.fields.order_details_comp.hhi_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.price.get().has_value() ? bench::digest(message.fields.order_details_comp.price.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::order_delete& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.request_time.get().has_value() ? bench::digest(message.fields.request_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.transact_time.get().has_value() ? bench::digest(message.fields.transact_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.trd_reg_ts_time_priority.get().has_value() ? bench::digest(message.fields.order_details_comp.trd_reg_ts_time_priority.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.display_qty.get().has_value() ? bench::digest(message.fields.order_details_comp.display_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.side.get().has_value() ? bench::digest(message.fields.order_details_comp.side.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.ord_type.get().has_value() ? bench::digest(message.fields.order_details_comp.ord_type.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.hhi_indicator.get().has_value() ? bench::digest(message.fields.order_details_comp.hhi_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.price.get().has_value() ? bench::digest(message.fields.order_details_comp.price.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::order_mass_delete& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.transact_time.get().has_value() ? bench::digest(message.fields.transact_time.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::order_modify& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.request_time.get().has_value() ? bench::digest(message.fields.request_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trd_reg_ts_prev_time_priority.get().has_value() ? bench::digest(message.fields.trd_reg_ts_prev_time_priority.get().value()) : std::uint64_t{0});
        checksum += (message.fields.prev_price.get().has_value() ? bench::digest(message.fields.prev_price.get().value()) : std::uint64_t{0});
        checksum += (message.fields.prev_display_qty.get().has_value() ? bench::digest(message.fields.prev_display_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.trd_reg_ts_time_priority.get().has_value() ? bench::digest(message.fields.order_details_comp.trd_reg_ts_time_priority.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.display_qty.get().has_value() ? bench::digest(message.fields.order_details_comp.display_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.side.get().has_value() ? bench::digest(message.fields.order_details_comp.side.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.ord_type.get().has_value() ? bench::digest(message.fields.order_details_comp.ord_type.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.hhi_indicator.get().has_value() ? bench::digest(message.fields.order_details_comp.hhi_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.price.get().has_value() ? bench::digest(message.fields.order_details_comp.price.get().value()) : std::uint64_t{0});
        checksum += (message.fields.prev_price_hhi_indicator.get().has_value() ? bench::digest(message.fields.prev_price_hhi_indicator.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::order_modify_same_prio& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.request_time.get().has_value() ? bench::digest(message.fields.request_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.transact_time.get().has_value() ? bench::digest(message.fields.transact_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.prev_display_qty.get().has_value() ? bench::digest(message.fields.prev_display_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.trd_reg_ts_time_priority.get().has_value() ? bench::digest(message.fields.order_details_comp.trd_reg_ts_time_priority.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.display_qty.get().has_value() ? bench::digest(message.fields.order_details_comp.display_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.side.get().has_value() ? bench::digest(message.fields.order_details_comp.side.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.ord_type.get().has_value() ? bench::digest(message.fields.order_details_comp.ord_type.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.hhi_indicator.get().has_value() ? bench::digest(message.fields.order_details_comp.hhi_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.price.get().has_value() ? bench::digest(message.fields.order_details_comp.price.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::partial_order_execution& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.side.get().has_value() ? bench::digest(message.fields.side.get().value()) : std::uint64_t{0});
        checksum += (message.fields.ord_type.get().has_value() ? bench::digest(message.fields.ord_type.get().value()) : std::uint64_t{0});
        checksum += (message.fields.algorithmic_trade_indicator.get().has_value() ? bench::digest(message.fields.algorithmic_trade_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.hhi_indicator.get().has_value() ? bench::digest(message.fields.hhi_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trd_match_id.get().has_value() ? bench::digest(message.fields.trd_match_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.price.get().has_value() ? bench::digest(message.fields.price.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trd_reg_ts_time_priority.get().has_value() ? bench::digest(message.fields.trd_reg_ts_time_priority.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_qty.get().has_value() ? bench::digest(message.fields.last_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_px.get().has_value() ? bench::digest(message.fields.last_px.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::product_state_change& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trading_session_id.get().has_value() ? bench::digest(message.fields.trading_session_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trading_session_sub_id.get().has_value() ? bench::digest(message.fields.trading_session_sub_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trad_ses_status.get().has_value() ? bench::digest(message.fields.trad_ses_status.get().value()) : std::uint64_t{0});
        checksum += (message.fields.market_condition.get().has_value() ? bench::digest(message.fields.market_condition.get().value()) : std::uint64_t{0});
        checksum += (message.fields.fast_market_indicator.get().has_value() ? bench::digest(message.fields.fast_market_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.tes_trad_ses_status.get().has_value() ? bench::digest(message.fields.tes_trad_ses_status.get().value()) : std::uint64_t{0});
        checksum += (message.fields.transact_time.get().has_value() ? bench::digest(message.fields.transact_time.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::product_summary& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_msg_seq_num_processed.get().has_value() ? bench::digest(message.fields.last_msg_seq_num_processed.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trading_session_id.get().has_value() ? bench::digest(message.fields.trading_session_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trading_session_sub_id.get().has_value() ? bench::digest(message.fields.trading_session_sub_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trad_ses_status.get().has_value() ? bench::digest(message.fields.trad_ses_status.get().value()) : std::uint64_t{0});
        checksum += (message.fields.market_condition.get().has_value() ? bench::digest(message.fields.market_condition.get().value()) : std::uint64_t{0});
        checksum += (message.fields.fast_market_indicator.get().has_value() ? bench::digest(message.fields.fast_market_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.tes_trad_ses_status.get().has_value() ? bench::digest(message.fields.tes_trad_ses_status.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::quote_request& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_qty.get().has_value() ? bench::digest(message.fields.last_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.side.get().has_value() ? bench::digest(message.fields.side.get().value()) : std::uint64_t{0});
        checksum += (message.fields.transact_time.get().has_value() ? bench::digest(message.fields.transact_time.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::snapshot_order& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.trd_reg_ts_time_priority.get().has_value() ? bench::digest(message.fields.order_details_comp.trd_reg_ts_time_priority.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.display_qty.get().has_value() ? bench::digest(message.fields.order_details_comp.display_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.side.get().has_value() ? bench::digest(message.fields.order_details_comp.side.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.ord_type.get().has_value() ? bench::digest(message.fields.order_details_comp.ord_type.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.hhi_indicator.get().has_value() ? bench::digest(message.fields.order_details_comp.hhi_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.order_details_comp.price.get().has_value() ? bench::digest(message.fields.order_details_comp.price.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::tes_trade_report& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.transact_time.get().has_value() ? bench::digest(message.fields.transact_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_qty.get().has_value() ? bench::digest(message.fields.last_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_px.get().has_value() ? bench::digest(message.fields.last_px.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trd_match_id.get().has_value() ? bench::digest(message.fields.trd_match_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trd_type.get().has_value() ? bench::digest(message.fields.trd_type.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trade_condition.get().has_value() ? bench::digest(message.fields.trade_condition.get().value()) : std::uint64_t{0});
        checksum += (message.fields.multi_leg_reporting_type.get().has_value() ? bench::digest(message.fields.multi_leg_reporting_type.get().value()) : std::uint64_t{0});
        checksum += (message.fields.multi_leg_price_model.get().has_value() ? bench::digest(message.fields.multi_leg_price_model.get().value()) : std::uint64_t{0});
        checksum += (message.fields.non_disclosed_trade_volume.get().has_value() ? bench::digest(message.fields.non_disclosed_trade_volume.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trans_bkd_time.get().has_value() ? bench::digest(message.fields.trans_bkd_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.number_of_buy_sides.get().has_value() ? bench::digest(message.fields.number_of_buy_sides.get().value()) : std::uint64_t{0});
        checksum += (message.fields.number_of_sell_sides.get().has_value() ? bench::digest(message.fields.number_of_sell_sides.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::top_of_book& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.transact_time.get().has_value() ? bench::digest(message.fields.transact_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.bid_px.get().has_value() ? bench::digest(message.fields.bid_px.get().value()) : std::uint64_t{0});
        checksum += (message.fields.offer_px.get().has_value() ? bench::digest(message.fields.offer_px.get().value()) : std::uint64_t{0});
        checksum += (message.fields.bid_size.get().has_value() ? bench::digest(message.fields.bid_size.get().value()) : std::uint64_t{0});
        checksum += (message.fields.offer_size.get().has_value() ? bench::digest(message.fields.offer_size.get().value()) : std::uint64_t{0});
        checksum += (message.fields.number_of_buy_orders.get().has_value() ? bench::digest(message.fields.number_of_buy_orders.get().value()) : std::uint64_t{0});
        checksum += (message.fields.number_of_sell_orders.get().has_value() ? bench::digest(message.fields.number_of_sell_orders.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::trade_report& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.transact_time.get().has_value() ? bench::digest(message.fields.transact_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_qty.get().has_value() ? bench::digest(message.fields.last_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_px.get().has_value() ? bench::digest(message.fields.last_px.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trd_match_id.get().has_value() ? bench::digest(message.fields.trd_match_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.match_type.get().has_value() ? bench::digest(message.fields.match_type.get().value()) : std::uint64_t{0});
        checksum += (message.fields.match_sub_type.get().has_value() ? bench::digest(message.fields.match_sub_type.get().value()) : std::uint64_t{0});
        checksum += (message.fields.algorithmic_trade_indicator.get().has_value() ? bench::digest(message.fields.algorithmic_trade_indicator.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trade_condition.get().has_value() ? bench::digest(message.fields.trade_condition.get().value()) : std::uint64_t{0});
    }

    void on_message(const protocol::trade_reversal& message, std::uint64_t, const protocol::packet_header&) {
        checksum += index++;
        checksum += (message.header.body_len.get().has_value() ? bench::digest(message.header.body_len.get().value()) : std::uint64_t{0});
        checksum += (message.header.template_id.get().has_value() ? bench::digest(message.header.template_id.get().value()) : std::uint64_t{0});
        checksum += (message.header.msg_seq_num.get().has_value() ? bench::digest(message.header.msg_seq_num.get().value()) : std::uint64_t{0});
        checksum += (message.fields.security_id.get().has_value() ? bench::digest(message.fields.security_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.transact_time.get().has_value() ? bench::digest(message.fields.transact_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_qty.get().has_value() ? bench::digest(message.fields.last_qty.get().value()) : std::uint64_t{0});
        checksum += (message.fields.last_px.get().has_value() ? bench::digest(message.fields.last_px.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trd_reg_ts_execution_time.get().has_value() ? bench::digest(message.fields.trd_reg_ts_execution_time.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trd_match_id.get().has_value() ? bench::digest(message.fields.trd_match_id.get().value()) : std::uint64_t{0});
        checksum += (message.fields.trade_condition.get().has_value() ? bench::digest(message.fields.trade_condition.get().value()) : std::uint64_t{0});
        checksum += (message.fields.md_origin_type.get().has_value() ? bench::digest(message.fields.md_origin_type.get().value()) : std::uint64_t{0});
        checksum += (message.fields.no_md_entries.get().has_value() ? bench::digest(message.fields.no_md_entries.get().value()) : std::uint64_t{0});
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
    return bench::run("Eurex.T7.Eobi.Fbe.v13.0", "advanced", argc, argv, [](const packet::Frame& frame) { return read(frame); });
}
