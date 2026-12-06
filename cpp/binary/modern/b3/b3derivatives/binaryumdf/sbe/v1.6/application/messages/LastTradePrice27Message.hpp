// B3.B3Derivatives.BinaryUmdf.Sbe.v1.6: application/messages/LastTradePrice27Message.hpp
#pragma once

#include "../../types/SecurityId.hpp"
#include "../../bitfields/MatchEventIndicator.hpp"
#include "../../types/TradingSessionId.hpp"
#include "../../bitfields/TradeCondition.hpp"
#include "../../types/MdFuturePrice.hpp"
#include "../../types/MdEntrySize.hpp"
#include "../../types/TradeId.hpp"
#include "../../types/MdEntryBuyer.hpp"
#include "../../types/MdEntrySeller.hpp"
#include "../../types/TradeDate.hpp"
#include "../../types/MdEntryTimestamp.hpp"
#include "../../types/RptSeq.hpp"
#include "../../types/SellerDays.hpp"
#include "../../types/MdEntryInterestRate.hpp"
#include "../../types/TrdSubType.hpp"
#include "../../types/Padding3.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_6 {

#pragma pack(push, 1)

// LastTradePrice_27Message
struct LastTradePrice27Message {

    SecurityId security_id;
    MatchEventIndicator match_event_indicator;
    TradingSessionId trading_session_id;
    TradeCondition trade_condition;
    MdFuturePrice md_future_price;
    MdEntrySize md_entry_size;
    TradeId trade_id;
    MdEntryBuyer md_entry_buyer;
    MdEntrySeller md_entry_seller;
    TradeDate trade_date;
    MdEntryTimestamp md_entry_timestamp;
    RptSeq rpt_seq;
    SellerDays seller_days;
    MdEntryInterestRate md_entry_interest_rate;
    TrdSubType trd_sub_type;
    Padding3 padding_3;

    // parse method
    static LastTradePrice27Message* parse(std::byte* buffer) {
        return reinterpret_cast<LastTradePrice27Message*>(buffer);
    }

    // parse method const
    static const LastTradePrice27Message* parse(const std::byte* buffer) {
        return reinterpret_cast<const LastTradePrice27Message*>(buffer);
    }
};

#pragma pack(pop)
}
