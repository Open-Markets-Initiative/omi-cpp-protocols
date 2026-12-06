// Lseg.Lse.Level2Mbo.Gtp.v26.2: types/DynamicCircuitBreakerTolerances.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include "../cache/Required.hpp"

namespace lseg::lse::level2mbo::gtp::v26_2 {

// dynamic_circuit_breaker_tolerances
struct dynamic_circuit_breaker_tolerances {

    static constexpr const char* name = "dynamic_circuit_breaker_tolerances";
    static constexpr std::size_t size = 8;
    static constexpr bool is_optional = false;
    static constexpr int exponent = -8;

    using result_type = required<std::int64_t>;
    using storage_type = result_type;

    static constexpr std::uint64_t sign = static_cast<std::uint64_t>(std::uint64_t{ 1 } << (64 - 1));

    // The number the wire's bits state: the magnitude, negated under a set sign.
    [[nodiscard]] static constexpr std::int64_t from_wire(std::uint64_t held) {
        const std::uint64_t host = held;
        const auto magnitude = static_cast<std::int64_t>(host & static_cast<std::uint64_t>(sign - 1));
        return (host & sign) == 0 ? magnitude : static_cast<std::int64_t>(-magnitude);
    }

    // The wire's bits for a number: its magnitude, under the sign when negative; the type's minimum writes a negative zero.
    [[nodiscard]] static constexpr std::uint64_t to_wire(std::int64_t v) {
        const auto raw = static_cast<std::uint64_t>(v);
        const std::uint64_t host = v < 0 ? static_cast<std::uint64_t>(sign | (static_cast<std::uint64_t>(std::uint64_t{ 0 } - raw) & static_cast<std::uint64_t>(sign - 1))) : raw;
        return host;
    }

    constexpr dynamic_circuit_breaker_tolerances()
     : value{ 0 } {}

    constexpr dynamic_circuit_breaker_tolerances(std::int64_t v)
     : value{ to_wire(v) } {}

    [[nodiscard]] constexpr result_type get() const {
        return result_type{from_wire(value)};
    }

    constexpr void set(std::int64_t v) {
        value = to_wire(v);
    }

    constexpr void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(0);
    }

  protected:
    std::uint64_t value;
};
}
