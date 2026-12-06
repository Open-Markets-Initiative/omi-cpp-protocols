// Cme.Globex.Mdp3.Sbe.v1.9: application/messages/MdIncrementalRefreshDailyStatisticsLegacy.hpp
#pragma once

#include "../../types/TransactTime.hpp"
#include "../../bitfields/MatchEventIndicator.hpp"
#include "../../types/Padding2.hpp"
#include "../../structs/SimpleBinaryHeader.hpp"

namespace cme::mdp3::v9 {

#pragma pack(push, 1)

// MDIncrementalRefreshDailyStatistics
struct MdIncrementalRefreshDailyStatisticsLegacy {

    TransactTime transact_time;
    MatchEventIndicator match_event_indicator;
    Padding2 padding_2;

    // the type code that selects this message in the dispatch switch
    static constexpr std::uint16_t message_type = 33;

    // parse method
    static MdIncrementalRefreshDailyStatisticsLegacy* parse(std::byte* buffer) {
        return reinterpret_cast<MdIncrementalRefreshDailyStatisticsLegacy*>(buffer);
    }

    // parse method const
    static const MdIncrementalRefreshDailyStatisticsLegacy* parse(const std::byte* buffer) {
        return reinterpret_cast<const MdIncrementalRefreshDailyStatisticsLegacy*>(buffer);
    }

    // parse the overlaid body from its selecting header
    static const MdIncrementalRefreshDailyStatisticsLegacy* parse(const SimpleBinaryHeader* header) {
        return reinterpret_cast<const MdIncrementalRefreshDailyStatisticsLegacy*>(reinterpret_cast<const std::byte*>(header) + sizeof(SimpleBinaryHeader));
    }
};

#pragma pack(pop)
}
