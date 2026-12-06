// Nasdaq.NsmEquities.TotalView.Itch.v5.0.2017: application/messages/StockTradingActionMessage.hpp
#pragma once

#include "../../types/StockLocate.hpp"
#include "../../types/TrackingNumber.hpp"
#include "../../types/Timestamp.hpp"
#include "../../types/Stock.hpp"
#include "../../types/TradingState.hpp"
#include "../../types/Reserved.hpp"
#include "../../types/ReasonCode.hpp"
#include "../../structs/MessageHeader.hpp"

namespace nasdaq::nsmequities::totalview::itch::v5_0_2017 {

#pragma pack(push, 1)

// NASDAQ uses this administrative message to indicate the current trading status of a security to the trading community.
struct StockTradingActionMessage {

    StockLocate stock_locate;
    TrackingNumber tracking_number;
    Timestamp timestamp;
    Stock stock;
    TradingState trading_state;
    Reserved reserved;
    ReasonCode reason_code;

    // the type code that selects this message in the dispatch switch
    static constexpr char message_type = 'H';

    // parse method
    static StockTradingActionMessage* parse(std::byte* buffer) {
        return reinterpret_cast<StockTradingActionMessage*>(buffer);
    }

    // parse method const
    static const StockTradingActionMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const StockTradingActionMessage*>(buffer);
    }

    // parse the overlaid body from its selecting header
    static const StockTradingActionMessage* parse(const MessageHeader* header) {
        return reinterpret_cast<const StockTradingActionMessage*>(reinterpret_cast<const std::byte*>(header) + sizeof(MessageHeader));
    }
};

#pragma pack(pop)
}
