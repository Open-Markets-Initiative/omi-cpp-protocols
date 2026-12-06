// Siac.Cts.Output.Cta.v2.11.b: types/PreviousClosePriceDate.hpp
#pragma once

#include <bit>
#include <cstddef>
#include <cstdint>

namespace siac::cts::output::cta::v2_11_b {

// Represents the date the security last traded. Represented in seconds since Epoch
struct PreviousClosePriceDate {

    static constexpr const char* name = "Previous Close Price Date";
    static constexpr std::size_t size =  4;
    using type = std::uint32_t;
static const type no_value = 0;

    // default constructor: the null the model states, where it states one
    constexpr PreviousClosePriceDate()
     : value{ std::byteswap(no_value) } {}

    // standard constructor
    constexpr explicit PreviousClosePriceDate(const std::uint32_t value)
     : value{ std::byteswap(value) } {}

    // get value of PreviousClosePriceDate field
    [[nodiscard]] std::uint32_t get() const {
        return std::byteswap(value);
    }

  protected:
    std::uint32_t value;
};
}
