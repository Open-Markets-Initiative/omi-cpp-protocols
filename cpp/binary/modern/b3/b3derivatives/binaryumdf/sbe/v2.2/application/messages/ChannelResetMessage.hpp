// B3.B3Derivatives.BinaryUmdf.Sbe.v2.2: application/messages/ChannelResetMessage.hpp
#pragma once

#include "../../bitfields/MatchEventIndicator.hpp"
#include "../../types/Offset1Padding3.hpp"
#include "../../types/MdEntryTimestamp.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v2_2 {

#pragma pack(push, 1)

// ChannelReset_11Message
struct ChannelResetMessage {

    MatchEventIndicator match_event_indicator;
    Offset1Padding3 offset_1_padding_3;
    MdEntryTimestamp md_entry_timestamp;

    // parse method
    static ChannelResetMessage* parse(std::byte* buffer) {
        return reinterpret_cast<ChannelResetMessage*>(buffer);
    }

    // parse method const
    static const ChannelResetMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const ChannelResetMessage*>(buffer);
    }
};

#pragma pack(pop)
}
