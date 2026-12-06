// Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026: application/messages/MwcbDeclineLevelMessage.hpp
#pragma once

#include "../../types/StockLocate.hpp"
#include "../../types/TrackingNumber.hpp"
#include "../../types/Timestamp.hpp"
#include "../../types/Level1.hpp"
#include "../../types/Level2.hpp"
#include "../../types/Level3.hpp"
#include "../../structs/MessageHeader.hpp"

namespace nasdaq::nsmequities::totalview::itch::v5_0_2026 {

#pragma pack(push, 1)

// Informs data recipients what the daily MWCB breach points are set to for the current trading day.
struct MwcbDeclineLevelMessage {

    StockLocate stock_locate;
    TrackingNumber tracking_number;
    Timestamp timestamp;
    Level1 level_1;
    Level2 level_2;
    Level3 level_3;

    // the type code that selects this message in the dispatch switch
    static constexpr char message_type = 'V';

    // parse method
    static MwcbDeclineLevelMessage* parse(std::byte* buffer) {
        return reinterpret_cast<MwcbDeclineLevelMessage*>(buffer);
    }

    // parse method const
    static const MwcbDeclineLevelMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const MwcbDeclineLevelMessage*>(buffer);
    }

    // parse the overlaid body from its selecting header
    static const MwcbDeclineLevelMessage* parse(const MessageHeader* header) {
        return reinterpret_cast<const MwcbDeclineLevelMessage*>(reinterpret_cast<const std::byte*>(header) + sizeof(MessageHeader));
    }
};

#pragma pack(pop)
}
