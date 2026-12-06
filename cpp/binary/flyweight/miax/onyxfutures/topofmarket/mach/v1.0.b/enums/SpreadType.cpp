// Miax.OnyxFutures.TopOfMarket.Mach.v1.0.b: enums/SpreadType.cpp
#include "SpreadType.hpp"

namespace miax::onyxfutures::topofmarket::mach::v1_0_b {

std::string_view to_string(SpreadType value) {
    switch (value) {
        case SpreadType::StandardCalendarSpread: return "Standard Calendar Spread";
        case SpreadType::EquityCalendarSpread: return "Equity Calendar Spread";
        case SpreadType::ButterflySpread: return "Butterfly Spread";
        default: return {};
    }
}

std::ostream& operator<<(std::ostream& out, SpreadType value) {
    const auto name = to_string(value);
    if (!name.empty()) { return out << name; }
    return out << '\'' << static_cast<char>(value) << '\'';
}

} // namespace miax::onyxfutures::topofmarket::mach::v1_0_b
