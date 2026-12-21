// B3.B3Derivatives.BinaryUmdf.Sbe.v1.8 canonical values, through the Modern iterator: every value Modern reads from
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
#include "cpp/binary/modern/b3/b3derivatives/binaryumdf/sbe/v1.8/definitions.hpp"

namespace protocol = ::b3::b3derivatives::binaryumdf::sbe::v1_8;

namespace {

// The values the Modern iterator reads from one datagram, by indexed address
canonical::Listing read(const packet::Frame& frame) {
    canonical::Listing values;
    protocol::MessageIterator iterator;
    iterator.initialize(frame.payload, frame.payload_len);

    values["packet.packetheader.channelid"] = canonical::number(iterator.packet_header->channel_id.get());
    values["packet.packetheader.sequenceversion"] = canonical::number(iterator.packet_header->sequence_version.get());
    values["packet.packetheader.sequencenumber"] = canonical::number(iterator.packet_header->sequence_number.get());
    values["packet.packetheader.sendingtime"] = canonical::number(iterator.packet_header->sending_time.get());

    std::size_t index = 0;

    while (iterator.next()) {
        const std::string entry = "packet.message[" + std::to_string(index++) + "]";
        values[entry + ".framingheader.messagelength"] = canonical::number(iterator.framing_header->message_length.get());
        values[entry + ".framingheader.encodingtype"] = canonical::number(iterator.framing_header->encoding_type.get());
        values[entry + ".messageheader.blocklength"] = canonical::number(iterator.message_header->block_length.get());
        values[entry + ".messageheader.templateid"] = canonical::number(iterator.message_header->template_id.get());
        values[entry + ".messageheader.schemaid"] = canonical::number(iterator.message_header->schema_id.get());
        values[entry + ".messageheader.version"] = canonical::number(iterator.message_header->version.get());

        if (iterator.template_id == 2) {
            values[entry + ".payload"] = "packet.message.payload.sequencemessage";
            [[maybe_unused]] const auto* message = protocol::SequenceMessage::parse(iterator.message);
            values[entry + ".payload.sequencemessage.nextseqno"] = canonical::number(message->next_seq_no.get());
        } else if (iterator.template_id == 9) {
            values[entry + ".payload"] = "packet.message.payload.emptybookmessage";
            [[maybe_unused]] const auto* message = protocol::EmptyBookMessage::parse(iterator.message);
            values[entry + ".payload.emptybookmessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.emptybookmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.emptybookmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.emptybookmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.emptybookmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.emptybookmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.emptybookmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.emptybookmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.emptybookmessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
        } else if (iterator.template_id == 11) {
            values[entry + ".payload"] = "packet.message.payload.channelresetmessage";
            [[maybe_unused]] const auto* message = protocol::ChannelResetMessage::parse(iterator.message);
            values[entry + ".payload.channelresetmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.channelresetmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.channelresetmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.channelresetmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.channelresetmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.channelresetmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.channelresetmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.channelresetmessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
        } else if (iterator.template_id == 3) {
            values[entry + ".payload"] = "packet.message.payload.securitystatusmessage";
            [[maybe_unused]] const auto* message = protocol::SecurityStatusMessage::parse(iterator.message);
            values[entry + ".payload.securitystatusmessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.securitystatusmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.securitystatusmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.securitystatusmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.securitystatusmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.securitystatusmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.securitystatusmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.securitystatusmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.securitystatusmessage.tradingsessionid"] = canonical::number(message->trading_session_id.get());
            values[entry + ".payload.securitystatusmessage.securitytradingstatus"] = canonical::number(message->security_trading_status.get());
            values[entry + ".payload.securitystatusmessage.securitytradingevent"] = (static_cast<std::uint8_t>(message->security_trading_event.get()) != 0x0FFU ? canonical::number(message->security_trading_event.get()) : canonical::absent());
            values[entry + ".payload.securitystatusmessage.tradedate"] = canonical::number(message->trade_date.get());
            values[entry + ".payload.securitystatusmessage.tradsesopentime"] = (static_cast<std::uint64_t>(message->trad_ses_open_time.get()) != 0x0ULL ? canonical::number(message->trad_ses_open_time.get()) : canonical::absent());
            values[entry + ".payload.securitystatusmessage.transacttime"] = (static_cast<std::uint64_t>(message->transact_time.get()) != 0x0ULL ? canonical::number(message->transact_time.get()) : canonical::absent());
            values[entry + ".payload.securitystatusmessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
        } else if (iterator.template_id == 10) {
            values[entry + ".payload"] = "packet.message.payload.securitygroupphasemessage";
            [[maybe_unused]] const auto* message = protocol::SecurityGroupPhaseMessage::parse(iterator.message);
            values[entry + ".payload.securitygroupphasemessage.securitygroup"] = canonical::text(std::string(message->security_group.get()), '\0', false);
            values[entry + ".payload.securitygroupphasemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.securitygroupphasemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.securitygroupphasemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.securitygroupphasemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.securitygroupphasemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.securitygroupphasemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.securitygroupphasemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.securitygroupphasemessage.tradingsessionid"] = canonical::number(message->trading_session_id.get());
            values[entry + ".payload.securitygroupphasemessage.tradingsessionsubid"] = canonical::number(message->trading_session_sub_id.get());
            values[entry + ".payload.securitygroupphasemessage.securitytradingevent"] = (static_cast<std::uint8_t>(message->security_trading_event.get()) != 0x0FFU ? canonical::number(message->security_trading_event.get()) : canonical::absent());
            values[entry + ".payload.securitygroupphasemessage.tradedate"] = canonical::number(message->trade_date.get());
            values[entry + ".payload.securitygroupphasemessage.tradsesopentime"] = (static_cast<std::uint64_t>(message->trad_ses_open_time.get()) != 0x0ULL ? canonical::number(message->trad_ses_open_time.get()) : canonical::absent());
            values[entry + ".payload.securitygroupphasemessage.transacttime"] = (static_cast<std::uint64_t>(message->transact_time.get()) != 0x0ULL ? canonical::number(message->transact_time.get()) : canonical::absent());
        } else if (iterator.template_id == 4) {
            values[entry + ".payload"] = "packet.message.payload.deprecatedsecuritydefinitionmessage";
            [[maybe_unused]] const auto* message = protocol::DeprecatedSecurityDefinitionMessage::parse(iterator.message);
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityexchange"] = canonical::text(std::string(message->security_exchange.get()), '\0', false);
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityidsource"] = canonical::text(canonical::character(message->security_id_source.get()));
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitygroup"] = canonical::text(std::string(message->security_group.get()), '\0', false);
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.symbol"] = canonical::text(std::string(message->symbol.get()), '\0', false);
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityupdateaction"] = canonical::text(canonical::character(message->security_update_action.get()));
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitytype"] = canonical::number(message->security_type.get());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitysubtype"] = canonical::number(message->security_sub_type.get());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.totnorelatedsym"] = canonical::number(message->tot_no_related_sym.get());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.minpriceincrementlegacy"] = (static_cast<std::uint64_t>(message->min_price_increment_legacy.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->min_price_increment_legacy.integer(), -4) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.strikeprice"] = (static_cast<std::uint64_t>(message->strike_price.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->strike_price.integer(), -4) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractmultiplier"] = (static_cast<std::uint64_t>(message->contract_multiplier.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->contract_multiplier.integer(), -8) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.pricedivisor"] = (static_cast<std::uint64_t>(message->price_divisor.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->price_divisor.integer(), -8) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityvaliditytimestamp"] = (static_cast<std::uint64_t>(message->security_validity_timestamp.get()) != 0x08000000000000000ULL ? canonical::number(message->security_validity_timestamp.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.nosharesissued"] = (static_cast<std::uint64_t>(message->no_shares_issued.get()) != 0x0ULL ? canonical::number(message->no_shares_issued.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.clearinghouseid"] = (static_cast<std::uint64_t>(message->clearing_house_id.get()) != 0x0ULL ? canonical::number(message->clearing_house_id.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.minorderqty"] = (static_cast<std::uint64_t>(message->min_order_qty.get()) != 0x08000000000000000ULL ? canonical::number(message->min_order_qty.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.maxorderqty"] = (static_cast<std::uint64_t>(message->max_order_qty.get()) != 0x08000000000000000ULL ? canonical::number(message->max_order_qty.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.minlotsize"] = (static_cast<std::uint64_t>(message->min_lot_size.get()) != 0x08000000000000000ULL ? canonical::number(message->min_lot_size.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.mintradevol"] = (static_cast<std::uint64_t>(message->min_trade_vol.get()) != 0x08000000000000000ULL ? canonical::number(message->min_trade_vol.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.corporateactioneventid"] = (static_cast<std::uint32_t>(message->corporate_action_event_id.get()) != 0x0U ? canonical::number(message->corporate_action_event_id.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.issuedate"] = canonical::number(message->issue_date.get());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitydate"] = (static_cast<std::uint32_t>(message->maturity_date.get()) != 0x0U ? canonical::number(message->maturity_date.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.countryofissue"] = canonical::opened(std::string(message->country_of_issue.get()), '\0', true, canonical::text(std::string(message->country_of_issue.get()), '\0', false));
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.startdate"] = (static_cast<std::uint32_t>(message->start_date.get()) != 0x0U ? canonical::number(message->start_date.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.enddate"] = (static_cast<std::uint32_t>(message->end_date.get()) != 0x0U ? canonical::number(message->end_date.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.settltype"] = (static_cast<std::uint16_t>(message->settl_type.get()) != 0x0FFFFU ? canonical::number(message->settl_type.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.settldate"] = (static_cast<std::uint32_t>(message->settl_date.get()) != 0x0U ? canonical::number(message->settl_date.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.dateddate"] = (static_cast<std::uint32_t>(message->dated_date.get()) != 0x0U ? canonical::number(message->dated_date.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.isinnumber"] = canonical::opened(std::string(message->isin_number.get()), '\0', true, canonical::text(std::string(message->isin_number.get()), '\0', false));
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.asset"] = canonical::text(std::string(message->asset.get()), '\0', false);
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.cficode"] = canonical::text(std::string(message->cfi_code.get()), '\0', false);
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitymonthyear.year"] = (static_cast<std::uint16_t>(message->maturity_month_year.year.get()) != 0x0U ? canonical::number(message->maturity_month_year.year.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitymonthyear.month"] = (static_cast<std::uint8_t>(message->maturity_month_year.month.get()) != 0x0U ? canonical::number(message->maturity_month_year.month.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitymonthyear.day"] = (static_cast<std::uint8_t>(message->maturity_month_year.day.get()) != 0x0U ? canonical::number(message->maturity_month_year.day.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitymonthyear.week"] = (static_cast<std::uint8_t>(message->maturity_month_year.week.get()) != 0x0U ? canonical::number(message->maturity_month_year.week.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractsettlmonth.year"] = (static_cast<std::uint16_t>(message->contract_settl_month.year.get()) != 0x0U ? canonical::number(message->contract_settl_month.year.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractsettlmonth.month"] = (static_cast<std::uint8_t>(message->contract_settl_month.month.get()) != 0x0U ? canonical::number(message->contract_settl_month.month.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractsettlmonth.day"] = (static_cast<std::uint8_t>(message->contract_settl_month.day.get()) != 0x0U ? canonical::number(message->contract_settl_month.day.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractsettlmonth.week"] = (static_cast<std::uint8_t>(message->contract_settl_month.week.get()) != 0x0U ? canonical::number(message->contract_settl_month.week.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.currency"] = canonical::text(std::string(message->currency.get()), '\0', false);
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.strikecurrency"] = canonical::opened(std::string(message->strike_currency.get()), '\0', true, canonical::text(std::string(message->strike_currency.get()), '\0', false));
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.settlcurrency"] = canonical::opened(std::string(message->settl_currency.get()), '\0', true, canonical::text(std::string(message->settl_currency.get()), '\0', false));
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitystrategytype"] = canonical::opened(std::string(message->security_strategy_type.get()), '\0', true, canonical::text(std::string(message->security_strategy_type.get()), '\0', false));
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.lottype"] = (static_cast<std::uint8_t>(message->lot_type.get()) != 0x0FFU ? canonical::number(message->lot_type.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.ticksizedenominator"] = (static_cast<std::uint8_t>(message->tick_size_denominator.get()) != 0x0FFU ? canonical::number(message->tick_size_denominator.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.product"] = canonical::number(message->product.get());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.exercisestyle"] = (static_cast<std::uint8_t>(message->exercise_style.get()) != 0x0FFU ? canonical::number(message->exercise_style.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.putorcall"] = (static_cast<std::uint8_t>(message->put_or_call.get()) != 0x0FFU ? canonical::number(message->put_or_call.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.pricetypeoptional"] = (static_cast<std::uint8_t>(message->price_type_optional.get()) != 0x0U ? canonical::number(message->price_type_optional.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.marketsegmentid"] = (static_cast<std::uint8_t>(message->market_segment_id.get()) != 0x0U ? canonical::number(message->market_segment_id.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.governanceindicator"] = (static_cast<std::uint8_t>(message->governance_indicator.get()) != 0x0FFU ? canonical::number(message->governance_indicator.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitymatchtype"] = (static_cast<std::uint8_t>(message->security_match_type.get()) != 0x0FFU ? canonical::number(message->security_match_type.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.lastfragment"] = (static_cast<std::uint8_t>(message->last_fragment.get()) != 0x0FFU ? canonical::number(message->last_fragment.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.multilegmodel"] = (static_cast<std::uint8_t>(message->multi_leg_model.get()) != 0x0FFU ? canonical::number(message->multi_leg_model.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.multilegpricemethod"] = (static_cast<std::uint8_t>(message->multi_leg_price_method.get()) != 0x0FFU ? canonical::number(message->multi_leg_price_method.get()) : canonical::absent());
            values[entry + ".payload.deprecatedsecuritydefinitionmessage.mincrossqty"] = (static_cast<std::uint64_t>(message->min_cross_qty.get()) != 0x08000000000000000ULL ? canonical::number(message->min_cross_qty.get()) : canonical::absent());
        } else if (iterator.template_id == 12) {
            values[entry + ".payload"] = "packet.message.payload.securitydefinitionmessage";
            [[maybe_unused]] const auto* message = protocol::SecurityDefinitionMessage::parse(iterator.message);
            values[entry + ".payload.securitydefinitionmessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.securitydefinitionmessage.securityexchange"] = canonical::text(std::string(message->security_exchange.get()), '\0', false);
            values[entry + ".payload.securitydefinitionmessage.securityidsource"] = canonical::text(canonical::character(message->security_id_source.get()));
            values[entry + ".payload.securitydefinitionmessage.securitygroup"] = canonical::text(std::string(message->security_group.get()), '\0', false);
            values[entry + ".payload.securitydefinitionmessage.symbol"] = canonical::text(std::string(message->symbol.get()), '\0', false);
            values[entry + ".payload.securitydefinitionmessage.securityupdateaction"] = canonical::text(canonical::character(message->security_update_action.get()));
            values[entry + ".payload.securitydefinitionmessage.securitytype"] = canonical::number(message->security_type.get());
            values[entry + ".payload.securitydefinitionmessage.securitysubtype"] = canonical::number(message->security_sub_type.get());
            values[entry + ".payload.securitydefinitionmessage.totnorelatedsym"] = canonical::number(message->tot_no_related_sym.get());
            values[entry + ".payload.securitydefinitionmessage.minpriceincrementoptional"] = (static_cast<std::uint64_t>(message->min_price_increment_optional.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->min_price_increment_optional.integer(), -8) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.strikeprice"] = (static_cast<std::uint64_t>(message->strike_price.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->strike_price.integer(), -4) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.contractmultiplier"] = (static_cast<std::uint64_t>(message->contract_multiplier.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->contract_multiplier.integer(), -8) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.pricedivisor"] = (static_cast<std::uint64_t>(message->price_divisor.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->price_divisor.integer(), -8) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.securityvaliditytimestamp"] = (static_cast<std::uint64_t>(message->security_validity_timestamp.get()) != 0x08000000000000000ULL ? canonical::number(message->security_validity_timestamp.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.nosharesissued"] = (static_cast<std::uint64_t>(message->no_shares_issued.get()) != 0x0ULL ? canonical::number(message->no_shares_issued.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.clearinghouseid"] = (static_cast<std::uint64_t>(message->clearing_house_id.get()) != 0x0ULL ? canonical::number(message->clearing_house_id.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.minorderqty"] = (static_cast<std::uint64_t>(message->min_order_qty.get()) != 0x08000000000000000ULL ? canonical::number(message->min_order_qty.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.maxorderqty"] = (static_cast<std::uint64_t>(message->max_order_qty.get()) != 0x08000000000000000ULL ? canonical::number(message->max_order_qty.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.minlotsize"] = (static_cast<std::uint64_t>(message->min_lot_size.get()) != 0x08000000000000000ULL ? canonical::number(message->min_lot_size.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.mintradevol"] = (static_cast<std::uint64_t>(message->min_trade_vol.get()) != 0x08000000000000000ULL ? canonical::number(message->min_trade_vol.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.corporateactioneventid"] = (static_cast<std::uint32_t>(message->corporate_action_event_id.get()) != 0x0U ? canonical::number(message->corporate_action_event_id.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.issuedate"] = canonical::number(message->issue_date.get());
            values[entry + ".payload.securitydefinitionmessage.maturitydate"] = (static_cast<std::uint32_t>(message->maturity_date.get()) != 0x0U ? canonical::number(message->maturity_date.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.countryofissue"] = canonical::opened(std::string(message->country_of_issue.get()), '\0', true, canonical::text(std::string(message->country_of_issue.get()), '\0', false));
            values[entry + ".payload.securitydefinitionmessage.startdate"] = (static_cast<std::uint32_t>(message->start_date.get()) != 0x0U ? canonical::number(message->start_date.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.enddate"] = (static_cast<std::uint32_t>(message->end_date.get()) != 0x0U ? canonical::number(message->end_date.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.settltype"] = (static_cast<std::uint16_t>(message->settl_type.get()) != 0x0FFFFU ? canonical::number(message->settl_type.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.settldate"] = (static_cast<std::uint32_t>(message->settl_date.get()) != 0x0U ? canonical::number(message->settl_date.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.dateddate"] = (static_cast<std::uint32_t>(message->dated_date.get()) != 0x0U ? canonical::number(message->dated_date.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.isinnumber"] = canonical::opened(std::string(message->isin_number.get()), '\0', true, canonical::text(std::string(message->isin_number.get()), '\0', false));
            values[entry + ".payload.securitydefinitionmessage.asset"] = canonical::text(std::string(message->asset.get()), '\0', false);
            values[entry + ".payload.securitydefinitionmessage.cficode"] = canonical::text(std::string(message->cfi_code.get()), '\0', false);
            values[entry + ".payload.securitydefinitionmessage.maturitymonthyear.year"] = (static_cast<std::uint16_t>(message->maturity_month_year.year.get()) != 0x0U ? canonical::number(message->maturity_month_year.year.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.maturitymonthyear.month"] = (static_cast<std::uint8_t>(message->maturity_month_year.month.get()) != 0x0U ? canonical::number(message->maturity_month_year.month.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.maturitymonthyear.day"] = (static_cast<std::uint8_t>(message->maturity_month_year.day.get()) != 0x0U ? canonical::number(message->maturity_month_year.day.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.maturitymonthyear.week"] = (static_cast<std::uint8_t>(message->maturity_month_year.week.get()) != 0x0U ? canonical::number(message->maturity_month_year.week.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.contractsettlmonth.year"] = (static_cast<std::uint16_t>(message->contract_settl_month.year.get()) != 0x0U ? canonical::number(message->contract_settl_month.year.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.contractsettlmonth.month"] = (static_cast<std::uint8_t>(message->contract_settl_month.month.get()) != 0x0U ? canonical::number(message->contract_settl_month.month.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.contractsettlmonth.day"] = (static_cast<std::uint8_t>(message->contract_settl_month.day.get()) != 0x0U ? canonical::number(message->contract_settl_month.day.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.contractsettlmonth.week"] = (static_cast<std::uint8_t>(message->contract_settl_month.week.get()) != 0x0U ? canonical::number(message->contract_settl_month.week.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.currency"] = canonical::text(std::string(message->currency.get()), '\0', false);
            values[entry + ".payload.securitydefinitionmessage.strikecurrency"] = canonical::opened(std::string(message->strike_currency.get()), '\0', true, canonical::text(std::string(message->strike_currency.get()), '\0', false));
            values[entry + ".payload.securitydefinitionmessage.settlcurrency"] = canonical::opened(std::string(message->settl_currency.get()), '\0', true, canonical::text(std::string(message->settl_currency.get()), '\0', false));
            values[entry + ".payload.securitydefinitionmessage.securitystrategytype"] = canonical::opened(std::string(message->security_strategy_type.get()), '\0', true, canonical::text(std::string(message->security_strategy_type.get()), '\0', false));
            values[entry + ".payload.securitydefinitionmessage.lottype"] = (static_cast<std::uint8_t>(message->lot_type.get()) != 0x0FFU ? canonical::number(message->lot_type.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.ticksizedenominator"] = (static_cast<std::uint8_t>(message->tick_size_denominator.get()) != 0x0FFU ? canonical::number(message->tick_size_denominator.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.product"] = canonical::number(message->product.get());
            values[entry + ".payload.securitydefinitionmessage.exercisestyle"] = (static_cast<std::uint8_t>(message->exercise_style.get()) != 0x0FFU ? canonical::number(message->exercise_style.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.putorcall"] = (static_cast<std::uint8_t>(message->put_or_call.get()) != 0x0FFU ? canonical::number(message->put_or_call.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.pricetypeoptional"] = (static_cast<std::uint8_t>(message->price_type_optional.get()) != 0x0U ? canonical::number(message->price_type_optional.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.marketsegmentid"] = (static_cast<std::uint8_t>(message->market_segment_id.get()) != 0x0U ? canonical::number(message->market_segment_id.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.governanceindicator"] = (static_cast<std::uint8_t>(message->governance_indicator.get()) != 0x0FFU ? canonical::number(message->governance_indicator.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.securitymatchtype"] = (static_cast<std::uint8_t>(message->security_match_type.get()) != 0x0FFU ? canonical::number(message->security_match_type.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.lastfragment"] = (static_cast<std::uint8_t>(message->last_fragment.get()) != 0x0FFU ? canonical::number(message->last_fragment.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.multilegmodel"] = (static_cast<std::uint8_t>(message->multi_leg_model.get()) != 0x0FFU ? canonical::number(message->multi_leg_model.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.multilegpricemethod"] = (static_cast<std::uint8_t>(message->multi_leg_price_method.get()) != 0x0FFU ? canonical::number(message->multi_leg_price_method.get()) : canonical::absent());
            values[entry + ".payload.securitydefinitionmessage.mincrossqty"] = (static_cast<std::uint64_t>(message->min_cross_qty.get()) != 0x08000000000000000ULL ? canonical::number(message->min_cross_qty.get()) : canonical::absent());
        } else if (iterator.template_id == 5) {
            values[entry + ".payload"] = "packet.message.payload.newsmessage";
            [[maybe_unused]] const auto* message = protocol::NewsMessage::parse(iterator.message);
            values[entry + ".payload.newsmessage.securityidoptional"] = (static_cast<std::uint64_t>(message->security_id_optional.get()) != 0x0ULL ? canonical::number(message->security_id_optional.get()) : canonical::absent());
            values[entry + ".payload.newsmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.newsmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.newsmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.newsmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.newsmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.newsmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.newsmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.newsmessage.newssource"] = canonical::number(message->news_source.get());
            values[entry + ".payload.newsmessage.languagecode"] = canonical::opened(std::string(message->language_code.get()), '\0', true, canonical::text(std::string(message->language_code.get()), '\0', false));
            values[entry + ".payload.newsmessage.partcount"] = canonical::number(message->part_count.get());
            values[entry + ".payload.newsmessage.partnumber"] = canonical::number(message->part_number.get());
            values[entry + ".payload.newsmessage.newsid"] = (static_cast<std::uint64_t>(message->news_id.get()) != 0x0ULL ? canonical::number(message->news_id.get()) : canonical::absent());
            values[entry + ".payload.newsmessage.origtime"] = (static_cast<std::uint64_t>(message->orig_time.get()) != 0x0ULL ? canonical::number(message->orig_time.get()) : canonical::absent());
            values[entry + ".payload.newsmessage.totaltextlength"] = canonical::number(message->total_text_length.get());
        } else if (iterator.template_id == 15) {
            values[entry + ".payload"] = "packet.message.payload.openingpricemessage";
            [[maybe_unused]] const auto* message = protocol::OpeningPriceMessage::parse(iterator.message);
            values[entry + ".payload.openingpricemessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.openingpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.openingpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.openingpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.openingpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.openingpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.openingpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.openingpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.openingpricemessage.mdupdateaction"] = canonical::number(message->md_update_action.get());
            values[entry + ".payload.openingpricemessage.openclosesettlflag"] = canonical::number(message->open_close_settl_flag.get());
            values[entry + ".payload.openingpricemessage.mdfutureprice"] = canonical::scaled(message->md_future_price.integer(), -4);
            values[entry + ".payload.openingpricemessage.netchgprevday"] = (static_cast<std::uint64_t>(message->net_chg_prev_day.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->net_chg_prev_day.integer(), -8) : canonical::absent());
            values[entry + ".payload.openingpricemessage.tradedate"] = canonical::number(message->trade_date.get());
            values[entry + ".payload.openingpricemessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
            values[entry + ".payload.openingpricemessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
        } else if (iterator.template_id == 16) {
            values[entry + ".payload"] = "packet.message.payload.theoreticalopeningpricemessage";
            [[maybe_unused]] const auto* message = protocol::TheoreticalOpeningPriceMessage::parse(iterator.message);
            values[entry + ".payload.theoreticalopeningpricemessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.theoreticalopeningpricemessage.mdupdateaction"] = canonical::number(message->md_update_action.get());
            values[entry + ".payload.theoreticalopeningpricemessage.tradedate"] = canonical::number(message->trade_date.get());
            values[entry + ".payload.theoreticalopeningpricemessage.mdcorporateoffsetpriceoptional"] = (static_cast<std::uint64_t>(message->md_corporate_offset_price_optional.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->md_corporate_offset_price_optional.integer(), -4) : canonical::absent());
            values[entry + ".payload.theoreticalopeningpricemessage.mdentrysizeoptional"] = (static_cast<std::uint64_t>(message->md_entry_size_optional.get()) != 0x08000000000000000ULL ? canonical::number(message->md_entry_size_optional.get()) : canonical::absent());
            values[entry + ".payload.theoreticalopeningpricemessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
            values[entry + ".payload.theoreticalopeningpricemessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
        } else if (iterator.template_id == 17) {
            values[entry + ".payload"] = "packet.message.payload.closingpricemessage";
            [[maybe_unused]] const auto* message = protocol::ClosingPriceMessage::parse(iterator.message);
            values[entry + ".payload.closingpricemessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.closingpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.closingpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.closingpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.closingpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.closingpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.closingpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.closingpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.closingpricemessage.openclosesettlflag"] = canonical::number(message->open_close_settl_flag.get());
            values[entry + ".payload.closingpricemessage.mdcorporateprice"] = canonical::scaled(message->md_corporate_price.integer(), -8);
            values[entry + ".payload.closingpricemessage.lasttradedate"] = (static_cast<std::uint16_t>(message->last_trade_date.get()) != 0x0U ? canonical::number(message->last_trade_date.get()) : canonical::absent());
            values[entry + ".payload.closingpricemessage.tradedate"] = canonical::number(message->trade_date.get());
            values[entry + ".payload.closingpricemessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
            values[entry + ".payload.closingpricemessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
        } else if (iterator.template_id == 19) {
            values[entry + ".payload"] = "packet.message.payload.auctionimbalancemessage";
            [[maybe_unused]] const auto* message = protocol::AuctionImbalanceMessage::parse(iterator.message);
            values[entry + ".payload.auctionimbalancemessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.auctionimbalancemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.auctionimbalancemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.auctionimbalancemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.auctionimbalancemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.auctionimbalancemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.auctionimbalancemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.auctionimbalancemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.auctionimbalancemessage.mdupdateaction"] = canonical::number(message->md_update_action.get());
            values[entry + ".payload.auctionimbalancemessage.imbalancecondition.imbalancemorebuyers"] = canonical::number(static_cast<std::uint64_t>(message->imbalance_condition.ImbalanceMoreBuyers()));
            values[entry + ".payload.auctionimbalancemessage.imbalancecondition.imbalancemoresellers"] = canonical::number(static_cast<std::uint64_t>(message->imbalance_condition.ImbalanceMoreSellers()));
            values[entry + ".payload.auctionimbalancemessage.mdentrysizeoptional"] = (static_cast<std::uint64_t>(message->md_entry_size_optional.get()) != 0x08000000000000000ULL ? canonical::number(message->md_entry_size_optional.get()) : canonical::absent());
            values[entry + ".payload.auctionimbalancemessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
            values[entry + ".payload.auctionimbalancemessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
        } else if (iterator.template_id == 20) {
            values[entry + ".payload"] = "packet.message.payload.deprecatedpricebandmessage";
            [[maybe_unused]] const auto* message = protocol::DeprecatedPriceBandMessage::parse(iterator.message);
            values[entry + ".payload.deprecatedpricebandmessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.deprecatedpricebandmessage.pricebandtype"] = (static_cast<std::uint8_t>(message->price_band_type.get()) != 0x0FFU ? canonical::number(message->price_band_type.get()) : canonical::absent());
            values[entry + ".payload.deprecatedpricebandmessage.pricelimittype"] = (static_cast<std::uint8_t>(message->price_limit_type.get()) != 0x0FFU ? canonical::number(message->price_limit_type.get()) : canonical::absent());
            values[entry + ".payload.deprecatedpricebandmessage.pricebandmidpointpricetype"] = (static_cast<std::uint8_t>(message->price_band_midpoint_price_type.get()) != 0x0FFU ? canonical::number(message->price_band_midpoint_price_type.get()) : canonical::absent());
            values[entry + ".payload.deprecatedpricebandmessage.lowlimitprice"] = (static_cast<std::uint64_t>(message->low_limit_price.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->low_limit_price.integer(), -4) : canonical::absent());
            values[entry + ".payload.deprecatedpricebandmessage.highlimitprice"] = (static_cast<std::uint64_t>(message->high_limit_price.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->high_limit_price.integer(), -4) : canonical::absent());
            values[entry + ".payload.deprecatedpricebandmessage.tradingreferencepricelegacy"] = (static_cast<std::uint64_t>(message->trading_reference_price_legacy.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->trading_reference_price_legacy.integer(), -4) : canonical::absent());
            values[entry + ".payload.deprecatedpricebandmessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
            values[entry + ".payload.deprecatedpricebandmessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
        } else if (iterator.template_id == 21) {
            values[entry + ".payload"] = "packet.message.payload.quantitybandmessage";
            [[maybe_unused]] const auto* message = protocol::QuantityBandMessage::parse(iterator.message);
            values[entry + ".payload.quantitybandmessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.quantitybandmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.quantitybandmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.quantitybandmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.quantitybandmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.quantitybandmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.quantitybandmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.quantitybandmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.quantitybandmessage.avgdailytradedqty"] = (static_cast<std::uint64_t>(message->avg_daily_traded_qty.get()) != 0x08000000000000000ULL ? canonical::number(message->avg_daily_traded_qty.get()) : canonical::absent());
            values[entry + ".payload.quantitybandmessage.maxtradevol"] = (static_cast<std::uint64_t>(message->max_trade_vol.get()) != 0x08000000000000000ULL ? canonical::number(message->max_trade_vol.get()) : canonical::absent());
            values[entry + ".payload.quantitybandmessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
            values[entry + ".payload.quantitybandmessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
        } else if (iterator.template_id == 22) {
            values[entry + ".payload"] = "packet.message.payload.pricebandmessage";
            [[maybe_unused]] const auto* message = protocol::PriceBandMessage::parse(iterator.message);
            values[entry + ".payload.pricebandmessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.pricebandmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.pricebandmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.pricebandmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.pricebandmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.pricebandmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.pricebandmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.pricebandmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.pricebandmessage.pricebandtype"] = (static_cast<std::uint8_t>(message->price_band_type.get()) != 0x0FFU ? canonical::number(message->price_band_type.get()) : canonical::absent());
            values[entry + ".payload.pricebandmessage.pricelimittype"] = (static_cast<std::uint8_t>(message->price_limit_type.get()) != 0x0FFU ? canonical::number(message->price_limit_type.get()) : canonical::absent());
            values[entry + ".payload.pricebandmessage.pricebandmidpointpricetype"] = (static_cast<std::uint8_t>(message->price_band_midpoint_price_type.get()) != 0x0FFU ? canonical::number(message->price_band_midpoint_price_type.get()) : canonical::absent());
            values[entry + ".payload.pricebandmessage.lowlimitprice"] = (static_cast<std::uint64_t>(message->low_limit_price.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->low_limit_price.integer(), -4) : canonical::absent());
            values[entry + ".payload.pricebandmessage.highlimitprice"] = (static_cast<std::uint64_t>(message->high_limit_price.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->high_limit_price.integer(), -4) : canonical::absent());
            values[entry + ".payload.pricebandmessage.tradingreferencepriceoptional"] = (static_cast<std::uint64_t>(message->trading_reference_price_optional.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->trading_reference_price_optional.integer(), -8) : canonical::absent());
            values[entry + ".payload.pricebandmessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
            values[entry + ".payload.pricebandmessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
        } else if (iterator.template_id == 24) {
            values[entry + ".payload"] = "packet.message.payload.highpricemessage";
            [[maybe_unused]] const auto* message = protocol::HighPriceMessage::parse(iterator.message);
            values[entry + ".payload.highpricemessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.highpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.highpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.highpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.highpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.highpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.highpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.highpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.highpricemessage.mdupdateaction"] = canonical::number(message->md_update_action.get());
            values[entry + ".payload.highpricemessage.tradedate"] = canonical::number(message->trade_date.get());
            values[entry + ".payload.highpricemessage.mdfutureprice"] = canonical::scaled(message->md_future_price.integer(), -4);
            values[entry + ".payload.highpricemessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
            values[entry + ".payload.highpricemessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
        } else if (iterator.template_id == 25) {
            values[entry + ".payload"] = "packet.message.payload.lowpricemessage";
            [[maybe_unused]] const auto* message = protocol::LowPriceMessage::parse(iterator.message);
            values[entry + ".payload.lowpricemessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.lowpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.lowpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.lowpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.lowpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.lowpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.lowpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.lowpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.lowpricemessage.mdupdateaction"] = canonical::number(message->md_update_action.get());
            values[entry + ".payload.lowpricemessage.tradedate"] = canonical::number(message->trade_date.get());
            values[entry + ".payload.lowpricemessage.mdfutureprice"] = canonical::scaled(message->md_future_price.integer(), -4);
            values[entry + ".payload.lowpricemessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
            values[entry + ".payload.lowpricemessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
        } else if (iterator.template_id == 27) {
            values[entry + ".payload"] = "packet.message.payload.lasttradepricemessage";
            [[maybe_unused]] const auto* message = protocol::LastTradePriceMessage::parse(iterator.message);
            values[entry + ".payload.lasttradepricemessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.lasttradepricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.lasttradepricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.lasttradepricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.lasttradepricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.lasttradepricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.lasttradepricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.lasttradepricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.lasttradepricemessage.tradingsessionid"] = canonical::number(message->trading_session_id.get());
            values[entry + ".payload.lasttradepricemessage.tradecondition.openingprice"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.OpeningPrice()));
            values[entry + ".payload.lasttradepricemessage.tradecondition.crossed"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.Crossed()));
            values[entry + ".payload.lasttradepricemessage.tradecondition.lasttradeatthesameprice"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.LastTradeAtTheSamePrice()));
            values[entry + ".payload.lasttradepricemessage.tradecondition.outofsequence"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.OutOfSequence()));
            values[entry + ".payload.lasttradepricemessage.tradecondition.tradeonbehalf"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.TradeOnBehalf()));
            values[entry + ".payload.lasttradepricemessage.tradecondition.regulartrade"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.RegularTrade()));
            values[entry + ".payload.lasttradepricemessage.tradecondition.blocktrade"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.BlockTrade()));
            values[entry + ".payload.lasttradepricemessage.mdfutureprice"] = canonical::scaled(message->md_future_price.integer(), -4);
            values[entry + ".payload.lasttradepricemessage.mdentrysize"] = canonical::number(message->md_entry_size.get());
            values[entry + ".payload.lasttradepricemessage.tradeid"] = canonical::number(message->trade_id.get());
            values[entry + ".payload.lasttradepricemessage.mdentrybuyer"] = (static_cast<std::uint32_t>(message->md_entry_buyer.get()) != 0x0U ? canonical::number(message->md_entry_buyer.get()) : canonical::absent());
            values[entry + ".payload.lasttradepricemessage.mdentryseller"] = (static_cast<std::uint32_t>(message->md_entry_seller.get()) != 0x0U ? canonical::number(message->md_entry_seller.get()) : canonical::absent());
            values[entry + ".payload.lasttradepricemessage.tradedate"] = canonical::number(message->trade_date.get());
            values[entry + ".payload.lasttradepricemessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
            values[entry + ".payload.lasttradepricemessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
            values[entry + ".payload.lasttradepricemessage.sellerdays"] = (static_cast<std::uint16_t>(message->seller_days.get()) != 0x0U ? canonical::number(message->seller_days.get()) : canonical::absent());
            values[entry + ".payload.lasttradepricemessage.mdentryinterestrate"] = (static_cast<std::uint64_t>(message->md_entry_interest_rate.integer()) != 0x0ULL ? canonical::scaled(message->md_entry_interest_rate.integer(), -4) : canonical::absent());
            values[entry + ".payload.lasttradepricemessage.trdsubtype"] = (static_cast<std::uint8_t>(message->trd_sub_type.get()) != 0x0U ? canonical::number(message->trd_sub_type.get()) : canonical::absent());
        } else if (iterator.template_id == 28) {
            values[entry + ".payload"] = "packet.message.payload.settlementpricemessage";
            [[maybe_unused]] const auto* message = protocol::SettlementPriceMessage::parse(iterator.message);
            values[entry + ".payload.settlementpricemessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.settlementpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.settlementpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.settlementpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.settlementpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.settlementpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.settlementpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.settlementpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.settlementpricemessage.tradedate"] = canonical::number(message->trade_date.get());
            values[entry + ".payload.settlementpricemessage.mdfutureprice"] = canonical::scaled(message->md_future_price.integer(), -4);
            values[entry + ".payload.settlementpricemessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
            values[entry + ".payload.settlementpricemessage.openclosesettlflag"] = canonical::number(message->open_close_settl_flag.get());
            values[entry + ".payload.settlementpricemessage.pricetype"] = canonical::number(message->price_type.get());
            values[entry + ".payload.settlementpricemessage.settlpricetype"] = canonical::number(message->settl_price_type.get());
            values[entry + ".payload.settlementpricemessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
        } else if (iterator.template_id == 29) {
            values[entry + ".payload"] = "packet.message.payload.openinterestmessage";
            [[maybe_unused]] const auto* message = protocol::OpenInterestMessage::parse(iterator.message);
            values[entry + ".payload.openinterestmessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.openinterestmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.openinterestmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.openinterestmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.openinterestmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.openinterestmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.openinterestmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.openinterestmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.openinterestmessage.tradedate"] = canonical::number(message->trade_date.get());
            values[entry + ".payload.openinterestmessage.mdentrysize"] = canonical::number(message->md_entry_size.get());
            values[entry + ".payload.openinterestmessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
            values[entry + ".payload.openinterestmessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
        } else if (iterator.template_id == 30) {
            values[entry + ".payload"] = "packet.message.payload.snapshotfullrefreshheadermessage";
            [[maybe_unused]] const auto* message = protocol::SnapshotFullRefreshHeaderMessage::parse(iterator.message);
            values[entry + ".payload.snapshotfullrefreshheadermessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.snapshotfullrefreshheadermessage.lastmsgseqnumprocessed"] = canonical::number(message->last_msg_seq_num_processed.get());
            values[entry + ".payload.snapshotfullrefreshheadermessage.totnumreports"] = canonical::number(message->tot_num_reports.get());
            values[entry + ".payload.snapshotfullrefreshheadermessage.totnumbids"] = canonical::number(message->tot_num_bids.get());
            values[entry + ".payload.snapshotfullrefreshheadermessage.totnumoffers"] = canonical::number(message->tot_num_offers.get());
            values[entry + ".payload.snapshotfullrefreshheadermessage.totnumstats"] = canonical::number(message->tot_num_stats.get());
            values[entry + ".payload.snapshotfullrefreshheadermessage.lastrptseq"] = (static_cast<std::uint32_t>(message->last_rpt_seq.get()) != 0x0U ? canonical::number(message->last_rpt_seq.get()) : canonical::absent());
        } else if (iterator.template_id == 50) {
            values[entry + ".payload"] = "packet.message.payload.ordermbomessage";
            [[maybe_unused]] const auto* message = protocol::OrderMboMessage::parse(iterator.message);
            values[entry + ".payload.ordermbomessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.ordermbomessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.ordermbomessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.ordermbomessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.ordermbomessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.ordermbomessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.ordermbomessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.ordermbomessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.ordermbomessage.mdupdateaction"] = canonical::number(message->md_update_action.get());
            values[entry + ".payload.ordermbomessage.mdentrytype"] = canonical::text(canonical::character(message->md_entry_type.get()));
            values[entry + ".payload.ordermbomessage.mdcorporateoffsetpriceoptional"] = (static_cast<std::uint64_t>(message->md_corporate_offset_price_optional.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->md_corporate_offset_price_optional.integer(), -4) : canonical::absent());
            values[entry + ".payload.ordermbomessage.mdentrysize"] = canonical::number(message->md_entry_size.get());
            values[entry + ".payload.ordermbomessage.mdentrypositionno"] = canonical::number(message->md_entry_position_no.get());
            values[entry + ".payload.ordermbomessage.enteringfirm"] = (static_cast<std::uint32_t>(message->entering_firm.get()) != 0x0U ? canonical::number(message->entering_firm.get()) : canonical::absent());
            values[entry + ".payload.ordermbomessage.mdinserttimestamp"] = (static_cast<std::uint64_t>(message->md_insert_timestamp.get()) != 0x0ULL ? canonical::number(message->md_insert_timestamp.get()) : canonical::absent());
            values[entry + ".payload.ordermbomessage.secondaryorderid"] = canonical::number(message->secondary_order_id.get());
            values[entry + ".payload.ordermbomessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
            values[entry + ".payload.ordermbomessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
        } else if (iterator.template_id == 51) {
            values[entry + ".payload"] = "packet.message.payload.deleteordermbomessage";
            [[maybe_unused]] const auto* message = protocol::DeleteOrderMboMessage::parse(iterator.message);
            values[entry + ".payload.deleteordermbomessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.deleteordermbomessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.deleteordermbomessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.deleteordermbomessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.deleteordermbomessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.deleteordermbomessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.deleteordermbomessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.deleteordermbomessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.deleteordermbomessage.mdentrytype"] = canonical::text(canonical::character(message->md_entry_type.get()));
            values[entry + ".payload.deleteordermbomessage.mdentrypositionno"] = canonical::number(message->md_entry_position_no.get());
            values[entry + ".payload.deleteordermbomessage.mdentrysizeoptional"] = (static_cast<std::uint64_t>(message->md_entry_size_optional.get()) != 0x08000000000000000ULL ? canonical::number(message->md_entry_size_optional.get()) : canonical::absent());
            values[entry + ".payload.deleteordermbomessage.secondaryorderid"] = canonical::number(message->secondary_order_id.get());
            values[entry + ".payload.deleteordermbomessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
            values[entry + ".payload.deleteordermbomessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
        } else if (iterator.template_id == 52) {
            values[entry + ".payload"] = "packet.message.payload.massdeleteordersmbomessage";
            [[maybe_unused]] const auto* message = protocol::MassDeleteOrdersMboMessage::parse(iterator.message);
            values[entry + ".payload.massdeleteordersmbomessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.massdeleteordersmbomessage.mdupdateaction"] = canonical::number(message->md_update_action.get());
            values[entry + ".payload.massdeleteordersmbomessage.mdentrytype"] = canonical::text(canonical::character(message->md_entry_type.get()));
            values[entry + ".payload.massdeleteordersmbomessage.mdentrypositionno"] = canonical::number(message->md_entry_position_no.get());
            values[entry + ".payload.massdeleteordersmbomessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
            values[entry + ".payload.massdeleteordersmbomessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
        } else if (iterator.template_id == 53) {
            values[entry + ".payload"] = "packet.message.payload.trademessage";
            [[maybe_unused]] const auto* message = protocol::TradeMessage::parse(iterator.message);
            values[entry + ".payload.trademessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.trademessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.trademessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.trademessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.trademessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.trademessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.trademessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.trademessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.trademessage.tradingsessionid"] = canonical::number(message->trading_session_id.get());
            values[entry + ".payload.trademessage.tradecondition.openingprice"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.OpeningPrice()));
            values[entry + ".payload.trademessage.tradecondition.crossed"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.Crossed()));
            values[entry + ".payload.trademessage.tradecondition.lasttradeatthesameprice"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.LastTradeAtTheSamePrice()));
            values[entry + ".payload.trademessage.tradecondition.outofsequence"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.OutOfSequence()));
            values[entry + ".payload.trademessage.tradecondition.tradeonbehalf"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.TradeOnBehalf()));
            values[entry + ".payload.trademessage.tradecondition.regulartrade"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.RegularTrade()));
            values[entry + ".payload.trademessage.tradecondition.blocktrade"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.BlockTrade()));
            values[entry + ".payload.trademessage.mdfutureprice"] = canonical::scaled(message->md_future_price.integer(), -4);
            values[entry + ".payload.trademessage.mdentrysize"] = canonical::number(message->md_entry_size.get());
            values[entry + ".payload.trademessage.tradeid"] = canonical::number(message->trade_id.get());
            values[entry + ".payload.trademessage.mdentrybuyer"] = (static_cast<std::uint32_t>(message->md_entry_buyer.get()) != 0x0U ? canonical::number(message->md_entry_buyer.get()) : canonical::absent());
            values[entry + ".payload.trademessage.mdentryseller"] = (static_cast<std::uint32_t>(message->md_entry_seller.get()) != 0x0U ? canonical::number(message->md_entry_seller.get()) : canonical::absent());
            values[entry + ".payload.trademessage.tradedate"] = canonical::number(message->trade_date.get());
            values[entry + ".payload.trademessage.trdsubtype"] = (static_cast<std::uint8_t>(message->trd_sub_type.get()) != 0x0U ? canonical::number(message->trd_sub_type.get()) : canonical::absent());
            values[entry + ".payload.trademessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
            values[entry + ".payload.trademessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
        } else if (iterator.template_id == 54) {
            values[entry + ".payload"] = "packet.message.payload.forwardtrademessage";
            [[maybe_unused]] const auto* message = protocol::ForwardTradeMessage::parse(iterator.message);
            values[entry + ".payload.forwardtrademessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.forwardtrademessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.forwardtrademessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.forwardtrademessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.forwardtrademessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.forwardtrademessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.forwardtrademessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.forwardtrademessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.forwardtrademessage.tradingsessionid"] = canonical::number(message->trading_session_id.get());
            values[entry + ".payload.forwardtrademessage.tradecondition.openingprice"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.OpeningPrice()));
            values[entry + ".payload.forwardtrademessage.tradecondition.crossed"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.Crossed()));
            values[entry + ".payload.forwardtrademessage.tradecondition.lasttradeatthesameprice"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.LastTradeAtTheSamePrice()));
            values[entry + ".payload.forwardtrademessage.tradecondition.outofsequence"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.OutOfSequence()));
            values[entry + ".payload.forwardtrademessage.tradecondition.tradeonbehalf"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.TradeOnBehalf()));
            values[entry + ".payload.forwardtrademessage.tradecondition.regulartrade"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.RegularTrade()));
            values[entry + ".payload.forwardtrademessage.tradecondition.blocktrade"] = canonical::number(static_cast<std::uint64_t>(message->trade_condition.BlockTrade()));
            values[entry + ".payload.forwardtrademessage.mdfutureprice"] = canonical::scaled(message->md_future_price.integer(), -4);
            values[entry + ".payload.forwardtrademessage.mdentrysize"] = canonical::number(message->md_entry_size.get());
            values[entry + ".payload.forwardtrademessage.tradeid"] = canonical::number(message->trade_id.get());
            values[entry + ".payload.forwardtrademessage.mdentrybuyer"] = (static_cast<std::uint32_t>(message->md_entry_buyer.get()) != 0x0U ? canonical::number(message->md_entry_buyer.get()) : canonical::absent());
            values[entry + ".payload.forwardtrademessage.mdentryseller"] = (static_cast<std::uint32_t>(message->md_entry_seller.get()) != 0x0U ? canonical::number(message->md_entry_seller.get()) : canonical::absent());
            values[entry + ".payload.forwardtrademessage.tradedate"] = canonical::number(message->trade_date.get());
            values[entry + ".payload.forwardtrademessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
            values[entry + ".payload.forwardtrademessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
            values[entry + ".payload.forwardtrademessage.sellerdays"] = (static_cast<std::uint16_t>(message->seller_days.get()) != 0x0U ? canonical::number(message->seller_days.get()) : canonical::absent());
            values[entry + ".payload.forwardtrademessage.mdentryinterestrate"] = (static_cast<std::uint64_t>(message->md_entry_interest_rate.integer()) != 0x0ULL ? canonical::scaled(message->md_entry_interest_rate.integer(), -4) : canonical::absent());
            values[entry + ".payload.forwardtrademessage.trdsubtype"] = (static_cast<std::uint8_t>(message->trd_sub_type.get()) != 0x0U ? canonical::number(message->trd_sub_type.get()) : canonical::absent());
        } else if (iterator.template_id == 55) {
            values[entry + ".payload"] = "packet.message.payload.executionsummarymessage";
            [[maybe_unused]] const auto* message = protocol::ExecutionSummaryMessage::parse(iterator.message);
            values[entry + ".payload.executionsummarymessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.executionsummarymessage.aggressorside"] = canonical::number(message->aggressor_side.get());
            values[entry + ".payload.executionsummarymessage.lastpx"] = canonical::scaled(message->last_px.integer(), -4);
            values[entry + ".payload.executionsummarymessage.fillqty"] = canonical::number(message->fill_qty.get());
            values[entry + ".payload.executionsummarymessage.tradedhiddenqty"] = (static_cast<std::uint64_t>(message->traded_hidden_qty.get()) != 0x08000000000000000ULL ? canonical::number(message->traded_hidden_qty.get()) : canonical::absent());
            values[entry + ".payload.executionsummarymessage.cxlqty"] = (static_cast<std::uint64_t>(message->cxl_qty.get()) != 0x08000000000000000ULL ? canonical::number(message->cxl_qty.get()) : canonical::absent());
            values[entry + ".payload.executionsummarymessage.aggressortime"] = (static_cast<std::uint64_t>(message->aggressor_time.get()) != 0x0ULL ? canonical::number(message->aggressor_time.get()) : canonical::absent());
            values[entry + ".payload.executionsummarymessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
            values[entry + ".payload.executionsummarymessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
        } else if (iterator.template_id == 56) {
            values[entry + ".payload"] = "packet.message.payload.executionstatisticsmessage";
            [[maybe_unused]] const auto* message = protocol::ExecutionStatisticsMessage::parse(iterator.message);
            values[entry + ".payload.executionstatisticsmessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.executionstatisticsmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.executionstatisticsmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.executionstatisticsmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.executionstatisticsmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.executionstatisticsmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.executionstatisticsmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.executionstatisticsmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.executionstatisticsmessage.tradingsessionid"] = canonical::number(message->trading_session_id.get());
            values[entry + ".payload.executionstatisticsmessage.tradedate"] = canonical::number(message->trade_date.get());
            values[entry + ".payload.executionstatisticsmessage.tradevolume"] = canonical::number(message->trade_volume.get());
            values[entry + ".payload.executionstatisticsmessage.vwappx"] = (static_cast<std::uint64_t>(message->vwap_px.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->vwap_px.integer(), -4) : canonical::absent());
            values[entry + ".payload.executionstatisticsmessage.netchgprevday"] = (static_cast<std::uint64_t>(message->net_chg_prev_day.integer()) != 0x08000000000000000ULL ? canonical::scaled(message->net_chg_prev_day.integer(), -8) : canonical::absent());
            values[entry + ".payload.executionstatisticsmessage.numberoftrades"] = canonical::number(message->number_of_trades.get());
            values[entry + ".payload.executionstatisticsmessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
            values[entry + ".payload.executionstatisticsmessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
        } else if (iterator.template_id == 57) {
            values[entry + ".payload"] = "packet.message.payload.tradebustmessage";
            [[maybe_unused]] const auto* message = protocol::TradeBustMessage::parse(iterator.message);
            values[entry + ".payload.tradebustmessage.securityid"] = canonical::number(message->security_id.get());
            values[entry + ".payload.tradebustmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastTradeMsg()));
            values[entry + ".payload.tradebustmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastVolumeMsg()));
            values[entry + ".payload.tradebustmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastQuoteMsg()));
            values[entry + ".payload.tradebustmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastStatsMsg()));
            values[entry + ".payload.tradebustmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.LastImpliedMsg()));
            values[entry + ".payload.tradebustmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.RecoveryMsg()));
            values[entry + ".payload.tradebustmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message->match_event_indicator.EndOfEvent()));
            values[entry + ".payload.tradebustmessage.tradingsessionid"] = canonical::number(message->trading_session_id.get());
            values[entry + ".payload.tradebustmessage.mdfutureprice"] = canonical::scaled(message->md_future_price.integer(), -4);
            values[entry + ".payload.tradebustmessage.mdentrysize"] = canonical::number(message->md_entry_size.get());
            values[entry + ".payload.tradebustmessage.tradeid"] = canonical::number(message->trade_id.get());
            values[entry + ".payload.tradebustmessage.tradedate"] = canonical::number(message->trade_date.get());
            values[entry + ".payload.tradebustmessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message->md_entry_timestamp.get()) != 0x0ULL ? canonical::number(message->md_entry_timestamp.get()) : canonical::absent());
            values[entry + ".payload.tradebustmessage.rptseq"] = (static_cast<std::uint32_t>(message->rpt_seq.get()) != 0x0U ? canonical::number(message->rpt_seq.get()) : canonical::absent());
        } else if (iterator.template_id == 71) {
            values[entry + ".payload"] = "packet.message.payload.snapshotfullrefreshordersmbomessage";
            [[maybe_unused]] const auto* message = protocol::SnapshotFullRefreshOrdersMboMessage::parse(iterator.message);
            values[entry + ".payload.snapshotfullrefreshordersmbomessage.securityid"] = canonical::number(message->security_id.get());
        }
    }

    return values;
}

// Read each datagram of a sample with Modern and hold it to the model's values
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
    std::printf("== B3.B3Derivatives.BinaryUmdf.Sbe.v1.8 (modern values)\n");
    int failures = 0;
    failures += check("SecurityDefinitionMessage", "B3/B3Derivatives.BinaryUmdf.Sbe.v1.8/SecurityDefinitionMessage.pcap", "b3/b3derivatives/binaryumdf/sbe/v1.8/SecurityDefinitionMessage.values");
    failures += check("SequenceMessage", "B3/B3Derivatives.BinaryUmdf.Sbe.v1.8/SequenceMessage.pcap", "b3/b3derivatives/binaryumdf/sbe/v1.8/SequenceMessage.values");
    return failures == 0 ? 0 : 1;
}
