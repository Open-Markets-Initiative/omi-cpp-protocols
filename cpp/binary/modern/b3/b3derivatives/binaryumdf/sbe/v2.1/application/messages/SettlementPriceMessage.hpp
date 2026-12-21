// B3.B3Derivatives.BinaryUmdf.Sbe.v2.1: application/messages/SettlementPriceMessage.hpp
#pragma once

#include "../../types/SecurityId.hpp"
#include "../../bitfields/MatchEventIndicator.hpp"
#include "../../types/Offset9Padding1.hpp"
#include "../../types/TradeDate.hpp"
#include "../../types/MdFuturePrice.hpp"
#include "../../types/MdEntryTimestamp.hpp"
#include "../../types/OpenCloseSettlFlag.hpp"
#include "../../types/PriceType.hpp"
#include "../../types/SettlPriceType.hpp"
#include "../../types/RptSeq.hpp"
#include "../../types/Padding1.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v2_1 {

#pragma pack(push, 1)

// SettlementPrice_28Message
struct SettlementPriceMessage {

    SecurityId security_id;
    MatchEventIndicator match_event_indicator;
    Offset9Padding1 offset_9_padding_1;
    TradeDate trade_date;
    MdFuturePrice md_future_price;
    MdEntryTimestamp md_entry_timestamp;
    OpenCloseSettlFlag open_close_settl_flag;
    PriceType price_type;
    SettlPriceType settl_price_type;
    RptSeq rpt_seq;
    Padding1 padding_1;

    // parse method
    static SettlementPriceMessage* parse(std::byte* buffer) {
        return reinterpret_cast<SettlementPriceMessage*>(buffer);
    }

    // parse method const
    static const SettlementPriceMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const SettlementPriceMessage*>(buffer);
    }
};

#pragma pack(pop)
}
