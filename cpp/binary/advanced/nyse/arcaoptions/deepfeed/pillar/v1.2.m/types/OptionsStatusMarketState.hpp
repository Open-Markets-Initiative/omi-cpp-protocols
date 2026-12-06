// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: types/OptionsStatusMarketState.hpp
#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {

// options_status_market_state
struct options_status_market_state {

    enum class enum_type : char {
        pre_opening = 'P',
        core_session = 'O',
        closed = 'X',
        early_session_eth_eligible_only = 'E',
        late_session_eth_eligible_only = 'L'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 5> from_string_map = {{
        {"Closed", enum_type::closed},
        {"Core Session", enum_type::core_session},
        {"Early Session Eth Eligible Only", enum_type::early_session_eth_eligible_only},
        {"Late Session Eth Eligible Only", enum_type::late_session_eth_eligible_only},
        {"Pre Opening", enum_type::pre_opening}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::pre_opening: return "Pre Opening";
            case enum_type::core_session: return "Core Session";
            case enum_type::closed: return "Closed";
            case enum_type::early_session_eth_eligible_only: return "Early Session Eth Eligible Only";
            case enum_type::late_session_eth_eligible_only: return "Late Session Eth Eligible Only";
            default: return "unknown";
        }
    }

    static constexpr std::optional<enum_type> from_string(std::string_view str) {
        auto it = std::lower_bound(
            from_string_map.begin(),
            from_string_map.end(),
            str,
            [](const auto& pair, std::string_view s) { return pair.first < s; }
        );
        if (it != from_string_map.end() && it->first == str) {
            return it->second;
        }
        return std::nullopt;
    }

    static constexpr const char* name = "options_status_market_state";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<options_status_market_state::enum_type>;
    using storage_type = result_type;

    constexpr options_status_market_state()
     : value{ enum_type{} } {}

    constexpr options_status_market_state(enum_type v)
     : value{ v } {}

    [[nodiscard]] constexpr result_type get() const {
        return result_type{value};
    }

    constexpr void set(enum_type v) {
        value = v;
    }

    constexpr void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(enum_type::late_session_eth_eligible_only);
    }

  protected:
    enum_type value;
};
}
