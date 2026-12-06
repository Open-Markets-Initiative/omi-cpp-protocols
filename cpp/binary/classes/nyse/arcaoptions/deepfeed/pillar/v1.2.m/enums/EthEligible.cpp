// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: enums/EthEligible.cpp
#include "EthEligible.hpp"

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {

std::string_view to_string(EthEligible value) {
    switch (value) {
        case EthEligible::NotEligible: return "Not Eligible";
        case EthEligible::Eligible: return "Eligible";
        default: return {};
    }
}

std::ostream& operator<<(std::ostream& out, EthEligible value) {
    const auto name = to_string(value);
    if (!name.empty()) { return out << name; }
    return out << static_cast<long long>(value);
}

} // namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m
