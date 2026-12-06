// Cboe.CfeFutures.MulticastDepthOfBook.Pitch.v1.2.22: types/PriceLong.hpp
#pragma once

#include <cstddef>
#include <cstdint>

namespace cboe::cfefutures::multicastdepthofbook::pitch::v1_2_22 {

// The limit order price.
struct PriceLong {

    static constexpr const char* name = "Price Long";
    static constexpr std::size_t size =  8;
    static constexpr std::size_t precision = 4;
    static constexpr double denominator = 10000;
    using type = std::int64_t;

    // default constructor
    constexpr PriceLong()
     : value{ 0 } {}

    // constructor for PriceLong field
    constexpr explicit PriceLong(const std::int64_t value)
     : value{ value } {}

    // get underlying integer of PriceLong field
    [[nodiscard]] std::int64_t integer() const {
        return value;
    }

    // decimal value of PriceLong field
    [[nodiscard]] double get() const {
        return integer() / denominator;
    }

  protected:
    std::int64_t value;
};
}
