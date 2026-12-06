// Siac.Cqs.Output.Cta.v2.10.a: application/messages/ResetBlockSequenceNumberMessage.hpp
#pragma once

#include "../../types/ParticipantId.hpp"
#include "../../structs/Timestamp1.hpp"
#include "../../types/MessageId.hpp"
#include "../../types/TransactionId.hpp"
#include "../../types/ParticipantReferenceNumber.hpp"

namespace siac::cqs::output::cta::v2_10_a {

#pragma pack(push, 1)

// Reset Block Sequence Number Message
struct ResetBlockSequenceNumberMessage {

    ParticipantId participant_id;
    Timestamp1 timestamp_1;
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
