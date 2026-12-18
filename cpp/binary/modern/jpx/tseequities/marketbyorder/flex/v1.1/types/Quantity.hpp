// Jpx.TseEquities.MarketByOrder.Flex.v1.1: types/Quantity.hpp
#pragma once

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>

namespace jpx::tseequities::marketbyorder::flex::v1_1 {

// Order quantity registered on the order book in number of shares
struct Quantity {

    static constexpr const char* name = "Quantity";
    static constexpr std::size_t size =  6;

    // 6 wire bytes, read into the type that holds them
    using type = std::uint64_t;

    // default constructor
    constexpr Quantity()
     : value{} {}

    // standard constructor
    constexpr explicit Quantity(const std::uint64_t number)
     : value{ bytes(number) } {}

    // get value of Quantity field
    [[nodiscard]] std::uint64_t get() const {
        std::uint64_t result = 0;
        for (std::size_t index = 0; index < size; ++index) {
            result = static_cast<std::uint64_t>((result << 8) | value[index]);
        }

        return result;
    }

  protected:
    // the value's bytes, as the wire holds them
    static constexpr std::array<std::uint8_t, size> bytes(const std::uint64_t number) {
        std::array<std::uint8_t, size> result{};
        for (std::size_t index = size; index > 0; --index) {
            result[index - 1] = static_cast<std::uint8_t>(number >> (((size - index)) * 8));
        }

        return result;
    }

    std::array<std::uint8_t, size> value;
};
}
