// Siac.Cqs.Output.Cta.v1.91: enums/LuldIndicator.hpp
#pragma once

#include <cstdint>
#include <ostream>
#include <string_view>

namespace siac::cqs::output::cta::v1_91 {

// Indicates the affect the Quote has on the Limit Up-Limit Down Price Band range.
enum class LuldIndicator : char {
    LimitUpLimitDownNotApplicable = ' ', // Limit Up Limit Down Not Applicable
    BidIsNonExecutable = 'A',            // Bid Is Non Executable
    OfferIsNonExecutable = 'B',          // Offer Is Non Executable
};

// The documented name of a code, or empty for one the specification does not list
std::string_view to_string(LuldIndicator value);

// The documented name, or the raw code when there is none
std::ostream& operator<<(std::ostream& out, LuldIndicator value);

} // namespace siac::cqs::output::cta::v1_91
