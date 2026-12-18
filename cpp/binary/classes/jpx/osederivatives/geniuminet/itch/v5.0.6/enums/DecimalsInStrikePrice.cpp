// Jpx.OseDerivatives.GeniumInet.Itch.v5.0.6: enums/DecimalsInStrikePrice.cpp
#include "DecimalsInStrikePrice.hpp"

namespace jpx::osederivatives::geniuminet::itch::v5_0_6 {

std::string_view to_string(DecimalsInStrikePrice value) {
    switch (value) {
        case DecimalsInStrikePrice::ZeroDecimals: return "Zero Decimals";
        case DecimalsInStrikePrice::OneDecimals: return "One Decimals";
        case DecimalsInStrikePrice::TwoDecimals: return "Two Decimals";
        case DecimalsInStrikePrice::ThreeDecimals: return "Three Decimals";
        case DecimalsInStrikePrice::FourDecimals: return "Four Decimals";
        case DecimalsInStrikePrice::FiveDecimals: return "Five Decimals";
        case DecimalsInStrikePrice::SixDecimals: return "Six Decimals";
        case DecimalsInStrikePrice::SevenDecimals: return "Seven Decimals";
        case DecimalsInStrikePrice::EightDecimals: return "Eight Decimals";
        case DecimalsInStrikePrice::NineDecimals: return "Nine Decimals";
        default: return {};
    }
}

std::ostream& operator<<(std::ostream& out, DecimalsInStrikePrice value) {
    const auto name = to_string(value);
    if (!name.empty()) { return out << name; }
    return out << static_cast<long long>(value);
}

} // namespace jpx::osederivatives::geniuminet::itch::v5_0_6
