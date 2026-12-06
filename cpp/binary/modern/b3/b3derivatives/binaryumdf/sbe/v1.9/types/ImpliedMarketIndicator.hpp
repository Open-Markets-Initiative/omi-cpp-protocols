// B3.B3Derivatives.BinaryUmdf.Sbe.v1.9: types/ImpliedMarketIndicator.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

namespace b3::b3derivatives::binaryumdf::sbe::v1_9 {


// impliedMarketIndicator
struct ImpliedMarketIndicator {

    static constexpr auto name = "Implied Market Indicator";
    static constexpr std::size_t size = 1;
    using type = std::uint8_t;
static const type no_value = 255;

    // default constructor: the null the model states, so an unset field reads as no value
    constexpr ImpliedMarketIndicator()
     : value{ no_value } {}

    // standard constructor
    constexpr explicit ImpliedMarketIndicator(const std::uint8_t &value)
     : value{ value } {}

    // get value of ImpliedMarketIndicator field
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
