// Nasdaq.NsmEquities.TotalView.Itch.v5.0.2017: application/messages/AddOrderNoMpidAttributionMessage.hpp
#pragma once

#include "../../types/StockLocate.hpp"
#include "../../types/TrackingNumber.hpp"
#include "../../types/Timestamp.hpp"
#include "../../types/OrderReferenceNumber.hpp"
#include "../../types/BuySellIndicator.hpp"
#include "../../types/Shares.hpp"
#include "../../types/Stock.hpp"
#include "../../types/Price.hpp"
#include "../../structs/MessageHeader.hpp"

namespace nasdaq::nsmequities::totalview::itch::v5_0_2017 {

#pragma pack(push, 1)

// This message will be generated for unattributed orders accepted by the Nasdaq system.
struct AddOrderNoMpidAttributionMessage {

    StockLocate stock_locate;
    TrackingNumber tracking_number;
    Timestamp timestamp;
    OrderReferenceNumber order_reference_number;
    BuySellIndicator buy_sell_indicator;
    Shares shares;
    Stock stock;
    Price price;

    // the type code that selects this message in the dispatch switch
    static constexpr char message_type = 'A';

    // parse method
    static AddOrderNoMpidAttributionMessage* parse(std::byte* buffer) {
        return reinterpret_cast<AddOrderNoMpidAttributionMessage*>(buffer);
    }

    // parse method const
    static const AddOrderNoMpidAttributionMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const AddOrderNoMpidAttributionMessage*>(buffer);
    }

    // parse the overlaid body from its selecting header
    static const AddOrderNoMpidAttributionMessage* parse(const MessageHeader* header) {
        return reinterpret_cast<const AddOrderNoMpidAttributionMessage*>(reinterpret_cast<const std::byte*>(header) + sizeof(MessageHeader));
    }
};

#pragma pack(pop)
}
