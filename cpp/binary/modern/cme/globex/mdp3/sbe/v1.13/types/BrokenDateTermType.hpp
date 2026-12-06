// Cme.Globex.Mdp3.Sbe.v1.13: types/BrokenDateTermType.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

namespace cme::mdp3::v13 {


// Optionally used in tailor made repo contracts and defines the type of broken dates as requested by trader. Null = Not applicable, 0 = Custom, 1 = Quarterly, 2 = Monthly
struct BrokenDateTermType {

    static constexpr auto name = "Broken Date Term Type";
    static constexpr std::size_t size = 1;
    using type = std::uint8_t;
static const type no_value = 255;

    // default constructor: the null the model states, so an unset field reads as no value
    constexpr BrokenDateTermType()
     : value{ no_value } {}

    // standard constructor
    constexpr explicit BrokenDateTermType(const std::uint8_t &value)
     : value{ value } {}

    // get value of BrokenDateTermType field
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
