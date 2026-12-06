// Jpx.OseDerivatives.GeniumInet.Itch.v5.0.6: types/EquilibriumPrice.hpp
#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace jpx::osederivatives::geniuminet::itch::v5_0_6 {

// Equilibrium Price
struct EquilibriumPrice {

    static constexpr const char* name = "Equilibrium Price";
    static constexpr std::size_t size =  4;
    using type = std::int32_t;

    // the denominators decimalsinprice states; any other value it holds is a count of decimal places
    static constexpr std::array<std::int64_t, 1> denominators { 256 };
static const type no_value = -2147483648;

    // default constructor: the null the model states
    constexpr EquilibriumPrice()
     : value{ std::byteswap(no_value) } {}

    // constructor for EquilibriumPrice field
    constexpr explicit EquilibriumPrice(const std::int32_t value)
     : value{ std::byteswap(value) } {}

    // get underlying integer of EquilibriumPrice field
    [[nodiscard]] std::int32_t integer() const {
        return std::byteswap(value);
    }

    // does EquilibriumPrice hold a value, rather than the one reserved for none
    [[nodiscard]] bool has_value() const {
        return integer() != no_value;
    }

    // does decimalsinprice name one of the stated denominators, making this a fraction
    [[nodiscard]] static constexpr bool is_fraction(const std::int64_t recorded) {
        return std::ranges::find(denominators, recorded) != denominators.end();
    }

    // is this an ordinary decimal instead, decimalsinprice counting its places
    [[nodiscard]] static constexpr bool is_decimal(const std::int64_t recorded) {
        return !is_fraction(recorded);
    }

    // mantissa over the denominator decimalsinprice names
    [[nodiscard]] double fraction(const std::int64_t recorded) const {
        return recorded == 0 ? static_cast<double>(integer())
                             : static_cast<double>(integer()) / static_cast<double>(recorded);
    }

    // mantissa shifted by the places decimalsinprice counts
    [[nodiscard]] double decimal(const std::int64_t recorded) const {
        return static_cast<double>(integer()) / std::pow(10.0, static_cast<double>(recorded));
    }

    // value of EquilibriumPrice field, read the way decimalsinprice says to read it
    [[nodiscard]] double get(const std::int64_t recorded) const {
        return is_fraction(recorded) ? fraction(recorded) : decimal(recorded);
    }

  protected:
    std::int32_t value;
};
}
