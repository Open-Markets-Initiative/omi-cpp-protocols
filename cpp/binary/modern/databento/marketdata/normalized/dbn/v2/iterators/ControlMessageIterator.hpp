// Databento.MarketData.Normalized.Dbn.v2: iterators/ControlMessageIterator.hpp
#pragma once

#include "../definitions.hpp"

namespace databento::marketdata::normalized::dbn::v2 {
// ControlMessageIterator
struct ControlMessageIterator {

    const std::byte* current = nullptr;
    const std::byte* end = nullptr;
    const std::byte* message = nullptr;

    // initialize over reassembled byte stream
    void initialize(const std::byte* data, std::size_t bytes) {
        current = data;
        end = data + bytes;
        message = nullptr;
    }

    // next line, ended by its terminator: it spans message up to current
    bool next() {

        if (current >= end) {
            return false;
        }

        const std::byte* stop = current;
        while (stop < end && *stop != std::byte{ 10 }) {
            ++stop;
        }

        if (stop == end) {
            return false;
        }

        message = current;
        current = stop + 1;

        return true;
    }

    // reset iterator
    void reset() {
        current = nullptr;
        end = nullptr;
        message = nullptr;
    }
};
}
