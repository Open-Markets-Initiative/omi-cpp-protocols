// Asx.AsxDerivatives.Ntp.Itch.v1.05: application/messages/AddOrderMessage.hpp
#pragma once

#include "../../types/Nanoseconds.hpp"
#include "../../types/TradeDate.hpp"
#include "../../types/TradeableInstrumentId.hpp"
#include "../../types/Side.hpp"
#include "../../types/OrderId.hpp"
#include "../../types/OrderBookPriority.hpp"
#include "../../types/Quantity.hpp"
#include "../../types/Price.hpp"
#include "../../structs/MessageHeader.hpp"

namespace asx::asxderivatives::ntp::itch::v1_05 {

#pragma pack(push, 1)

// An Order Added message indicates a new order or a restated order that has been accepted by the matching engine and added to the order book
struct AddOrderMessage {

    Nanoseconds nanoseconds;
    TradeDate trade_date;
    TradeableInstrumentId tradeable_instrument_id;
    Side side;
    OrderId order_id;
    OrderBookPriority order_book_priority;
    Quantity quantity;
    Price price;

    // the type code that selects this message in the dispatch switch
    static constexpr char message_type = 'A';

    // parse method
    static AddOrderMessage* parse(std::byte* buffer) {
        return reinterpret_cast<AddOrderMessage*>(buffer);
    }

    // parse method const
    static const AddOrderMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const AddOrderMessage*>(buffer);
    }

    // parse the overlaid body from its selecting header
    static const AddOrderMessage* parse(const MessageHeader* header) {
        return reinterpret_cast<const AddOrderMessage*>(reinterpret_cast<const std::byte*>(header) + sizeof(MessageHeader));
    }
};

#pragma pack(pop)
}
