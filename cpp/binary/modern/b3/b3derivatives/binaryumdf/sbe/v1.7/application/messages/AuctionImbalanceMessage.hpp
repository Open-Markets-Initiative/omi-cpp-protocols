// B3.B3Derivatives.BinaryUmdf.Sbe.v1.7: application/messages/AuctionImbalanceMessage.hpp
#pragma once

#include "../../types/SecurityId.hpp"
#include "../../bitfields/MatchEventIndicator.hpp"
#include "../../types/MdUpdateAction.hpp"
#include "../../bitfields/ImbalanceCondition.hpp"
#include "../../types/MdEntrySizeOptional.hpp"
#include "../../types/MdEntryTimestamp.hpp"
#include "../../types/RptSeq.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_7 {

#pragma pack(push, 1)

// AuctionImbalance_19Message
struct AuctionImbalanceMessage {

    SecurityId security_id;
    MatchEventIndicator match_event_indicator;
    MdUpdateAction md_update_action;
    ImbalanceCondition imbalance_condition;
    MdEntrySizeOptional md_entry_size_optional;
    MdEntryTimestamp md_entry_timestamp;
    RptSeq rpt_seq;

    // parse method
    static AuctionImbalanceMessage* parse(std::byte* buffer) {
        return reinterpret_cast<AuctionImbalanceMessage*>(buffer);
    }

    // parse method const
    static const AuctionImbalanceMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const AuctionImbalanceMessage*>(buffer);
    }
};

#pragma pack(pop)
}
