// Siac.Cqs.Output.Cta.v2.10.a: types/Timestamp2Optional.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <array>
#include <cstring>
#include <optional>
#include "../structs/Timestamp2.hpp"

namespace siac::cqs::output::cta::v2_10_a {

// timestamp_2_optional
struct timestamp_2_optional {

    static constexpr const char* name = "timestamp_2_optional";
    static constexpr std::size_t size = 8;
    static constexpr bool is_optional = true;
    // the bytes it holds where it holds no value: its null value, 0, laid as its traits lay a number
    static constexpr std::array<unsigned char, 8> null_bytes{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

    using result_type = std::optional<timestamp_2>;
    using storage_type = timestamp_2;

    timestamp_2_optional() {
        set_null();
    }

    timestamp_2_optional(const timestamp_2& v)
     : value{ v } {}

    [[nodiscard]] result_type get() const {
        if (std::memcmp(&value, null_bytes.data(), size) == 0) {
            return std::nullopt;
        }
        return value;
    }

    void set(const timestamp_2& v) {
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
    timestamp_2 value;
};
}
