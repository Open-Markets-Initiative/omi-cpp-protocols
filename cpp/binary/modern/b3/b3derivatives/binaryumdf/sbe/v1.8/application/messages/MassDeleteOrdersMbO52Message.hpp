// B3.B3Derivatives.BinaryUmdf.Sbe.v1.8: application/messages/MassDeleteOrdersMbO52Message.hpp
#pragma once

#include "../../types/SecurityId.hpp"
#include "../../bitfields/MatchEventIndicator.hpp"
#include "../../types/MdUpdateAction.hpp"
#include "../../types/MdEntryType.hpp"
#include "../../types/Offset11Padding1.hpp"
#include "../../types/MdEntryPositionNo.hpp"
#include "../../types/MdEntryTimestamp.hpp"
#include "../../types/RptSeq.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_8 {

#pragma pack(push, 1)

// MassDeleteOrders_MBO_52Message
struct MassDeleteOrdersMbO52Message {

    SecurityId security_id;
    MatchEventIndicator match_event_indicator;
    MdUpdateAction md_update_action;
    MdEntryType md_entry_type;
    Offset11Padding1 offset_11_padding_1;
    MdEntryPositionNo md_entry_position_no;
    MdEntryTimestamp md_entry_timestamp;
    RptSeq rpt_seq;

    // parse method
    static MassDeleteOrdersMbO52Message* parse(std::byte* buffer) {
        return reinterpret_cast<MassDeleteOrdersMbO52Message*>(buffer);
    }

    // parse method const
    static const MassDeleteOrdersMbO52Message* parse(const std::byte* buffer) {
        return reinterpret_cast<const MassDeleteOrdersMbO52Message*>(buffer);
    }
};

#pragma pack(pop)
}
