// B3.B3Derivatives.BinaryUmdf.Sbe.v1.8 canonical values, through the Advanced session layer: every value Advanced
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
#include "cpp/binary/advanced/b3/b3derivatives/binaryumdf/sbe/v1.8/messages/session.hpp"

namespace protocol = ::b3::b3derivatives::binaryumdf::sbe::v1_8;

namespace {

// The handler the session layer hands each datagram's values to
struct Reader {
    canonical::Listing values;
    std::size_t index = 0;

    protocol::seq_action on_transport_header(const protocol::packet_header& header, const packet::Frame&) {
        values["packet.packetheader.channelid"] = canonical::number(header.channel_id.get().value());
        values["packet.packetheader.sequenceversion"] = canonical::number(header.sequence_version.get().value());
        values["packet.packetheader.sequencenumber"] = canonical::number(header.sequence_number.get().value());
        values["packet.packetheader.sendingtime"] = canonical::number(header.sending_time.get().value());
        return protocol::seq_action::process;
    }

    // a message this test prints no values of still takes its entry
    template <typename Message>
    void on_message(const Message&, std::uint64_t, const protocol::packet_header&) {
        ++index;
    }

    void on_message(const protocol::sequence_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.sequencemessage";
        values[entry + ".payload.sequencemessage.nextseqno"] = canonical::number(message.fields.next_seq_no.get().value());
    }

    void on_message(const protocol::empty_book_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.emptybookmessage";
        values[entry + ".payload.emptybookmessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.emptybookmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.emptybookmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.emptybookmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.emptybookmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.emptybookmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.emptybookmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.emptybookmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.emptybookmessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
    }

    void on_message(const protocol::channel_reset_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.channelresetmessage";
        values[entry + ".payload.channelresetmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.channelresetmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.channelresetmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.channelresetmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.channelresetmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.channelresetmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.channelresetmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.channelresetmessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
    }

    void on_message(const protocol::security_status_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.securitystatusmessage";
        values[entry + ".payload.securitystatusmessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.securitystatusmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.securitystatusmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.securitystatusmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.securitystatusmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.securitystatusmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.securitystatusmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.securitystatusmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.securitystatusmessage.tradingsessionid"] = canonical::number(message.fields.trading_session_id.get().value());
        values[entry + ".payload.securitystatusmessage.securitytradingstatus"] = canonical::number(message.fields.security_trading_status.get().value());
        values[entry + ".payload.securitystatusmessage.securitytradingevent"] = (message.fields.security_trading_event.get().has_value() ? canonical::number(message.fields.security_trading_event.get().value()) : canonical::absent());
        values[entry + ".payload.securitystatusmessage.tradedate"] = canonical::number(message.fields.trade_date.get().value());
        values[entry + ".payload.securitystatusmessage.tradsesopentime"] = (message.fields.trad_ses_open_time.get().has_value() ? canonical::number(message.fields.trad_ses_open_time.get().value()) : canonical::absent());
        values[entry + ".payload.securitystatusmessage.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
        values[entry + ".payload.securitystatusmessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
    }

    void on_message(const protocol::security_group_phase_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.securitygroupphasemessage";
        values[entry + ".payload.securitygroupphasemessage.securitygroup"] = canonical::text(std::string(message.fields.security_group.get().value()), '\0', false);
        values[entry + ".payload.securitygroupphasemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.securitygroupphasemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.securitygroupphasemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.securitygroupphasemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.securitygroupphasemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.securitygroupphasemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.securitygroupphasemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.securitygroupphasemessage.tradingsessionid"] = canonical::number(message.fields.trading_session_id.get().value());
        values[entry + ".payload.securitygroupphasemessage.tradingsessionsubid"] = canonical::number(message.fields.trading_session_sub_id.get().value());
        values[entry + ".payload.securitygroupphasemessage.securitytradingevent"] = (message.fields.security_trading_event.get().has_value() ? canonical::number(message.fields.security_trading_event.get().value()) : canonical::absent());
        values[entry + ".payload.securitygroupphasemessage.tradedate"] = canonical::number(message.fields.trade_date.get().value());
        values[entry + ".payload.securitygroupphasemessage.tradsesopentime"] = (message.fields.trad_ses_open_time.get().has_value() ? canonical::number(message.fields.trad_ses_open_time.get().value()) : canonical::absent());
        values[entry + ".payload.securitygroupphasemessage.transacttime"] = (message.fields.transact_time.get().has_value() ? canonical::number(message.fields.transact_time.get().value()) : canonical::absent());
    }

    void on_message(const protocol::deprecated_security_definition_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.deprecatedsecuritydefinitionmessage";
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityexchange"] = canonical::text(std::string(message.fields.security_exchange.get().value()), '\0', false);
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityidsource"] = canonical::text(canonical::character(message.fields.security_id_source.get().value()));
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitygroup"] = canonical::text(std::string(message.fields.security_group.get().value()), '\0', false);
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.symbol"] = canonical::text(std::string(message.fields.symbol.get().value()), '\0', false);
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityupdateaction"] = canonical::text(canonical::character(message.fields.security_update_action.get().value()));
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitytype"] = canonical::number(message.fields.security_type.get().value());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitysubtype"] = canonical::number(message.fields.security_sub_type.get().value());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.totnorelatedsym"] = canonical::number(message.fields.tot_no_related_sym.get().value());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.minpriceincrementlegacy"] = (message.fields.min_price_increment_legacy.get().has_value() ? canonical::scaled(message.fields.min_price_increment_legacy.get().value(), -4) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.strikeprice"] = (message.fields.strike_price.get().has_value() ? canonical::scaled(message.fields.strike_price.get().value(), -4) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractmultiplier"] = (message.fields.contract_multiplier.get().has_value() ? canonical::scaled(message.fields.contract_multiplier.get().value(), -8) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.pricedivisor"] = (message.fields.price_divisor.get().has_value() ? canonical::scaled(message.fields.price_divisor.get().value(), -8) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityvaliditytimestamp"] = (message.fields.security_validity_timestamp.get().has_value() ? canonical::number(message.fields.security_validity_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.nosharesissued"] = (message.fields.no_shares_issued.get().has_value() ? canonical::number(message.fields.no_shares_issued.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.clearinghouseid"] = (message.fields.clearing_house_id.get().has_value() ? canonical::number(message.fields.clearing_house_id.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.minorderqty"] = (message.fields.min_order_qty.get().has_value() ? canonical::number(message.fields.min_order_qty.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.maxorderqty"] = (message.fields.max_order_qty.get().has_value() ? canonical::number(message.fields.max_order_qty.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.minlotsize"] = (message.fields.min_lot_size.get().has_value() ? canonical::number(message.fields.min_lot_size.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.mintradevol"] = (message.fields.min_trade_vol.get().has_value() ? canonical::number(message.fields.min_trade_vol.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.corporateactioneventid"] = (message.fields.corporate_action_event_id.get().has_value() ? canonical::number(message.fields.corporate_action_event_id.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.issuedate"] = canonical::number(message.fields.issue_date.get().value());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitydate"] = (message.fields.maturity_date.get().has_value() ? canonical::number(message.fields.maturity_date.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.countryofissue"] = canonical::opened(std::string(message.fields.country_of_issue.get().value()), '\0', true, canonical::text(std::string(message.fields.country_of_issue.get().value()), '\0', false));
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.startdate"] = (message.fields.start_date.get().has_value() ? canonical::number(message.fields.start_date.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.enddate"] = (message.fields.end_date.get().has_value() ? canonical::number(message.fields.end_date.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.settltype"] = (message.fields.settl_type.get().has_value() ? canonical::number(message.fields.settl_type.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.settldate"] = (message.fields.settl_date.get().has_value() ? canonical::number(message.fields.settl_date.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.dateddate"] = (message.fields.dated_date.get().has_value() ? canonical::number(message.fields.dated_date.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.isinnumber"] = canonical::opened(std::string(message.fields.isin_number.get().value()), '\0', true, canonical::text(std::string(message.fields.isin_number.get().value()), '\0', false));
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.asset"] = canonical::text(std::string(message.fields.asset.get().value()), '\0', false);
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.cficode"] = canonical::text(std::string(message.fields.cfi_code.get().value()), '\0', false);
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitymonthyear.year"] = (message.fields.maturity_month_year.year.get().has_value() ? canonical::number(message.fields.maturity_month_year.year.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitymonthyear.month"] = (message.fields.maturity_month_year.month.get().has_value() ? canonical::number(message.fields.maturity_month_year.month.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitymonthyear.day"] = (message.fields.maturity_month_year.day.get().has_value() ? canonical::number(message.fields.maturity_month_year.day.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitymonthyear.week"] = (message.fields.maturity_month_year.week.get().has_value() ? canonical::number(message.fields.maturity_month_year.week.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractsettlmonth.year"] = (message.fields.contract_settl_month.year.get().has_value() ? canonical::number(message.fields.contract_settl_month.year.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractsettlmonth.month"] = (message.fields.contract_settl_month.month.get().has_value() ? canonical::number(message.fields.contract_settl_month.month.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractsettlmonth.day"] = (message.fields.contract_settl_month.day.get().has_value() ? canonical::number(message.fields.contract_settl_month.day.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractsettlmonth.week"] = (message.fields.contract_settl_month.week.get().has_value() ? canonical::number(message.fields.contract_settl_month.week.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.currency"] = canonical::text(std::string(message.fields.currency.get().value()), '\0', false);
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.strikecurrency"] = canonical::opened(std::string(message.fields.strike_currency.get().value()), '\0', true, canonical::text(std::string(message.fields.strike_currency.get().value()), '\0', false));
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.settlcurrency"] = canonical::opened(std::string(message.fields.settl_currency.get().value()), '\0', true, canonical::text(std::string(message.fields.settl_currency.get().value()), '\0', false));
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitystrategytype"] = canonical::opened(std::string(message.fields.security_strategy_type.get().value()), '\0', true, canonical::text(std::string(message.fields.security_strategy_type.get().value()), '\0', false));
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.lottype"] = (message.fields.lot_type.get().has_value() ? canonical::number(message.fields.lot_type.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.ticksizedenominator"] = (message.fields.tick_size_denominator.get().has_value() ? canonical::number(message.fields.tick_size_denominator.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.product"] = canonical::number(message.fields.product.get().value());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.exercisestyle"] = (message.fields.exercise_style.get().has_value() ? canonical::number(message.fields.exercise_style.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.putorcall"] = (message.fields.put_or_call.get().has_value() ? canonical::number(message.fields.put_or_call.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.pricetypeoptional"] = (message.fields.price_type_optional.get().has_value() ? canonical::number(message.fields.price_type_optional.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.marketsegmentid"] = (message.fields.market_segment_id.get().has_value() ? canonical::number(message.fields.market_segment_id.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.governanceindicator"] = (message.fields.governance_indicator.get().has_value() ? canonical::number(message.fields.governance_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitymatchtype"] = (message.fields.security_match_type.get().has_value() ? canonical::number(message.fields.security_match_type.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.lastfragment"] = (message.fields.last_fragment.get().has_value() ? canonical::number(message.fields.last_fragment.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.multilegmodel"] = (message.fields.multi_leg_model.get().has_value() ? canonical::number(message.fields.multi_leg_model.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.multilegpricemethod"] = (message.fields.multi_leg_price_method.get().has_value() ? canonical::number(message.fields.multi_leg_price_method.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedsecuritydefinitionmessage.mincrossqty"] = (message.fields.min_cross_qty.get().has_value() ? canonical::number(message.fields.min_cross_qty.get().value()) : canonical::absent());
    }

    void on_message(const protocol::security_definition_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.securitydefinitionmessage";
        values[entry + ".payload.securitydefinitionmessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.securitydefinitionmessage.securityexchange"] = canonical::text(std::string(message.fields.security_exchange.get().value()), '\0', false);
        values[entry + ".payload.securitydefinitionmessage.securityidsource"] = canonical::text(canonical::character(message.fields.security_id_source.get().value()));
        values[entry + ".payload.securitydefinitionmessage.securitygroup"] = canonical::text(std::string(message.fields.security_group.get().value()), '\0', false);
        values[entry + ".payload.securitydefinitionmessage.symbol"] = canonical::text(std::string(message.fields.symbol.get().value()), '\0', false);
        values[entry + ".payload.securitydefinitionmessage.securityupdateaction"] = canonical::text(canonical::character(message.fields.security_update_action.get().value()));
        values[entry + ".payload.securitydefinitionmessage.securitytype"] = canonical::number(message.fields.security_type.get().value());
        values[entry + ".payload.securitydefinitionmessage.securitysubtype"] = canonical::number(message.fields.security_sub_type.get().value());
        values[entry + ".payload.securitydefinitionmessage.totnorelatedsym"] = canonical::number(message.fields.tot_no_related_sym.get().value());
        values[entry + ".payload.securitydefinitionmessage.minpriceincrementoptional"] = (message.fields.min_price_increment_optional.get().has_value() ? canonical::scaled(message.fields.min_price_increment_optional.get().value(), -8) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.strikeprice"] = (message.fields.strike_price.get().has_value() ? canonical::scaled(message.fields.strike_price.get().value(), -4) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.contractmultiplier"] = (message.fields.contract_multiplier.get().has_value() ? canonical::scaled(message.fields.contract_multiplier.get().value(), -8) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.pricedivisor"] = (message.fields.price_divisor.get().has_value() ? canonical::scaled(message.fields.price_divisor.get().value(), -8) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.securityvaliditytimestamp"] = (message.fields.security_validity_timestamp.get().has_value() ? canonical::number(message.fields.security_validity_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.nosharesissued"] = (message.fields.no_shares_issued.get().has_value() ? canonical::number(message.fields.no_shares_issued.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.clearinghouseid"] = (message.fields.clearing_house_id.get().has_value() ? canonical::number(message.fields.clearing_house_id.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.minorderqty"] = (message.fields.min_order_qty.get().has_value() ? canonical::number(message.fields.min_order_qty.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.maxorderqty"] = (message.fields.max_order_qty.get().has_value() ? canonical::number(message.fields.max_order_qty.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.minlotsize"] = (message.fields.min_lot_size.get().has_value() ? canonical::number(message.fields.min_lot_size.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.mintradevol"] = (message.fields.min_trade_vol.get().has_value() ? canonical::number(message.fields.min_trade_vol.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.corporateactioneventid"] = (message.fields.corporate_action_event_id.get().has_value() ? canonical::number(message.fields.corporate_action_event_id.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.issuedate"] = canonical::number(message.fields.issue_date.get().value());
        values[entry + ".payload.securitydefinitionmessage.maturitydate"] = (message.fields.maturity_date.get().has_value() ? canonical::number(message.fields.maturity_date.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.countryofissue"] = canonical::opened(std::string(message.fields.country_of_issue.get().value()), '\0', true, canonical::text(std::string(message.fields.country_of_issue.get().value()), '\0', false));
        values[entry + ".payload.securitydefinitionmessage.startdate"] = (message.fields.start_date.get().has_value() ? canonical::number(message.fields.start_date.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.enddate"] = (message.fields.end_date.get().has_value() ? canonical::number(message.fields.end_date.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.settltype"] = (message.fields.settl_type.get().has_value() ? canonical::number(message.fields.settl_type.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.settldate"] = (message.fields.settl_date.get().has_value() ? canonical::number(message.fields.settl_date.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.dateddate"] = (message.fields.dated_date.get().has_value() ? canonical::number(message.fields.dated_date.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.isinnumber"] = canonical::opened(std::string(message.fields.isin_number.get().value()), '\0', true, canonical::text(std::string(message.fields.isin_number.get().value()), '\0', false));
        values[entry + ".payload.securitydefinitionmessage.asset"] = canonical::text(std::string(message.fields.asset.get().value()), '\0', false);
        values[entry + ".payload.securitydefinitionmessage.cficode"] = canonical::text(std::string(message.fields.cfi_code.get().value()), '\0', false);
        values[entry + ".payload.securitydefinitionmessage.maturitymonthyear.year"] = (message.fields.maturity_month_year.year.get().has_value() ? canonical::number(message.fields.maturity_month_year.year.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.maturitymonthyear.month"] = (message.fields.maturity_month_year.month.get().has_value() ? canonical::number(message.fields.maturity_month_year.month.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.maturitymonthyear.day"] = (message.fields.maturity_month_year.day.get().has_value() ? canonical::number(message.fields.maturity_month_year.day.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.maturitymonthyear.week"] = (message.fields.maturity_month_year.week.get().has_value() ? canonical::number(message.fields.maturity_month_year.week.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.contractsettlmonth.year"] = (message.fields.contract_settl_month.year.get().has_value() ? canonical::number(message.fields.contract_settl_month.year.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.contractsettlmonth.month"] = (message.fields.contract_settl_month.month.get().has_value() ? canonical::number(message.fields.contract_settl_month.month.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.contractsettlmonth.day"] = (message.fields.contract_settl_month.day.get().has_value() ? canonical::number(message.fields.contract_settl_month.day.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.contractsettlmonth.week"] = (message.fields.contract_settl_month.week.get().has_value() ? canonical::number(message.fields.contract_settl_month.week.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.currency"] = canonical::text(std::string(message.fields.currency.get().value()), '\0', false);
        values[entry + ".payload.securitydefinitionmessage.strikecurrency"] = canonical::opened(std::string(message.fields.strike_currency.get().value()), '\0', true, canonical::text(std::string(message.fields.strike_currency.get().value()), '\0', false));
        values[entry + ".payload.securitydefinitionmessage.settlcurrency"] = canonical::opened(std::string(message.fields.settl_currency.get().value()), '\0', true, canonical::text(std::string(message.fields.settl_currency.get().value()), '\0', false));
        values[entry + ".payload.securitydefinitionmessage.securitystrategytype"] = canonical::opened(std::string(message.fields.security_strategy_type.get().value()), '\0', true, canonical::text(std::string(message.fields.security_strategy_type.get().value()), '\0', false));
        values[entry + ".payload.securitydefinitionmessage.lottype"] = (message.fields.lot_type.get().has_value() ? canonical::number(message.fields.lot_type.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.ticksizedenominator"] = (message.fields.tick_size_denominator.get().has_value() ? canonical::number(message.fields.tick_size_denominator.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.product"] = canonical::number(message.fields.product.get().value());
        values[entry + ".payload.securitydefinitionmessage.exercisestyle"] = (message.fields.exercise_style.get().has_value() ? canonical::number(message.fields.exercise_style.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.putorcall"] = (message.fields.put_or_call.get().has_value() ? canonical::number(message.fields.put_or_call.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.pricetypeoptional"] = (message.fields.price_type_optional.get().has_value() ? canonical::number(message.fields.price_type_optional.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.marketsegmentid"] = (message.fields.market_segment_id.get().has_value() ? canonical::number(message.fields.market_segment_id.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.governanceindicator"] = (message.fields.governance_indicator.get().has_value() ? canonical::number(message.fields.governance_indicator.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.securitymatchtype"] = (message.fields.security_match_type.get().has_value() ? canonical::number(message.fields.security_match_type.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.lastfragment"] = (message.fields.last_fragment.get().has_value() ? canonical::number(message.fields.last_fragment.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.multilegmodel"] = (message.fields.multi_leg_model.get().has_value() ? canonical::number(message.fields.multi_leg_model.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.multilegpricemethod"] = (message.fields.multi_leg_price_method.get().has_value() ? canonical::number(message.fields.multi_leg_price_method.get().value()) : canonical::absent());
        values[entry + ".payload.securitydefinitionmessage.mincrossqty"] = (message.fields.min_cross_qty.get().has_value() ? canonical::number(message.fields.min_cross_qty.get().value()) : canonical::absent());
    }

    void on_message(const protocol::news_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.newsmessage";
        values[entry + ".payload.newsmessage.securityidoptional"] = (message.fields.security_id_optional.get().has_value() ? canonical::number(message.fields.security_id_optional.get().value()) : canonical::absent());
        values[entry + ".payload.newsmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.newsmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.newsmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.newsmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.newsmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.newsmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.newsmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.newsmessage.newssource"] = canonical::number(message.fields.news_source.get().value());
        values[entry + ".payload.newsmessage.languagecode"] = canonical::opened(std::string(message.fields.language_code.get().value()), '\0', true, canonical::text(std::string(message.fields.language_code.get().value()), '\0', false));
        values[entry + ".payload.newsmessage.partcount"] = canonical::number(message.fields.part_count.get().value());
        values[entry + ".payload.newsmessage.partnumber"] = canonical::number(message.fields.part_number.get().value());
        values[entry + ".payload.newsmessage.newsid"] = (message.fields.news_id.get().has_value() ? canonical::number(message.fields.news_id.get().value()) : canonical::absent());
        values[entry + ".payload.newsmessage.origtime"] = (message.fields.orig_time.get().has_value() ? canonical::number(message.fields.orig_time.get().value()) : canonical::absent());
        values[entry + ".payload.newsmessage.totaltextlength"] = canonical::number(message.fields.total_text_length.get().value());
    }

    void on_message(const protocol::opening_price_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.openingpricemessage";
        values[entry + ".payload.openingpricemessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.openingpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.openingpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.openingpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.openingpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.openingpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.openingpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.openingpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.openingpricemessage.mdupdateaction"] = canonical::number(message.fields.md_update_action.get().value());
        values[entry + ".payload.openingpricemessage.openclosesettlflag"] = canonical::number(message.fields.open_close_settl_flag.get().value());
        values[entry + ".payload.openingpricemessage.mdfutureprice"] = canonical::scaled(message.fields.md_future_price.get().value(), -4);
        values[entry + ".payload.openingpricemessage.netchgprevday"] = (message.fields.net_chg_prev_day.get().has_value() ? canonical::scaled(message.fields.net_chg_prev_day.get().value(), -8) : canonical::absent());
        values[entry + ".payload.openingpricemessage.tradedate"] = canonical::number(message.fields.trade_date.get().value());
        values[entry + ".payload.openingpricemessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.openingpricemessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
    }

    void on_message(const protocol::theoretical_opening_price_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.theoreticalopeningpricemessage";
        values[entry + ".payload.theoreticalopeningpricemessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.theoreticalopeningpricemessage.mdupdateaction"] = canonical::number(message.fields.md_update_action.get().value());
        values[entry + ".payload.theoreticalopeningpricemessage.tradedate"] = canonical::number(message.fields.trade_date.get().value());
        values[entry + ".payload.theoreticalopeningpricemessage.mdcorporateoffsetpriceoptional"] = (message.fields.md_corporate_offset_price_optional.get().has_value() ? canonical::scaled(message.fields.md_corporate_offset_price_optional.get().value(), -4) : canonical::absent());
        values[entry + ".payload.theoreticalopeningpricemessage.mdentrysizeoptional"] = (message.fields.md_entry_size_optional.get().has_value() ? canonical::number(message.fields.md_entry_size_optional.get().value()) : canonical::absent());
        values[entry + ".payload.theoreticalopeningpricemessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.theoreticalopeningpricemessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
    }

    void on_message(const protocol::closing_price_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.closingpricemessage";
        values[entry + ".payload.closingpricemessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.closingpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.closingpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.closingpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.closingpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.closingpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.closingpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.closingpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.closingpricemessage.openclosesettlflag"] = canonical::number(message.fields.open_close_settl_flag.get().value());
        values[entry + ".payload.closingpricemessage.mdcorporateprice"] = canonical::scaled(message.fields.md_corporate_price.get().value(), -8);
        values[entry + ".payload.closingpricemessage.lasttradedate"] = (message.fields.last_trade_date.get().has_value() ? canonical::number(message.fields.last_trade_date.get().value()) : canonical::absent());
        values[entry + ".payload.closingpricemessage.tradedate"] = canonical::number(message.fields.trade_date.get().value());
        values[entry + ".payload.closingpricemessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.closingpricemessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
    }

    void on_message(const protocol::auction_imbalance_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.auctionimbalancemessage";
        values[entry + ".payload.auctionimbalancemessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.auctionimbalancemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.auctionimbalancemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.auctionimbalancemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.auctionimbalancemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.auctionimbalancemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.auctionimbalancemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.auctionimbalancemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.auctionimbalancemessage.mdupdateaction"] = canonical::number(message.fields.md_update_action.get().value());
        values[entry + ".payload.auctionimbalancemessage.imbalancecondition.imbalancemorebuyers"] = canonical::number(static_cast<std::uint64_t>(message.fields.imbalance_condition.has_imbalance_more_buyers()));
        values[entry + ".payload.auctionimbalancemessage.imbalancecondition.imbalancemoresellers"] = canonical::number(static_cast<std::uint64_t>(message.fields.imbalance_condition.has_imbalance_more_sellers()));
        values[entry + ".payload.auctionimbalancemessage.mdentrysizeoptional"] = (message.fields.md_entry_size_optional.get().has_value() ? canonical::number(message.fields.md_entry_size_optional.get().value()) : canonical::absent());
        values[entry + ".payload.auctionimbalancemessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.auctionimbalancemessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
    }

    void on_message(const protocol::deprecated_price_band_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.deprecatedpricebandmessage";
        values[entry + ".payload.deprecatedpricebandmessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.deprecatedpricebandmessage.pricebandtype"] = (message.fields.price_band_type.get().has_value() ? canonical::number(message.fields.price_band_type.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedpricebandmessage.pricelimittype"] = (message.fields.price_limit_type.get().has_value() ? canonical::number(message.fields.price_limit_type.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedpricebandmessage.pricebandmidpointpricetype"] = (message.fields.price_band_midpoint_price_type.get().has_value() ? canonical::number(message.fields.price_band_midpoint_price_type.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedpricebandmessage.lowlimitprice"] = (message.fields.low_limit_price.get().has_value() ? canonical::scaled(message.fields.low_limit_price.get().value(), -4) : canonical::absent());
        values[entry + ".payload.deprecatedpricebandmessage.highlimitprice"] = (message.fields.high_limit_price.get().has_value() ? canonical::scaled(message.fields.high_limit_price.get().value(), -4) : canonical::absent());
        values[entry + ".payload.deprecatedpricebandmessage.tradingreferencepricelegacy"] = (message.fields.trading_reference_price_legacy.get().has_value() ? canonical::scaled(message.fields.trading_reference_price_legacy.get().value(), -4) : canonical::absent());
        values[entry + ".payload.deprecatedpricebandmessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.deprecatedpricebandmessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
    }

    void on_message(const protocol::quantity_band_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.quantitybandmessage";
        values[entry + ".payload.quantitybandmessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.quantitybandmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.quantitybandmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.quantitybandmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.quantitybandmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.quantitybandmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.quantitybandmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.quantitybandmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.quantitybandmessage.avgdailytradedqty"] = (message.fields.avg_daily_traded_qty.get().has_value() ? canonical::number(message.fields.avg_daily_traded_qty.get().value()) : canonical::absent());
        values[entry + ".payload.quantitybandmessage.maxtradevol"] = (message.fields.max_trade_vol.get().has_value() ? canonical::number(message.fields.max_trade_vol.get().value()) : canonical::absent());
        values[entry + ".payload.quantitybandmessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.quantitybandmessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
    }

    void on_message(const protocol::price_band_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.pricebandmessage";
        values[entry + ".payload.pricebandmessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.pricebandmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.pricebandmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.pricebandmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.pricebandmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.pricebandmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.pricebandmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.pricebandmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.pricebandmessage.pricebandtype"] = (message.fields.price_band_type.get().has_value() ? canonical::number(message.fields.price_band_type.get().value()) : canonical::absent());
        values[entry + ".payload.pricebandmessage.pricelimittype"] = (message.fields.price_limit_type.get().has_value() ? canonical::number(message.fields.price_limit_type.get().value()) : canonical::absent());
        values[entry + ".payload.pricebandmessage.pricebandmidpointpricetype"] = (message.fields.price_band_midpoint_price_type.get().has_value() ? canonical::number(message.fields.price_band_midpoint_price_type.get().value()) : canonical::absent());
        values[entry + ".payload.pricebandmessage.lowlimitprice"] = (message.fields.low_limit_price.get().has_value() ? canonical::scaled(message.fields.low_limit_price.get().value(), -4) : canonical::absent());
        values[entry + ".payload.pricebandmessage.highlimitprice"] = (message.fields.high_limit_price.get().has_value() ? canonical::scaled(message.fields.high_limit_price.get().value(), -4) : canonical::absent());
        values[entry + ".payload.pricebandmessage.tradingreferencepriceoptional"] = (message.fields.trading_reference_price_optional.get().has_value() ? canonical::scaled(message.fields.trading_reference_price_optional.get().value(), -8) : canonical::absent());
        values[entry + ".payload.pricebandmessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.pricebandmessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
    }

    void on_message(const protocol::high_price_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.highpricemessage";
        values[entry + ".payload.highpricemessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.highpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.highpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.highpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.highpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.highpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.highpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.highpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.highpricemessage.mdupdateaction"] = canonical::number(message.fields.md_update_action.get().value());
        values[entry + ".payload.highpricemessage.tradedate"] = canonical::number(message.fields.trade_date.get().value());
        values[entry + ".payload.highpricemessage.mdfutureprice"] = canonical::scaled(message.fields.md_future_price.get().value(), -4);
        values[entry + ".payload.highpricemessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.highpricemessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
    }

    void on_message(const protocol::low_price_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.lowpricemessage";
        values[entry + ".payload.lowpricemessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.lowpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.lowpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.lowpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.lowpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.lowpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.lowpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.lowpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.lowpricemessage.mdupdateaction"] = canonical::number(message.fields.md_update_action.get().value());
        values[entry + ".payload.lowpricemessage.tradedate"] = canonical::number(message.fields.trade_date.get().value());
        values[entry + ".payload.lowpricemessage.mdfutureprice"] = canonical::scaled(message.fields.md_future_price.get().value(), -4);
        values[entry + ".payload.lowpricemessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.lowpricemessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
    }

    void on_message(const protocol::last_trade_price_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.lasttradepricemessage";
        values[entry + ".payload.lasttradepricemessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.lasttradepricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.lasttradepricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.lasttradepricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.lasttradepricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.lasttradepricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.lasttradepricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.lasttradepricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.lasttradepricemessage.tradingsessionid"] = canonical::number(message.fields.trading_session_id.get().value());
        values[entry + ".payload.lasttradepricemessage.tradecondition.openingprice"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_opening_price()));
        values[entry + ".payload.lasttradepricemessage.tradecondition.crossed"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_crossed()));
        values[entry + ".payload.lasttradepricemessage.tradecondition.lasttradeatthesameprice"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_last_trade_at_the_same_price()));
        values[entry + ".payload.lasttradepricemessage.tradecondition.outofsequence"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_out_of_sequence()));
        values[entry + ".payload.lasttradepricemessage.tradecondition.tradeonbehalf"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_trade_on_behalf()));
        values[entry + ".payload.lasttradepricemessage.tradecondition.regulartrade"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_regular_trade()));
        values[entry + ".payload.lasttradepricemessage.tradecondition.blocktrade"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_block_trade()));
        values[entry + ".payload.lasttradepricemessage.mdfutureprice"] = canonical::scaled(message.fields.md_future_price.get().value(), -4);
        values[entry + ".payload.lasttradepricemessage.mdentrysize"] = canonical::number(message.fields.md_entry_size.get().value());
        values[entry + ".payload.lasttradepricemessage.tradeid"] = canonical::number(message.fields.trade_id.get().value());
        values[entry + ".payload.lasttradepricemessage.mdentrybuyer"] = (message.fields.md_entry_buyer.get().has_value() ? canonical::number(message.fields.md_entry_buyer.get().value()) : canonical::absent());
        values[entry + ".payload.lasttradepricemessage.mdentryseller"] = (message.fields.md_entry_seller.get().has_value() ? canonical::number(message.fields.md_entry_seller.get().value()) : canonical::absent());
        values[entry + ".payload.lasttradepricemessage.tradedate"] = canonical::number(message.fields.trade_date.get().value());
        values[entry + ".payload.lasttradepricemessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.lasttradepricemessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
        values[entry + ".payload.lasttradepricemessage.sellerdays"] = (message.fields.seller_days.get().has_value() ? canonical::number(message.fields.seller_days.get().value()) : canonical::absent());
        values[entry + ".payload.lasttradepricemessage.mdentryinterestrate"] = (message.fields.md_entry_interest_rate.get().has_value() ? canonical::scaled(message.fields.md_entry_interest_rate.get().value(), -4) : canonical::absent());
        values[entry + ".payload.lasttradepricemessage.trdsubtype"] = (message.fields.trd_sub_type.get().has_value() ? canonical::number(message.fields.trd_sub_type.get().value()) : canonical::absent());
    }

    void on_message(const protocol::settlement_price_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.settlementpricemessage";
        values[entry + ".payload.settlementpricemessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.settlementpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.settlementpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.settlementpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.settlementpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.settlementpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.settlementpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.settlementpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.settlementpricemessage.tradedate"] = canonical::number(message.fields.trade_date.get().value());
        values[entry + ".payload.settlementpricemessage.mdfutureprice"] = canonical::scaled(message.fields.md_future_price.get().value(), -4);
        values[entry + ".payload.settlementpricemessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.settlementpricemessage.openclosesettlflag"] = canonical::number(message.fields.open_close_settl_flag.get().value());
        values[entry + ".payload.settlementpricemessage.pricetype"] = canonical::number(message.fields.price_type.get().value());
        values[entry + ".payload.settlementpricemessage.settlpricetype"] = canonical::number(message.fields.settl_price_type.get().value());
        values[entry + ".payload.settlementpricemessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
    }

    void on_message(const protocol::open_interest_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.openinterestmessage";
        values[entry + ".payload.openinterestmessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.openinterestmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.openinterestmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.openinterestmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.openinterestmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.openinterestmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.openinterestmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.openinterestmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.openinterestmessage.tradedate"] = canonical::number(message.fields.trade_date.get().value());
        values[entry + ".payload.openinterestmessage.mdentrysize"] = canonical::number(message.fields.md_entry_size.get().value());
        values[entry + ".payload.openinterestmessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.openinterestmessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
    }

    void on_message(const protocol::snapshot_full_refresh_header_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.snapshotfullrefreshheadermessage";
        values[entry + ".payload.snapshotfullrefreshheadermessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.snapshotfullrefreshheadermessage.lastmsgseqnumprocessed"] = canonical::number(message.fields.last_msg_seq_num_processed.get().value());
        values[entry + ".payload.snapshotfullrefreshheadermessage.totnumreports"] = canonical::number(message.fields.tot_num_reports.get().value());
        values[entry + ".payload.snapshotfullrefreshheadermessage.totnumbids"] = canonical::number(message.fields.tot_num_bids.get().value());
        values[entry + ".payload.snapshotfullrefreshheadermessage.totnumoffers"] = canonical::number(message.fields.tot_num_offers.get().value());
        values[entry + ".payload.snapshotfullrefreshheadermessage.totnumstats"] = canonical::number(message.fields.tot_num_stats.get().value());
        values[entry + ".payload.snapshotfullrefreshheadermessage.lastrptseq"] = (message.fields.last_rpt_seq.get().has_value() ? canonical::number(message.fields.last_rpt_seq.get().value()) : canonical::absent());
    }

    void on_message(const protocol::order_mbo_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.ordermbomessage";
        values[entry + ".payload.ordermbomessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.ordermbomessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.ordermbomessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.ordermbomessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.ordermbomessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.ordermbomessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.ordermbomessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.ordermbomessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.ordermbomessage.mdupdateaction"] = canonical::number(message.fields.md_update_action.get().value());
        values[entry + ".payload.ordermbomessage.mdentrytype"] = canonical::text(canonical::character(message.fields.md_entry_type.get().value()));
        values[entry + ".payload.ordermbomessage.mdcorporateoffsetpriceoptional"] = (message.fields.md_corporate_offset_price_optional.get().has_value() ? canonical::scaled(message.fields.md_corporate_offset_price_optional.get().value(), -4) : canonical::absent());
        values[entry + ".payload.ordermbomessage.mdentrysize"] = canonical::number(message.fields.md_entry_size.get().value());
        values[entry + ".payload.ordermbomessage.mdentrypositionno"] = canonical::number(message.fields.md_entry_position_no.get().value());
        values[entry + ".payload.ordermbomessage.enteringfirm"] = (message.fields.entering_firm.get().has_value() ? canonical::number(message.fields.entering_firm.get().value()) : canonical::absent());
        values[entry + ".payload.ordermbomessage.mdinserttimestamp"] = (message.fields.md_insert_timestamp.get().has_value() ? canonical::number(message.fields.md_insert_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.ordermbomessage.secondaryorderid"] = canonical::number(message.fields.secondary_order_id.get().value());
        values[entry + ".payload.ordermbomessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
        values[entry + ".payload.ordermbomessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
    }

    void on_message(const protocol::delete_order_mbo_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.deleteordermbomessage";
        values[entry + ".payload.deleteordermbomessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.deleteordermbomessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.deleteordermbomessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.deleteordermbomessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.deleteordermbomessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.deleteordermbomessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.deleteordermbomessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.deleteordermbomessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.deleteordermbomessage.mdentrytype"] = canonical::text(canonical::character(message.fields.md_entry_type.get().value()));
        values[entry + ".payload.deleteordermbomessage.mdentrypositionno"] = canonical::number(message.fields.md_entry_position_no.get().value());
        values[entry + ".payload.deleteordermbomessage.mdentrysizeoptional"] = (message.fields.md_entry_size_optional.get().has_value() ? canonical::number(message.fields.md_entry_size_optional.get().value()) : canonical::absent());
        values[entry + ".payload.deleteordermbomessage.secondaryorderid"] = canonical::number(message.fields.secondary_order_id.get().value());
        values[entry + ".payload.deleteordermbomessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.deleteordermbomessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
    }

    void on_message(const protocol::mass_delete_orders_mbo_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.massdeleteordersmbomessage";
        values[entry + ".payload.massdeleteordersmbomessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.massdeleteordersmbomessage.mdupdateaction"] = canonical::number(message.fields.md_update_action.get().value());
        values[entry + ".payload.massdeleteordersmbomessage.mdentrytype"] = canonical::text(canonical::character(message.fields.md_entry_type.get().value()));
        values[entry + ".payload.massdeleteordersmbomessage.mdentrypositionno"] = canonical::number(message.fields.md_entry_position_no.get().value());
        values[entry + ".payload.massdeleteordersmbomessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.massdeleteordersmbomessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
    }

    void on_message(const protocol::trade_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.trademessage";
        values[entry + ".payload.trademessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.trademessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.trademessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.trademessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.trademessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.trademessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.trademessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.trademessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.trademessage.tradingsessionid"] = canonical::number(message.fields.trading_session_id.get().value());
        values[entry + ".payload.trademessage.tradecondition.openingprice"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_opening_price()));
        values[entry + ".payload.trademessage.tradecondition.crossed"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_crossed()));
        values[entry + ".payload.trademessage.tradecondition.lasttradeatthesameprice"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_last_trade_at_the_same_price()));
        values[entry + ".payload.trademessage.tradecondition.outofsequence"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_out_of_sequence()));
        values[entry + ".payload.trademessage.tradecondition.tradeonbehalf"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_trade_on_behalf()));
        values[entry + ".payload.trademessage.tradecondition.regulartrade"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_regular_trade()));
        values[entry + ".payload.trademessage.tradecondition.blocktrade"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_block_trade()));
        values[entry + ".payload.trademessage.mdfutureprice"] = canonical::scaled(message.fields.md_future_price.get().value(), -4);
        values[entry + ".payload.trademessage.mdentrysize"] = canonical::number(message.fields.md_entry_size.get().value());
        values[entry + ".payload.trademessage.tradeid"] = canonical::number(message.fields.trade_id.get().value());
        values[entry + ".payload.trademessage.mdentrybuyer"] = (message.fields.md_entry_buyer.get().has_value() ? canonical::number(message.fields.md_entry_buyer.get().value()) : canonical::absent());
        values[entry + ".payload.trademessage.mdentryseller"] = (message.fields.md_entry_seller.get().has_value() ? canonical::number(message.fields.md_entry_seller.get().value()) : canonical::absent());
        values[entry + ".payload.trademessage.tradedate"] = canonical::number(message.fields.trade_date.get().value());
        values[entry + ".payload.trademessage.trdsubtype"] = (message.fields.trd_sub_type.get().has_value() ? canonical::number(message.fields.trd_sub_type.get().value()) : canonical::absent());
        values[entry + ".payload.trademessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.trademessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
    }

    void on_message(const protocol::forward_trade_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.forwardtrademessage";
        values[entry + ".payload.forwardtrademessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.forwardtrademessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.forwardtrademessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.forwardtrademessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.forwardtrademessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.forwardtrademessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.forwardtrademessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.forwardtrademessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.forwardtrademessage.tradingsessionid"] = canonical::number(message.fields.trading_session_id.get().value());
        values[entry + ".payload.forwardtrademessage.tradecondition.openingprice"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_opening_price()));
        values[entry + ".payload.forwardtrademessage.tradecondition.crossed"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_crossed()));
        values[entry + ".payload.forwardtrademessage.tradecondition.lasttradeatthesameprice"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_last_trade_at_the_same_price()));
        values[entry + ".payload.forwardtrademessage.tradecondition.outofsequence"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_out_of_sequence()));
        values[entry + ".payload.forwardtrademessage.tradecondition.tradeonbehalf"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_trade_on_behalf()));
        values[entry + ".payload.forwardtrademessage.tradecondition.regulartrade"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_regular_trade()));
        values[entry + ".payload.forwardtrademessage.tradecondition.blocktrade"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_condition.has_block_trade()));
        values[entry + ".payload.forwardtrademessage.mdfutureprice"] = canonical::scaled(message.fields.md_future_price.get().value(), -4);
        values[entry + ".payload.forwardtrademessage.mdentrysize"] = canonical::number(message.fields.md_entry_size.get().value());
        values[entry + ".payload.forwardtrademessage.tradeid"] = canonical::number(message.fields.trade_id.get().value());
        values[entry + ".payload.forwardtrademessage.mdentrybuyer"] = (message.fields.md_entry_buyer.get().has_value() ? canonical::number(message.fields.md_entry_buyer.get().value()) : canonical::absent());
        values[entry + ".payload.forwardtrademessage.mdentryseller"] = (message.fields.md_entry_seller.get().has_value() ? canonical::number(message.fields.md_entry_seller.get().value()) : canonical::absent());
        values[entry + ".payload.forwardtrademessage.tradedate"] = canonical::number(message.fields.trade_date.get().value());
        values[entry + ".payload.forwardtrademessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.forwardtrademessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
        values[entry + ".payload.forwardtrademessage.sellerdays"] = (message.fields.seller_days.get().has_value() ? canonical::number(message.fields.seller_days.get().value()) : canonical::absent());
        values[entry + ".payload.forwardtrademessage.mdentryinterestrate"] = (message.fields.md_entry_interest_rate.get().has_value() ? canonical::scaled(message.fields.md_entry_interest_rate.get().value(), -4) : canonical::absent());
        values[entry + ".payload.forwardtrademessage.trdsubtype"] = (message.fields.trd_sub_type.get().has_value() ? canonical::number(message.fields.trd_sub_type.get().value()) : canonical::absent());
    }

    void on_message(const protocol::execution_summary_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.executionsummarymessage";
        values[entry + ".payload.executionsummarymessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.executionsummarymessage.aggressorside"] = canonical::number(message.fields.aggressor_side.get().value());
        values[entry + ".payload.executionsummarymessage.lastpx"] = canonical::scaled(message.fields.last_px.get().value(), -4);
        values[entry + ".payload.executionsummarymessage.fillqty"] = canonical::number(message.fields.fill_qty.get().value());
        values[entry + ".payload.executionsummarymessage.tradedhiddenqty"] = (message.fields.traded_hidden_qty.get().has_value() ? canonical::number(message.fields.traded_hidden_qty.get().value()) : canonical::absent());
        values[entry + ".payload.executionsummarymessage.cxlqty"] = (message.fields.cxl_qty.get().has_value() ? canonical::number(message.fields.cxl_qty.get().value()) : canonical::absent());
        values[entry + ".payload.executionsummarymessage.aggressortime"] = (message.fields.aggressor_time.get().has_value() ? canonical::number(message.fields.aggressor_time.get().value()) : canonical::absent());
        values[entry + ".payload.executionsummarymessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
        values[entry + ".payload.executionsummarymessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
    }

    void on_message(const protocol::execution_statistics_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.executionstatisticsmessage";
        values[entry + ".payload.executionstatisticsmessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.executionstatisticsmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.executionstatisticsmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.executionstatisticsmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.executionstatisticsmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.executionstatisticsmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.executionstatisticsmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.executionstatisticsmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.executionstatisticsmessage.tradingsessionid"] = canonical::number(message.fields.trading_session_id.get().value());
        values[entry + ".payload.executionstatisticsmessage.tradedate"] = canonical::number(message.fields.trade_date.get().value());
        values[entry + ".payload.executionstatisticsmessage.tradevolume"] = canonical::number(message.fields.trade_volume.get().value());
        values[entry + ".payload.executionstatisticsmessage.vwappx"] = (message.fields.vwap_px.get().has_value() ? canonical::scaled(message.fields.vwap_px.get().value(), -4) : canonical::absent());
        values[entry + ".payload.executionstatisticsmessage.netchgprevday"] = (message.fields.net_chg_prev_day.get().has_value() ? canonical::scaled(message.fields.net_chg_prev_day.get().value(), -8) : canonical::absent());
        values[entry + ".payload.executionstatisticsmessage.numberoftrades"] = canonical::number(message.fields.number_of_trades.get().value());
        values[entry + ".payload.executionstatisticsmessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.executionstatisticsmessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
    }

    void on_message(const protocol::trade_bust_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.tradebustmessage";
        values[entry + ".payload.tradebustmessage.securityid"] = canonical::number(message.fields.security_id.get().value());
        values[entry + ".payload.tradebustmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_trade_msg()));
        values[entry + ".payload.tradebustmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_volume_msg()));
        values[entry + ".payload.tradebustmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_quote_msg()));
        values[entry + ".payload.tradebustmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_stats_msg()));
        values[entry + ".payload.tradebustmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_last_implied_msg()));
        values[entry + ".payload.tradebustmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_recovery_msg()));
        values[entry + ".payload.tradebustmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.fields.match_event_indicator.has_end_of_event()));
        values[entry + ".payload.tradebustmessage.tradingsessionid"] = canonical::number(message.fields.trading_session_id.get().value());
        values[entry + ".payload.tradebustmessage.mdfutureprice"] = canonical::scaled(message.fields.md_future_price.get().value(), -4);
        values[entry + ".payload.tradebustmessage.mdentrysize"] = canonical::number(message.fields.md_entry_size.get().value());
        values[entry + ".payload.tradebustmessage.tradeid"] = canonical::number(message.fields.trade_id.get().value());
        values[entry + ".payload.tradebustmessage.tradedate"] = canonical::number(message.fields.trade_date.get().value());
        values[entry + ".payload.tradebustmessage.mdentrytimestamp"] = (message.fields.md_entry_timestamp.get().has_value() ? canonical::number(message.fields.md_entry_timestamp.get().value()) : canonical::absent());
        values[entry + ".payload.tradebustmessage.rptseq"] = (message.fields.rpt_seq.get().has_value() ? canonical::number(message.fields.rpt_seq.get().value()) : canonical::absent());
    }

    void on_message(const protocol::snapshot_full_refresh_orders_mbo_message& message, std::uint64_t, const protocol::packet_header&) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(message.header.message_length.get().value());
        values[entry + ".framingheader.encodingtype"] = canonical::number(message.header.encoding_type.get().value());
        values[entry + ".payload"] = "packet.message.payload.snapshotfullrefreshordersmbomessage";
        values[entry + ".payload.snapshotfullrefreshordersmbomessage.securityid"] = canonical::number(message.fields.security_id.get().value());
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
    std::printf("== B3.B3Derivatives.BinaryUmdf.Sbe.v1.8 (advanced values)\n");
    int failures = 0;
    failures += check("SecurityDefinitionMessage", "B3/B3Derivatives.BinaryUmdf.Sbe.v1.8/SecurityDefinitionMessage.pcap", "b3/b3derivatives/binaryumdf/sbe/v1.8/SecurityDefinitionMessage.values");
    failures += check("SequenceMessage", "B3/B3Derivatives.BinaryUmdf.Sbe.v1.8/SequenceMessage.pcap", "b3/b3derivatives/binaryumdf/sbe/v1.8/SequenceMessage.values");
    return failures == 0 ? 0 : 1;
}
