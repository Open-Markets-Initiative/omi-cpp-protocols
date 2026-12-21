// B3.B3Derivatives.BinaryUmdf.Sbe.v2.1: application/messages/TheoreticalOpeningPriceMessage.hpp
#pragma once

#include "../../types/SecurityId.hpp"
#include "../../bitfields/MatchEventIndicator.hpp"
#include "../../types/MdUpdateAction.hpp"
#include "../../types/TradeDate.hpp"
#include "../../types/MdCorporateOffsetPriceOptional.hpp"
#include "../../types/MdEntrySizeOptional.hpp"
#include "../../types/MdEntryTimestamp.hpp"
#include "../../types/RptSeq.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v2_1 {

#pragma pack(push, 1)

// TheoreticalOpeningPrice_16Message
struct TheoreticalOpeningPriceMessage {

    SecurityId security_id;
    MatchEventIndicator match_event_indicator;
    MdUpdateAction md_update_action;
    TradeDate trade_date;
    MdCorporateOffsetPriceOptional md_corporate_offset_price_optional;
    MdEntrySizeOptional md_entry_size_optional;
    MdEntryTimestamp md_entry_timestamp;
    RptSeq rpt_seq;

    // parse method
    static TheoreticalOpeningPriceMessage* parse(std::byte* buffer) {
        return reinterpret_cast<TheoreticalOpeningPriceMessage*>(buffer);
    }

    // parse method const
    static const TheoreticalOpeningPriceMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const TheoreticalOpeningPriceMessage*>(buffer);
    }
};

#pragma pack(pop)
}
