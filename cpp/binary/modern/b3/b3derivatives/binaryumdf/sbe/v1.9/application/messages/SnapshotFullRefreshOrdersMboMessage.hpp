// B3.B3Derivatives.BinaryUmdf.Sbe.v1.9: application/messages/SnapshotFullRefreshOrdersMboMessage.hpp
#pragma once

#include "../../types/SecurityId.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_9 {

#pragma pack(push, 1)

// SnapshotFullRefresh_Orders_MBO_71Message
struct SnapshotFullRefreshOrdersMboMessage {

    SecurityId security_id;

    // parse method
    static SnapshotFullRefreshOrdersMboMessage* parse(std::byte* buffer) {
        return reinterpret_cast<SnapshotFullRefreshOrdersMboMessage*>(buffer);
    }

    // parse method const
    static const SnapshotFullRefreshOrdersMboMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const SnapshotFullRefreshOrdersMboMessage*>(buffer);
    }
};

#pragma pack(pop)
}
