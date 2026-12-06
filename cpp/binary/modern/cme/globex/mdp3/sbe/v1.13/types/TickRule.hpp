// Cme.Globex.Mdp3.Sbe.v1.13: types/TickRule.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

namespace cme::mdp3::v13 {


// VTT code referencing variable tick table
struct TickRule {

    static constexpr auto name = "Tick Rule";
    static constexpr std::size_t size = 1;
    using type = std::int8_t;
static const type no_value = 127;

    // default constructor: the null the model states, so an unset field reads as no value
    constexpr TickRule()
     : value{ no_value } {}

    // standard constructor
    constexpr explicit TickRule(const std::int8_t &value)
     : value{ value } {}

    // get value of TickRule field
    [[nodiscard]] std::int8_t get() const {
        return value;
    }

    // value, or empty where it equals the null sentinel
    [[nodiscard]] std::optional<std::int8_t> try_get() const {
        const auto current = get();
        return current == no_value ? std::nullopt : std::optional<std::int8_t>{ current };
    }

  protected:
    std::int8_t value;
};
}
