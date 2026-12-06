// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: enums/LateCloseEligible.cpp
#include "LateCloseEligible.hpp"

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {

std::string_view to_string(LateCloseEligible value) {
    switch (value) {
        case LateCloseEligible::NotEligible: return "Not Eligible";
        case LateCloseEligible::Eligible: return "Eligible";
        default: return {};
    }
}

std::ostream& operator<<(std::ostream& out, LateCloseEligible value) {
    const auto name = to_string(value);
    if (!name.empty()) { return out << name; }
    return out << static_cast<long long>(value);
}

} // namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m
