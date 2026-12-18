// Jpx.OseDerivatives.GeniumInet.Itch.v5.0.6: enums/DecimalsInNominalValue.cpp
#include "DecimalsInNominalValue.hpp"

namespace jpx::osederivatives::geniuminet::itch::v5_0_6 {

std::string_view to_string(DecimalsInNominalValue value) {
    switch (value) {
        case DecimalsInNominalValue::ZeroDecimals: return "Zero Decimals";
        case DecimalsInNominalValue::OneDecimals: return "One Decimals";
        case DecimalsInNominalValue::TwoDecimals: return "Two Decimals";
        case DecimalsInNominalValue::ThreeDecimals: return "Three Decimals";
        case DecimalsInNominalValue::FourDecimals: return "Four Decimals";
        case DecimalsInNominalValue::FiveDecimals: return "Five Decimals";
        case DecimalsInNominalValue::SixDecimals: return "Six Decimals";
        case DecimalsInNominalValue::SevenDecimals: return "Seven Decimals";
        case DecimalsInNominalValue::EightDecimals: return "Eight Decimals";
        case DecimalsInNominalValue::NineDecimals: return "Nine Decimals";
        default: return {};
    }
}

std::ostream& operator<<(std::ostream& out, DecimalsInNominalValue value) {
    const auto name = to_string(value);
    if (!name.empty()) { return out << name; }
    return out << static_cast<long long>(value);
}

} // namespace jpx::osederivatives::geniuminet::itch::v5_0_6
