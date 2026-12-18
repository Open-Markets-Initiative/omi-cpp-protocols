// Tmx.Tsx.QuantumFeedLevel2.Xmt.v2.10: iterators/AdminBodyIterator.hpp
#pragma once

#include "../definitions.hpp"
#include "../structs/BodyHeader.hpp"
#include "../types/AdminId.hpp"
#include "../types/HbInterval.hpp"

namespace tmx::tsx::quantumfeedlevel2::xmt::v2_10 {
// AdminBodyIterator
struct AdminBodyIterator {

    const std::byte* current = nullptr;
    // where the bytes walked end, or null where the caller states none
    const std::byte* end = nullptr;

    const FrameHeader* frame_header = nullptr;

    std::uint8_t num_body = 0;
    std::uint8_t entry_index = 0;
    const std::byte* entry = nullptr;

    // initialize iterator over a packet's bytes
    void initialize(const std::byte* data, std::size_t length) {
        // a packet too short for the header holds no entries
        if (length < sizeof(FrameHeader)) {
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

        frame_header = FrameHeader::parse(current);
        current += sizeof(FrameHeader);

        num_body = frame_header->num_body.get();

        // the first entry lies elsewhere than where FrameHeader ends: step over what is in front of it
        current += sizeof(BodyHeader);
        current += sizeof(AdminId);
        current += sizeof(HbInterval);

        entry_index = 0;
        entry = nullptr;
    }

    // next entry
    bool next() {

        if (entry_index >= num_body) {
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

        frame_header = nullptr;

        num_body = 0;
        entry_index = 0;
        entry = nullptr;
    }
};
}
