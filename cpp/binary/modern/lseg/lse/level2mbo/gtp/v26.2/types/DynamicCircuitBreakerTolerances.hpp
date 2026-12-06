// Lseg.Lse.Level2Mbo.Gtp.v26.2: types/DynamicCircuitBreakerTolerances.hpp
#pragma once

#include <cstddef>
#include <cstdint>

namespace lseg::lse::level2mbo::gtp::v26_2 {

// Dynamic Circuit Breaker Tolerance (%) of the instrument.
struct DynamicCircuitBreakerTolerances {

    static constexpr const char* name = "Dynamic Circuit Breaker Tolerances";
    static constexpr std::size_t size =  8;
    static constexpr std::size_t precision = 8;
    static constexpr double denominator = 100000000;
    using type = std::int64_t;

    // sign and magnitude: the top bit of the width is the sign, the bits below it the magnitude
    static constexpr std::uint64_t sign = static_cast<std::uint64_t>(std::uint64_t{ 1 } << (8 * 8 - 1));

    // the number the wire's bits state; a set sign over a zero magnitude reads as zero
    [[nodiscard]] static constexpr std::int64_t from_wire(const std::int64_t held) {
        const auto raw = static_cast<std::uint64_t>(held);
        const auto magnitude = static_cast<std::int64_t>(raw & static_cast<std::uint64_t>(sign - 1));
        return (raw & sign) == 0 ? magnitude : static_cast<std::int64_t>(-magnitude);
    }

    // the wire's bits for a number; the type's minimum has no magnitude below the sign and writes a negative zero
    [[nodiscard]] static constexpr std::int64_t to_wire(const std::int64_t number) {
        const auto raw = static_cast<std::uint64_t>(number);
        return static_cast<std::int64_t>(number < 0 ? static_cast<std::uint64_t>(sign | (static_cast<std::uint64_t>(std::uint64_t{ 0 } - raw) & static_cast<std::uint64_t>(sign - 1))) : raw);
    }

    // default constructor
    constexpr DynamicCircuitBreakerTolerances()
     : value{ 0 } {}

    // constructor for DynamicCircuitBreakerTolerances field
    constexpr explicit DynamicCircuitBreakerTolerances(const std::int64_t value)
     : value{ to_wire(value) } {}

    // get underlying integer of DynamicCircuitBreakerTolerances field
    [[nodiscard]] std::int64_t integer() const {
        return from_wire(value);
    }

    // decimal value of DynamicCircuitBreakerTolerances field
    [[nodiscard]] double get() const {
        return integer() / denominator;
    }

  protected:
    std::int64_t value;
};
}
