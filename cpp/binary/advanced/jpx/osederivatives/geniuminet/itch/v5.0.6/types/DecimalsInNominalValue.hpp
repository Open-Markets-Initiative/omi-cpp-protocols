// Jpx.OseDerivatives.GeniumInet.Itch.v5.0.6: types/DecimalsInNominalValue.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include <type_traits>
#include "../cache/Required.hpp"

namespace jpx::osederivatives::geniuminet::itch::v5_0_6 {

// decimals_in_nominal_value
struct decimals_in_nominal_value {

    enum class enum_type : std::uint16_t {
        zero_decimals = 0,
        one_decimals = 1,
        two_decimals = 2,
        three_decimals = 3,
        four_decimals = 4,
        five_decimals = 5,
        six_decimals = 6,
        seven_decimals = 7,
        eight_decimals = 8,
        nine_decimals = 9
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 10> from_string_map = {{
        {"Eight Decimals", enum_type::eight_decimals},
        {"Five Decimals", enum_type::five_decimals},
        {"Four Decimals", enum_type::four_decimals},
        {"Nine Decimals", enum_type::nine_decimals},
        {"One Decimals", enum_type::one_decimals},
        {"Seven Decimals", enum_type::seven_decimals},
        {"Six Decimals", enum_type::six_decimals},
        {"Three Decimals", enum_type::three_decimals},
        {"Two Decimals", enum_type::two_decimals},
        {"Zero Decimals", enum_type::zero_decimals}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::zero_decimals: return "Zero Decimals";
            case enum_type::one_decimals: return "One Decimals";
            case enum_type::two_decimals: return "Two Decimals";
            case enum_type::three_decimals: return "Three Decimals";
            case enum_type::four_decimals: return "Four Decimals";
            case enum_type::five_decimals: return "Five Decimals";
            case enum_type::six_decimals: return "Six Decimals";
            case enum_type::seven_decimals: return "Seven Decimals";
            case enum_type::eight_decimals: return "Eight Decimals";
            case enum_type::nine_decimals: return "Nine Decimals";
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

    static constexpr const char* name = "decimals_in_nominal_value";
    static constexpr std::size_t size = 2;
    static constexpr bool is_optional = false;

    using result_type = required<decimals_in_nominal_value::enum_type>;
    using storage_type = result_type;

    decimals_in_nominal_value()
     : value{ enum_type{} } {}

    decimals_in_nominal_value(enum_type v)
     : value{ static_cast<enum_type>(__builtin_bswap16(static_cast<std::underlying_type_t<enum_type>>(v))) } {}

    [[nodiscard]] result_type get() const {
        return result_type{static_cast<enum_type>(__builtin_bswap16(static_cast<std::underlying_type_t<enum_type>>(value)))};
    }

    void set(enum_type v) {
        value = static_cast<enum_type>(__builtin_bswap16(static_cast<std::underlying_type_t<enum_type>>(v)));
    }

    void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(enum_type::nine_decimals);
    }

  protected:
    enum_type value;
};
}
