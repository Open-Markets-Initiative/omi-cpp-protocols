// B3.B3Derivatives.BinaryEntryPoint.Sbe.v8.3: types/SingleCancelRestatementReason.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

namespace b3::b3derivatives::binaryentrypoint::sbe::v8_3 {


// execRestatementReason
struct SingleCancelRestatementReason {

    static constexpr auto name = "Single Cancel Restatement Reason";
    static constexpr std::size_t size = 1;
    using type = std::uint8_t;
static const type no_value = 0;

    // default constructor: the null the model states, so an unset field reads as no value
    constexpr SingleCancelRestatementReason()
     : value{ no_value } {}

    // standard constructor
    constexpr explicit SingleCancelRestatementReason(const std::uint8_t &value)
     : value{ value } {}

    // get value of SingleCancelRestatementReason field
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
