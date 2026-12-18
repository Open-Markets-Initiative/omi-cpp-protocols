// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: enums/SymbolPriceScaleCode.cpp
#include "SymbolPriceScaleCode.hpp"

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {

std::string_view to_string(SymbolPriceScaleCode value) {
    switch (value) {
        case SymbolPriceScaleCode::LowPricedSecurities: return "Low Priced Securities";
        case SymbolPriceScaleCode::MediumPricedSecurities: return "Medium Priced Securities";
        case SymbolPriceScaleCode::HighPricedSecurities: return "High Priced Securities";
        default: return {};
    }
}

std::ostream& operator<<(std::ostream& out, SymbolPriceScaleCode value) {
    const auto name = to_string(value);
    if (!name.empty()) { return out << name; }
    return out << static_cast<long long>(value);
}

} // namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m
