// Cboe.EdgxOptions.MulticastDepthOfBook.Pitch.v2.41.80: application/messages/TransactionEndMessage.hpp
#pragma once

#include "../../types/TimeOffset.hpp"
#include "../../structs/MessageHeader.hpp"

namespace cboe::edgxoptions::multicastdepthofbook::pitch::v2_41_80 {

#pragma pack(push, 1)

// Options Only. The Transaction End message indicates that a transaction indicated by a previous Transaction Begin message has completed. Transaction End messages do not alter the book and can be ignored if messages are being used solely to build a book.
struct TransactionEndMessage {

    TimeOffset time_offset;

    // the type code that selects this message in the dispatch switch
    static constexpr std::uint8_t message_type = 0xBD;

    // parse method
    static TransactionEndMessage* parse(std::byte* buffer) {
        return reinterpret_cast<TransactionEndMessage*>(buffer);
    }

    // parse method const
    static const TransactionEndMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const TransactionEndMessage*>(buffer);
    }

    // parse the overlaid body from its selecting header
    static const TransactionEndMessage* parse(const MessageHeader* header) {
        return reinterpret_cast<const TransactionEndMessage*>(reinterpret_cast<const std::byte*>(header) + sizeof(MessageHeader));
    }
};

#pragma pack(pop)
}
