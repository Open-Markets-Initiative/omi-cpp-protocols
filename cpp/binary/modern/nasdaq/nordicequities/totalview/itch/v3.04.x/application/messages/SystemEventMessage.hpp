// Nasdaq.NordicEquities.TotalView.Itch.v3.04.X: application/messages/SystemEventMessage.hpp
#pragma once

#include "../../types/Timestamp.hpp"
#include "../../types/TrackingNumber.hpp"
#include "../../types/EventCode.hpp"
#include "../../structs/MessageHeader.hpp"

namespace nasdaq::nordicequities::totalview::itch::v3_04_x {

#pragma pack(push, 1)

// Signals a market or data feed handler event
struct SystemEventMessage {

    Timestamp timestamp;
    TrackingNumber tracking_number;
    EventCode event_code;

    // the type code that selects this message in the dispatch switch
    static constexpr char message_type = 'S';

    // parse method
    static SystemEventMessage* parse(std::byte* buffer) {
        return reinterpret_cast<SystemEventMessage*>(buffer);
    }

    // parse method const
    static const SystemEventMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const SystemEventMessage*>(buffer);
    }

    // parse the overlaid body from its selecting header
    static const SystemEventMessage* parse(const MessageHeader* header) {
        return reinterpret_cast<const SystemEventMessage*>(reinterpret_cast<const std::byte*>(header) + sizeof(MessageHeader));
    }
};

#pragma pack(pop)
}
