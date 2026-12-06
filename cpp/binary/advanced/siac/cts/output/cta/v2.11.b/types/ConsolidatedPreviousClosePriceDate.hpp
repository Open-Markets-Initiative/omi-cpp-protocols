// Siac.Cts.Output.Cta.v2.11.b: types/ConsolidatedPreviousClosePriceDate.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include "../cache/Required.hpp"

namespace siac::cts::output::cta::v2_11_b {

// consolidated_previous_close_price_date
struct consolidated_previous_close_price_date {

    static constexpr const char* name = "consolidated_previous_close_price_date";
    static constexpr std::size_t size = 4;
    static constexpr bool is_optional = true;
    static constexpr std::uint32_t null_value = 0;

    using result_type = std::optional<std::uint32_t>;
    using storage_type = result_type;

    consolidated_previous_close_price_date()
     : value{ static_cast<std::uint32_t>(__builtin_bswap32(null_value)) } {}

    consolidated_previous_close_price_date(std::uint32_t v)
     : value{ static_cast<std::uint32_t>(__builtin_bswap32(v)) } {}

    [[nodiscard]] result_type get() const {
        auto host = static_cast<std::uint32_t>(__builtin_bswap32(value));
        return host == null_value ? std::nullopt : result_type{host};
    }

    void set(std::uint32_t v) {
        value = __builtin_bswap32(v);
    }

    void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(null_value);
    }

    void set_null() {
        value = static_cast<std::uint32_t>(__builtin_bswap32(null_value));
    }

  protected:
    std::uint32_t value;
};
}
