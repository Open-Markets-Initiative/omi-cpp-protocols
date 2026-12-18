// Nasdaq.IseOptions.TopComboQuoteFeed.Itch.v1.0: iterators/LegInformationIterator.hpp
#pragma once

#include "../definitions.hpp"

namespace nasdaq::iseoptions::topcomboquotefeed::itch::v1_0 {
// LegInformationIterator
struct LegInformationIterator {

    const std::byte* current = nullptr;
    // where the bytes walked end, or null where the caller states none
    const std::byte* end = nullptr;

    const ComplexStrategyDirectoryMessage* complex_strategy_directory_message = nullptr;

    std::uint8_t number_of_legs = 0;
    std::uint8_t entry_index = 0;
    const std::byte* entry = nullptr;

    // initialize iterator over a packet's bytes
    void initialize(const std::byte* data, std::size_t length) {
        // a packet too short for the header holds no entries
        if (length < sizeof(ComplexStrategyDirectoryMessage)) {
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

        complex_strategy_directory_message = ComplexStrategyDirectoryMessage::parse(current);
        current += sizeof(ComplexStrategyDirectoryMessage);

        number_of_legs = complex_strategy_directory_message->number_of_legs.get();
        entry_index = 0;
        entry = nullptr;
    }

    // next entry
    bool next() {

        if (entry_index >= number_of_legs) {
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

        complex_strategy_directory_message = nullptr;

        number_of_legs = 0;
        entry_index = 0;
        entry = nullptr;
    }
};
}
