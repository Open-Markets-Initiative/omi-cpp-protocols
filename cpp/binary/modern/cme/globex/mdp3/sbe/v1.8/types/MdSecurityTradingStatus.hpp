// Cme.Globex.Mdp3.Sbe.v1.8: types/MdSecurityTradingStatus.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

namespace cme::mdp3::v8 {


// Identifies the current state of the instrument. In Security Definition message this tag is available in the Instrument Replay feed only
struct MdSecurityTradingStatus {

    static constexpr auto name = "Md Security Trading Status";
    static constexpr std::size_t size = 1;
    using type = std::uint8_t;
static const type no_value = 255;

    // default constructor: the null the model states, so an unset field reads as no value
    constexpr MdSecurityTradingStatus()
     : value{ no_value } {}

    // standard constructor
    constexpr explicit MdSecurityTradingStatus(const std::uint8_t &value)
     : value{ value } {}

    // get value of MdSecurityTradingStatus field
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
