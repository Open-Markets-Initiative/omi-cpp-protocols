// Eurex.T7.Eobi.Fbe.v13.0: types/PrevPriceHhiIndicator.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

namespace eurex::t7::eobi::fbe::v13_0 {


// 
struct PrevPriceHhiIndicator {

    static constexpr auto name = "Prev Price Hhi Indicator";
    static constexpr std::size_t size = 1;
    using type = std::int8_t;
static const type no_value = -128;
static const type maximum_value = 100;
static const type minimum_value = -1;

    // default constructor: the null the model states, so an unset field reads as no value
    constexpr PrevPriceHhiIndicator()
     : value{ no_value } {}

    // standard constructor
    constexpr explicit PrevPriceHhiIndicator(const std::int8_t &value)
     : value{ value } {}

    // get value of PrevPriceHhiIndicator field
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
