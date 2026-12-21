// B3.B3Derivatives.BinaryUmdf.Sbe.v1.8 canonical values, through the Classes Packet: every value Classes decodes from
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
#include "cpp/binary/classes/b3/b3derivatives/binaryumdf/sbe/v1.8/definitions.hpp"

namespace protocol = ::b3::b3derivatives::binaryumdf::sbe::v1_8;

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

    values["packet.packetheader.channelid"] = canonical::number(packet.packet_header().channel_id());
    values["packet.packetheader.sequenceversion"] = canonical::number(packet.packet_header().sequence_version());
    values["packet.packetheader.sequencenumber"] = canonical::number(packet.packet_header().sequence_number());
    values["packet.packetheader.sendingtime"] = canonical::number(packet.packet_header().sending_time());

    std::size_t index = 0;

    for (const auto& each : packet.frames()) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(each.framing_header().message_length());
        values[entry + ".framingheader.encodingtype"] = canonical::number(each.framing_header().encoding_type());
        values[entry + ".messageheader.blocklength"] = canonical::number(each.message_header().block_length());
        values[entry + ".messageheader.templateid"] = canonical::number(each.message_header().template_id());
        values[entry + ".messageheader.schemaid"] = canonical::number(each.message_header().schema_id());
        values[entry + ".messageheader.version"] = canonical::number(each.message_header().version());

        if (const auto* message = dynamic_cast<const protocol::SequenceMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.sequencemessage";
            values[entry + ".payload.sequencemessage.nextseqno"] = canonical::number((*message).next_seq_no());
        } else if (const auto* message = dynamic_cast<const protocol::EmptyBookMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.emptybookmessage";
            values[entry + ".payload.emptybookmessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.emptybookmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.emptybookmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.emptybookmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.emptybookmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.emptybookmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.emptybookmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.emptybookmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.emptybookmessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::ChannelResetMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.channelresetmessage";
            values[entry + ".payload.channelresetmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.channelresetmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.channelresetmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.channelresetmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.channelresetmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.channelresetmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.channelresetmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.channelresetmessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::SecurityStatusMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.securitystatusmessage";
            values[entry + ".payload.securitystatusmessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.securitystatusmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.securitystatusmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.securitystatusmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.securitystatusmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.securitystatusmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.securitystatusmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.securitystatusmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.securitystatusmessage.tradingsessionid"] = canonical::number((*message).trading_session_id());
            values[entry + ".payload.securitystatusmessage.securitytradingstatus"] = canonical::number((*message).security_trading_status());
            values[entry + ".payload.securitystatusmessage.securitytradingevent"] = ((*message).security_trading_event().has_value() ? canonical::number((*(*message).security_trading_event())) : canonical::absent());
            values[entry + ".payload.securitystatusmessage.tradedate"] = canonical::number((*message).trade_date());
            values[entry + ".payload.securitystatusmessage.tradsesopentime"] = ((*message).trad_ses_open_time().has_value() ? canonical::number((*(*message).trad_ses_open_time())) : canonical::absent());
            values[entry + ".payload.securitystatusmessage.transacttime"] = ((*message).transact_time().has_value() ? canonical::number((*(*message).transact_time())) : canonical::absent());
            values[entry + ".payload.securitystatusmessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::SecurityGroupPhaseMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.securitygroupphasemessage";
            values[entry + ".payload.securitygroupphasemessage.securitygroup"] = canonical::text(std::string((*message).security_group()), '\0', false);
            values[entry + ".payload.securitygroupphasemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.securitygroupphasemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.securitygroupphasemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.securitygroupphasemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.securitygroupphasemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.securitygroupphasemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.securitygroupphasemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.securitygroupphasemessage.tradingsessionid"] = canonical::number((*message).trading_session_id());
            values[entry + ".payload.securitygroupphasemessage.tradingsessionsubid"] = canonical::number((*message).trading_session_sub_id());
            values[entry + ".payload.securitygroupphasemessage.securitytradingevent"] = ((*message).security_trading_event().has_value() ? canonical::number((*(*message).security_trading_event())) : canonical::absent());
            values[entry + ".payload.securitygroupphasemessage.tradedate"] = canonical::number((*message).trade_date());
            values[entry + ".payload.securitygroupphasemessage.tradsesopentime"] = ((*message).trad_ses_open_time().has_value() ? canonical::number((*(*message).trad_ses_open_time())) : canonical::absent());
            values[entry + ".payload.securitygroupphasemessage.transacttime"] = ((*message).transact_time().has_value() ? canonical::number((*(*message).transact_time())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::DeprecatedSecurityDefinitionMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.deprecatedsecuritydefinitionmessage";
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityexchange"] = canonical::text(std::string((*message).security_exchange()), '\0', false);
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityidsource"] = canonical::text(canonical::character((*message).security_id_source()));
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitygroup"] = canonical::text(std::string((*message).security_group()), '\0', false);
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.symbol"] = canonical::text(std::string((*message).symbol()), '\0', false);
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityupdateaction"] = canonical::text(canonical::character((*message).security_update_action()));
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitytype"] = canonical::number((*message).security_type());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitysubtype"] = canonical::number((*message).security_sub_type());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.totnorelatedsym"] = canonical::number((*message).tot_no_related_sym());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.minpriceincrementlegacy"] = ((*message).min_price_increment_legacy().has_value() ? canonical::scaled((*(*message).min_price_increment_legacy()).mantissa(), (*(*message).min_price_increment_legacy()).exponent()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.strikeprice"] = ((*message).strike_price().has_value() ? canonical::scaled((*(*message).strike_price()).mantissa(), (*(*message).strike_price()).exponent()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractmultiplier"] = ((*message).contract_multiplier().has_value() ? canonical::scaled((*(*message).contract_multiplier()).mantissa(), (*(*message).contract_multiplier()).exponent()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.pricedivisor"] = ((*message).price_divisor().has_value() ? canonical::scaled((*(*message).price_divisor()).mantissa(), (*(*message).price_divisor()).exponent()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityvaliditytimestamp"] = ((*message).security_validity_timestamp().has_value() ? canonical::number((*(*message).security_validity_timestamp())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.nosharesissued"] = ((*message).no_shares_issued().has_value() ? canonical::number((*(*message).no_shares_issued())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.clearinghouseid"] = ((*message).clearing_house_id().has_value() ? canonical::number((*(*message).clearing_house_id())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.minorderqty"] = ((*message).min_order_qty().has_value() ? canonical::number((*(*message).min_order_qty())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.maxorderqty"] = ((*message).max_order_qty().has_value() ? canonical::number((*(*message).max_order_qty())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.minlotsize"] = ((*message).min_lot_size().has_value() ? canonical::number((*(*message).min_lot_size())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.mintradevol"] = ((*message).min_trade_vol().has_value() ? canonical::number((*(*message).min_trade_vol())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.corporateactioneventid"] = ((*message).corporate_action_event_id().has_value() ? canonical::number((*(*message).corporate_action_event_id())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.issuedate"] = canonical::number((*message).issue_date());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitydate"] = ((*message).maturity_date().has_value() ? canonical::number((*(*message).maturity_date())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.countryofissue"] = canonical::opened(std::string((*message).country_of_issue()), '\0', true, canonical::text(std::string((*message).country_of_issue()), '\0', false));
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.startdate"] = ((*message).start_date().has_value() ? canonical::number((*(*message).start_date())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.enddate"] = ((*message).end_date().has_value() ? canonical::number((*(*message).end_date())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.settltype"] = ((*message).settl_type().has_value() ? canonical::number((*(*message).settl_type())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.settldate"] = ((*message).settl_date().has_value() ? canonical::number((*(*message).settl_date())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.dateddate"] = ((*message).dated_date().has_value() ? canonical::number((*(*message).dated_date())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.isinnumber"] = canonical::opened(std::string((*message).isin_number()), '\0', true, canonical::text(std::string((*message).isin_number()), '\0', false));
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.asset"] = canonical::text(std::string((*message).asset()), '\0', false);
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.cficode"] = canonical::text(std::string((*message).cfi_code()), '\0', false);
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitymonthyear.year"] = ((*message).maturity_month_year().year().has_value() ? canonical::number((*(*message).maturity_month_year().year())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitymonthyear.month"] = ((*message).maturity_month_year().month().has_value() ? canonical::number((*(*message).maturity_month_year().month())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitymonthyear.day"] = ((*message).maturity_month_year().day().has_value() ? canonical::number((*(*message).maturity_month_year().day())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitymonthyear.week"] = ((*message).maturity_month_year().week().has_value() ? canonical::number((*(*message).maturity_month_year().week())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractsettlmonth.year"] = ((*message).contract_settl_month().year().has_value() ? canonical::number((*(*message).contract_settl_month().year())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractsettlmonth.month"] = ((*message).contract_settl_month().month().has_value() ? canonical::number((*(*message).contract_settl_month().month())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractsettlmonth.day"] = ((*message).contract_settl_month().day().has_value() ? canonical::number((*(*message).contract_settl_month().day())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractsettlmonth.week"] = ((*message).contract_settl_month().week().has_value() ? canonical::number((*(*message).contract_settl_month().week())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.currency"] = canonical::text(std::string((*message).currency()), '\0', false);
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.strikecurrency"] = canonical::opened(std::string((*message).strike_currency()), '\0', true, canonical::text(std::string((*message).strike_currency()), '\0', false));
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.settlcurrency"] = canonical::opened(std::string((*message).settl_currency()), '\0', true, canonical::text(std::string((*message).settl_currency()), '\0', false));
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitystrategytype"] = canonical::opened(std::string((*message).security_strategy_type()), '\0', true, canonical::text(std::string((*message).security_strategy_type()), '\0', false));
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.lottype"] = ((*message).lot_type().has_value() ? canonical::number((*(*message).lot_type())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.ticksizedenominator"] = ((*message).tick_size_denominator().has_value() ? canonical::number((*(*message).tick_size_denominator())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.product"] = canonical::number((*message).product());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.exercisestyle"] = ((*message).exercise_style().has_value() ? canonical::number((*(*message).exercise_style())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.putorcall"] = ((*message).put_or_call().has_value() ? canonical::number((*(*message).put_or_call())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.pricetypeoptional"] = ((*message).price_type_optional().has_value() ? canonical::number((*(*message).price_type_optional())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.marketsegmentid"] = ((*message).market_segment_id().has_value() ? canonical::number((*(*message).market_segment_id())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.governanceindicator"] = ((*message).governance_indicator().has_value() ? canonical::number((*(*message).governance_indicator())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitymatchtype"] = ((*message).security_match_type().has_value() ? canonical::number((*(*message).security_match_type())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.lastfragment"] = ((*message).last_fragment().has_value() ? canonical::number((*(*message).last_fragment())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.multilegmodel"] = ((*message).multi_leg_model().has_value() ? canonical::number((*(*message).multi_leg_model())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.multilegpricemethod"] = ((*message).multi_leg_price_method().has_value() ? canonical::number((*(*message).multi_leg_price_method())) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.mincrossqty"] = ((*message).min_cross_qty().has_value() ? canonical::number((*(*message).min_cross_qty())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::SecurityDefinitionMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.securitydefinitionmessage";
            values[entry + ".payload.securitydefinitionmessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.securitydefinitionmessage.securityexchange"] = canonical::text(std::string((*message).security_exchange()), '\0', false);
            values[entry + ".payload.securitydefinitionmessage.securityidsource"] = canonical::text(canonical::character((*message).security_id_source()));
            values[entry + ".payload.securitydefinitionmessage.securitygroup"] = canonical::text(std::string((*message).security_group()), '\0', false);
            values[entry + ".payload.securitydefinitionmessage.symbol"] = canonical::text(std::string((*message).symbol()), '\0', false);
            values[entry + ".payload.securitydefinitionmessage.securityupdateaction"] = canonical::text(canonical::character((*message).security_update_action()));
            values[entry + ".payload.securitydefinitionmessage.securitytype"] = canonical::number((*message).security_type());
            values[entry + ".payload.securitydefinitionmessage.securitysubtype"] = canonical::number((*message).security_sub_type());
            values[entry + ".payload.securitydefinitionmessage.totnorelatedsym"] = canonical::number((*message).tot_no_related_sym());
            values[entry + ".payload.securitydefinitionmessage.minpriceincrementoptional"] = ((*message).min_price_increment_optional().has_value() ? canonical::scaled((*(*message).min_price_increment_optional()).mantissa(), (*(*message).min_price_increment_optional()).exponent()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.strikeprice"] = ((*message).strike_price().has_value() ? canonical::scaled((*(*message).strike_price()).mantissa(), (*(*message).strike_price()).exponent()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.contractmultiplier"] = ((*message).contract_multiplier().has_value() ? canonical::scaled((*(*message).contract_multiplier()).mantissa(), (*(*message).contract_multiplier()).exponent()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.pricedivisor"] = ((*message).price_divisor().has_value() ? canonical::scaled((*(*message).price_divisor()).mantissa(), (*(*message).price_divisor()).exponent()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.securityvaliditytimestamp"] = ((*message).security_validity_timestamp().has_value() ? canonical::number((*(*message).security_validity_timestamp())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.nosharesissued"] = ((*message).no_shares_issued().has_value() ? canonical::number((*(*message).no_shares_issued())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.clearinghouseid"] = ((*message).clearing_house_id().has_value() ? canonical::number((*(*message).clearing_house_id())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.minorderqty"] = ((*message).min_order_qty().has_value() ? canonical::number((*(*message).min_order_qty())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.maxorderqty"] = ((*message).max_order_qty().has_value() ? canonical::number((*(*message).max_order_qty())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.minlotsize"] = ((*message).min_lot_size().has_value() ? canonical::number((*(*message).min_lot_size())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.mintradevol"] = ((*message).min_trade_vol().has_value() ? canonical::number((*(*message).min_trade_vol())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.corporateactioneventid"] = ((*message).corporate_action_event_id().has_value() ? canonical::number((*(*message).corporate_action_event_id())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.issuedate"] = canonical::number((*message).issue_date());
            values[entry + ".payload.securitydefinitionmessage.maturitydate"] = ((*message).maturity_date().has_value() ? canonical::number((*(*message).maturity_date())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.countryofissue"] = canonical::opened(std::string((*message).country_of_issue()), '\0', true, canonical::text(std::string((*message).country_of_issue()), '\0', false));
            values[entry + ".payload.securitydefinitionmessage.startdate"] = ((*message).start_date().has_value() ? canonical::number((*(*message).start_date())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.enddate"] = ((*message).end_date().has_value() ? canonical::number((*(*message).end_date())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.settltype"] = ((*message).settl_type().has_value() ? canonical::number((*(*message).settl_type())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.settldate"] = ((*message).settl_date().has_value() ? canonical::number((*(*message).settl_date())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.dateddate"] = ((*message).dated_date().has_value() ? canonical::number((*(*message).dated_date())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.isinnumber"] = canonical::opened(std::string((*message).isin_number()), '\0', true, canonical::text(std::string((*message).isin_number()), '\0', false));
            values[entry + ".payload.securitydefinitionmessage.asset"] = canonical::text(std::string((*message).asset()), '\0', false);
            values[entry + ".payload.securitydefinitionmessage.cficode"] = canonical::text(std::string((*message).cfi_code()), '\0', false);
            values[entry + ".payload.securitydefinitionmessage.maturitymonthyear.year"] = ((*message).maturity_month_year().year().has_value() ? canonical::number((*(*message).maturity_month_year().year())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.maturitymonthyear.month"] = ((*message).maturity_month_year().month().has_value() ? canonical::number((*(*message).maturity_month_year().month())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.maturitymonthyear.day"] = ((*message).maturity_month_year().day().has_value() ? canonical::number((*(*message).maturity_month_year().day())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.maturitymonthyear.week"] = ((*message).maturity_month_year().week().has_value() ? canonical::number((*(*message).maturity_month_year().week())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.contractsettlmonth.year"] = ((*message).contract_settl_month().year().has_value() ? canonical::number((*(*message).contract_settl_month().year())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.contractsettlmonth.month"] = ((*message).contract_settl_month().month().has_value() ? canonical::number((*(*message).contract_settl_month().month())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.contractsettlmonth.day"] = ((*message).contract_settl_month().day().has_value() ? canonical::number((*(*message).contract_settl_month().day())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.contractsettlmonth.week"] = ((*message).contract_settl_month().week().has_value() ? canonical::number((*(*message).contract_settl_month().week())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.currency"] = canonical::text(std::string((*message).currency()), '\0', false);
            values[entry + ".payload.securitydefinitionmessage.strikecurrency"] = canonical::opened(std::string((*message).strike_currency()), '\0', true, canonical::text(std::string((*message).strike_currency()), '\0', false));
            values[entry + ".payload.securitydefinitionmessage.settlcurrency"] = canonical::opened(std::string((*message).settl_currency()), '\0', true, canonical::text(std::string((*message).settl_currency()), '\0', false));
            values[entry + ".payload.securitydefinitionmessage.securitystrategytype"] = canonical::opened(std::string((*message).security_strategy_type()), '\0', true, canonical::text(std::string((*message).security_strategy_type()), '\0', false));
            values[entry + ".payload.securitydefinitionmessage.lottype"] = ((*message).lot_type().has_value() ? canonical::number((*(*message).lot_type())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.ticksizedenominator"] = ((*message).tick_size_denominator().has_value() ? canonical::number((*(*message).tick_size_denominator())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.product"] = canonical::number((*message).product());
            values[entry + ".payload.securitydefinitionmessage.exercisestyle"] = ((*message).exercise_style().has_value() ? canonical::number((*(*message).exercise_style())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.putorcall"] = ((*message).put_or_call().has_value() ? canonical::number((*(*message).put_or_call())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.pricetypeoptional"] = ((*message).price_type_optional().has_value() ? canonical::number((*(*message).price_type_optional())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.marketsegmentid"] = ((*message).market_segment_id().has_value() ? canonical::number((*(*message).market_segment_id())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.governanceindicator"] = ((*message).governance_indicator().has_value() ? canonical::number((*(*message).governance_indicator())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.securitymatchtype"] = ((*message).security_match_type().has_value() ? canonical::number((*(*message).security_match_type())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.lastfragment"] = ((*message).last_fragment().has_value() ? canonical::number((*(*message).last_fragment())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.multilegmodel"] = ((*message).multi_leg_model().has_value() ? canonical::number((*(*message).multi_leg_model())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.multilegpricemethod"] = ((*message).multi_leg_price_method().has_value() ? canonical::number((*(*message).multi_leg_price_method())) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.mincrossqty"] = ((*message).min_cross_qty().has_value() ? canonical::number((*(*message).min_cross_qty())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::NewsMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.newsmessage";
            values[entry + ".payload.newsmessage.securityidoptional"] = ((*message).security_id_optional().has_value() ? canonical::number((*(*message).security_id_optional())) : canonical::absent());
            values[entry + ".payload.newsmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.newsmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.newsmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.newsmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.newsmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.newsmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.newsmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.newsmessage.newssource"] = canonical::number((*message).news_source());
            values[entry + ".payload.newsmessage.languagecode"] = canonical::opened(std::string((*message).language_code()), '\0', true, canonical::text(std::string((*message).language_code()), '\0', false));
            values[entry + ".payload.newsmessage.partcount"] = canonical::number((*message).part_count());
            values[entry + ".payload.newsmessage.partnumber"] = canonical::number((*message).part_number());
            values[entry + ".payload.newsmessage.newsid"] = ((*message).news_id().has_value() ? canonical::number((*(*message).news_id())) : canonical::absent());
            values[entry + ".payload.newsmessage.origtime"] = ((*message).orig_time().has_value() ? canonical::number((*(*message).orig_time())) : canonical::absent());
            values[entry + ".payload.newsmessage.totaltextlength"] = canonical::number((*message).total_text_length());
        } else if (const auto* message = dynamic_cast<const protocol::OpeningPriceMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.openingpricemessage";
            values[entry + ".payload.openingpricemessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.openingpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.openingpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.openingpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.openingpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.openingpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.openingpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.openingpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.openingpricemessage.mdupdateaction"] = canonical::number((*message).md_update_action());
            values[entry + ".payload.openingpricemessage.openclosesettlflag"] = canonical::number((*message).open_close_settl_flag());
            values[entry + ".payload.openingpricemessage.mdfutureprice"] = canonical::scaled((*message).md_future_price().mantissa(), (*message).md_future_price().exponent());
            values[entry + ".payload.openingpricemessage.netchgprevday"] = ((*message).net_chg_prev_day().has_value() ? canonical::scaled((*(*message).net_chg_prev_day()).mantissa(), (*(*message).net_chg_prev_day()).exponent()) : canonical::absent());
            values[entry + ".payload.openingpricemessage.tradedate"] = canonical::number((*message).trade_date());
            values[entry + ".payload.openingpricemessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
            values[entry + ".payload.openingpricemessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::TheoreticalOpeningPriceMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.theoreticalopeningpricemessage";
            values[entry + ".payload.theoreticalopeningpricemessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.theoreticalopeningpricemessage.mdupdateaction"] = canonical::number((*message).md_update_action());
            values[entry + ".payload.theoreticalopeningpricemessage.tradedate"] = canonical::number((*message).trade_date());
            values[entry + ".payload.theoreticalopeningpricemessage.mdcorporateoffsetpriceoptional"] = ((*message).md_corporate_offset_price_optional().has_value() ? canonical::scaled((*(*message).md_corporate_offset_price_optional()).mantissa(), (*(*message).md_corporate_offset_price_optional()).exponent()) : canonical::absent());
            values[entry + ".payload.theoreticalopeningpricemessage.mdentrysizeoptional"] = ((*message).md_entry_size_optional().has_value() ? canonical::number((*(*message).md_entry_size_optional())) : canonical::absent());
            values[entry + ".payload.theoreticalopeningpricemessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
            values[entry + ".payload.theoreticalopeningpricemessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::ClosingPriceMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.closingpricemessage";
            values[entry + ".payload.closingpricemessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.closingpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.closingpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.closingpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.closingpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.closingpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.closingpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.closingpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.closingpricemessage.openclosesettlflag"] = canonical::number((*message).open_close_settl_flag());
            values[entry + ".payload.closingpricemessage.mdcorporateprice"] = canonical::scaled((*message).md_corporate_price().mantissa(), (*message).md_corporate_price().exponent());
            values[entry + ".payload.closingpricemessage.lasttradedate"] = ((*message).last_trade_date().has_value() ? canonical::number((*(*message).last_trade_date())) : canonical::absent());
            values[entry + ".payload.closingpricemessage.tradedate"] = canonical::number((*message).trade_date());
            values[entry + ".payload.closingpricemessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
            values[entry + ".payload.closingpricemessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::AuctionImbalanceMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.auctionimbalancemessage";
            values[entry + ".payload.auctionimbalancemessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.auctionimbalancemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.auctionimbalancemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.auctionimbalancemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.auctionimbalancemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.auctionimbalancemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.auctionimbalancemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.auctionimbalancemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.auctionimbalancemessage.mdupdateaction"] = canonical::number((*message).md_update_action());
            values[entry + ".payload.auctionimbalancemessage.imbalancecondition.imbalancemorebuyers"] = canonical::number(static_cast<std::uint64_t>((*message).imbalance_condition().imbalance_more_buyers()));
            values[entry + ".payload.auctionimbalancemessage.imbalancecondition.imbalancemoresellers"] = canonical::number(static_cast<std::uint64_t>((*message).imbalance_condition().imbalance_more_sellers()));
            values[entry + ".payload.auctionimbalancemessage.mdentrysizeoptional"] = ((*message).md_entry_size_optional().has_value() ? canonical::number((*(*message).md_entry_size_optional())) : canonical::absent());
            values[entry + ".payload.auctionimbalancemessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
            values[entry + ".payload.auctionimbalancemessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::DeprecatedPriceBandMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.deprecatedpricebandmessage";
            values[entry + ".payload.deprecatedpricebandmessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.deprecatedpricebandmessage.pricebandtype"] = ((*message).price_band_type().has_value() ? canonical::number((*(*message).price_band_type())) : canonical::absent());
            values[entry + ".payload.deprecatedpricebandmessage.pricelimittype"] = ((*message).price_limit_type().has_value() ? canonical::number((*(*message).price_limit_type())) : canonical::absent());
            values[entry + ".payload.deprecatedpricebandmessage.pricebandmidpointpricetype"] = ((*message).price_band_midpoint_price_type().has_value() ? canonical::number((*(*message).price_band_midpoint_price_type())) : canonical::absent());
            values[entry + ".payload.deprecatedpricebandmessage.lowlimitprice"] = ((*message).low_limit_price().has_value() ? canonical::scaled((*(*message).low_limit_price()).mantissa(), (*(*message).low_limit_price()).exponent()) : canonical::absent());
            values[entry + ".payload.deprecatedpricebandmessage.highlimitprice"] = ((*message).high_limit_price().has_value() ? canonical::scaled((*(*message).high_limit_price()).mantissa(), (*(*message).high_limit_price()).exponent()) : canonical::absent());
            values[entry + ".payload.deprecatedpricebandmessage.tradingreferencepricelegacy"] = ((*message).trading_reference_price_legacy().has_value() ? canonical::scaled((*(*message).trading_reference_price_legacy()).mantissa(), (*(*message).trading_reference_price_legacy()).exponent()) : canonical::absent());
            values[entry + ".payload.deprecatedpricebandmessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
            values[entry + ".payload.deprecatedpricebandmessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::QuantityBandMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.quantitybandmessage";
            values[entry + ".payload.quantitybandmessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.quantitybandmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.quantitybandmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.quantitybandmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.quantitybandmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.quantitybandmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.quantitybandmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.quantitybandmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.quantitybandmessage.avgdailytradedqty"] = ((*message).avg_daily_traded_qty().has_value() ? canonical::number((*(*message).avg_daily_traded_qty())) : canonical::absent());
            values[entry + ".payload.quantitybandmessage.maxtradevol"] = ((*message).max_trade_vol().has_value() ? canonical::number((*(*message).max_trade_vol())) : canonical::absent());
            values[entry + ".payload.quantitybandmessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
            values[entry + ".payload.quantitybandmessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::PriceBandMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.pricebandmessage";
            values[entry + ".payload.pricebandmessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.pricebandmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.pricebandmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.pricebandmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.pricebandmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.pricebandmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.pricebandmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.pricebandmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.pricebandmessage.pricebandtype"] = ((*message).price_band_type().has_value() ? canonical::number((*(*message).price_band_type())) : canonical::absent());
            values[entry + ".payload.pricebandmessage.pricelimittype"] = ((*message).price_limit_type().has_value() ? canonical::number((*(*message).price_limit_type())) : canonical::absent());
            values[entry + ".payload.pricebandmessage.pricebandmidpointpricetype"] = ((*message).price_band_midpoint_price_type().has_value() ? canonical::number((*(*message).price_band_midpoint_price_type())) : canonical::absent());
            values[entry + ".payload.pricebandmessage.lowlimitprice"] = ((*message).low_limit_price().has_value() ? canonical::scaled((*(*message).low_limit_price()).mantissa(), (*(*message).low_limit_price()).exponent()) : canonical::absent());
            values[entry + ".payload.pricebandmessage.highlimitprice"] = ((*message).high_limit_price().has_value() ? canonical::scaled((*(*message).high_limit_price()).mantissa(), (*(*message).high_limit_price()).exponent()) : canonical::absent());
            values[entry + ".payload.pricebandmessage.tradingreferencepriceoptional"] = ((*message).trading_reference_price_optional().has_value() ? canonical::scaled((*(*message).trading_reference_price_optional()).mantissa(), (*(*message).trading_reference_price_optional()).exponent()) : canonical::absent());
            values[entry + ".payload.pricebandmessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
            values[entry + ".payload.pricebandmessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::HighPriceMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.highpricemessage";
            values[entry + ".payload.highpricemessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.highpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.highpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.highpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.highpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.highpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.highpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.highpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.highpricemessage.mdupdateaction"] = canonical::number((*message).md_update_action());
            values[entry + ".payload.highpricemessage.tradedate"] = canonical::number((*message).trade_date());
            values[entry + ".payload.highpricemessage.mdfutureprice"] = canonical::scaled((*message).md_future_price().mantissa(), (*message).md_future_price().exponent());
            values[entry + ".payload.highpricemessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
            values[entry + ".payload.highpricemessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::LowPriceMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.lowpricemessage";
            values[entry + ".payload.lowpricemessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.lowpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.lowpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.lowpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.lowpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.lowpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.lowpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.lowpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.lowpricemessage.mdupdateaction"] = canonical::number((*message).md_update_action());
            values[entry + ".payload.lowpricemessage.tradedate"] = canonical::number((*message).trade_date());
            values[entry + ".payload.lowpricemessage.mdfutureprice"] = canonical::scaled((*message).md_future_price().mantissa(), (*message).md_future_price().exponent());
            values[entry + ".payload.lowpricemessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
            values[entry + ".payload.lowpricemessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::LastTradePriceMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.lasttradepricemessage";
            values[entry + ".payload.lasttradepricemessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.lasttradepricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.lasttradepricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.lasttradepricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.lasttradepricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.lasttradepricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.lasttradepricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.lasttradepricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.lasttradepricemessage.tradingsessionid"] = canonical::number((*message).trading_session_id());
            values[entry + ".payload.lasttradepricemessage.tradecondition.openingprice"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().opening_price()));
            values[entry + ".payload.lasttradepricemessage.tradecondition.crossed"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().crossed()));
            values[entry + ".payload.lasttradepricemessage.tradecondition.lasttradeatthesameprice"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().last_trade_at_the_same_price()));
            values[entry + ".payload.lasttradepricemessage.tradecondition.outofsequence"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().out_of_sequence()));
            values[entry + ".payload.lasttradepricemessage.tradecondition.tradeonbehalf"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().trade_on_behalf()));
            values[entry + ".payload.lasttradepricemessage.tradecondition.regulartrade"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().regular_trade()));
            values[entry + ".payload.lasttradepricemessage.tradecondition.blocktrade"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().block_trade()));
            values[entry + ".payload.lasttradepricemessage.mdfutureprice"] = canonical::scaled((*message).md_future_price().mantissa(), (*message).md_future_price().exponent());
            values[entry + ".payload.lasttradepricemessage.mdentrysize"] = canonical::number((*message).md_entry_size());
            values[entry + ".payload.lasttradepricemessage.tradeid"] = canonical::number((*message).trade_id());
            values[entry + ".payload.lasttradepricemessage.mdentrybuyer"] = ((*message).md_entry_buyer().has_value() ? canonical::number((*(*message).md_entry_buyer())) : canonical::absent());
            values[entry + ".payload.lasttradepricemessage.mdentryseller"] = ((*message).md_entry_seller().has_value() ? canonical::number((*(*message).md_entry_seller())) : canonical::absent());
            values[entry + ".payload.lasttradepricemessage.tradedate"] = canonical::number((*message).trade_date());
            values[entry + ".payload.lasttradepricemessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
            values[entry + ".payload.lasttradepricemessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
            values[entry + ".payload.lasttradepricemessage.sellerdays"] = ((*message).seller_days().has_value() ? canonical::number((*(*message).seller_days())) : canonical::absent());
            values[entry + ".payload.lasttradepricemessage.mdentryinterestrate"] = ((*message).md_entry_interest_rate().has_value() ? canonical::scaled((*(*message).md_entry_interest_rate()).mantissa(), (*(*message).md_entry_interest_rate()).exponent()) : canonical::absent());
            values[entry + ".payload.lasttradepricemessage.trdsubtype"] = ((*message).trd_sub_type().has_value() ? canonical::number((*(*message).trd_sub_type())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::SettlementPriceMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.settlementpricemessage";
            values[entry + ".payload.settlementpricemessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.settlementpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.settlementpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.settlementpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.settlementpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.settlementpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.settlementpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.settlementpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.settlementpricemessage.tradedate"] = canonical::number((*message).trade_date());
            values[entry + ".payload.settlementpricemessage.mdfutureprice"] = canonical::scaled((*message).md_future_price().mantissa(), (*message).md_future_price().exponent());
            values[entry + ".payload.settlementpricemessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
            values[entry + ".payload.settlementpricemessage.openclosesettlflag"] = canonical::number((*message).open_close_settl_flag());
            values[entry + ".payload.settlementpricemessage.pricetype"] = canonical::number((*message).price_type());
            values[entry + ".payload.settlementpricemessage.settlpricetype"] = canonical::number((*message).settl_price_type());
            values[entry + ".payload.settlementpricemessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::OpenInterestMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.openinterestmessage";
            values[entry + ".payload.openinterestmessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.openinterestmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.openinterestmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.openinterestmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.openinterestmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.openinterestmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.openinterestmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.openinterestmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.openinterestmessage.tradedate"] = canonical::number((*message).trade_date());
            values[entry + ".payload.openinterestmessage.mdentrysize"] = canonical::number((*message).md_entry_size());
            values[entry + ".payload.openinterestmessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
            values[entry + ".payload.openinterestmessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::SnapshotFullRefreshHeaderMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.snapshotfullrefreshheadermessage";
            values[entry + ".payload.snapshotfullrefreshheadermessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.snapshotfullrefreshheadermessage.lastmsgseqnumprocessed"] = canonical::number((*message).last_msg_seq_num_processed());
            values[entry + ".payload.snapshotfullrefreshheadermessage.totnumreports"] = canonical::number((*message).tot_num_reports());
            values[entry + ".payload.snapshotfullrefreshheadermessage.totnumbids"] = canonical::number((*message).tot_num_bids());
            values[entry + ".payload.snapshotfullrefreshheadermessage.totnumoffers"] = canonical::number((*message).tot_num_offers());
            values[entry + ".payload.snapshotfullrefreshheadermessage.totnumstats"] = canonical::number((*message).tot_num_stats());
            values[entry + ".payload.snapshotfullrefreshheadermessage.lastrptseq"] = ((*message).last_rpt_seq().has_value() ? canonical::number((*(*message).last_rpt_seq())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::OrderMboMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.ordermbomessage";
            values[entry + ".payload.ordermbomessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.ordermbomessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.ordermbomessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.ordermbomessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.ordermbomessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.ordermbomessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.ordermbomessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.ordermbomessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.ordermbomessage.mdupdateaction"] = canonical::number((*message).md_update_action());
            values[entry + ".payload.ordermbomessage.mdentrytype"] = canonical::text(canonical::character((*message).md_entry_type()));
            values[entry + ".payload.ordermbomessage.mdcorporateoffsetpriceoptional"] = ((*message).md_corporate_offset_price_optional().has_value() ? canonical::scaled((*(*message).md_corporate_offset_price_optional()).mantissa(), (*(*message).md_corporate_offset_price_optional()).exponent()) : canonical::absent());
            values[entry + ".payload.ordermbomessage.mdentrysize"] = canonical::number((*message).md_entry_size());
            values[entry + ".payload.ordermbomessage.mdentrypositionno"] = canonical::number((*message).md_entry_position_no());
            values[entry + ".payload.ordermbomessage.enteringfirm"] = ((*message).entering_firm().has_value() ? canonical::number((*(*message).entering_firm())) : canonical::absent());
            values[entry + ".payload.ordermbomessage.mdinserttimestamp"] = ((*message).md_insert_timestamp().has_value() ? canonical::number((*(*message).md_insert_timestamp())) : canonical::absent());
            values[entry + ".payload.ordermbomessage.secondaryorderid"] = canonical::number((*message).secondary_order_id());
            values[entry + ".payload.ordermbomessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
            values[entry + ".payload.ordermbomessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::DeleteOrderMboMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.deleteordermbomessage";
            values[entry + ".payload.deleteordermbomessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.deleteordermbomessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.deleteordermbomessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.deleteordermbomessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.deleteordermbomessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.deleteordermbomessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.deleteordermbomessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.deleteordermbomessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.deleteordermbomessage.mdentrytype"] = canonical::text(canonical::character((*message).md_entry_type()));
            values[entry + ".payload.deleteordermbomessage.mdentrypositionno"] = canonical::number((*message).md_entry_position_no());
            values[entry + ".payload.deleteordermbomessage.mdentrysizeoptional"] = ((*message).md_entry_size_optional().has_value() ? canonical::number((*(*message).md_entry_size_optional())) : canonical::absent());
            values[entry + ".payload.deleteordermbomessage.secondaryorderid"] = canonical::number((*message).secondary_order_id());
            values[entry + ".payload.deleteordermbomessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
            values[entry + ".payload.deleteordermbomessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::MassDeleteOrdersMboMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.massdeleteordersmbomessage";
            values[entry + ".payload.massdeleteordersmbomessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.massdeleteordersmbomessage.mdupdateaction"] = canonical::number((*message).md_update_action());
            values[entry + ".payload.massdeleteordersmbomessage.mdentrytype"] = canonical::text(canonical::character((*message).md_entry_type()));
            values[entry + ".payload.massdeleteordersmbomessage.mdentrypositionno"] = canonical::number((*message).md_entry_position_no());
            values[entry + ".payload.massdeleteordersmbomessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
            values[entry + ".payload.massdeleteordersmbomessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::TradeMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.trademessage";
            values[entry + ".payload.trademessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.trademessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.trademessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.trademessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.trademessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.trademessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.trademessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.trademessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.trademessage.tradingsessionid"] = canonical::number((*message).trading_session_id());
            values[entry + ".payload.trademessage.tradecondition.openingprice"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().opening_price()));
            values[entry + ".payload.trademessage.tradecondition.crossed"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().crossed()));
            values[entry + ".payload.trademessage.tradecondition.lasttradeatthesameprice"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().last_trade_at_the_same_price()));
            values[entry + ".payload.trademessage.tradecondition.outofsequence"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().out_of_sequence()));
            values[entry + ".payload.trademessage.tradecondition.tradeonbehalf"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().trade_on_behalf()));
            values[entry + ".payload.trademessage.tradecondition.regulartrade"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().regular_trade()));
            values[entry + ".payload.trademessage.tradecondition.blocktrade"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().block_trade()));
            values[entry + ".payload.trademessage.mdfutureprice"] = canonical::scaled((*message).md_future_price().mantissa(), (*message).md_future_price().exponent());
            values[entry + ".payload.trademessage.mdentrysize"] = canonical::number((*message).md_entry_size());
            values[entry + ".payload.trademessage.tradeid"] = canonical::number((*message).trade_id());
            values[entry + ".payload.trademessage.mdentrybuyer"] = ((*message).md_entry_buyer().has_value() ? canonical::number((*(*message).md_entry_buyer())) : canonical::absent());
            values[entry + ".payload.trademessage.mdentryseller"] = ((*message).md_entry_seller().has_value() ? canonical::number((*(*message).md_entry_seller())) : canonical::absent());
            values[entry + ".payload.trademessage.tradedate"] = canonical::number((*message).trade_date());
            values[entry + ".payload.trademessage.trdsubtype"] = ((*message).trd_sub_type().has_value() ? canonical::number((*(*message).trd_sub_type())) : canonical::absent());
            values[entry + ".payload.trademessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
            values[entry + ".payload.trademessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::ForwardTradeMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.forwardtrademessage";
            values[entry + ".payload.forwardtrademessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.forwardtrademessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.forwardtrademessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.forwardtrademessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.forwardtrademessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.forwardtrademessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.forwardtrademessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.forwardtrademessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.forwardtrademessage.tradingsessionid"] = canonical::number((*message).trading_session_id());
            values[entry + ".payload.forwardtrademessage.tradecondition.openingprice"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().opening_price()));
            values[entry + ".payload.forwardtrademessage.tradecondition.crossed"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().crossed()));
            values[entry + ".payload.forwardtrademessage.tradecondition.lasttradeatthesameprice"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().last_trade_at_the_same_price()));
            values[entry + ".payload.forwardtrademessage.tradecondition.outofsequence"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().out_of_sequence()));
            values[entry + ".payload.forwardtrademessage.tradecondition.tradeonbehalf"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().trade_on_behalf()));
            values[entry + ".payload.forwardtrademessage.tradecondition.regulartrade"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().regular_trade()));
            values[entry + ".payload.forwardtrademessage.tradecondition.blocktrade"] = canonical::number(static_cast<std::uint64_t>((*message).trade_condition().block_trade()));
            values[entry + ".payload.forwardtrademessage.mdfutureprice"] = canonical::scaled((*message).md_future_price().mantissa(), (*message).md_future_price().exponent());
            values[entry + ".payload.forwardtrademessage.mdentrysize"] = canonical::number((*message).md_entry_size());
            values[entry + ".payload.forwardtrademessage.tradeid"] = canonical::number((*message).trade_id());
            values[entry + ".payload.forwardtrademessage.mdentrybuyer"] = ((*message).md_entry_buyer().has_value() ? canonical::number((*(*message).md_entry_buyer())) : canonical::absent());
            values[entry + ".payload.forwardtrademessage.mdentryseller"] = ((*message).md_entry_seller().has_value() ? canonical::number((*(*message).md_entry_seller())) : canonical::absent());
            values[entry + ".payload.forwardtrademessage.tradedate"] = canonical::number((*message).trade_date());
            values[entry + ".payload.forwardtrademessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
            values[entry + ".payload.forwardtrademessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
            values[entry + ".payload.forwardtrademessage.sellerdays"] = ((*message).seller_days().has_value() ? canonical::number((*(*message).seller_days())) : canonical::absent());
            values[entry + ".payload.forwardtrademessage.mdentryinterestrate"] = ((*message).md_entry_interest_rate().has_value() ? canonical::scaled((*(*message).md_entry_interest_rate()).mantissa(), (*(*message).md_entry_interest_rate()).exponent()) : canonical::absent());
            values[entry + ".payload.forwardtrademessage.trdsubtype"] = ((*message).trd_sub_type().has_value() ? canonical::number((*(*message).trd_sub_type())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::ExecutionSummaryMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.executionsummarymessage";
            values[entry + ".payload.executionsummarymessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.executionsummarymessage.aggressorside"] = canonical::number((*message).aggressor_side());
            values[entry + ".payload.executionsummarymessage.lastpx"] = canonical::scaled((*message).last_px().mantissa(), (*message).last_px().exponent());
            values[entry + ".payload.executionsummarymessage.fillqty"] = canonical::number((*message).fill_qty());
            values[entry + ".payload.executionsummarymessage.tradedhiddenqty"] = ((*message).traded_hidden_qty().has_value() ? canonical::number((*(*message).traded_hidden_qty())) : canonical::absent());
            values[entry + ".payload.executionsummarymessage.cxlqty"] = ((*message).cxl_qty().has_value() ? canonical::number((*(*message).cxl_qty())) : canonical::absent());
            values[entry + ".payload.executionsummarymessage.aggressortime"] = ((*message).aggressor_time().has_value() ? canonical::number((*(*message).aggressor_time())) : canonical::absent());
            values[entry + ".payload.executionsummarymessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
            values[entry + ".payload.executionsummarymessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::ExecutionStatisticsMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.executionstatisticsmessage";
            values[entry + ".payload.executionstatisticsmessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.executionstatisticsmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.executionstatisticsmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.executionstatisticsmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.executionstatisticsmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.executionstatisticsmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.executionstatisticsmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.executionstatisticsmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.executionstatisticsmessage.tradingsessionid"] = canonical::number((*message).trading_session_id());
            values[entry + ".payload.executionstatisticsmessage.tradedate"] = canonical::number((*message).trade_date());
            values[entry + ".payload.executionstatisticsmessage.tradevolume"] = canonical::number((*message).trade_volume());
            values[entry + ".payload.executionstatisticsmessage.vwappx"] = ((*message).vwap_px().has_value() ? canonical::scaled((*(*message).vwap_px()).mantissa(), (*(*message).vwap_px()).exponent()) : canonical::absent());
            values[entry + ".payload.executionstatisticsmessage.netchgprevday"] = ((*message).net_chg_prev_day().has_value() ? canonical::scaled((*(*message).net_chg_prev_day()).mantissa(), (*(*message).net_chg_prev_day()).exponent()) : canonical::absent());
            values[entry + ".payload.executionstatisticsmessage.numberoftrades"] = canonical::number((*message).number_of_trades());
            values[entry + ".payload.executionstatisticsmessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
            values[entry + ".payload.executionstatisticsmessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::TradeBustMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.tradebustmessage";
            values[entry + ".payload.tradebustmessage.securityid"] = canonical::number((*message).security_id());
            values[entry + ".payload.tradebustmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_trade_msg()));
            values[entry + ".payload.tradebustmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_volume_msg()));
            values[entry + ".payload.tradebustmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_quote_msg()));
            values[entry + ".payload.tradebustmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_stats_msg()));
            values[entry + ".payload.tradebustmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().last_implied_msg()));
            values[entry + ".payload.tradebustmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().recovery_msg()));
            values[entry + ".payload.tradebustmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>((*message).match_event_indicator().end_of_event()));
            values[entry + ".payload.tradebustmessage.tradingsessionid"] = canonical::number((*message).trading_session_id());
            values[entry + ".payload.tradebustmessage.mdfutureprice"] = canonical::scaled((*message).md_future_price().mantissa(), (*message).md_future_price().exponent());
            values[entry + ".payload.tradebustmessage.mdentrysize"] = canonical::number((*message).md_entry_size());
            values[entry + ".payload.tradebustmessage.tradeid"] = canonical::number((*message).trade_id());
            values[entry + ".payload.tradebustmessage.tradedate"] = canonical::number((*message).trade_date());
            values[entry + ".payload.tradebustmessage.mdentrytimestamp"] = ((*message).md_entry_timestamp().has_value() ? canonical::number((*(*message).md_entry_timestamp())) : canonical::absent());
            values[entry + ".payload.tradebustmessage.rptseq"] = ((*message).rpt_seq().has_value() ? canonical::number((*(*message).rpt_seq())) : canonical::absent());
        } else if (const auto* message = dynamic_cast<const protocol::SnapshotFullRefreshOrdersMboMessage*>(each.message())) {
            values[entry + ".payload"] = "packet.message.payload.snapshotfullrefreshordersmbomessage";
            values[entry + ".payload.snapshotfullrefreshordersmbomessage.securityid"] = canonical::number((*message).security_id());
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
    std::printf("== B3.B3Derivatives.BinaryUmdf.Sbe.v1.8 (classes values)\n");
    int failures = 0;
    failures += check("SecurityDefinitionMessage", "B3/B3Derivatives.BinaryUmdf.Sbe.v1.8/SecurityDefinitionMessage.pcap", "b3/b3derivatives/binaryumdf/sbe/v1.8/SecurityDefinitionMessage.values");
    failures += check("SequenceMessage", "B3/B3Derivatives.BinaryUmdf.Sbe.v1.8/SequenceMessage.pcap", "b3/b3derivatives/binaryumdf/sbe/v1.8/SequenceMessage.values");
    return failures == 0 ? 0 : 1;
}
