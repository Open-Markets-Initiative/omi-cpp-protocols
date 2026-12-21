// Eurex.T7.Eobi.Fbe.v15.0: types/TradingStyle.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace eurex::t7::eobi::fbe::v15_0 {

// trading_style
struct trading_style {

    enum class enum_type : std::uint8_t {
        regular = 1,
        trf_tac = 2,
        trf_tam = 3,
        moc = 4,
        no_value = 0xFF
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 5> from_string_map = {{
        {"Moc", enum_type::moc},
        {"No Value", enum_type::no_value},
        {"Regular", enum_type::regular},
        {"Trf Tac", enum_type::trf_tac},
        {"Trf Tam", enum_type::trf_tam}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::regular: return "Regular";
            case enum_type::trf_tac: return "Trf Tac";
            case enum_type::trf_tam: return "Trf Tam";
            case enum_type::moc: return "Moc";
            case enum_type::no_value: return "No Value";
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

    static constexpr const char* name = "trading_style";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = true;
    static constexpr enum_type null_value = static_cast<enum_type>(0xFF);

    using result_type = std::optional<trading_style::enum_type>;
    using storage_type = result_type;

    constexpr trading_style()
     : value{ static_cast<enum_type>(0xFF) } {}

    constexpr trading_style(enum_type v)
     : value{ v } {}

    [[nodiscard]] constexpr result_type get() const {
        const enum_type held = value;
        return held == null_value ? std::nullopt : result_type{held};
    }

    constexpr void set(enum_type v) {
        value = v;
    }

    constexpr void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(null_value);
    }

    constexpr void set_null() {
        set(null_value);
    }

  protected:
    enum_type value;
};
}
