// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: types/Mpv.hpp
#pragma once

#include <cstddef>
#include <cstdint>

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {

// The minimum trade price increment for this security on the Pillar equity markets, in 100ths of a cent. Typically 1, or $0.0001, but for some Tick Pilot stocks, can be 500, or $0.05. Only populated for the Top and Deep feeds, not for the Complex feed.
struct Mpv {

    static constexpr const char* name = "Mpv";
    static constexpr std::size_t size =  2;
    static constexpr std::size_t precision = 4;
    static constexpr double denominator = 10000;
    using type = std::uint16_t;

    // default constructor
    constexpr Mpv()
     : value{ 0 } {}

    // constructor for Mpv field
    constexpr explicit Mpv(const std::uint16_t value)
     : value{ value } {}

    // get underlying integer of Mpv field
    [[nodiscard]] std::uint16_t integer() const {
        return value;
    }

    // decimal value of Mpv field
    [[nodiscard]] double get() const {
        return integer() / denominator;
    }

  protected:
    std::uint16_t value;
};
}
