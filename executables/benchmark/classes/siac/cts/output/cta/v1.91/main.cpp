// Siac.Cts.Output.Cta.v1.91: main.cpp
// Siac.Cts.Output.Cta.v1.91 benchmark, through the Classes Packet: every value it reads from every message of the simulated
// sequence (tests/simulated/siac/cts/output/cta/v1.91.pcap), folded into a checksum and timed by executables/benchmark/Benchmark.hpp.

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
#include "cpp/binary/classes/siac/cts/output/cta/v1.91/definitions.hpp"

namespace protocol = ::siac::cts::output::cta::v1_91;

namespace {

// The values the Classes Packet decodes from one datagram, folded into a checksum. A datagram it cannot
// decode is a value the model never reads, so the benchmark refuses to time it.
std::uint64_t read(const packet::Frame& frame) {
    std::uint64_t checksum = 0;
    protocol::Packet packet;

    try {
        packet.decode(frame.payload, frame.payload_len);
    } catch (const protocol::DecodeError& error) {
        throw;
        return checksum;
    }

    checksum += bench::digest(packet.block_header().version());
    checksum += bench::digest(packet.block_header().block_size());
    checksum += bench::digest(packet.block_header().data_feed_indicator());
    checksum += bench::digest(packet.block_header().retransmission_indicator());
    checksum += bench::digest(packet.block_header().block_sequence_number());
    checksum += bench::digest(packet.block_header().messages_in_block());
    checksum += bench::digest(packet.block_header().sip_block_timestamp().seconds());
    checksum += bench::digest(packet.block_header().sip_block_timestamp().nanoseconds());
    checksum += bench::digest(packet.block_header().block_checksum());

    std::size_t index = 0;

    for (const auto& each : packet.frames()) {
        checksum += index++;
        checksum += bench::digest(each.message_length());
        checksum += bench::digest(each.message_category());

        if (const auto* message = dynamic_cast<const protocol::AdministrativeMessage*>(each.message())) {
            checksum += bench::digest((*message).administrative_message_type());
            if (const auto* message_2 = dynamic_cast<const protocol::StartOfEndOfDaySummaryMessage*>(message->administrative_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
            } else if (const auto* message_2 = dynamic_cast<const protocol::EndOfEndOfDaySummaryMessage*>(message->administrative_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
            } else if (const auto* message_2 = dynamic_cast<const protocol::StartOfStartOfDaySummaryMessage*>(message->administrative_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
            } else if (const auto* message_2 = dynamic_cast<const protocol::EndOfStartOfDaySummaryMessage*>(message->administrative_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
            } else if (const auto* message_2 = dynamic_cast<const protocol::AdministrativeUnformattedMessage*>(message->administrative_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).text());
            }
        } else if (const auto* message = dynamic_cast<const protocol::ControlMessage*>(each.message())) {
            checksum += bench::digest((*message).control_message_type());
            if (const auto* message_2 = dynamic_cast<const protocol::StartOfDayMessage*>(message->control_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
            } else if (const auto* message_2 = dynamic_cast<const protocol::ResetBlockSequenceNumberMessage*>(message->control_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
            } else if (const auto* message_2 = dynamic_cast<const protocol::StartOfTestCycleMessage*>(message->control_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
            } else if (const auto* message_2 = dynamic_cast<const protocol::EndOfTestCycleMessage*>(message->control_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
            } else if (const auto* message_2 = dynamic_cast<const protocol::DisasterRecoveryDataCenterActivationMessage*>(message->control_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
            } else if (const auto* message_2 = dynamic_cast<const protocol::LineIntegrityMessage*>(message->control_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
            } else if (const auto* message_2 = dynamic_cast<const protocol::EndOfDayMessage*>(message->control_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
            }
        } else if (const auto* message = dynamic_cast<const protocol::IndicesMessage*>(each.message())) {
            checksum += bench::digest((*message).indices_message_type());
            if (const auto* message_2 = dynamic_cast<const protocol::IndexMessage*>(message->indices_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).index_symbol());
                checksum += bench::digest((*message_2).index_value().mantissa());
            } else if (const auto* message_2 = dynamic_cast<const protocol::BidAndOfferIndexMessage*>(message->indices_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).index_symbol());
                checksum += bench::digest((*message_2).bid_index_value().mantissa());
                checksum += bench::digest((*message_2).offer_index_value().mantissa());
            }
        } else if (const auto* message = dynamic_cast<const protocol::MarketStatusMessage*>(each.message())) {
            checksum += bench::digest((*message).market_status_message_type());
            if (const auto* message_2 = dynamic_cast<const protocol::MarketWideCircuitBreakerDeclineLevelStatusMessage*>(message->market_status_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).mwcb_level_1().mantissa());
                checksum += bench::digest((*message_2).mwcb_level_2().mantissa());
                checksum += bench::digest((*message_2).mwcb_level_3().mantissa());
            } else if (const auto* message_2 = dynamic_cast<const protocol::MarketWideCircuitBreakerStatusMessage*>(message->market_status_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).market_wide_circuit_breaker_level_indicator());
            } else if (const auto* message_2 = dynamic_cast<const protocol::ApproximateAdjustedVolumeMarketCenterMessage*>(message->market_status_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).number_of_participants());
            } else if (const auto* message_2 = dynamic_cast<const protocol::ApproximateTradesAndTotalDollarValueMessage*>(message->market_status_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).total_trades());
                checksum += bench::digest((*message_2).dollar_value().mantissa());
            } else if (const auto* message_2 = dynamic_cast<const protocol::CrossingSessionSummaryMessage*>(message->market_status_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).crossing_session_i_total_trades_volume());
                checksum += bench::digest((*message_2).crossing_session_ii_dollar_value().mantissa());
                checksum += bench::digest((*message_2).crossing_session_ii_total_trades_volume());
            }
        } else if (const auto* message = dynamic_cast<const protocol::PriorDayMessage*>(each.message())) {
            checksum += bench::digest((*message).prior_day_message_type());
            if (const auto* message_2 = dynamic_cast<const protocol::PriorDayTradeCorrectionMessage*>(message->prior_day_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).security_symbol());
                checksum += bench::digest((*message_2).instrument_type());
                checksum += bench::digest((*message_2).corrected_trade().sale_conditions().category_1());
                checksum += bench::digest((*message_2).corrected_trade().sale_conditions().category_2());
                checksum += bench::digest((*message_2).corrected_trade().sale_conditions().category_3());
                checksum += bench::digest((*message_2).corrected_trade().sale_conditions().category_4());
                checksum += bench::digest((*message_2).corrected_trade().trade_price_long().mantissa());
                checksum += bench::digest((*message_2).corrected_trade().trade_volume_long());
                checksum += bench::digest((*message_2).corrected_trade().sellers_sale_days());
                checksum += bench::digest((*message_2).corrected_trade().stop_stock_indicator());
                checksum += bench::digest((*message_2).corrected_trade().trade_through_exempt_indicator());
                checksum += bench::digest((*message_2).corrected_trade().short_sale_restriction_indicator());
                checksum += bench::digest((*message_2).corrected_trade().prior_day_trade_date_and_time().seconds());
                checksum += bench::digest((*message_2).corrected_trade().prior_day_trade_date_and_time().nanoseconds());
                checksum += bench::digest((*message_2).trade_reporting_facility_id());
                checksum += bench::digest((*message_2).original_trade().sale_conditions().category_1());
                checksum += bench::digest((*message_2).original_trade().sale_conditions().category_2());
                checksum += bench::digest((*message_2).original_trade().sale_conditions().category_3());
                checksum += bench::digest((*message_2).original_trade().sale_conditions().category_4());
                checksum += bench::digest((*message_2).original_trade().trade_price_long().mantissa());
                checksum += bench::digest((*message_2).original_trade().trade_volume_long());
                checksum += bench::digest((*message_2).original_trade().sellers_sale_days());
                checksum += bench::digest((*message_2).original_trade().stop_stock_indicator());
                checksum += bench::digest((*message_2).original_trade().trade_through_exempt_indicator());
                checksum += bench::digest((*message_2).original_trade().short_sale_restriction_indicator());
                checksum += bench::digest((*message_2).original_trade().prior_day_trade_date_and_time().seconds());
                checksum += bench::digest((*message_2).original_trade().prior_day_trade_date_and_time().nanoseconds());
            } else if (const auto* message_2 = dynamic_cast<const protocol::PriorDayTradeMessage*>(message->prior_day_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).security_symbol());
                checksum += bench::digest((*message_2).instrument_type());
                checksum += bench::digest((*message_2).sale_conditions().category_1());
                checksum += bench::digest((*message_2).sale_conditions().category_2());
                checksum += bench::digest((*message_2).sale_conditions().category_3());
                checksum += bench::digest((*message_2).sale_conditions().category_4());
                checksum += bench::digest((*message_2).trade_price().mantissa());
                checksum += bench::digest((*message_2).trade_volume());
                checksum += bench::digest((*message_2).sellers_sale_days());
                checksum += bench::digest((*message_2).stop_stock_indicator());
                checksum += bench::digest((*message_2).trade_through_exempt_indicator());
                checksum += bench::digest((*message_2).short_sale_restriction_indicator());
                checksum += bench::digest((*message_2).trade_reporting_facility_id());
                checksum += bench::digest((*message_2).prior_day_trade_date_and_time().seconds());
                checksum += bench::digest((*message_2).prior_day_trade_date_and_time().nanoseconds());
            } else if (const auto* message_2 = dynamic_cast<const protocol::PriorDayTradeCancelErrorMessage*>(message->prior_day_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).security_symbol());
                checksum += bench::digest((*message_2).instrument_type());
                checksum += bench::digest((*message_2).sale_conditions().category_1());
                checksum += bench::digest((*message_2).sale_conditions().category_2());
                checksum += bench::digest((*message_2).sale_conditions().category_3());
                checksum += bench::digest((*message_2).sale_conditions().category_4());
                checksum += bench::digest((*message_2).trade_price().mantissa());
                checksum += bench::digest((*message_2).trade_volume());
                checksum += bench::digest((*message_2).sellers_sale_days());
                checksum += bench::digest((*message_2).stop_stock_indicator());
                checksum += bench::digest((*message_2).trade_through_exempt_indicator());
                checksum += bench::digest((*message_2).short_sale_restriction_indicator());
                checksum += bench::digest((*message_2).trade_reporting_facility_id());
                checksum += bench::digest((*message_2).prior_day_trade_date_and_time().seconds());
                checksum += bench::digest((*message_2).prior_day_trade_date_and_time().nanoseconds());
                checksum += bench::digest((*message_2).cancel_error_action());
            }
        } else if (const auto* message = dynamic_cast<const protocol::SummaryMessage*>(each.message())) {
            checksum += bench::digest((*message).summary_message_type());
            if (const auto* message_2 = dynamic_cast<const protocol::ConsolidatedStartOfDaySummaryMessage*>(message->summary_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).security_symbol());
                checksum += bench::digest((*message_2).instrument_type());
                checksum += bench::digest((*message_2).summary_participant_id());
                checksum += ((*message_2).previous_close_price_date().has_value() ? bench::digest((*(*message_2).previous_close_price_date())) : std::uint64_t{0});
                checksum += bench::digest((*message_2).previous_close_price().mantissa());
                checksum += bench::digest((*message_2).short_sale_restriction_indicator());
                checksum += bench::digest((*message_2).primary_listing_market_participant_id());
                checksum += bench::digest((*message_2).financial_status_indicator());
                checksum += bench::digest((*message_2).number_of_participants());
            } else if (const auto* message_2 = dynamic_cast<const protocol::ParticipantStartOfDaySummaryMessage*>(message->summary_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).security_symbol());
                checksum += bench::digest((*message_2).instrument_type());
                checksum += bench::digest((*message_2).summary_participant_id());
                checksum += ((*message_2).previous_close_price_date().has_value() ? bench::digest((*(*message_2).previous_close_price_date())) : std::uint64_t{0});
                checksum += bench::digest((*message_2).previous_close_price().mantissa());
            } else if (const auto* message_2 = dynamic_cast<const protocol::ConsolidatedEndOfDaySummaryMessage*>(message->summary_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).security_symbol());
                checksum += bench::digest((*message_2).instrument_type());
                checksum += bench::digest((*message_2).last_participant_id());
                checksum += ((*message_2).previous_close_price_date().has_value() ? bench::digest((*(*message_2).previous_close_price_date())) : std::uint64_t{0});
                checksum += bench::digest((*message_2).last_price().mantissa());
                checksum += bench::digest((*message_2).high_price().mantissa());
                checksum += bench::digest((*message_2).low_price().mantissa());
                checksum += bench::digest((*message_2).total_volume());
                checksum += bench::digest((*message_2).short_sale_restriction_indicator());
                checksum += bench::digest((*message_2).primary_listing_market_participant_id());
                checksum += bench::digest((*message_2).financial_status_indicator());
                checksum += bench::digest((*message_2).number_of_participants());
            } else if (const auto* message_2 = dynamic_cast<const protocol::ParticipantEndOfDaySummaryMessage*>(message->summary_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).security_symbol());
                checksum += bench::digest((*message_2).instrument_type());
                checksum += bench::digest((*message_2).summary_participant_id());
                checksum += ((*message_2).previous_close_price_date().has_value() ? bench::digest((*(*message_2).previous_close_price_date())) : std::uint64_t{0});
                checksum += bench::digest((*message_2).last_price().mantissa());
                checksum += bench::digest((*message_2).high_price().mantissa());
                checksum += bench::digest((*message_2).low_price().mantissa());
                checksum += bench::digest((*message_2).open_price().mantissa());
                checksum += bench::digest((*message_2).total_volume());
                checksum += bench::digest((*message_2).tick());
            }
        } else if (const auto* message = dynamic_cast<const protocol::TradeMessage*>(each.message())) {
            checksum += bench::digest((*message).trade_message_type());
            if (const auto* message_2 = dynamic_cast<const protocol::AuctionStatusMessage*>(message->trade_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).security_symbol());
                checksum += bench::digest((*message_2).instrument_type());
                checksum += bench::digest((*message_2).auction_collar_reference_price().mantissa());
                checksum += bench::digest((*message_2).auction_collar_upper_threshold_price().mantissa());
                checksum += bench::digest((*message_2).auction_collar_lower_threshold_price().mantissa());
                checksum += bench::digest((*message_2).number_of_extensions());
                checksum += bench::digest((*message_2).short_sale_restriction_indicator());
                checksum += bench::digest((*message_2).primary_listing_market_participant_id());
                checksum += bench::digest((*message_2).financial_status_indicator());
                checksum += bench::digest((*message_2).future_use());
            } else if (const auto* message_2 = dynamic_cast<const protocol::TradeCorrectionMessage*>(message->trade_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).security_symbol());
                checksum += bench::digest((*message_2).instrument_type());
                checksum += bench::digest((*message_2).corrected_trade().sale_conditions().category_1());
                checksum += bench::digest((*message_2).corrected_trade().sale_conditions().category_2());
                checksum += bench::digest((*message_2).corrected_trade().sale_conditions().category_3());
                checksum += bench::digest((*message_2).corrected_trade().sale_conditions().category_4());
                checksum += bench::digest((*message_2).corrected_trade().trade_price_long().mantissa());
                checksum += bench::digest((*message_2).corrected_trade().trade_volume_long());
                checksum += bench::digest((*message_2).corrected_trade().sellers_sale_days());
                checksum += bench::digest((*message_2).corrected_trade().stop_stock_indicator());
                checksum += bench::digest((*message_2).corrected_trade().trade_through_exempt_indicator());
                checksum += bench::digest((*message_2).corrected_trade().short_sale_restriction_indicator());
                checksum += bench::digest((*message_2).corrected_trade().prior_day_trade_date_and_time().seconds());
                checksum += bench::digest((*message_2).corrected_trade().prior_day_trade_date_and_time().nanoseconds());
                checksum += bench::digest((*message_2).trade_reporting_facility_id());
                checksum += bench::digest((*message_2).timestamp_2().seconds());
                checksum += bench::digest((*message_2).timestamp_2().nanoseconds());
                checksum += bench::digest((*message_2).original_participant_reference_number());
                checksum += bench::digest((*message_2).original_trade().sale_conditions().category_1());
                checksum += bench::digest((*message_2).original_trade().sale_conditions().category_2());
                checksum += bench::digest((*message_2).original_trade().sale_conditions().category_3());
                checksum += bench::digest((*message_2).original_trade().sale_conditions().category_4());
                checksum += bench::digest((*message_2).original_trade().trade_price_long().mantissa());
                checksum += bench::digest((*message_2).original_trade().trade_volume_long());
                checksum += bench::digest((*message_2).original_trade().sellers_sale_days());
                checksum += bench::digest((*message_2).original_trade().stop_stock_indicator());
                checksum += bench::digest((*message_2).original_trade().trade_through_exempt_indicator());
                checksum += bench::digest((*message_2).original_trade().short_sale_restriction_indicator());
                checksum += bench::digest((*message_2).original_trade().prior_day_trade_date_and_time().seconds());
                checksum += bench::digest((*message_2).original_trade().prior_day_trade_date_and_time().nanoseconds());
                checksum += bench::digest((*message_2).primary_listing_market_participant_id());
                checksum += bench::digest((*message_2).financial_status_indicator());
                checksum += ((*message_2).consolidated_data().previous_close_price_date().has_value() ? bench::digest((*(*message_2).consolidated_data().previous_close_price_date())) : std::uint64_t{0});
                checksum += bench::digest((*message_2).consolidated_data().last_participant_id());
                checksum += bench::digest((*message_2).consolidated_data().last_price().mantissa());
                checksum += bench::digest((*message_2).consolidated_data().high_price().mantissa());
                checksum += bench::digest((*message_2).consolidated_data().low_price().mantissa());
                checksum += bench::digest((*message_2).consolidated_data().total_volume());
                checksum += bench::digest((*message_2).consolidated_data().tick());
                checksum += ((*message_2).participant_data().previous_close_price_date().has_value() ? bench::digest((*(*message_2).participant_data().previous_close_price_date())) : std::uint64_t{0});
                checksum += bench::digest((*message_2).participant_data().last_participant_id());
                checksum += bench::digest((*message_2).participant_data().last_price().mantissa());
                checksum += bench::digest((*message_2).participant_data().high_price().mantissa());
                checksum += bench::digest((*message_2).participant_data().low_price().mantissa());
                checksum += bench::digest((*message_2).participant_data().total_volume());
                checksum += bench::digest((*message_2).participant_data().tick());
            } else if (const auto* message_2 = dynamic_cast<const protocol::LongTradeMessage*>(message->trade_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).security_symbol());
                checksum += bench::digest((*message_2).instrument_type());
                checksum += bench::digest((*message_2).sale_conditions().category_1());
                checksum += bench::digest((*message_2).sale_conditions().category_2());
                checksum += bench::digest((*message_2).sale_conditions().category_3());
                checksum += bench::digest((*message_2).sale_conditions().category_4());
                checksum += bench::digest((*message_2).trade_price().mantissa());
                checksum += bench::digest((*message_2).trade_volume());
                checksum += bench::digest((*message_2).sellers_sale_days());
                checksum += bench::digest((*message_2).stop_stock_indicator());
                checksum += bench::digest((*message_2).trade_through_exempt_indicator());
                checksum += bench::digest((*message_2).trade_reporting_facility_id());
                checksum += bench::digest((*message_2).timestamp_2().seconds());
                checksum += bench::digest((*message_2).timestamp_2().nanoseconds());
                checksum += bench::digest((*message_2).short_sale_restriction_indicator());
                checksum += bench::digest((*message_2).primary_listing_market_participant_id());
                checksum += bench::digest((*message_2).financial_status_indicator());
                checksum += bench::digest((*message_2).held_trade_indicator());
                checksum += bench::digest((*message_2).consolidated_high_low_last_indicator());
                checksum += bench::digest((*message_2).participant_open_high_low_last_indicator());
            } else if (const auto* message_2 = dynamic_cast<const protocol::TradingStatusMessage*>(message->trade_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).security_symbol());
                checksum += bench::digest((*message_2).instrument_type());
                checksum += bench::digest((*message_2).last_price().mantissa());
                checksum += bench::digest((*message_2).high_indication_price_upper_limit_price_band().mantissa());
                checksum += bench::digest((*message_2).low_indication_price_lower_limit_price_band().mantissa());
                checksum += bench::digest((*message_2).buy_volume());
                checksum += bench::digest((*message_2).sell_volume());
                checksum += bench::digest((*message_2).security_status());
                checksum += bench::digest((*message_2).halt_reason());
                checksum += bench::digest((*message_2).short_sale_restriction_indicator());
                checksum += bench::digest((*message_2).primary_listing_market_participant_id());
                checksum += bench::digest((*message_2).financial_status_indicator());
                checksum += bench::digest((*message_2).limit_up_limit_down_indicator());
            } else if (const auto* message_2 = dynamic_cast<const protocol::ShortTradeMessage*>(message->trade_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).security_symbol_short());
                checksum += bench::digest((*message_2).sale_condition());
                checksum += bench::digest((*message_2).sale_condition_category());
                checksum += bench::digest((*message_2).trade_price_short().mantissa());
                checksum += bench::digest((*message_2).trade_volume_short());
                checksum += bench::digest((*message_2).primary_listing_market_participant_id());
                checksum += bench::digest((*message_2).consolidated_high_low_last_indicator());
                checksum += bench::digest((*message_2).participant_open_high_low_last_indicator());
            } else if (const auto* message_2 = dynamic_cast<const protocol::TradeCancelErrorMessage*>(message->trade_message_payload())) {
                checksum += bench::digest((*message_2).participant_id());
                checksum += bench::digest((*message_2).timestamp_1().seconds());
                checksum += bench::digest((*message_2).timestamp_1().nanoseconds());
                checksum += bench::digest((*message_2).message_id());
                checksum += bench::digest((*message_2).transaction_id());
                checksum += bench::digest((*message_2).participant_reference_number());
                checksum += bench::digest((*message_2).security_symbol());
                checksum += bench::digest((*message_2).instrument_type());
                checksum += bench::digest((*message_2).sale_conditions().category_1());
                checksum += bench::digest((*message_2).sale_conditions().category_2());
                checksum += bench::digest((*message_2).sale_conditions().category_3());
                checksum += bench::digest((*message_2).sale_conditions().category_4());
                checksum += bench::digest((*message_2).trade_price().mantissa());
                checksum += bench::digest((*message_2).trade_volume());
                checksum += bench::digest((*message_2).sellers_sale_days());
                checksum += bench::digest((*message_2).stop_stock_indicator());
                checksum += bench::digest((*message_2).trade_through_exempt_indicator());
                checksum += bench::digest((*message_2).trade_reporting_facility_id());
                checksum += bench::digest((*message_2).original_participant_reference_number());
                checksum += bench::digest((*message_2).timestamp_2().seconds());
                checksum += bench::digest((*message_2).timestamp_2().nanoseconds());
                checksum += bench::digest((*message_2).cancel_error_action());
                checksum += bench::digest((*message_2).short_sale_restriction_indicator());
                checksum += bench::digest((*message_2).primary_listing_market_participant_id());
                checksum += bench::digest((*message_2).financial_status_indicator());
                checksum += ((*message_2).consolidated_data().previous_close_price_date().has_value() ? bench::digest((*(*message_2).consolidated_data().previous_close_price_date())) : std::uint64_t{0});
                checksum += bench::digest((*message_2).consolidated_data().last_participant_id());
                checksum += bench::digest((*message_2).consolidated_data().last_price().mantissa());
                checksum += bench::digest((*message_2).consolidated_data().high_price().mantissa());
                checksum += bench::digest((*message_2).consolidated_data().low_price().mantissa());
                checksum += bench::digest((*message_2).consolidated_data().total_volume());
                checksum += bench::digest((*message_2).consolidated_data().tick());
                checksum += ((*message_2).participant_data().previous_close_price_date().has_value() ? bench::digest((*(*message_2).participant_data().previous_close_price_date())) : std::uint64_t{0});
                checksum += bench::digest((*message_2).participant_data().last_participant_id());
                checksum += bench::digest((*message_2).participant_data().last_price().mantissa());
                checksum += bench::digest((*message_2).participant_data().high_price().mantissa());
                checksum += bench::digest((*message_2).participant_data().low_price().mantissa());
                checksum += bench::digest((*message_2).participant_data().total_volume());
                checksum += bench::digest((*message_2).participant_data().tick());
            }
        }
    }

    return checksum;
}

}

int main(int argc, char** argv) {
    // read named through a call, as POSIX declares a read of its own
    return bench::run("Siac.Cts.Output.Cta.v1.91", "classes", argc, argv, [](const packet::Frame& frame) { return read(frame); });
}
