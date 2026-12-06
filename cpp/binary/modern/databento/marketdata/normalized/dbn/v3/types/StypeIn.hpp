// Databento.MarketData.Normalized.Dbn.v3: types/StypeIn.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

namespace databento::marketdata::normalized::dbn::v3 {


// The input symbology type
struct StypeIn {

    static constexpr auto name = "Stype In";
    static constexpr std::size_t size = 1;
    using type = std::uint8_t;
static const type no_value = 255;

    // default constructor: the null the model states, so an unset field reads as no value
    constexpr StypeIn()
     : value{ no_value } {}

    // standard constructor
    constexpr explicit StypeIn(const std::uint8_t &value)
     : value{ value } {}

    // get value of StypeIn field
    [[nodiscard]] std::uint8_t get() const {
        return value;
    }

    // value, or empty where it equals the null sentinel
    [[nodiscard]] std::optional<std::uint8_t> try_get() const {
        const auto current = get();
        return current == no_value ? std::nullopt : std::optional<std::uint8_t>{ current };
    }

  protected:
    std::uint8_t value;
};
}
