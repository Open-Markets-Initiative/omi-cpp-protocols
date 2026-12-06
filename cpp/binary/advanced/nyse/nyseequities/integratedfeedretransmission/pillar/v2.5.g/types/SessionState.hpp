// Nyse.NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g: types/SessionState.hpp
#pragma once

#include <cstddef>
#include <optional>
#include "../cache/Required.hpp"

namespace nyse::nyseequities::integratedfeedretransmission::pillar::v2_5_g {

// session_state
struct session_state {

    static constexpr const char* name = "session_state";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = true;

    using result_type = std::optional<char>;
    using storage_type = result_type;

    constexpr session_state()
     : value{ 0 } {}

    constexpr session_state(char v)
     : value{ v } {}

    [[nodiscard]] constexpr result_type get() const {
        return result_type{value};
    }

    constexpr void set(char v) {
        value = v;
    }

    constexpr void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(0);
    }

  protected:
    char value;
};
}
