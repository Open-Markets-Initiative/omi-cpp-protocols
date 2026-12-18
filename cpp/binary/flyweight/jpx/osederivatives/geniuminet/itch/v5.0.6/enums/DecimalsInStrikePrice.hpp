// Jpx.OseDerivatives.GeniumInet.Itch.v5.0.6: enums/DecimalsInStrikePrice.hpp
#pragma once

#include <cstdint>
#include <ostream>
#include <string_view>

namespace jpx::osederivatives::geniuminet::itch::v5_0_6 {

// Decimals in Strike Price
enum class DecimalsInStrikePrice : std::uint16_t {
    ZeroDecimals = 0,  // Zero Decimals
    OneDecimals = 1,   // One Decimals
    TwoDecimals = 2,   // Two Decimals
    ThreeDecimals = 3, // Three Decimals
    FourDecimals = 4,  // Four Decimals
    FiveDecimals = 5,  // Five Decimals
    SixDecimals = 6,   // Six Decimals
    SevenDecimals = 7, // Seven Decimals
    EightDecimals = 8, // Eight Decimals
    NineDecimals = 9,  // Nine Decimals
};

// The documented name of a code, or empty for one the specification does not list
std::string_view to_string(DecimalsInStrikePrice value);

// The documented name, or the raw code when there is none
std::ostream& operator<<(std::ostream& out, DecimalsInStrikePrice value);

} // namespace jpx::osederivatives::geniuminet::itch::v5_0_6
