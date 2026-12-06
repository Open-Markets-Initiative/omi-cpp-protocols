// Siac.Cqs.Output.Cta.v1.91: types/LuldIndicator.hpp
#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace siac::cqs::output::cta::v1_91 {

// luld_indicator
struct luld_indicator {

    enum class enum_type : char {
        limit_up_limit_down_not_applicable = ' ',
        bid_is_non_executable = 'A',
        offer_is_non_executable = 'B'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 3> from_string_map = {{
        {"Bid Is Non Executable", enum_type::bid_is_non_executable},
        {"Limit Up Limit Down Not Applicable", enum_type::limit_up_limit_down_not_applicable},
        {"Offer Is Non Executable", enum_type::offer_is_non_executable}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::limit_up_limit_down_not_applicable: return "Limit Up Limit Down Not Applicable";
            case enum_type::bid_is_non_executable: return "Bid Is Non Executable";
            case enum_type::offer_is_non_executable: return "Offer Is Non Executable";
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

    static constexpr const char* name = "luld_indicator";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<luld_indicator::enum_type>;
    using storage_type = result_type;

    constexpr luld_indicator()
     : value{ enum_type{} } {}

    constexpr luld_indicator(enum_type v)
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
            set(enum_type::offer_is_non_executable);
    }

  protected:
    enum_type value;
};
}
