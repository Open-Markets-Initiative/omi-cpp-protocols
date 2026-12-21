// B3.B3Derivatives.BinaryUmdf.Sbe.v1.9: application/messages/QuantityBandMessage.hpp
#pragma once

#include "../../types/SecurityId.hpp"
#include "../../bitfields/MatchEventIndicator.hpp"
#include "../../types/Offset9Padding3.hpp"
#include "../../types/AvgDailyTradedQty.hpp"
#include "../../types/MaxTradeVol.hpp"
#include "../../types/MdEntryTimestamp.hpp"
#include "../../types/RptSeq.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_9 {

#pragma pack(push, 1)

// QuantityBand_21Message
struct QuantityBandMessage {

    SecurityId security_id;
    MatchEventIndicator match_event_indicator;
    Offset9Padding3 offset_9_padding_3;
    AvgDailyTradedQty avg_daily_traded_qty;
    MaxTradeVol max_trade_vol;
    MdEntryTimestamp md_entry_timestamp;
    RptSeq rpt_seq;

    // parse method
    static QuantityBandMessage* parse(std::byte* buffer) {
        return reinterpret_cast<QuantityBandMessage*>(buffer);
    }

    // parse method const
    static const QuantityBandMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const QuantityBandMessage*>(buffer);
    }
};

#pragma pack(pop)
}
