// Siac.Cqs.Output.Cta.v1.91: enums/LuldIndicator.cpp
#include "LuldIndicator.hpp"

namespace siac::cqs::output::cta::v1_91 {

std::string_view to_string(LuldIndicator value) {
    switch (value) {
        case LuldIndicator::LimitUpLimitDownNotApplicable: return "Limit Up Limit Down Not Applicable";
        case LuldIndicator::BidIsNonExecutable: return "Bid Is Non Executable";
        case LuldIndicator::OfferIsNonExecutable: return "Offer Is Non Executable";
        default: return {};
    }
}

std::ostream& operator<<(std::ostream& out, LuldIndicator value) {
    const auto name = to_string(value);
    if (!name.empty()) { return out << name; }
    return out << '\'' << static_cast<char>(value) << '\'';
}

} // namespace siac::cqs::output::cta::v1_91
