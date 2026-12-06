// Cme.Globex.Mdp3.Sbe.v1.13: application/messages/Terminate.hpp
#pragma once

#include "../../types/Reason.hpp"
#include "../../types/Uuid.hpp"
#include "../../types/RequestTimestamp.hpp"
#include "../../types/ErrorCodes.hpp"
#include "../../types/Padding5.hpp"
#include "../../structs/SimpleBinaryHeader.hpp"

namespace cme::mdp3::v13 {

#pragma pack(push, 1)

// Terminate
struct Terminate {

    Reason reason;
    Uuid uuid;
    RequestTimestamp request_timestamp;
    ErrorCodes error_codes;
    Padding5 padding_5;

    // the type code that selects this message in the dispatch switch
    static constexpr std::uint16_t message_type = 203;

    // parse method
    static Terminate* parse(std::byte* buffer) {
        return reinterpret_cast<Terminate*>(buffer);
    }

    // parse method const
    static const Terminate* parse(const std::byte* buffer) {
        return reinterpret_cast<const Terminate*>(buffer);
    }

    // parse the overlaid body from its selecting header
    static const Terminate* parse(const SimpleBinaryHeader* header) {
        return reinterpret_cast<const Terminate*>(reinterpret_cast<const std::byte*>(header) + sizeof(SimpleBinaryHeader));
    }
};

#pragma pack(pop)
}
