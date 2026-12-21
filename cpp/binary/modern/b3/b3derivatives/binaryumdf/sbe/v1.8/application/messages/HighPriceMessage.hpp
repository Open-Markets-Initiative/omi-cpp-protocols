// B3.B3Derivatives.BinaryUmdf.Sbe.v1.8: application/messages/HighPriceMessage.hpp
#pragma once

#include "../../types/SecurityId.hpp"
#include "../../bitfields/MatchEventIndicator.hpp"
#include "../../types/MdUpdateAction.hpp"
#include "../../types/TradeDate.hpp"
#include "../../types/MdFuturePrice.hpp"
#include "../../types/MdEntryTimestamp.hpp"
#include "../../types/RptSeq.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_8 {

#pragma pack(push, 1)

// HighPrice_24Message
struct HighPriceMessage {

    SecurityId security_id;
    MatchEventIndicator match_event_indicator;
    MdUpdateAction md_update_action;
    TradeDate trade_date;
    MdFuturePrice md_future_price;
    MdEntryTimestamp md_entry_timestamp;
    RptSeq rpt_seq;

    // parse method
    static HighPriceMessage* parse(std::byte* buffer) {
        return reinterpret_cast<HighPriceMessage*>(buffer);
    }

    // parse method const
    static const HighPriceMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const HighPriceMessage*>(buffer);
    }
};

#pragma pack(pop)
}
