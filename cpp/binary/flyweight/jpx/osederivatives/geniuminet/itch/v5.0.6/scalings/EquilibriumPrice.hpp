// Jpx.OseDerivatives.GeniumInet.Itch.v5.0.6: scalings/EquilibriumPrice.hpp
#pragma once

#include <array>
#include <cstdint>
#include <ostream>

#include "../common/Decimal.hpp"

namespace jpx::osederivatives::geniuminet::itch::v5_0_6 {

// Equilibrium Price
// A mantissa whose scale decimals_in_price states: one of the denominators below makes it a
// fraction, any other recorded value is a count of decimal places. Both readings are here, for
// the caller holding the recorded value to choose between.
class EquilibriumPrice {
  public:
    // The denominators decimals_in_price may state; any other value it holds is a count of decimal places
    static constexpr std::array<std::int64_t, 1> denominators { 256 };

    constexpr EquilibriumPrice() = default;
    constexpr explicit EquilibriumPrice(std::int64_t mantissa) : mantissa_(mantissa) {}

    // The wire integer, unscaled
    constexpr std::int64_t mantissa() const { return mantissa_; }

    // Does the recorded value name one of the stated denominators, making this a fraction?
    static constexpr bool is_fraction(std::int64_t recorded) {
        for (const auto denominator : denominators) { if (denominator == recorded) { return true; } }
        return false;
    }

    // Is this an ordinary decimal instead, the recorded value counting its places?
    static constexpr bool is_decimal(std::int64_t recorded) { return !is_fraction(recorded); }

    // The mantissa over the denominator the recorded value names
    constexpr double fraction(std::int64_t recorded) const {
        return recorded == 0 ? static_cast<double>(mantissa_) : static_cast<double>(mantissa_) / static_cast<double>(recorded);
    }

    // The mantissa with the recorded number of decimal places
    constexpr Decimal decimal(std::int64_t recorded) const { return Decimal(mantissa_, -static_cast<int>(recorded)); }

    // Either reading, as the recorded value says
    double to_double(std::int64_t recorded) const {
        return is_fraction(recorded) ? fraction(recorded) : decimal(recorded).to_double();
    }

    constexpr bool operator==(const EquilibriumPrice& other) const { return mantissa_ == other.mantissa_; }
    constexpr bool operator!=(const EquilibriumPrice& other) const { return mantissa_ != other.mantissa_; }

  private:
    std::int64_t mantissa_ = 0;
};

// The mantissa: the scale is not in the message
inline std::ostream& operator<<(std::ostream& out, const EquilibriumPrice& value) { return out << value.mantissa(); }

} // namespace jpx::osederivatives::geniuminet::itch::v5_0_6
