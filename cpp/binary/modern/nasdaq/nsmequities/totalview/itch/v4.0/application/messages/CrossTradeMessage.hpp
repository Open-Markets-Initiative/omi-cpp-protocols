// Nasdaq.NsmEquities.TotalView.Itch.v4.0: application/messages/CrossTradeMessage.hpp
#pragma once

#include "../../types/Nanoseconds.hpp"
#include "../../types/CrossShares.hpp"
#include "../../types/Stock.hpp"
#include "../../types/CrossPrice.hpp"
#include "../../types/MatchNumber.hpp"
#include "../../types/CrossType.hpp"
#include "../../structs/MessageHeader.hpp"

namespace nasdaq::nsmequities::totalview::itch::v4_0 {

#pragma pack(push, 1)

// Cross Trade message indicates that NASDAQ has completed its cross process for a specific security.
struct CrossTradeMessage {

    Nanoseconds nanoseconds;
    CrossShares cross_shares;
    Stock stock;
    CrossPrice cross_price;
    MatchNumber match_number;
    CrossType cross_type;

    // the type code that selects this message in the dispatch switch
    static constexpr char message_type = 'Q';

    // parse method
    static CrossTradeMessage* parse(std::byte* buffer) {
        return reinterpret_cast<CrossTradeMessage*>(buffer);
    }

    // parse method const
    static const CrossTradeMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const CrossTradeMessage*>(buffer);
    }

    // parse the overlaid body from its selecting header
    static const CrossTradeMessage* parse(const MessageHeader* header) {
        return reinterpret_cast<const CrossTradeMessage*>(reinterpret_cast<const std::byte*>(header) + sizeof(MessageHeader));
    }
};

#pragma pack(pop)
}
