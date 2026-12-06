// Siac.Cts.Output.Cta.v1.91: application/messages/EndOfEndOfDaySummaryMessage.hpp
#pragma once

#include "../../types/ParticipantId.hpp"
#include "../../structs/Timestamp1.hpp"
#include "../../types/MessageId.hpp"
#include "../../types/TransactionId.hpp"
#include "../../types/ParticipantReferenceNumber.hpp"

namespace siac::cts::output::cta::v1_91 {

#pragma pack(push, 1)

// The End of End of Day message signals the end of Consolidated End of Day Summary and Participant End of Day Summary message iterations
struct EndOfEndOfDaySummaryMessage {

    ParticipantId participant_id;
    Timestamp1 timestamp_1;
    MessageId message_id;
    TransactionId transaction_id;
    ParticipantReferenceNumber participant_reference_number;

    // parse method
    static EndOfEndOfDaySummaryMessage* parse(std::byte* buffer) {
        return reinterpret_cast<EndOfEndOfDaySummaryMessage*>(buffer);
    }

    // parse method const
    static const EndOfEndOfDaySummaryMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const EndOfEndOfDaySummaryMessage*>(buffer);
    }
};

#pragma pack(pop)
}
