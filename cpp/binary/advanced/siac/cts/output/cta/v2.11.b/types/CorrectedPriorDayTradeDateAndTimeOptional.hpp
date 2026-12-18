// Siac.Cts.Output.Cta.v2.11.b: types/CorrectedPriorDayTradeDateAndTimeOptional.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <array>
#include <cstring>
#include <optional>
#include "../structs/CorrectedPriorDayTradeDateAndTime.hpp"

namespace siac::cts::output::cta::v2_11_b {

// corrected_prior_day_trade_date_and_time_optional
struct corrected_prior_day_trade_date_and_time_optional {

    static constexpr const char* name = "corrected_prior_day_trade_date_and_time_optional";
    static constexpr std::size_t size = 8;
    static constexpr bool is_optional = true;
    // the bytes it holds where it holds no value: its null value, 0, laid as its traits lay a number
    static constexpr std::array<unsigned char, 8> null_bytes{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

    using result_type = std::optional<corrected_prior_day_trade_date_and_time>;
    using storage_type = corrected_prior_day_trade_date_and_time;

    corrected_prior_day_trade_date_and_time_optional() {
        set_null();
    }

    corrected_prior_day_trade_date_and_time_optional(const corrected_prior_day_trade_date_and_time& v)
     : value{ v } {}

    [[nodiscard]] result_type get() const {
        if (std::memcmp(&value, null_bytes.data(), size) == 0) {
            return std::nullopt;
        }
        return value;
    }

    void set(const corrected_prior_day_trade_date_and_time& v) {
        value = v;
    }

    void set(const result_type& held) {
        if (held.has_value())
            set(held.value());
        else
            set_null();
    }

    void set_null() {
        std::memcpy(&value, null_bytes.data(), size);
    }

  protected:
    corrected_prior_day_trade_date_and_time value;
};
}
