// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m canonical values, through the Classes Packet: every value Classes decodes from
// each sample, at its address, held to what the model reads.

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
#include "cpp/binary/classes/nyse/arcaoptions/deepfeed/pillar/v1.2.m/definitions.hpp"

namespace protocol = ::nyse::arcaoptions::deepfeed::pillar::v1_2_m;

namespace {

// The values the Classes Packet decodes from one datagram, by indexed address. A datagram it cannot
// decode is a value the model never reads, so it fails rather than passing with nothing compared.
canonical::Listing read(const packet::Frame& frame) {
    canonical::Listing values;
    protocol::Packet packet;

    try {
        packet.decode(frame.payload, frame.payload_len);
    } catch (const protocol::DecodeError& error) {
        values["(does not decode)"] = error.what();
        return values;
    }

    values["packet.packetheader.pktsize"] = canonical::number(packet.packet_header().pkt_size());
    values["packet.packetheader.deliveryflag"] = canonical::number(packet.packet_header().delivery_flag());
    values["packet.packetheader.numbermsgs"] = canonical::number(packet.packet_header().number_msgs());
    values["packet.packetheader.seqnum"] = canonical::number(packet.packet_header().seq_num());
    values["packet.packetheader.sendtime.seconds"] = canonical::number(packet.packet_header().send_time().seconds());
    values["packet.packetheader.sendtime.nanoseconds"] = canonical::number(packet.packet_header().send_time().nanoseconds());

    std::size_t index = 0;

    for (const auto& each : packet.frames()) {
        const std::string entry = "packet.messages.message[" + std::to_string(index++) + "]";
        values[entry + ".messageheader.messagesize"] = canonical::number(each.message_header().message_size());
        values[entry + ".messageheader.messagetype"] = canonical::number(each.message_header().message_type());

        if (const auto* message = dynamic_cast<const protocol::SequenceNumberResetMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.sequencenumberresetmessage";
            values[entry + ".payload.sequencenumberresetmessage.sourcetime"] = canonical::number((*message).source_time());
            values[entry + ".payload.sequencenumberresetmessage.sourcetimens"] = canonical::number((*message).source_time_ns());
            values[entry + ".payload.sequencenumberresetmessage.productid"] = canonical::number((*message).product_id());
            values[entry + ".payload.sequencenumberresetmessage.channelid"] = canonical::number((*message).channel_id());
        } else if (const auto* message = dynamic_cast<const protocol::SourceTimeReferenceMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.sourcetimereferencemessage";
            values[entry + ".payload.sourcetimereferencemessage.id"] = canonical::number((*message).id());
            values[entry + ".payload.sourcetimereferencemessage.symbolseqnum"] = canonical::number((*message).symbol_seq_num());
            values[entry + ".payload.sourcetimereferencemessage.sourcetime"] = canonical::number((*message).source_time());
        } else if (const auto* message = dynamic_cast<const protocol::SymbolIndexMappingMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.symbolindexmappingmessage";
            values[entry + ".payload.symbolindexmappingmessage.symbolindex"] = canonical::number((*message).symbol_index());
            values[entry + ".payload.symbolindexmappingmessage.symbol"] = canonical::text(std::string((*message).symbol()), '\0', false);
            values[entry + ".payload.symbolindexmappingmessage.marketid"] = canonical::number((*message).market_id());
            values[entry + ".payload.symbolindexmappingmessage.systemid"] = canonical::number((*message).system_id());
            values[entry + ".payload.symbolindexmappingmessage.exchangecode"] = canonical::text(canonical::character((*message).exchange_code()), '\0', false, {std::string_view(" ", 1)});
            values[entry + ".payload.symbolindexmappingmessage.pricescalecode"] = canonical::number((*message).price_scale_code());
            values[entry + ".payload.symbolindexmappingmessage.securitytype"] = canonical::text(canonical::character((*message).security_type()), '\0', false);
            values[entry + ".payload.symbolindexmappingmessage.lotsize"] = canonical::number((*message).lot_size());
            values[entry + ".payload.symbolindexmappingmessage.prevcloseprice"] = canonical::number((*message).prev_close_price());
            values[entry + ".payload.symbolindexmappingmessage.prevclosevolume"] = canonical::number((*message).prev_close_volume());
            values[entry + ".payload.symbolindexmappingmessage.priceresolution"] = canonical::number((*message).price_resolution());
            values[entry + ".payload.symbolindexmappingmessage.roundlot"] = canonical::text(canonical::character((*message).round_lot()), '\0', false);
            values[entry + ".payload.symbolindexmappingmessage.mpv"] = canonical::number((*message).mpv());
            values[entry + ".payload.symbolindexmappingmessage.unitoftrade"] = canonical::number((*message).unit_of_trade());
            values[entry + ".payload.symbolindexmappingmessage.latecloseeligible"] = canonical::number((*message).late_close_eligible());
            values[entry + ".payload.symbolindexmappingmessage.etheligible"] = canonical::number((*message).eth_eligible());
        } else if (const auto* message = dynamic_cast<const protocol::SymbolClearMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.symbolclearmessage";
            values[entry + ".payload.symbolclearmessage.sourcetime"] = canonical::number((*message).source_time());
            values[entry + ".payload.symbolclearmessage.sourcetimens"] = canonical::number((*message).source_time_ns());
            values[entry + ".payload.symbolclearmessage.symbolindex"] = canonical::number((*message).symbol_index());
            values[entry + ".payload.symbolclearmessage.nextsourceseqnum"] = canonical::number((*message).next_source_seq_num());
        } else if (const auto* message = dynamic_cast<const protocol::SecurityStatusMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.securitystatusmessage";
            values[entry + ".payload.securitystatusmessage.sourcetime"] = canonical::number((*message).source_time());
            values[entry + ".payload.securitystatusmessage.sourcetimens"] = canonical::number((*message).source_time_ns());
            values[entry + ".payload.securitystatusmessage.symbolindex"] = canonical::number((*message).symbol_index());
            values[entry + ".payload.securitystatusmessage.symbolseqnum"] = canonical::number((*message).symbol_seq_num());
            values[entry + ".payload.securitystatusmessage.securitystatus"] = canonical::text(canonical::character((*message).security_status()), '\0', false);
            values[entry + ".payload.securitystatusmessage.haltcondition"] = canonical::text(canonical::character((*message).halt_condition()), '\0', false);
            values[entry + ".payload.securitystatusmessage.price1"] = canonical::number((*message).price_1());
            values[entry + ".payload.securitystatusmessage.price2"] = canonical::number((*message).price_2());
            values[entry + ".payload.securitystatusmessage.ssrtriggeringexchangeid"] = canonical::text(canonical::character((*message).ssr_triggering_exchange_id()), '\0', false, {std::string_view(" ", 1)});
            values[entry + ".payload.securitystatusmessage.ssrtriggeringvolume"] = canonical::number((*message).ssr_triggering_volume());
            values[entry + ".payload.securitystatusmessage.time"] = ((*message).time().has_value() ? canonical::number((*(*message).time())) : canonical::absent());
            values[entry + ".payload.securitystatusmessage.ssrstate"] = canonical::text(canonical::character((*message).ssr_state()), '\0', false);
            values[entry + ".payload.securitystatusmessage.marketstate"] = canonical::text(canonical::character((*message).market_state()), '\0', false);
            values[entry + ".payload.securitystatusmessage.sessionstate"] = canonical::text(canonical::character((*message).session_state()), '\0', false);
        } else if (const auto* message = dynamic_cast<const protocol::OutrightSeriesIndexMappingMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.outrightseriesindexmappingmessage";
            values[entry + ".payload.outrightseriesindexmappingmessage.seriesindex"] = canonical::number((*message).series_index());
            values[entry + ".payload.outrightseriesindexmappingmessage.seriestype"] = canonical::number((*message).series_type());
            values[entry + ".payload.outrightseriesindexmappingmessage.marketid"] = canonical::number((*message).market_id());
            values[entry + ".payload.outrightseriesindexmappingmessage.systemid"] = canonical::number((*message).system_id());
            values[entry + ".payload.outrightseriesindexmappingmessage.optionsymbolroot"] = canonical::text(std::string((*message).option_symbol_root()), '\0', false);
            values[entry + ".payload.outrightseriesindexmappingmessage.underlyingsymbol"] = canonical::text(std::string((*message).underlying_symbol()), '\0', false);
            values[entry + ".payload.outrightseriesindexmappingmessage.underlyingindex"] = canonical::number((*message).underlying_index());
            values[entry + ".payload.outrightseriesindexmappingmessage.pricescalecode"] = canonical::number((*message).price_scale_code());
            values[entry + ".payload.outrightseriesindexmappingmessage.contractmultiplier"] = canonical::number((*message).contract_multiplier());
            values[entry + ".payload.outrightseriesindexmappingmessage.maturitydate"] = canonical::text(std::string((*message).maturity_date()), '\0', false);
            values[entry + ".payload.outrightseriesindexmappingmessage.putorcall"] = canonical::number((*message).put_or_call());
            values[entry + ".payload.outrightseriesindexmappingmessage.strikeprice"] = canonical::text(std::string((*message).strike_price()), '\0', false);
            values[entry + ".payload.outrightseriesindexmappingmessage.closingonlyindicator"] = canonical::text(canonical::character((*message).closing_only_indicator()), '\0', false);
        } else if (const auto* message = dynamic_cast<const protocol::OptionsStatusMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.optionsstatusmessage";
            values[entry + ".payload.optionsstatusmessage.sourcetime"] = canonical::number((*message).source_time());
            values[entry + ".payload.optionsstatusmessage.sourcetimens"] = canonical::number((*message).source_time_ns());
            values[entry + ".payload.optionsstatusmessage.seriesindex"] = canonical::number((*message).series_index());
            values[entry + ".payload.optionsstatusmessage.seriesseqnum"] = canonical::number((*message).series_seq_num());
            values[entry + ".payload.optionsstatusmessage.seriesstatus"] = canonical::text(canonical::character((*message).series_status()), '\0', false);
            values[entry + ".payload.optionsstatusmessage.optionsstatusmarketstate"] = canonical::text(canonical::character((*message).options_status_market_state()), '\0', false);
            values[entry + ".payload.optionsstatusmessage.optionsstatushaltcondition"] = canonical::text(canonical::character((*message).options_status_halt_condition()), '\0', false);
        } else if (const auto* message = dynamic_cast<const protocol::ComplexSeriesIndexMappingMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.complexseriesindexmappingmessage";
            values[entry + ".payload.complexseriesindexmappingmessage.seriesindex"] = canonical::number((*message).series_index());
            values[entry + ".payload.complexseriesindexmappingmessage.marketid"] = canonical::number((*message).market_id());
            values[entry + ".payload.complexseriesindexmappingmessage.systemid"] = canonical::number((*message).system_id());
            values[entry + ".payload.complexseriesindexmappingmessage.nooflegs"] = canonical::number((*message).no_of_legs());
        } else if (const auto* message = dynamic_cast<const protocol::RetransmissionRequestMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.retransmissionrequestmessage";
            values[entry + ".payload.retransmissionrequestmessage.beginseqnum"] = canonical::number((*message).begin_seq_num());
            values[entry + ".payload.retransmissionrequestmessage.endseqnum"] = canonical::number((*message).end_seq_num());
            values[entry + ".payload.retransmissionrequestmessage.sourceid"] = canonical::text(std::string((*message).source_id()), '\0', false);
            values[entry + ".payload.retransmissionrequestmessage.productid"] = canonical::number((*message).product_id());
            values[entry + ".payload.retransmissionrequestmessage.channelid"] = canonical::number((*message).channel_id());
        } else if (const auto* message = dynamic_cast<const protocol::RefreshHeaderMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.refreshheadermessage";
            values[entry + ".payload.refreshheadermessage.currentrefreshpkt"] = canonical::number((*message).current_refresh_pkt());
            values[entry + ".payload.refreshheadermessage.totalrefreshpkts"] = canonical::number((*message).total_refresh_pkts());
        } else if (const auto* message = dynamic_cast<const protocol::RefreshRequestMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.refreshrequestmessage";
            values[entry + ".payload.refreshrequestmessage.symbolindex"] = canonical::number((*message).symbol_index());
            values[entry + ".payload.refreshrequestmessage.sourceid"] = canonical::text(std::string((*message).source_id()), '\0', false);
            values[entry + ".payload.refreshrequestmessage.productid"] = canonical::number((*message).product_id());
            values[entry + ".payload.refreshrequestmessage.channelid"] = canonical::number((*message).channel_id());
        } else if (const auto* message = dynamic_cast<const protocol::SymbolIndexMappingRequestMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.symbolindexmappingrequestmessage";
            values[entry + ".payload.symbolindexmappingrequestmessage.symbolindex"] = canonical::number((*message).symbol_index());
            values[entry + ".payload.symbolindexmappingrequestmessage.sourceid"] = canonical::text(std::string((*message).source_id()), '\0', false);
            values[entry + ".payload.symbolindexmappingrequestmessage.productid"] = canonical::number((*message).product_id());
            values[entry + ".payload.symbolindexmappingrequestmessage.channelid"] = canonical::number((*message).channel_id());
            values[entry + ".payload.symbolindexmappingrequestmessage.retransmitmethod"] = canonical::number((*message).retransmit_method());
        } else if (const auto* message = dynamic_cast<const protocol::MessageUnavailableMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.messageunavailablemessage";
            values[entry + ".payload.messageunavailablemessage.beginseqnum"] = canonical::number((*message).begin_seq_num());
            values[entry + ".payload.messageunavailablemessage.endseqnum"] = canonical::number((*message).end_seq_num());
            values[entry + ".payload.messageunavailablemessage.productid"] = canonical::number((*message).product_id());
            values[entry + ".payload.messageunavailablemessage.channelid"] = canonical::number((*message).channel_id());
        } else if (const auto* message = dynamic_cast<const protocol::RequestResponseMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.requestresponsemessage";
            values[entry + ".payload.requestresponsemessage.requestseqnum"] = canonical::number((*message).request_seq_num());
            values[entry + ".payload.requestresponsemessage.beginseqnum"] = canonical::number((*message).begin_seq_num());
            values[entry + ".payload.requestresponsemessage.endseqnum"] = canonical::number((*message).end_seq_num());
            values[entry + ".payload.requestresponsemessage.sourceid"] = canonical::text(std::string((*message).source_id()), '\0', false);
            values[entry + ".payload.requestresponsemessage.productid"] = canonical::number((*message).product_id());
            values[entry + ".payload.requestresponsemessage.channelid"] = canonical::number((*message).channel_id());
            values[entry + ".payload.requestresponsemessage.status"] = canonical::text(canonical::character((*message).status()), '\0', false);
        } else if (const auto* message = dynamic_cast<const protocol::HeartbeatResponseMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.heartbeatresponsemessage";
            values[entry + ".payload.heartbeatresponsemessage.sourceid"] = canonical::text(std::string((*message).source_id()), '\0', false);
        } else if (const auto* message = dynamic_cast<const protocol::OptionsAddOrderMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.optionsaddordermessage";
            values[entry + ".payload.optionsaddordermessage.sourcetimens"] = canonical::number((*message).source_time_ns());
            values[entry + ".payload.optionsaddordermessage.seriesindex"] = canonical::number((*message).series_index());
            values[entry + ".payload.optionsaddordermessage.seriesseqnum"] = canonical::number((*message).series_seq_num());
            values[entry + ".payload.optionsaddordermessage.orderid"] = canonical::number((*message).order_id());
            values[entry + ".payload.optionsaddordermessage.price"] = canonical::number((*message).price());
            values[entry + ".payload.optionsaddordermessage.volume"] = canonical::number((*message).volume());
            values[entry + ".payload.optionsaddordermessage.side"] = canonical::text(canonical::character((*message).side()), '\0', false);
            values[entry + ".payload.optionsaddordermessage.firmid"] = canonical::text(std::string((*message).firm_id()), ' ', false);
            values[entry + ".payload.optionsaddordermessage.custindicator"] = canonical::text(canonical::character((*message).cust_indicator()), '\0', false);
        } else if (const auto* message = dynamic_cast<const protocol::OptionsModifyOrderMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.optionsmodifyordermessage";
            values[entry + ".payload.optionsmodifyordermessage.sourcetimens"] = canonical::number((*message).source_time_ns());
            values[entry + ".payload.optionsmodifyordermessage.seriesindex"] = canonical::number((*message).series_index());
            values[entry + ".payload.optionsmodifyordermessage.seriesseqnum"] = canonical::number((*message).series_seq_num());
            values[entry + ".payload.optionsmodifyordermessage.orderid"] = canonical::number((*message).order_id());
            values[entry + ".payload.optionsmodifyordermessage.price"] = canonical::number((*message).price());
            values[entry + ".payload.optionsmodifyordermessage.volume"] = canonical::number((*message).volume());
            values[entry + ".payload.optionsmodifyordermessage.positionchange"] = canonical::number((*message).position_change());
            values[entry + ".payload.optionsmodifyordermessage.side"] = canonical::text(canonical::character((*message).side()), '\0', false);
            values[entry + ".payload.optionsmodifyordermessage.custindicator"] = canonical::text(canonical::character((*message).cust_indicator()), '\0', false);
        } else if (const auto* message = dynamic_cast<const protocol::OptionsDeleteOrderMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.optionsdeleteordermessage";
            values[entry + ".payload.optionsdeleteordermessage.sourcetimens"] = canonical::number((*message).source_time_ns());
            values[entry + ".payload.optionsdeleteordermessage.seriesindex"] = canonical::number((*message).series_index());
            values[entry + ".payload.optionsdeleteordermessage.seriesseqnum"] = canonical::number((*message).series_seq_num());
            values[entry + ".payload.optionsdeleteordermessage.orderid"] = canonical::number((*message).order_id());
        } else if (const auto* message = dynamic_cast<const protocol::OptionsOrderExecutionMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.optionsorderexecutionmessage";
            values[entry + ".payload.optionsorderexecutionmessage.sourcetimens"] = canonical::number((*message).source_time_ns());
            values[entry + ".payload.optionsorderexecutionmessage.seriesindex"] = canonical::number((*message).series_index());
            values[entry + ".payload.optionsorderexecutionmessage.seriesseqnum"] = canonical::number((*message).series_seq_num());
            values[entry + ".payload.optionsorderexecutionmessage.orderid"] = canonical::number((*message).order_id());
            values[entry + ".payload.optionsorderexecutionmessage.tradeid"] = canonical::number((*message).trade_id());
            values[entry + ".payload.optionsorderexecutionmessage.price"] = canonical::number((*message).price());
            values[entry + ".payload.optionsorderexecutionmessage.volume"] = canonical::number((*message).volume());
            values[entry + ".payload.optionsorderexecutionmessage.printableflag"] = canonical::number((*message).printable_flag());
            values[entry + ".payload.optionsorderexecutionmessage.tradecond1"] = canonical::text(canonical::character((*message).trade_cond_1()), '\0', false);
        } else if (const auto* message = dynamic_cast<const protocol::OptionsReplaceOrderMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.optionsreplaceordermessage";
            values[entry + ".payload.optionsreplaceordermessage.sourcetimens"] = canonical::number((*message).source_time_ns());
            values[entry + ".payload.optionsreplaceordermessage.seriesindex"] = canonical::number((*message).series_index());
            values[entry + ".payload.optionsreplaceordermessage.seriesseqnum"] = canonical::number((*message).series_seq_num());
            values[entry + ".payload.optionsreplaceordermessage.orderid"] = canonical::number((*message).order_id());
            values[entry + ".payload.optionsreplaceordermessage.neworderid"] = canonical::number((*message).new_order_id());
            values[entry + ".payload.optionsreplaceordermessage.price"] = canonical::number((*message).price());
            values[entry + ".payload.optionsreplaceordermessage.volume"] = canonical::number((*message).volume());
            values[entry + ".payload.optionsreplaceordermessage.side"] = canonical::text(canonical::character((*message).side()), '\0', false);
            values[entry + ".payload.optionsreplaceordermessage.custindicator"] = canonical::text(canonical::character((*message).cust_indicator()), '\0', false);
        } else if (const auto* message = dynamic_cast<const protocol::OptionsImbalanceMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.optionsimbalancemessage";
            values[entry + ".payload.optionsimbalancemessage.sourcetime"] = canonical::number((*message).source_time());
            values[entry + ".payload.optionsimbalancemessage.sourcetimens"] = canonical::number((*message).source_time_ns());
            values[entry + ".payload.optionsimbalancemessage.seriesindex"] = canonical::number((*message).series_index());
            values[entry + ".payload.optionsimbalancemessage.seriesseqnum"] = canonical::number((*message).series_seq_num());
            values[entry + ".payload.optionsimbalancemessage.pairedqty"] = canonical::number((*message).paired_qty());
            values[entry + ".payload.optionsimbalancemessage.totalimbalanceqty"] = canonical::number((*message).total_imbalance_qty());
            values[entry + ".payload.optionsimbalancemessage.marketimbalanceqty"] = canonical::number((*message).market_imbalance_qty());
            values[entry + ".payload.optionsimbalancemessage.auctiontype"] = canonical::text(canonical::character((*message).auction_type()), '\0', false);
            values[entry + ".payload.optionsimbalancemessage.imbalanceside"] = canonical::text(canonical::character((*message).imbalance_side()), '\0', false, {std::string_view(" ", 1)});
            values[entry + ".payload.optionsimbalancemessage.continuousbookclearingprice"] = canonical::number((*message).continuous_book_clearing_price());
            values[entry + ".payload.optionsimbalancemessage.auctioninterestclearingprice"] = canonical::number((*message).auction_interest_clearing_price());
            values[entry + ".payload.optionsimbalancemessage.indicativematchprice"] = canonical::number((*message).indicative_match_price());
            values[entry + ".payload.optionsimbalancemessage.uppercollar"] = canonical::number((*message).upper_collar());
            values[entry + ".payload.optionsimbalancemessage.lowercollar"] = canonical::number((*message).lower_collar());
            values[entry + ".payload.optionsimbalancemessage.auctionstatus"] = canonical::number((*message).auction_status());
        } else if (const auto* message = dynamic_cast<const protocol::OptionsAddOrderRefreshMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.optionsaddorderrefreshmessage";
            values[entry + ".payload.optionsaddorderrefreshmessage.sourcetime"] = canonical::number((*message).source_time());
            values[entry + ".payload.optionsaddorderrefreshmessage.sourcetimens"] = canonical::number((*message).source_time_ns());
            values[entry + ".payload.optionsaddorderrefreshmessage.seriesindex"] = canonical::number((*message).series_index());
            values[entry + ".payload.optionsaddorderrefreshmessage.seriesseqnum"] = canonical::number((*message).series_seq_num());
            values[entry + ".payload.optionsaddorderrefreshmessage.orderid"] = canonical::number((*message).order_id());
            values[entry + ".payload.optionsaddorderrefreshmessage.price"] = canonical::number((*message).price());
            values[entry + ".payload.optionsaddorderrefreshmessage.volume"] = canonical::number((*message).volume());
            values[entry + ".payload.optionsaddorderrefreshmessage.side"] = canonical::text(canonical::character((*message).side()), '\0', false);
            values[entry + ".payload.optionsaddorderrefreshmessage.firmid"] = canonical::text(std::string((*message).firm_id()), ' ', false);
            values[entry + ".payload.optionsaddorderrefreshmessage.custindicator"] = canonical::text(canonical::character((*message).cust_indicator()), '\0', false);
        } else if (const auto* message = dynamic_cast<const protocol::OptionsSeriesRfqMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.optionsseriesrfqmessage";
            values[entry + ".payload.optionsseriesrfqmessage.sourcetime"] = canonical::number((*message).source_time());
            values[entry + ".payload.optionsseriesrfqmessage.sourcetimens"] = canonical::number((*message).source_time_ns());
            values[entry + ".payload.optionsseriesrfqmessage.seriesindex"] = canonical::number((*message).series_index());
            values[entry + ".payload.optionsseriesrfqmessage.seriesseqnum"] = canonical::number((*message).series_seq_num());
            values[entry + ".payload.optionsseriesrfqmessage.rfqside"] = canonical::text(canonical::character((*message).rfq_side()), '\0', false);
            values[entry + ".payload.optionsseriesrfqmessage.type"] = canonical::text(canonical::character((*message).type_field()), '\0', false);
            values[entry + ".payload.optionsseriesrfqmessage.capacity"] = canonical::text(canonical::character((*message).capacity()), '\0', false, {std::string_view(" ", 1)});
            values[entry + ".payload.optionsseriesrfqmessage.totalquantity"] = canonical::number((*message).total_quantity());
            values[entry + ".payload.optionsseriesrfqmessage.workingprice"] = canonical::number((*message).working_price());
            values[entry + ".payload.optionsseriesrfqmessage.participant"] = canonical::number((*message).participant());
            values[entry + ".payload.optionsseriesrfqmessage.auctionid"] = canonical::number((*message).auction_id());
            values[entry + ".payload.optionsseriesrfqmessage.rfqstatus"] = canonical::text(canonical::character((*message).rfq_status()), '\0', false);
        } else if (const auto* message = dynamic_cast<const protocol::OptionsNonDisplayedTradeMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.optionsnondisplayedtrademessage";
            values[entry + ".payload.optionsnondisplayedtrademessage.sourcetimens"] = canonical::number((*message).source_time_ns());
            values[entry + ".payload.optionsnondisplayedtrademessage.seriesindex"] = canonical::number((*message).series_index());
            values[entry + ".payload.optionsnondisplayedtrademessage.seriesseqnum"] = canonical::number((*message).series_seq_num());
            values[entry + ".payload.optionsnondisplayedtrademessage.tradeid"] = canonical::number((*message).trade_id());
            values[entry + ".payload.optionsnondisplayedtrademessage.price"] = canonical::number((*message).price());
            values[entry + ".payload.optionsnondisplayedtrademessage.volume"] = canonical::number((*message).volume());
            values[entry + ".payload.optionsnondisplayedtrademessage.printableflag"] = canonical::number((*message).printable_flag());
            values[entry + ".payload.optionsnondisplayedtrademessage.nondisplayedtradetradecond1"] = canonical::text(canonical::character((*message).non_displayed_trade_trade_cond_1()), '\0', false);
            values[entry + ".payload.optionsnondisplayedtrademessage.pricetype"] = canonical::number((*message).price_type());
        } else if (const auto* message = dynamic_cast<const protocol::OptionsCrossTradeMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.optionscrosstrademessage";
            values[entry + ".payload.optionscrosstrademessage.sourcetimens"] = canonical::number((*message).source_time_ns());
            values[entry + ".payload.optionscrosstrademessage.seriesindex"] = canonical::number((*message).series_index());
            values[entry + ".payload.optionscrosstrademessage.seriesseqnum"] = canonical::number((*message).series_seq_num());
            values[entry + ".payload.optionscrosstrademessage.crossid"] = canonical::number((*message).cross_id());
            values[entry + ".payload.optionscrosstrademessage.price"] = canonical::number((*message).price());
            values[entry + ".payload.optionscrosstrademessage.volume"] = canonical::number((*message).volume());
            values[entry + ".payload.optionscrosstrademessage.crosstype"] = canonical::text(canonical::character((*message).cross_type()), '\0', false);
        } else if (const auto* message = dynamic_cast<const protocol::OptionsTradeCancelMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.optionstradecancelmessage";
            values[entry + ".payload.optionstradecancelmessage.sourcetimens"] = canonical::number((*message).source_time_ns());
            values[entry + ".payload.optionstradecancelmessage.seriesindex"] = canonical::number((*message).series_index());
            values[entry + ".payload.optionstradecancelmessage.seriesseqnum"] = canonical::number((*message).series_seq_num());
            values[entry + ".payload.optionstradecancelmessage.tradeid"] = canonical::number((*message).trade_id());
        } else if (const auto* message = dynamic_cast<const protocol::OptionsOutrightSeriesSummaryMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.messages.message.payload.optionsoutrightseriessummarymessage";
            values[entry + ".payload.optionsoutrightseriessummarymessage.sourcetime"] = canonical::number((*message).source_time());
            values[entry + ".payload.optionsoutrightseriessummarymessage.sourcetimens"] = canonical::number((*message).source_time_ns());
            values[entry + ".payload.optionsoutrightseriessummarymessage.seriesindex"] = canonical::number((*message).series_index());
            values[entry + ".payload.optionsoutrightseriessummarymessage.highprice"] = canonical::number((*message).high_price());
            values[entry + ".payload.optionsoutrightseriessummarymessage.lowprice"] = canonical::number((*message).low_price());
            values[entry + ".payload.optionsoutrightseriessummarymessage.open"] = canonical::number((*message).open());
            values[entry + ".payload.optionsoutrightseriessummarymessage.close"] = canonical::number((*message).close());
            values[entry + ".payload.optionsoutrightseriessummarymessage.totalvolume"] = canonical::number((*message).total_volume());
        }
    }

    return values;
}

// Read each datagram of a sample with Classes and hold it to the model's values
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
    std::printf("== Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m (classes values)\n");
    int failures = 0;
    failures += check("OptionsAddOrderMessage", "Nyse/ArcaOptions.DeepFeed.Pillar.v1.2.m/OptionsAddOrderMessage.pcap", "nyse/arcaoptions/deepfeed/pillar/v1.2.m/OptionsAddOrderMessage.values");
    failures += check("OptionsCrossTradeMessage", "Nyse/ArcaOptions.DeepFeed.Pillar.v1.2.m/OptionsCrossTradeMessage.pcap", "nyse/arcaoptions/deepfeed/pillar/v1.2.m/OptionsCrossTradeMessage.values");
    failures += check("OptionsDeleteOrderMessage", "Nyse/ArcaOptions.DeepFeed.Pillar.v1.2.m/OptionsDeleteOrderMessage.pcap", "nyse/arcaoptions/deepfeed/pillar/v1.2.m/OptionsDeleteOrderMessage.values");
    failures += check("OptionsImbalanceMessage", "Nyse/ArcaOptions.DeepFeed.Pillar.v1.2.m/OptionsImbalanceMessage.pcap", "nyse/arcaoptions/deepfeed/pillar/v1.2.m/OptionsImbalanceMessage.values");
    failures += check("OptionsModifyOrderMessage", "Nyse/ArcaOptions.DeepFeed.Pillar.v1.2.m/OptionsModifyOrderMessage.pcap", "nyse/arcaoptions/deepfeed/pillar/v1.2.m/OptionsModifyOrderMessage.values");
    failures += check("OptionsNonDisplayedTradeMessage", "Nyse/ArcaOptions.DeepFeed.Pillar.v1.2.m/OptionsNonDisplayedTradeMessage.pcap", "nyse/arcaoptions/deepfeed/pillar/v1.2.m/OptionsNonDisplayedTradeMessage.values");
    failures += check("OptionsOrderExecutionMessage", "Nyse/ArcaOptions.DeepFeed.Pillar.v1.2.m/OptionsOrderExecutionMessage.pcap", "nyse/arcaoptions/deepfeed/pillar/v1.2.m/OptionsOrderExecutionMessage.values");
    failures += check("OptionsReplaceOrderMessage", "Nyse/ArcaOptions.DeepFeed.Pillar.v1.2.m/OptionsReplaceOrderMessage.pcap", "nyse/arcaoptions/deepfeed/pillar/v1.2.m/OptionsReplaceOrderMessage.values");
    failures += check("OptionsStatusMessage", "Nyse/ArcaOptions.DeepFeed.Pillar.v1.2.m/OptionsStatusMessage.pcap", "nyse/arcaoptions/deepfeed/pillar/v1.2.m/OptionsStatusMessage.values");
    failures += check("OutrightSeriesIndexMappingMessage", "Nyse/ArcaOptions.DeepFeed.Pillar.v1.2.m/OutrightSeriesIndexMappingMessage.pcap", "nyse/arcaoptions/deepfeed/pillar/v1.2.m/OutrightSeriesIndexMappingMessage.values");
    failures += check("SecurityStatusMessage", "Nyse/ArcaOptions.DeepFeed.Pillar.v1.2.m/SecurityStatusMessage.pcap", "nyse/arcaoptions/deepfeed/pillar/v1.2.m/SecurityStatusMessage.values");
    failures += check("SequenceNumberResetMessage", "Nyse/ArcaOptions.DeepFeed.Pillar.v1.2.m/SequenceNumberResetMessage.pcap", "nyse/arcaoptions/deepfeed/pillar/v1.2.m/SequenceNumberResetMessage.values");
    failures += check("SourceTimeReferenceMessage", "Nyse/ArcaOptions.DeepFeed.Pillar.v1.2.m/SourceTimeReferenceMessage.pcap", "nyse/arcaoptions/deepfeed/pillar/v1.2.m/SourceTimeReferenceMessage.values");
    failures += check("SymbolClearMessage", "Nyse/ArcaOptions.DeepFeed.Pillar.v1.2.m/SymbolClearMessage.pcap", "nyse/arcaoptions/deepfeed/pillar/v1.2.m/SymbolClearMessage.values");
    failures += check("SymbolIndexMappingMessage", "Nyse/ArcaOptions.DeepFeed.Pillar.v1.2.m/SymbolIndexMappingMessage.pcap", "nyse/arcaoptions/deepfeed/pillar/v1.2.m/SymbolIndexMappingMessage.values");
    return failures == 0 ? 0 : 1;
}
