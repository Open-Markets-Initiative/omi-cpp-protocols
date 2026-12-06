// Siac.Cts.Output.Cta.v2.10: application/messages/FractionalConsolidatedEndOfDaySummaryMessage.hpp
#pragma once

#include "../../types/ParticipantId.hpp"
#include "../../structs/Timestamp1.hpp"
#include "../../types/MessageId.hpp"
#include "../../types/TransactionId.hpp"
#include "../../types/ParticipantReferenceNumber.hpp"
#include "../../types/SecuritySymbol.hpp"
#include "../../types/InstrumentType.hpp"
#include "../../types/LastParticipantId.hpp"
#include "../../types/PreviousClosePriceDate.hpp"
#include "../../types/LastPrice.hpp"
#include "../../types/HighPrice.hpp"
#include "../../types/LowPrice.hpp"
#include "../../types/FractionalTotalVolume.hpp"
#include "../../types/ShortSaleRestrictionIndicator.hpp"
#include "../../types/PrimaryListingMarketParticipantId.hpp"
#include "../../types/FinancialStatusIndicator.hpp"
#include "../../types/NumberOfParticipants.hpp"

namespace siac::cts::output::cta::v2_10 {

#pragma pack(push, 1)

// The Consolidated End of Day Summary messages are transmitted shortly before the "Goodnight" messages
struct FractionalConsolidatedEndOfDaySummaryMessage {

    ParticipantId participant_id;
    Timestamp1 timestamp_1;
    MessageId message_id;
    TransactionId transaction_id;
    ParticipantReferenceNumber participant_reference_number;
    SecuritySymbol security_symbol;
    InstrumentType instrument_type;
    LastParticipantId last_participant_id;
    PreviousClosePriceDate previous_close_price_date;
    LastPrice last_price;
    HighPrice high_price;
    LowPrice low_price;
    FractionalTotalVolume fractional_total_volume;
    ShortSaleRestrictionIndicator short_sale_restriction_indicator;
    PrimaryListingMarketParticipantId primary_listing_market_participant_id;
    FinancialStatusIndicator financial_status_indicator;
    NumberOfParticipants number_of_participants;

    // parse method
    static FractionalConsolidatedEndOfDaySummaryMessage* parse(std::byte* buffer) {
        return reinterpret_cast<FractionalConsolidatedEndOfDaySummaryMessage*>(buffer);
    }

    // parse method const
    static const FractionalConsolidatedEndOfDaySummaryMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const FractionalConsolidatedEndOfDaySummaryMessage*>(buffer);
    }
};

#pragma pack(pop)
}
