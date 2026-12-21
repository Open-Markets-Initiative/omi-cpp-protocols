// B3.B3Derivatives.BinaryUmdf.Sbe.v1.8: types/TemplateId.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_8 {

// template_id
struct template_id {

    enum class enum_type : std::uint16_t {
        sequence_reset_message = 1,
        sequence_message = 2,
        empty_book_message = 9,
        channel_reset_message = 11,
        security_status_message = 3,
        security_group_phase_message = 10,
        deprecated_security_definition_message = 4,
        security_definition_message = 12,
        news_message = 5,
        opening_price_message = 15,
        theoretical_opening_price_message = 16,
        closing_price_message = 17,
        auction_imbalance_message = 19,
        deprecated_price_band_message = 20,
        quantity_band_message = 21,
        price_band_message = 22,
        high_price_message = 24,
        low_price_message = 25,
        last_trade_price_message = 27,
        settlement_price_message = 28,
        open_interest_message = 29,
        snapshot_full_refresh_header_message = 30,
        order_mbo_message = 50,
        delete_order_mbo_message = 51,
        mass_delete_orders_mbo_message = 52,
        trade_message = 53,
        forward_trade_message = 54,
        execution_summary_message = 55,
        execution_statistics_message = 56,
        trade_bust_message = 57,
        snapshot_full_refresh_orders_mbo_message = 71
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 31> from_string_map = {{
        {"Auction Imbalance Message", enum_type::auction_imbalance_message},
        {"Channel Reset Message", enum_type::channel_reset_message},
        {"Closing Price Message", enum_type::closing_price_message},
        {"Delete Order Mbo Message", enum_type::delete_order_mbo_message},
        {"Deprecated Price Band Message", enum_type::deprecated_price_band_message},
        {"Deprecated Security Definition Message", enum_type::deprecated_security_definition_message},
        {"Empty Book Message", enum_type::empty_book_message},
        {"Execution Statistics Message", enum_type::execution_statistics_message},
        {"Execution Summary Message", enum_type::execution_summary_message},
        {"Forward Trade Message", enum_type::forward_trade_message},
        {"High Price Message", enum_type::high_price_message},
        {"Last Trade Price Message", enum_type::last_trade_price_message},
        {"Low Price Message", enum_type::low_price_message},
        {"Mass Delete Orders Mbo Message", enum_type::mass_delete_orders_mbo_message},
        {"News Message", enum_type::news_message},
        {"Open Interest Message", enum_type::open_interest_message},
        {"Opening Price Message", enum_type::opening_price_message},
        {"Order Mbo Message", enum_type::order_mbo_message},
        {"Price Band Message", enum_type::price_band_message},
        {"Quantity Band Message", enum_type::quantity_band_message},
        {"Security Definition Message", enum_type::security_definition_message},
        {"Security Group Phase Message", enum_type::security_group_phase_message},
        {"Security Status Message", enum_type::security_status_message},
        {"Sequence Message", enum_type::sequence_message},
        {"Sequence Reset Message", enum_type::sequence_reset_message},
        {"Settlement Price Message", enum_type::settlement_price_message},
        {"Snapshot Full Refresh Header Message", enum_type::snapshot_full_refresh_header_message},
        {"Snapshot Full Refresh Orders Mbo Message", enum_type::snapshot_full_refresh_orders_mbo_message},
        {"Theoretical Opening Price Message", enum_type::theoretical_opening_price_message},
        {"Trade Bust Message", enum_type::trade_bust_message},
        {"Trade Message", enum_type::trade_message}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::sequence_reset_message: return "Sequence Reset Message";
            case enum_type::sequence_message: return "Sequence Message";
            case enum_type::empty_book_message: return "Empty Book Message";
            case enum_type::channel_reset_message: return "Channel Reset Message";
            case enum_type::security_status_message: return "Security Status Message";
            case enum_type::security_group_phase_message: return "Security Group Phase Message";
            case enum_type::deprecated_security_definition_message: return "Deprecated Security Definition Message";
            case enum_type::security_definition_message: return "Security Definition Message";
            case enum_type::news_message: return "News Message";
            case enum_type::opening_price_message: return "Opening Price Message";
            case enum_type::theoretical_opening_price_message: return "Theoretical Opening Price Message";
            case enum_type::closing_price_message: return "Closing Price Message";
            case enum_type::auction_imbalance_message: return "Auction Imbalance Message";
            case enum_type::deprecated_price_band_message: return "Deprecated Price Band Message";
            case enum_type::quantity_band_message: return "Quantity Band Message";
            case enum_type::price_band_message: return "Price Band Message";
            case enum_type::high_price_message: return "High Price Message";
            case enum_type::low_price_message: return "Low Price Message";
            case enum_type::last_trade_price_message: return "Last Trade Price Message";
            case enum_type::settlement_price_message: return "Settlement Price Message";
            case enum_type::open_interest_message: return "Open Interest Message";
            case enum_type::snapshot_full_refresh_header_message: return "Snapshot Full Refresh Header Message";
            case enum_type::order_mbo_message: return "Order Mbo Message";
            case enum_type::delete_order_mbo_message: return "Delete Order Mbo Message";
            case enum_type::mass_delete_orders_mbo_message: return "Mass Delete Orders Mbo Message";
            case enum_type::trade_message: return "Trade Message";
            case enum_type::forward_trade_message: return "Forward Trade Message";
            case enum_type::execution_summary_message: return "Execution Summary Message";
            case enum_type::execution_statistics_message: return "Execution Statistics Message";
            case enum_type::trade_bust_message: return "Trade Bust Message";
            case enum_type::snapshot_full_refresh_orders_mbo_message: return "Snapshot Full Refresh Orders Mbo Message";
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

    static constexpr const char* name = "template_id";
    static constexpr std::size_t size = 2;
    static constexpr bool is_optional = false;

    using result_type = required<template_id::enum_type>;
    using storage_type = result_type;

    constexpr template_id()
     : value{ enum_type{} } {}

    constexpr template_id(enum_type v)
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
            set(enum_type::snapshot_full_refresh_orders_mbo_message);
    }

  protected:
    enum_type value;
};
}
