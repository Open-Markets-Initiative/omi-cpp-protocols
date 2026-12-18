// Siac.Cts.Output.Cta.v1.91: types/Timestamp1Optional.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <array>
#include <cstring>
#include <optional>
#include "../structs/Timestamp1.hpp"

namespace siac::cts::output::cta::v1_91 {

// timestamp_1_optional
struct timestamp_1_optional {

    static constexpr const char* name = "timestamp_1_optional";
    static constexpr std::size_t size = 8;
    static constexpr bool is_optional = true;
    // the bytes it holds where it holds no value: its null value, 0, laid as its traits lay a number
    static constexpr std::array<unsigned char, 8> null_bytes{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

    using result_type = std::optional<timestamp_1>;
    using storage_type = timestamp_1;

    timestamp_1_optional() {
        set_null();
    }

    timestamp_1_optional(const timestamp_1& v)
     : value{ v } {}

    [[nodiscard]] result_type get() const {
        if (std::memcmp(&value, null_bytes.data(), size) == 0) {
            return std::nullopt;
        }
        return value;
    }

    void set(const timestamp_1& v) {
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
    timestamp_1 value;
};
}
