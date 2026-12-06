// Jnx.JnxEquities.Pts.Itch.v1.7: session/messages/LoginRejectedPacket.hpp
#pragma once

#include "../../types/RejectReasonCode.hpp"

namespace jnx::jnxequities::pts::itch::v1_7 {

#pragma pack(push, 1)

// The SoupBinTCP server sends this packet in response to an invalid Login Request Packet from the client
struct LoginRejectedPacket {

    RejectReasonCode reject_reason_code;

    // parse method
    static LoginRejectedPacket* parse(std::byte* buffer) {
        return reinterpret_cast<LoginRejectedPacket*>(buffer);
    }

    // parse method const
    static const LoginRejectedPacket* parse(const std::byte* buffer) {
        return reinterpret_cast<const LoginRejectedPacket*>(buffer);
    }
};

#pragma pack(pop)
}
