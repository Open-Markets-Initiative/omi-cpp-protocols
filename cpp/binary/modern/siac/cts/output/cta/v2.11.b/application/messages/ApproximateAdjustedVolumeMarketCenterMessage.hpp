// Siac.Cts.Output.Cta.v2.11.b: application/messages/ApproximateAdjustedVolumeMarketCenterMessage.hpp
#pragma once

#include "../../types/ParticipantId.hpp"
#include "../../structs/Timestamp1.hpp"
#include "../../types/MessageId.hpp"
#include "../../types/TransactionId.hpp"
#include "../../types/ParticipantReferenceNumber.hpp"
#include "../../types/NumberOfParticipants.hpp"

namespace siac::cts::output::cta::v2_11_b {

#pragma pack(push, 1)

// Used to report the volume of adjusted trading activity for each Participant. To be descoped when Fractional Trade Volume publication is activated
struct ApproximateAdjustedVolumeMarketCenterMessage {

    ParticipantId participant_id;
    Timestamp1 timestamp_1;
    MessageId message_id;
    TransactionId transaction_id;
    ParticipantReferenceNumber participant_reference_number;
    NumberOfParticipants number_of_participants;

    // parse method
    static ApproximateAdjustedVolumeMarketCenterMessage* parse(std::byte* buffer) {
        return reinterpret_cast<ApproximateAdjustedVolumeMarketCenterMessage*>(buffer);
    }

    // parse method const
    static const ApproximateAdjustedVolumeMarketCenterMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const ApproximateAdjustedVolumeMarketCenterMessage*>(buffer);
    }
};

#pragma pack(pop)
}
