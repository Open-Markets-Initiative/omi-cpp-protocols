// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: enums/LateCloseEligible.hpp
#pragma once

#include <cstdint>
#include <ostream>
#include <string_view>

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {

// The Outright series for the underlying symbol is eligible for a later Core session close. 0
// - Not eligible, 1 - Eligible.
enum class LateCloseEligible : std::uint8_t {
    NotEligible = 0, // Not Eligible
    Eligible = 1,    // Eligible
};

// The documented name of a code, or empty for one the specification does not list
std::string_view to_string(LateCloseEligible value);

// The documented name, or the raw code when there is none
std::ostream& operator<<(std::ostream& out, LateCloseEligible value);

} // namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m
