// Cboe.C1Options.Complex.Pitch.v2.1.18: iterators/ComplexInstrumentLegIterator.hpp
#pragma once

#include "../definitions.hpp"

namespace cboe::c1options::complex::pitch::v2_1_18 {
// ComplexInstrumentLegIterator
struct ComplexInstrumentLegIterator {

    const std::byte* current = nullptr;
    // where the bytes walked end, or null where the caller states none
    const std::byte* end = nullptr;

    const ComplexInstrumentDefinitionExpandedMessage* complex_instrument_definition_expanded_message = nullptr;

    std::uint8_t leg_count = 0;
    std::uint8_t entry_index = 0;
    const std::byte* entry = nullptr;

    // initialize iterator over a packet's bytes
    void initialize(const std::byte* data, std::size_t length) {
        // a packet too short for the header holds no entries
        if (length < sizeof(ComplexInstrumentDefinitionExpandedMessage)) {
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

        complex_instrument_definition_expanded_message = ComplexInstrumentDefinitionExpandedMessage::parse(current);
        current += sizeof(ComplexInstrumentDefinitionExpandedMessage);

        leg_count = complex_instrument_definition_expanded_message->leg_count.get();
        entry_index = 0;
        entry = nullptr;
    }

    // next entry
    bool next() {

        if (entry_index >= leg_count) {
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

        complex_instrument_definition_expanded_message = nullptr;

        leg_count = 0;
        entry_index = 0;
        entry = nullptr;
    }
};
}
