// Jpx.OseDerivatives.GeniumInet.Itch.v5.0.6: types/StrikePrice.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include "../cache/Required.hpp"

namespace jpx::osederivatives::geniuminet::itch::v5_0_6 {

// strike_price
struct strike_price {

    static constexpr const char* name = "strike_price";
    static constexpr std::size_t size = 4;
    static constexpr bool is_optional = true;
    static constexpr std::int32_t null_value = -2147483648;

    using result_type = std::optional<std::int32_t>;
    using storage_type = result_type;

    strike_price()
     : value{ static_cast<std::int32_t>(__builtin_bswap32(null_value)) } {}

    strike_price(std::int32_t v)
     : value{ static_cast<std::int32_t>(__builtin_bswap32(v)) } {}

    [[nodiscard]] result_type get() const {
        auto host = static_cast<std::int32_t>(__builtin_bswap32(value));
        return host == null_value ? std::nullopt : result_type{host};
    }

    void set(std::int32_t v) {
        value = __builtin_bswap32(v);
    }

    void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(null_value);
    }

    void set_null() {
        value = static_cast<std::int32_t>(__builtin_bswap32(null_value));
    }

  protected:
    std::int32_t value;
};
}
