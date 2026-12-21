// B3.B3Derivatives.BinaryUmdf.Sbe.v1.7: application/messages/MassDeleteOrdersMboMessage.hpp
#pragma once

#include "../../types/SecurityId.hpp"
#include "../../bitfields/MatchEventIndicator.hpp"
#include "../../types/MdUpdateAction.hpp"
#include "../../types/MdEntryType.hpp"
#include "../../types/Offset11Padding1.hpp"
#include "../../types/MdEntryPositionNo.hpp"
#include "../../types/MdEntryTimestamp.hpp"
#include "../../types/RptSeq.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_7 {

#pragma pack(push, 1)

// MassDeleteOrders_MBO_52Message
struct MassDeleteOrdersMboMessage {

    SecurityId security_id;
    MatchEventIndicator match_event_indicator;
    MdUpdateAction md_update_action;
    MdEntryType md_entry_type;
    Offset11Padding1 offset_11_padding_1;
    MdEntryPositionNo md_entry_position_no;
    MdEntryTimestamp md_entry_timestamp;
    RptSeq rpt_seq;

    // parse method
    static MassDeleteOrdersMboMessage* parse(std::byte* buffer) {
        return reinterpret_cast<MassDeleteOrdersMboMessage*>(buffer);
    }

    // parse method const
    static const MassDeleteOrdersMboMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const MassDeleteOrdersMboMessage*>(buffer);
    }
};

#pragma pack(pop)
}
