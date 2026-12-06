// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: types/LateCloseEligible.hpp
#pragma once

#include <cstddef>
#include <cstdint>

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {


// The Outright series for the underlying symbol is eligible for a later Core session close. 0 - Not eligible, 1 - Eligible.
struct LateCloseEligible {

    static constexpr auto name = "Late Close Eligible";
    static constexpr std::size_t size = 1;
    using type = std::uint8_t;

    // default constructor
    constexpr LateCloseEligible()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit LateCloseEligible(const std::uint8_t &value)
     : value{ value } {}

    // get value of LateCloseEligible field
    [[nodiscard]] std::uint8_t get() const {
        return value;
    }

  protected:
    std::uint8_t value;
};
}
