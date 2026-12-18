// Siac.Cqs.Output.Cta.v1.91: types/ParticipantTimestampOptional.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <array>
#include <cstring>
#include <optional>
#include "../structs/ParticipantTimestamp.hpp"

namespace siac::cqs::output::cta::v1_91 {

// participant_timestamp_optional
struct participant_timestamp_optional {

    static constexpr const char* name = "participant_timestamp_optional";
    static constexpr std::size_t size = 8;
    static constexpr bool is_optional = true;
    // the bytes it holds where it holds no value: its null value, 0, laid as its traits lay a number
    static constexpr std::array<unsigned char, 8> null_bytes{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

    using result_type = std::optional<participant_timestamp>;
    using storage_type = participant_timestamp;

    participant_timestamp_optional() {
        set_null();
    }

    participant_timestamp_optional(const participant_timestamp& v)
     : value{ v } {}

    [[nodiscard]] result_type get() const {
        if (std::memcmp(&value, null_bytes.data(), size) == 0) {
            return std::nullopt;
        }
        return value;
    }

    void set(const participant_timestamp& v) {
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
    participant_timestamp value;
};
}
