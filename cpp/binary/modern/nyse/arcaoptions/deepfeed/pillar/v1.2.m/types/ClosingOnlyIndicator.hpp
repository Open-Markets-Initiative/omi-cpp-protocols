// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: types/ClosingOnlyIndicator.hpp
#pragma once

#include <cstddef>

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {


// Closing Only Indicator. NYSE Options Select - for intraday added series, this field will be zeroed out.
struct ClosingOnlyIndicator {

    static constexpr auto name = "Closing Only Indicator";
    static constexpr std::size_t size = 1;

    // default constructor
    constexpr ClosingOnlyIndicator()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit ClosingOnlyIndicator(const char &value)
     : value{ value } {}

    // get value of ClosingOnlyIndicator field
    [[nodiscard]] char get() const {
        return value;
    }

  protected:
    char value;
};
}
