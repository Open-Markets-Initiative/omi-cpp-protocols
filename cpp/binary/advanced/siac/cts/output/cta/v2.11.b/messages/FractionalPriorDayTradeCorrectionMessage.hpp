// Siac.Cts.Output.Cta.v2.11.b: messages/FractionalPriorDayTradeCorrectionMessage.hpp
#pragma once

#include <cstddef>
#include "../types/ParticipantId.hpp"
#include "../structs/Timestamp1.hpp"
#include "../types/MessageId.hpp"
#include "../types/TransactionId.hpp"
#include "../types/ParticipantReferenceNumber.hpp"
#include "../types/SecuritySymbol.hpp"
#include "../types/InstrumentType.hpp"
#include "../types/CorrectedSaleCondition.hpp"
#include "../types/CorrectedTradePrice.hpp"
#include "../types/CorrectedFractionalTradeVolume.hpp"
#include "../types/CorrectedSellersSaleDays.hpp"
#include "../types/CorrectedStopStockIndicator.hpp"
#include "../types/CorrectedTradeThroughExemptIndicator.hpp"
#include "../types/CorrectedShortSaleRestrictionIndicator.hpp"
#include "../types/CorrectedPriorDayTradeDateAndTimeOptional.hpp"
#include "../types/TradeReportingFacilityId.hpp"
#include "../types/OriginalSaleCondition.hpp"
#include "../types/OriginalTradePrice.hpp"
#include "../types/OriginalFractionalTradeVolume.hpp"
#include "../types/OriginalSellersSaleDays.hpp"
#include "../types/OriginalStopStockIndicator.hpp"
#include "../types/OriginalTradeThroughExemptIndicator.hpp"
#include "../types/OriginalShortSaleRestrictionIndicator.hpp"
#include "../types/OriginalPriorDayTradeDateAndTimeOptional.hpp"
#include "../types/MessageLength.hpp"
#include "../types/MessageCategory.hpp"
#include "../types/PriorDayMessageType.hpp"

namespace siac::cts::output::cta::v2_11_b {

namespace cta_output = ::siac::cts::output::cta::v2_11_b;

#pragma pack(push, 1)

// Fractional Prior Day Trade Correction Message
struct fractional_prior_day_trade_correction_message {

    struct fields_type {
        cta_output::participant_id participant_id;
        cta_output::timestamp_1 timestamp_1;
        cta_output::message_id message_id;
        cta_output::transaction_id transaction_id;
        cta_output::participant_reference_number participant_reference_number;
        cta_output::security_symbol security_symbol;
        cta_output::instrument_type instrument_type;
        cta_output::corrected_sale_condition corrected_sale_condition;
        cta_output::corrected_trade_price corrected_trade_price;
        cta_output::corrected_fractional_trade_volume corrected_fractional_trade_volume;
        cta_output::corrected_sellers_sale_days corrected_sellers_sale_days;
        cta_output::corrected_stop_stock_indicator corrected_stop_stock_indicator;
        cta_output::corrected_trade_through_exempt_indicator corrected_trade_through_exempt_indicator;
        cta_output::corrected_short_sale_restriction_indicator corrected_short_sale_restriction_indicator;
        cta_output::corrected_prior_day_trade_date_and_time_optional corrected_prior_day_trade_date_and_time;
        cta_output::trade_reporting_facility_id trade_reporting_facility_id;
        cta_output::original_sale_condition original_sale_condition;
        cta_output::original_trade_price original_trade_price;
        cta_output::original_fractional_trade_volume original_fractional_trade_volume;
        cta_output::original_sellers_sale_days original_sellers_sale_days;
        cta_output::original_stop_stock_indicator original_stop_stock_indicator;
        cta_output::original_trade_through_exempt_indicator original_trade_through_exempt_indicator;
        cta_output::original_short_sale_restriction_indicator original_short_sale_restriction_indicator;
        cta_output::original_prior_day_trade_date_and_time_optional original_prior_day_trade_date_and_time;
    };

    // Transport framing: message size precedes the SBE header on the wire
    cta_output::message_length message_length;
    cta_output::message_category message_category = cta_output::message_category::enum_type::prior_day;
    cta_output::prior_day_message_type prior_day_message_type = cta_output::prior_day_message_type::enum_type::fractional_prior_day_trade_correction;

    fields_type fields;

    // parse method
    static fractional_prior_day_trade_correction_message* parse(std::byte* buffer) {
        return reinterpret_cast<fractional_prior_day_trade_correction_message*>(buffer);
    }

    // parse method const
    static const fractional_prior_day_trade_correction_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const fractional_prior_day_trade_correction_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, participant_id) == 0, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::participant_id");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, timestamp_1) == 1, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::timestamp_1");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, message_id) == 9, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::message_id");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, transaction_id) == 10, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::transaction_id");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, participant_reference_number) == 14, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::participant_reference_number");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, security_symbol) == 22, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::security_symbol");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, instrument_type) == 33, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::instrument_type");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, corrected_sale_condition) == 34, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::corrected_sale_condition");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, corrected_trade_price) == 38, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::corrected_trade_price");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, corrected_fractional_trade_volume) == 46, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::corrected_fractional_trade_volume");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, corrected_sellers_sale_days) == 54, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::corrected_sellers_sale_days");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, corrected_stop_stock_indicator) == 55, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::corrected_stop_stock_indicator");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, corrected_trade_through_exempt_indicator) == 56, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::corrected_trade_through_exempt_indicator");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, corrected_short_sale_restriction_indicator) == 57, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::corrected_short_sale_restriction_indicator");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, corrected_prior_day_trade_date_and_time) == 58, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::corrected_prior_day_trade_date_and_time");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, trade_reporting_facility_id) == 66, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::trade_reporting_facility_id");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, original_sale_condition) == 67, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::original_sale_condition");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, original_trade_price) == 71, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::original_trade_price");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, original_fractional_trade_volume) == 79, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::original_fractional_trade_volume");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, original_sellers_sale_days) == 87, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::original_sellers_sale_days");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, original_stop_stock_indicator) == 88, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::original_stop_stock_indicator");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, original_trade_through_exempt_indicator) == 89, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::original_trade_through_exempt_indicator");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, original_short_sale_restriction_indicator) == 90, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::original_short_sale_restriction_indicator");
static_assert(offsetof(fractional_prior_day_trade_correction_message::fields_type, original_prior_day_trade_date_and_time) == 91, "unexpected offset of fractional_prior_day_trade_correction_message::fields_type::original_prior_day_trade_date_and_time");
static_assert(sizeof(fractional_prior_day_trade_correction_message::fields_type) == 99, "unexpected sizeof fractional_prior_day_trade_correction_message::fields_type");
static_assert(sizeof(fractional_prior_day_trade_correction_message) == sizeof(cta_output::message_length) + sizeof(cta_output::message_category) + sizeof(cta_output::prior_day_message_type) + 99, "unexpected sizeof fractional_prior_day_trade_correction_message");

#pragma pack(pop)
}
