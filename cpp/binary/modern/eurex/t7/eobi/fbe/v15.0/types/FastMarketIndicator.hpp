// Eurex.T7.Eobi.Fbe.v15.0: types/FastMarketIndicator.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

namespace eurex::t7::eobi::fbe::v15_0 {


// 
struct FastMarketIndicator {

    static constexpr auto name = "Fast Market Indicator";
    static constexpr std::size_t size = 1;
    using type = std::uint8_t;
static const type no_value = 0xFF;
static const type maximum_value = 1;
static const type minimum_value = 0;

    // default constructor: the null the model states, so an unset field reads as no value
    constexpr FastMarketIndicator()
     : value{ no_value } {}

    // standard constructor
    constexpr explicit FastMarketIndicator(const std::uint8_t &value)
     : value{ value } {}

    // get value of FastMarketIndicator field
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
