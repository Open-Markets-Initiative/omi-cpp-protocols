// Siac.Cts.Output.Cta.v2.11.b: types/CorrectedPriorDayTradeDateAndTimeOptional.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include "../cache/Required.hpp"

namespace siac::cts::output::cta::v2_11_b {

// corrected_prior_day_trade_date_and_time_optional
struct corrected_prior_day_trade_date_and_time_optional {

    static constexpr const char* name = "corrected_prior_day_trade_date_and_time_optional";
    static constexpr std::size_t size = 8;
    static constexpr bool is_optional = true;
    static constexpr std::uint64_t null_value = 0ULL;

    using result_type = std::optional<std::uint64_t>;
    using storage_type = result_type;

    constexpr corrected_prior_day_trade_date_and_time_optional()
     : value{ null_value } {}

    constexpr corrected_prior_day_trade_date_and_time_optional(std::uint64_t v)
     : value{ v } {}

    [[nodiscard]] constexpr result_type get() const {
        return value == null_value ? std::nullopt : result_type{value};
    }

    constexpr void set(std::uint64_t v) {
        value = v;
    }

    constexpr void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(null_value);
    }

    constexpr void set_null() {
        value = null_value;
    }

  protected:
    std::uint64_t value;
};
}
