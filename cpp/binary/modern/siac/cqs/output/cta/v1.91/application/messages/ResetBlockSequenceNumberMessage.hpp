// Siac.Cqs.Output.Cta.v1.91: application/messages/ResetBlockSequenceNumberMessage.hpp
#pragma once

#include "../../types/ParticipantId.hpp"
#include "../../structs/ParticipantTimestamp.hpp"
#include "../../types/MessageId.hpp"
#include "../../types/TransactionId.hpp"
#include "../../types/ParticipantReferenceNumber.hpp"

namespace siac::cqs::output::cta::v1_91 {

#pragma pack(push, 1)

// The Reset Block Sequence Number message is transmitted when the block sequence number on an output multicast line requires resetting.
struct ResetBlockSequenceNumberMessage {

    ParticipantId participant_id;
    ParticipantTimestamp participant_timestamp;
    MessageId message_id;
    TransactionId transaction_id;
    ParticipantReferenceNumber participant_reference_number;

    // parse method
    static ResetBlockSequenceNumberMessage* parse(std::byte* buffer) {
        return reinterpret_cast<ResetBlockSequenceNumberMessage*>(buffer);
    }

    // parse method const
    static const ResetBlockSequenceNumberMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const ResetBlockSequenceNumberMessage*>(buffer);
    }
};

#pragma pack(pop)
}
