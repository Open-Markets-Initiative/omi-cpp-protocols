// Cme.Globex.Mdp3.Sbe.v1.13: types/OpenCloseSettlFlag.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

namespace cme::mdp3::v13 {


// Flag describing IOP and Open Price entries
struct OpenCloseSettlFlag {

    static constexpr auto name = "Open Close Settl Flag";
    static constexpr std::size_t size = 1;
    using type = std::uint8_t;
static const type no_value = 255;

    // default constructor: the null the model states, so an unset field reads as no value
    constexpr OpenCloseSettlFlag()
     : value{ no_value } {}

    // standard constructor
    constexpr explicit OpenCloseSettlFlag(const std::uint8_t &value)
     : value{ value } {}

    // get value of OpenCloseSettlFlag field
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
