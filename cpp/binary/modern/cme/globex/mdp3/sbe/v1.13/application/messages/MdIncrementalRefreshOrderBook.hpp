// Cme.Globex.Mdp3.Sbe.v1.13: application/messages/MdIncrementalRefreshOrderBook.hpp
#pragma once

#include "../../types/TransactTime.hpp"
#include "../../bitfields/MatchEventIndicator.hpp"
#include "../../types/Padding2.hpp"
#include "../../structs/SimpleBinaryHeader.hpp"

namespace cme::mdp3::v13 {

#pragma pack(push, 1)

// MDIncrementalRefreshOrderBook
struct MdIncrementalRefreshOrderBook {

    TransactTime transact_time;
    MatchEventIndicator match_event_indicator;
    Padding2 padding_2;

    // the type code that selects this message in the dispatch switch
    static constexpr std::uint16_t message_type = 47;

    // parse method
    static MdIncrementalRefreshOrderBook* parse(std::byte* buffer) {
        return reinterpret_cast<MdIncrementalRefreshOrderBook*>(buffer);
    }

    // parse method const
    static const MdIncrementalRefreshOrderBook* parse(const std::byte* buffer) {
        return reinterpret_cast<const MdIncrementalRefreshOrderBook*>(buffer);
    }

    // parse the overlaid body from its selecting header
    static const MdIncrementalRefreshOrderBook* parse(const SimpleBinaryHeader* header) {
        return reinterpret_cast<const MdIncrementalRefreshOrderBook*>(reinterpret_cast<const std::byte*>(header) + sizeof(SimpleBinaryHeader));
    }
};

#pragma pack(pop)
}
