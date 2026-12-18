// Nyse.AmexOptions.ComplexFeed.Xdp.v1.3.a: iterators/LegDefinitionIterator.hpp
#pragma once

#include "../definitions.hpp"

namespace nyse::amexoptions::complexfeed::xdp::v1_3_a {
// LegDefinitionIterator
struct LegDefinitionIterator {

    const std::byte* current = nullptr;
    // where the bytes walked end, or null where the caller states none
    const std::byte* end = nullptr;

    const ComplexSymbolDefinitionMessage* complex_symbol_definition_message = nullptr;

    std::uint16_t no_of_legs = 0;
    std::uint16_t entry_index = 0;
    const std::byte* entry = nullptr;

    // initialize iterator over a packet's bytes
    void initialize(const std::byte* data, std::size_t length) {
        // a packet too short for the header holds no entries
        if (length < sizeof(ComplexSymbolDefinitionMessage)) {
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

        complex_symbol_definition_message = ComplexSymbolDefinitionMessage::parse(current);
        current += sizeof(ComplexSymbolDefinitionMessage);

        no_of_legs = complex_symbol_definition_message->no_of_legs.get();
        entry_index = 0;
        entry = nullptr;
    }

    // next entry
    bool next() {

        if (entry_index >= no_of_legs) {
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

        complex_symbol_definition_message = nullptr;

        no_of_legs = 0;
        entry_index = 0;
        entry = nullptr;
    }
};
}
