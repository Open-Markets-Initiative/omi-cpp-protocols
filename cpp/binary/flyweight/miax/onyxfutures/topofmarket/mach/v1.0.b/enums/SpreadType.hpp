// Miax.OnyxFutures.TopOfMarket.Mach.v1.0.b: enums/SpreadType.hpp
#pragma once

#include <cstdint>
#include <ostream>
#include <string_view>

namespace miax::onyxfutures::topofmarket::mach::v1_0_b {

// Spread Type
enum class SpreadType : char {
    StandardCalendarSpread = 'S', // Standard Calendar Spread
    EquityCalendarSpread = 'E',   // Equity Calendar Spread
    ButterflySpread = 'B',        // Butterfly Spread
};

// The documented name of a code, or empty for one the specification does not list
std::string_view to_string(SpreadType value);

// The documented name, or the raw code when there is none
std::ostream& operator<<(std::ostream& out, SpreadType value);

} // namespace miax::onyxfutures::topofmarket::mach::v1_0_b
