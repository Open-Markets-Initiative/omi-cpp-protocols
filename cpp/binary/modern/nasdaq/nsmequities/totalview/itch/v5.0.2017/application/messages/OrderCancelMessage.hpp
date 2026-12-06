// Nasdaq.NsmEquities.TotalView.Itch.v5.0.2017: application/messages/OrderCancelMessage.hpp
#pragma once

#include "../../types/StockLocate.hpp"
#include "../../types/TrackingNumber.hpp"
#include "../../types/Timestamp.hpp"
#include "../../types/OrderReferenceNumber.hpp"
#include "../../types/CancelledShares.hpp"
#include "../../structs/MessageHeader.hpp"

namespace nasdaq::nsmequities::totalview::itch::v5_0_2017 {

#pragma pack(push, 1)

// This message is sent whenever an order on the book is modified as a result of a partial cancellation.
struct OrderCancelMessage {

    StockLocate stock_locate;
    TrackingNumber tracking_number;
    Timestamp timestamp;
    OrderReferenceNumber order_reference_number;
    CancelledShares cancelled_shares;

    // the type code that selects this message in the dispatch switch
    static constexpr char message_type = 'X';

    // parse method
    static OrderCancelMessage* parse(std::byte* buffer) {
        return reinterpret_cast<OrderCancelMessage*>(buffer);
    }

    // parse method const
    static const OrderCancelMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const OrderCancelMessage*>(buffer);
    }

    // parse the overlaid body from its selecting header
    static const OrderCancelMessage* parse(const MessageHeader* header) {
        return reinterpret_cast<const OrderCancelMessage*>(reinterpret_cast<const std::byte*>(header) + sizeof(MessageHeader));
    }
};

#pragma pack(pop)
}
