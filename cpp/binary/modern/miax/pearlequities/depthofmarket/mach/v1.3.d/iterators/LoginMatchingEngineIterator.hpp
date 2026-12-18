// Miax.PearlEquities.DepthOfMarket.Mach.v1.3.d: iterators/LoginMatchingEngineIterator.hpp
#pragma once

#include "../definitions.hpp"

namespace miax::pearlequities::depthofmarket::mach::v1_3_d {
// LoginMatchingEngineIterator
struct LoginMatchingEngineIterator {

    const std::byte* current = nullptr;
    // where the bytes walked end, or null where the caller states none
    const std::byte* end = nullptr;

    const LoginResponse* login_response = nullptr;

    std::uint8_t number_of_matching_engines = 0;
    std::uint8_t entry_index = 0;
    const std::byte* entry = nullptr;

    // initialize iterator over a packet's bytes
    void initialize(const std::byte* data, std::size_t length) {
        // a packet too short for the header holds no entries
        if (length < sizeof(LoginResponse)) {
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

        login_response = LoginResponse::parse(current);
        current += sizeof(LoginResponse);

        number_of_matching_engines = login_response->number_of_matching_engines.get();
        entry_index = 0;
        entry = nullptr;
    }

    // next entry
    bool next() {

        if (entry_index >= number_of_matching_engines) {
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

        login_response = nullptr;

        number_of_matching_engines = 0;
        entry_index = 0;
        entry = nullptr;
    }
};
}
