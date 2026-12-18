// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: types/SymbolPriceScaleCode.hpp
#pragma once

#include <cstddef>
#include <cstdint>

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {


// Specifies placement of the decimal point in price fields for this security.
struct SymbolPriceScaleCode {

    static constexpr auto name = "Symbol Price Scale Code";
    static constexpr std::size_t size = 1;
    using type = std::uint8_t;

    // default constructor
    constexpr SymbolPriceScaleCode()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit SymbolPriceScaleCode(const std::uint8_t &value)
     : value{ value } {}

    // get value of SymbolPriceScaleCode field
    [[nodiscard]] std::uint8_t get() const {
        return value;
    }

  protected:
    std::uint8_t value;
};
}
