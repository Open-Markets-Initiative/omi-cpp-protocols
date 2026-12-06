// Bse.BseIndia.Eobi.Fbe.v1.4: types/TradeCondition.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

namespace bse::bseindia::eobi::fbe::v1_4 {


// Indicates whether a synthetic match is occured.
struct TradeCondition {

    static constexpr auto name = "Trade Condition";
    static constexpr std::size_t size = 1;
    using type = std::uint8_t;
static const type no_value = 255;

    // default constructor: the null the model states, so an unset field reads as no value
    constexpr TradeCondition()
     : value{ no_value } {}

    // standard constructor
    constexpr explicit TradeCondition(const std::uint8_t &value)
     : value{ value } {}

    // get value of TradeCondition field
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
