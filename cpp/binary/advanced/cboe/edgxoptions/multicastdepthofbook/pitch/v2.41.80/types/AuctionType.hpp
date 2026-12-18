// Cboe.EdgxOptions.MulticastDepthOfBook.Pitch.v2.41.80: types/AuctionType.hpp
#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace cboe::edgxoptions::multicastdepthofbook::pitch::v2_41_80 {

// auction_type
struct auction_type {

    enum class enum_type : char {
        gth_opening = 'G',
        rth_opening = 'O',
        halt_re_opening = 'H',
        volatility_opening = 'V'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 4> from_string_map = {{
        {"Gth Opening", enum_type::gth_opening},
        {"Halt Re Opening", enum_type::halt_re_opening},
        {"Rth Opening", enum_type::rth_opening},
        {"Volatility Opening", enum_type::volatility_opening}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::gth_opening: return "Gth Opening";
            case enum_type::rth_opening: return "Rth Opening";
            case enum_type::halt_re_opening: return "Halt Re Opening";
            case enum_type::volatility_opening: return "Volatility Opening";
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

    static constexpr const char* name = "auction_type";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<auction_type::enum_type>;
    using storage_type = result_type;

    constexpr auction_type()
     : value{ enum_type{} } {}

    constexpr auction_type(enum_type v)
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
            set(enum_type::volatility_opening);
    }

  protected:
    enum_type value;
};
}
