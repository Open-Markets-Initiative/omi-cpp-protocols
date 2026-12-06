// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: types/OptionsStatusMarketState.hpp
#pragma once

#include <cstddef>

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {


// The current Market State.
struct OptionsStatusMarketState {

    static constexpr auto name = "Options Status Market State";
    static constexpr std::size_t size = 1;

    // default constructor
    constexpr OptionsStatusMarketState()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit OptionsStatusMarketState(const char &value)
     : value{ value } {}

    // get value of OptionsStatusMarketState field
    [[nodiscard]] char get() const {
        return value;
    }

  protected:
    char value;
};
}
