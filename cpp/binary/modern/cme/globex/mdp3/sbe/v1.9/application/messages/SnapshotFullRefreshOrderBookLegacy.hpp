// Cme.Globex.Mdp3.Sbe.v1.9: application/messages/SnapshotFullRefreshOrderBookLegacy.hpp
#pragma once

#include "../../types/LastMsgSeqNumProcessed.hpp"
#include "../../types/TotNumReports.hpp"
#include "../../types/SecurityId.hpp"
#include "../../types/NoChunks.hpp"
#include "../../types/CurrentChunk.hpp"
#include "../../types/TransactTime.hpp"
#include "../../structs/SimpleBinaryHeader.hpp"

namespace cme::mdp3::v9 {

#pragma pack(push, 1)

// SnapshotFullRefreshOrderBook
struct SnapshotFullRefreshOrderBookLegacy {

    LastMsgSeqNumProcessed last_msg_seq_num_processed;
    TotNumReports tot_num_reports;
    SecurityId security_id;
    NoChunks no_chunks;
    CurrentChunk current_chunk;
    TransactTime transact_time;

    // the type code that selects this message in the dispatch switch
    static constexpr std::uint16_t message_type = 44;

    // parse method
    static SnapshotFullRefreshOrderBookLegacy* parse(std::byte* buffer) {
        return reinterpret_cast<SnapshotFullRefreshOrderBookLegacy*>(buffer);
    }

    // parse method const
    static const SnapshotFullRefreshOrderBookLegacy* parse(const std::byte* buffer) {
        return reinterpret_cast<const SnapshotFullRefreshOrderBookLegacy*>(buffer);
    }

    // parse the overlaid body from its selecting header
    static const SnapshotFullRefreshOrderBookLegacy* parse(const SimpleBinaryHeader* header) {
        return reinterpret_cast<const SnapshotFullRefreshOrderBookLegacy*>(reinterpret_cast<const std::byte*>(header) + sizeof(SimpleBinaryHeader));
    }
};

#pragma pack(pop)
}
