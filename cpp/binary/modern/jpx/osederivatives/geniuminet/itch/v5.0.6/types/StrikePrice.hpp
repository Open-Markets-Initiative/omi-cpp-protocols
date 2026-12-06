// Jpx.OseDerivatives.GeniumInet.Itch.v5.0.6: types/StrikePrice.hpp
#pragma once

#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace jpx::osederivatives::geniuminet::itch::v5_0_6 {

// Derivative strike price
struct StrikePrice {

    static constexpr const char* name = "Strike Price";
    static constexpr std::size_t size =  4;
    using type = std::int32_t;
static const type no_value = -2147483648;

    // default constructor: the null the model states
    constexpr StrikePrice()
     : value{ std::byteswap(no_value) } {}

    // constructor for StrikePrice field
    constexpr explicit StrikePrice(const std::int32_t value)
     : value{ std::byteswap(value) } {}

    // get underlying integer of StrikePrice field
    [[nodiscard]] std::int32_t integer() const {
        return std::byteswap(value);
    }

    // does StrikePrice hold a value, rather than the one reserved for none
    [[nodiscard]] bool has_value() const {
        return integer() != no_value;
    }

    // the exponent decimalsinstrikeprice states, or 0 for a code it does not state
    [[nodiscard]] static constexpr int exponent(const std::uint16_t code) {
        switch (code) {
            case 0: return 0;
            case 1: return -1;
            case 2: return -2;
            case 3: return -3;
            case 4: return -4;
            case 5: return -5;
            case 6: return -6;
            case 7: return -7;
            case 8: return -8;
            case 9: return -9;
            default: return 0;
        }
    }

    // a code states an exponent, so this always reads as a decimal and never as a fraction.
    // Both predicates are here, and mean the same as they do on a fraction, so a caller can ask
    // either type the same question.
    [[nodiscard]] static constexpr bool is_decimal(const std::uint16_t) {
        return true;
    }

    [[nodiscard]] static constexpr bool is_fraction(const std::uint16_t) {
        return false;
    }

    // does decimalsinstrikeprice state this code? Where it does not, exponent() falls back to zero and the
    // mantissa reads unscaled, so a caller that needs to say so asks this and reports the code
    // it was handed rather than presenting a price the venue did not state
    [[nodiscard]] static constexpr bool is_stated(const std::uint16_t code) {
        switch (code) {
            case 0: return true;
            case 1: return true;
            case 2: return true;
            case 3: return true;
            case 4: return true;
            case 5: return true;
            case 6: return true;
            case 7: return true;
            case 8: return true;
            case 9: return true;
            default: return false;
        }
    }

    // decimal value of StrikePrice field, scaled by the code decimalsinstrikeprice states
    [[nodiscard]] double get(const std::uint16_t code) const {
        return static_cast<double>(integer()) * std::pow(10.0, static_cast<double>(exponent(code)));
    }

  protected:
    std::int32_t value;
};
}
