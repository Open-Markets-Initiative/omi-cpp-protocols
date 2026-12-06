// Jpx.OseDerivatives.GeniumInet.Itch.v5.0.6: application/messages/OrderDeleteMessage.hpp
#pragma once

#include "../../types/Nanoseconds.hpp"
#include "../../types/OrderId.hpp"
#include "../../types/OrderBookId.hpp"
#include "../../types/Side.hpp"
#include "../../structs/MessageHeader.hpp"

namespace jpx::osederivatives::geniuminet::itch::v5_0_6 {

#pragma pack(push, 1)

// Sent whenever an order on the book is being deleted. There will be no remaining quantity.
struct OrderDeleteMessage {

    Nanoseconds nanoseconds;
    OrderId order_id;
    OrderBookId order_book_id;
    Side side;

    // the type code that selects this message in the dispatch switch
    static constexpr char message_type = 'D';

    // parse method
    static OrderDeleteMessage* parse(std::byte* buffer) {
        return reinterpret_cast<OrderDeleteMessage*>(buffer);
    }

    // parse method const
    static const OrderDeleteMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const OrderDeleteMessage*>(buffer);
    }

    // parse the overlaid body from its selecting header
    static const OrderDeleteMessage* parse(const MessageHeader* header) {
        return reinterpret_cast<const OrderDeleteMessage*>(reinterpret_cast<const std::byte*>(header) + sizeof(MessageHeader));
    }
};

#pragma pack(pop)
}
