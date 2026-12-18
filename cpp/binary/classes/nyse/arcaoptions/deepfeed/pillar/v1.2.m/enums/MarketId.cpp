// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: enums/MarketId.cpp
#include "MarketId.hpp"

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {

std::string_view to_string(MarketId value) {
    switch (value) {
        case MarketId::NyseEquities: return "Nyse Equities";
        case MarketId::NyseArcaEquities: return "Nyse Arca Equities";
        case MarketId::NyseArcaOptions: return "Nyse Arca Options";
        case MarketId::NyseAmericanOptions: return "Nyse American Options";
        case MarketId::NyseAmericanEquities: return "Nyse American Equities";
        case MarketId::NyseNationalEquities: return "Nyse National Equities";
        case MarketId::NyseTexasEquities: return "Nyse Texas Equities";
        case MarketId::NyseOptionsSelect: return "Nyse Options Select";
        default: return {};
    }
}

std::ostream& operator<<(std::ostream& out, MarketId value) {
    const auto name = to_string(value);
    if (!name.empty()) { return out << name; }
    return out << static_cast<long long>(value);
}

} // namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m
