// Miax.MiaxOptions.TopOfMarket.Mach.v2.5: application/messages/LastSaleMessage.hpp
#pragma once

#include "../../types/Nanoseconds.hpp"
#include "../../types/ProductId.hpp"
#include "../../types/TradeId.hpp"
#include "../../types/CorrectionNumber.hpp"
#include "../../types/ReferenceTradeId.hpp"
#include "../../types/ReferenceCorrectionNumber.hpp"
#include "../../types/TradePrice.hpp"
#include "../../types/TradeSize.hpp"
#include "../../types/TradeCondition.hpp"
#include "../../structs/ApplicationMessage.hpp"

namespace miax::miaxoptions::topofmarket::mach::v2_5 {

#pragma pack(push, 1)

// This is the message format that will be used to disseminate Trades that are resulting from executions on MIAX during the current trading session.
struct LastSaleMessage {

    Nanoseconds nanoseconds;
    ProductId product_id;
    TradeId trade_id;
    CorrectionNumber correction_number;
    ReferenceTradeId reference_trade_id;
    ReferenceCorrectionNumber reference_correction_number;
    TradePrice trade_price;
    TradeSize trade_size;
    TradeCondition trade_condition;

    // the type code that selects this message in the dispatch switch
    static constexpr char message_type = 'T';

    // parse method
    static LastSaleMessage* parse(std::byte* buffer) {
        return reinterpret_cast<LastSaleMessage*>(buffer);
    }

    // parse method const
    static const LastSaleMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const LastSaleMessage*>(buffer);
    }

    // parse the overlaid body from its selecting header
    static const LastSaleMessage* parse(const ApplicationMessage* header) {
        return reinterpret_cast<const LastSaleMessage*>(reinterpret_cast<const std::byte*>(header) + sizeof(ApplicationMessage));
    }
};

#pragma pack(pop)
}
