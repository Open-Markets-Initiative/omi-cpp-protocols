// Tmx.Tsx.QuantumFeedLevel2.Xmt.v2.10: types/StockGroup.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

namespace tmx::tsx::quantumfeedlevel2::xmt::v2_10 {


// An Identifier Of The Stock Group
struct StockGroup {

    static constexpr auto name = "Stock Group";
    static constexpr std::size_t size = 1;
    using type = std::uint8_t;
static const type no_value = 0;

    // default constructor: the null the model states, so an unset field reads as no value
    constexpr StockGroup()
     : value{ no_value } {}

    // standard constructor
    constexpr explicit StockGroup(const std::uint8_t &value)
     : value{ value } {}

    // get value of StockGroup field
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
