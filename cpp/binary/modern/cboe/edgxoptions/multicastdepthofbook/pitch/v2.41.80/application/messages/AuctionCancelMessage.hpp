// Cboe.EdgxOptions.MulticastDepthOfBook.Pitch.v2.41.80: application/messages/AuctionCancelMessage.hpp
#pragma once

#include "../../types/TimeOffset.hpp"
#include "../../types/AuctionId.hpp"
#include "../../structs/MessageHeader.hpp"

namespace cboe::edgxoptions::multicastdepthofbook::pitch::v2_41_80 {

#pragma pack(push, 1)

// C1 and EDGX Options Only. Auction Cancel messages are used to disseminate the cancelation of an earlier Auction Notification message as a result of a user cancelation of the original order, a user modification request to change the price or increase the original order quantity, a fading of the NBBO or to cancel any remaining order quantity from the original Auction Notification messages following the auction termination. A user request to modify the order price or to increase the original order quantity will result in a cancelation of the auction followed by a new Auction Notification message. Auction Cancel messages will not be issued for order quantity decrements.
struct AuctionCancelMessage {

    TimeOffset time_offset;
    AuctionId auction_id;

    // the type code that selects this message in the dispatch switch
    static constexpr std::uint8_t message_type = 0xAE;

    // parse method
    static AuctionCancelMessage* parse(std::byte* buffer) {
        return reinterpret_cast<AuctionCancelMessage*>(buffer);
    }

    // parse method const
    static const AuctionCancelMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const AuctionCancelMessage*>(buffer);
    }

    // parse the overlaid body from its selecting header
    static const AuctionCancelMessage* parse(const MessageHeader* header) {
        return reinterpret_cast<const AuctionCancelMessage*>(reinterpret_cast<const std::byte*>(header) + sizeof(MessageHeader));
    }
};

#pragma pack(pop)
}
