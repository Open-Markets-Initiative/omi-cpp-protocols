// B3.B3Derivatives.BinaryUmdf.Sbe.v1.9: application/messages/ExecutionStatisticsMessage.hpp
#pragma once

#include "../../types/SecurityId.hpp"
#include "../../bitfields/MatchEventIndicator.hpp"
#include "../../types/TradingSessionId.hpp"
#include "../../types/TradeDate.hpp"
#include "../../types/TradeVolume.hpp"
#include "../../types/VwapPx.hpp"
#include "../../types/NetChgPrevDay.hpp"
#include "../../types/NumberOfTrades.hpp"
#include "../../types/MdEntryTimestamp.hpp"
#include "../../types/RptSeq.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_9 {

#pragma pack(push, 1)

// ExecutionStatistics_56Message
struct ExecutionStatisticsMessage {

    SecurityId security_id;
    MatchEventIndicator match_event_indicator;
    TradingSessionId trading_session_id;
    TradeDate trade_date;
    TradeVolume trade_volume;
    VwapPx vwap_px;
    NetChgPrevDay net_chg_prev_day;
    NumberOfTrades number_of_trades;
    MdEntryTimestamp md_entry_timestamp;
    RptSeq rpt_seq;

    // parse method
    static ExecutionStatisticsMessage* parse(std::byte* buffer) {
        return reinterpret_cast<ExecutionStatisticsMessage*>(buffer);
    }

    // parse method const
    static const ExecutionStatisticsMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const ExecutionStatisticsMessage*>(buffer);
    }
};

#pragma pack(pop)
}
