// Iex.IexEquities.Tops.IexTp.v1.66: application/messages/SecurityDirectoryMessage.hpp
#pragma once

#include "../../bitfields/SecurityDirectoryFlags.hpp"
#include "../../types/Timestamp.hpp"
#include "../../types/Symbol.hpp"
#include "../../types/RoundLotSize.hpp"
#include "../../types/AdjustedPocPrice.hpp"
#include "../../types/LuldTier.hpp"
#include "../../structs/MessageHeader.hpp"

namespace iex::iexequities::tops::iextp::v1_66 {

#pragma pack(push, 1)

// IEX disseminates a full pre-market spin of Security Directory Messages for all IEX-listed securities. After the pre-market spin, IEX will use the Security Directory Message to relay changes for an individual security.
struct SecurityDirectoryMessage {

    SecurityDirectoryFlags security_directory_flags;
    Timestamp timestamp;
    Symbol symbol;
    RoundLotSize round_lot_size;
    AdjustedPocPrice adjusted_poc_price;
    LuldTier luld_tier;

    // the type code that selects this message in the dispatch switch
    static constexpr char message_type = 'D';

    // parse method
    static SecurityDirectoryMessage* parse(std::byte* buffer) {
        return reinterpret_cast<SecurityDirectoryMessage*>(buffer);
    }

    // parse method const
    static const SecurityDirectoryMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const SecurityDirectoryMessage*>(buffer);
    }

    // parse the overlaid body from its selecting header
    static const SecurityDirectoryMessage* parse(const MessageHeader* header) {
        return reinterpret_cast<const SecurityDirectoryMessage*>(reinterpret_cast<const std::byte*>(header) + sizeof(MessageHeader));
    }
};

#pragma pack(pop)
}
