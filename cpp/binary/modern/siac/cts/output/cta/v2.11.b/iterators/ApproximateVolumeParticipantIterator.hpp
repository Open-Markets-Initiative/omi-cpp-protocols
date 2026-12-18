// Siac.Cts.Output.Cta.v2.11.b: iterators/ApproximateVolumeParticipantIterator.hpp
#pragma once

#include "../definitions.hpp"

namespace siac::cts::output::cta::v2_11_b {
// ApproximateVolumeParticipantIterator
struct ApproximateVolumeParticipantIterator {

    const std::byte* current = nullptr;
    // where the bytes walked end, or null where the caller states none
    const std::byte* end = nullptr;

    const ApproximateAdjustedVolumeMarketCenterMessage* approximate_adjusted_volume_market_center_message = nullptr;

    std::uint8_t number_of_participants = 0;
    std::uint8_t entry_index = 0;
    const std::byte* entry = nullptr;

    // initialize iterator over a packet's bytes
    void initialize(const std::byte* data, std::size_t length) {
        // a packet too short for the header holds no entries
        if (length < sizeof(ApproximateAdjustedVolumeMarketCenterMessage)) {
            reset();
            return;
        }

        initialize(data);
        end = data + length;
    }

    // initialize iterator
    void initialize(const std::byte* data) {

        current = data;
        end = nullptr;

        approximate_adjusted_volume_market_center_message = ApproximateAdjustedVolumeMarketCenterMessage::parse(current);
        current += sizeof(ApproximateAdjustedVolumeMarketCenterMessage);

        number_of_participants = approximate_adjusted_volume_market_center_message->number_of_participants.get();
        entry_index = 0;
        entry = nullptr;
    }

    // next entry
    bool next() {

        if (entry_index >= number_of_participants) {
            return false;
        }

        // a count the bytes cannot hold (a corrupt packet) ends the walk where they end
        if (end != nullptr && current >= end) {
            return false;
        }

        entry = current;
        entry_index++;

        return true;
    }

    // advance past processed entry
    void advance(std::size_t bytes) {
        current += bytes;
    }

    // reset iterator
    void reset() {
        current = nullptr;
        end = nullptr;

        approximate_adjusted_volume_market_center_message = nullptr;

        number_of_participants = 0;
        entry_index = 0;
        entry = nullptr;
    }
};
}
