// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: enums/SeriesType.hpp
#pragma once

#include <cstdint>
#include <ostream>
#include <string_view>

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {

// Identifies series type.
enum class SeriesType : std::uint8_t {
    Standard = 0,       // Standard
    Flex = 1,           // Flex
    FlexPercentage = 2, // Flex Percentage
    Binary = 4,         // Binary
};

// The documented name of a code, or empty for one the specification does not list
std::string_view to_string(SeriesType value);

// The documented name, or the raw code when there is none
std::ostream& operator<<(std::ostream& out, SeriesType value);

} // namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m
