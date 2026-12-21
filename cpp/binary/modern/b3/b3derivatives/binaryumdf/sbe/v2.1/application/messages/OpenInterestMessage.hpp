// B3.B3Derivatives.BinaryUmdf.Sbe.v2.1: application/messages/OpenInterestMessage.hpp
#pragma once

#include "../../types/SecurityId.hpp"
#include "../../bitfields/MatchEventIndicator.hpp"
#include "../../types/Offset9Padding1.hpp"
#include "../../types/TradeDate.hpp"
#include "../../types/MdEntrySize.hpp"
#include "../../types/MdEntryTimestamp.hpp"
#include "../../types/RptSeq.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v2_1 {

#pragma pack(push, 1)

// OpenInterest_29Message
struct OpenInterestMessage {

    SecurityId security_id;
    MatchEventIndicator match_event_indicator;
    Offset9Padding1 offset_9_padding_1;
    TradeDate trade_date;
    MdEntrySize md_entry_size;
    MdEntryTimestamp md_entry_timestamp;
    RptSeq rpt_seq;

    // parse method
    static OpenInterestMessage* parse(std::byte* buffer) {
        return reinterpret_cast<OpenInterestMessage*>(buffer);
    }

    // parse method const
    static const OpenInterestMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const OpenInterestMessage*>(buffer);
    }
};

#pragma pack(pop)
}
