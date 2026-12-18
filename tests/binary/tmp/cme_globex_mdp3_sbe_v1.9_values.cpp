// Cme.Globex.Mdp3.Sbe.v1.9 canonical values, through the Tmp header: every value the Tmp reading hands
// over from each sample, at its address, held to what the model reads.

#include <cstdio>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "PcapIterator.hpp"
#include "Frame.hpp"
#include "tests/canonical/Canonical.hpp"
#include "cpp/binary/tmp/cme/globex/mdp3/sbe/v1.9/cme_globex_mdp3_sbe_v1_9.hpp"

// Cme Globex Mdp3 Sbe 1.9: the reading of its packets, through its Template Meta Programming header
namespace cme::globex::mdp3::sbe::v1_9 {

/////////////////////////////////////////////////////////////////////
// Reading
/////////////////////////////////////////////////////////////////////

namespace tmp {
    // Thrown when the bytes end before what they must hold
    struct short_read : std::runtime_error {
        using std::runtime_error::runtime_error;
    };

    inline void require(std::size_t needed, std::size_t available) {
        if (needed > available) {
            throw short_read(std::to_string(needed) + " bytes needed, " + std::to_string(available) + " available");
        }
    }

    // The bytes left for a member when the members after it take some: refused when fewer remain
    inline std::size_t leaving(std::size_t available, std::size_t taken) {
        require(taken, available);
        return available - taken;
    }

    // Hand the handler a value, when it takes one
    template <typename Handler, typename T>
    constexpr void call(Handler& handler, const T& value) {
        if constexpr (requires { handler(value); }) { handler(value); }
    }

    // A type laid over its bytes, handed to the handler
    template <typename T, typename Handler>
    const T& read(const std::byte* data, std::size_t length, Handler& handler) {
        require(T::size, length);
        const auto& value = *reinterpret_cast<const T*>(data);
        call(handler, value);
        return value;
    }

    // A field as a rule reads it: an enum by the code the wire holds, a field by its value, and a
    // bit - which its bitfield answers as a value - as it is
    template <typename T>
    constexpr auto rule(const T& field) noexcept {
        if constexpr (requires { field.raw(); }) { return field.raw(); }
        else if constexpr (requires { field.value(); }) { return field.value(); }
        else { return field; }
    }

    // A field an optional member may hold, read as its type's zero when the member is absent
    template <typename T>
    struct maybe {
        const T* field;

        constexpr auto value() const noexcept {
            using type = decltype(field->value());
            return field != nullptr ? field->value() : type{};
        }

        constexpr auto raw() const noexcept requires requires(const T& held) { held.raw(); } {
            using type = decltype(field->raw());
            return field != nullptr ? field->raw() : type{};
        }

        // a bit of an optional bitfield, nothing when the bitfield is absent
        template <typename Bit>
        constexpr auto get() const noexcept requires requires(const T& held) { held.template get<Bit>(); } {
            using type = std::remove_cvref_t<decltype(field->template get<Bit>())>;
            return field != nullptr ? type{ field->template get<Bit>() } : type{};
        }
    };

    // A type laid over its bytes without handing it on: a frame's length, read before the frame is
    template <typename T>
    const T& at(const std::byte* data) noexcept {
        return *reinterpret_cast<const T*>(data);
    }

    // A type laid over bytes ahead of the walk, at a place every byte before it fixes, which a rule
    // reads before the walk reaches it: a branch's code in the header its messages begin with
    template <typename T>
    const T& ahead(const std::byte* data, std::size_t length, std::size_t at) {
        require(at + T::size, length);
        return *reinterpret_cast<const T*>(data + at);
    }

    // A type laid over its bytes and handed to the handler; what it returns is the bytes it took
    template <typename T, typename Handler>
    std::size_t take(const std::byte* data, std::size_t length, Handler& handler) {
        read<T>(data, length, handler);
        return T::size;
    }

    // The characters before a terminating zero, which the bytes must hold
    inline std::size_t terminated(const std::byte* data, std::size_t length) {
        for (std::size_t index = 0; index < length; ++index) {
            if (data[index] == std::byte{ 0 }) { return index; }
        }
        throw short_read("no terminator in " + std::to_string(length) + " bytes");
    }

    // The bytes before the first of a field's delimiters, which it leaves for what follows it; at
    // most its maximum, and the bytes must hold a delimiter when they are shorter than that
    template <std::size_t Count>
    std::size_t delimited(const std::byte* data, std::size_t length, std::size_t maximum, const std::array<std::byte, Count>& delimiters) {
        const std::size_t limit = std::min(maximum, length);
        for (std::size_t index = 0; index < limit; ++index) {
            for (const std::byte delimiter : delimiters) {
                if (data[index] == delimiter) { return index; }
            }
        }
        if (limit < length) { return limit; }
        throw short_read("no delimiter in " + std::to_string(length) + " bytes");
    }

    // The bytes of a frame ending on a terminator, the terminator included; none while the bytes
    // do not hold it yet
    inline std::size_t through(const std::byte* data, std::size_t length, std::byte terminator) noexcept {
        for (std::size_t index = 0; index < length; ++index) {
            if (data[index] == terminator) { return index + 1; }
        }
        return 0;
    }

    // Bytes a branch's code selects no message for, handed to the handler when it takes them
    template <typename Handler>
    void unknown(Handler& handler, const std::byte* data, std::size_t length) {
        if constexpr (requires { handler.unknown(data, length); }) { handler.unknown(data, length); }
    }

    // How many a count or a length states: a number, or digits of text
    template <typename T>
        requires std::is_integral_v<T>
    constexpr std::size_t count(T value) noexcept { return static_cast<std::size_t>(value); }

    inline std::size_t count(char digit) {
        if (digit < '0' || digit > '9') { throw short_read(std::string("'") + digit + "' is not a digit"); }
        return static_cast<std::size_t>(digit - '0');
    }

    inline std::size_t count(std::string_view digits) {
        std::size_t value = 0;
        for (const char digit : digits) {
            if (digit == ' ') { continue; }
            if (digit < '0' || digit > '9') { throw short_read("\"" + std::string(digits) + "\" is not a number"); }
            value = value * 10 + static_cast<std::size_t>(digit - '0');
        }
        return value;
    }
} // namespace tmp

/////////////////////////////////////////////////////////////////////
// Parsing
/////////////////////////////////////////////////////////////////////

// Request Ack Related Symbol Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_request_ack_related_symbol_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<request_ack_related_symbol_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Request Ack Security Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_request_ack_security_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<request_ack_security_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Request Ack: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_request_ack([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& request_ack_section_1_ = tmp::read<request_ack_section_1>(data + offset, bound - offset, handler); offset += request_ack_section_1::size;
    offset += parse_request_ack_security_groups(data + offset, bound - offset, handler);
    offset += parse_request_ack_related_symbol_groups(data + offset, bound - offset, handler);
    return offset;
}

// Legs Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_legs_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<legs_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Lot Type Rules Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_lot_type_rules_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<lot_type_rules_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Inst Attrib Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_inst_attrib_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<inst_attrib_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Feed Types Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_feed_types_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<feed_types_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Events Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_events_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<events_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Instrument Definition Spread: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_instrument_definition_spread([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_instrument_definition_spread_section_1_ = tmp::read<md_instrument_definition_spread_section_1>(data + offset, bound - offset, handler); offset += md_instrument_definition_spread_section_1::size;
    tmp::call(handler, md_instrument_definition_spread_section_1_.template get<match_event_indicator>());
    tmp::call(handler, md_instrument_definition_spread_section_1_.template get<maturity_month_year>());
    tmp::call(handler, md_instrument_definition_spread_section_1_.template get<settl_price_type>());
    offset += parse_events_groups(data + offset, bound - offset, handler);
    offset += parse_feed_types_groups(data + offset, bound - offset, handler);
    offset += parse_inst_attrib_groups(data + offset, bound - offset, handler);
    offset += parse_lot_type_rules_groups(data + offset, bound - offset, handler);
    offset += parse_legs_groups(data + offset, bound - offset, handler);
    return offset;
}

// Option Related Instruments Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_option_related_instruments_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<option_related_instruments_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Option Underlyings Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_option_underlyings_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<option_underlyings_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Instrument Definition Option: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_instrument_definition_option([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_instrument_definition_option_section_1_ = tmp::read<md_instrument_definition_option_section_1>(data + offset, bound - offset, handler); offset += md_instrument_definition_option_section_1::size;
    tmp::call(handler, md_instrument_definition_option_section_1_.template get<match_event_indicator>());
    tmp::call(handler, md_instrument_definition_option_section_1_.template get<maturity_month_year>());
    tmp::call(handler, md_instrument_definition_option_section_1_.template get<settl_price_type>());
    offset += parse_events_groups(data + offset, bound - offset, handler);
    offset += parse_feed_types_groups(data + offset, bound - offset, handler);
    offset += parse_inst_attrib_groups(data + offset, bound - offset, handler);
    offset += parse_lot_type_rules_groups(data + offset, bound - offset, handler);
    offset += parse_option_underlyings_groups(data + offset, bound - offset, handler);
    offset += parse_option_related_instruments_groups(data + offset, bound - offset, handler);
    return offset;
}

// Md Instrument Definition Future: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_instrument_definition_future([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_instrument_definition_future_section_1_ = tmp::read<md_instrument_definition_future_section_1>(data + offset, bound - offset, handler); offset += md_instrument_definition_future_section_1::size;
    tmp::call(handler, md_instrument_definition_future_section_1_.template get<match_event_indicator>());
    tmp::call(handler, md_instrument_definition_future_section_1_.template get<maturity_month_year>());
    tmp::call(handler, md_instrument_definition_future_section_1_.template get<settl_price_type>());
    offset += parse_events_groups(data + offset, bound - offset, handler);
    offset += parse_feed_types_groups(data + offset, bound - offset, handler);
    offset += parse_inst_attrib_groups(data + offset, bound - offset, handler);
    offset += parse_lot_type_rules_groups(data + offset, bound - offset, handler);
    return offset;
}

// Snapshot Full Refresh Order Book Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_snapshot_full_refresh_order_book_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<snapshot_full_refresh_order_book_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Snapshot Full Refresh Order Book: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_snapshot_full_refresh_order_book([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& snapshot_full_refresh_order_book_section_1_ = tmp::read<snapshot_full_refresh_order_book_section_1>(data + offset, bound - offset, handler); offset += snapshot_full_refresh_order_book_section_1::size;
    offset += parse_snapshot_full_refresh_order_book_groups(data + offset, bound - offset, handler);
    return offset;
}

// Snapshot Full Refresh Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_snapshot_full_refresh_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<snapshot_full_refresh_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Snapshot Full Refresh: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_snapshot_full_refresh([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& snapshot_full_refresh_section_1_ = tmp::read<snapshot_full_refresh_section_1>(data + offset, bound - offset, handler); offset += snapshot_full_refresh_section_1::size;
    offset += parse_snapshot_full_refresh_groups(data + offset, bound - offset, handler);
    return offset;
}

// Incremental Refresh Session Statistics Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_session_statistics_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_session_statistics_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Incremental Refresh Session Statistics: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_incremental_refresh_session_statistics([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_incremental_refresh_session_statistics_section_1_ = tmp::read<md_incremental_refresh_session_statistics_section_1>(data + offset, bound - offset, handler); offset += md_incremental_refresh_session_statistics_section_1::size;
    tmp::call(handler, md_incremental_refresh_session_statistics_section_1_.template get<match_event_indicator>());
    offset += parse_incremental_refresh_session_statistics_groups(data + offset, bound - offset, handler);
    return offset;
}

// Incremental Refresh Limits Banding Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_limits_banding_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_limits_banding_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Incremental Refresh Limits Banding: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_incremental_refresh_limits_banding([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_incremental_refresh_limits_banding_section_1_ = tmp::read<md_incremental_refresh_limits_banding_section_1>(data + offset, bound - offset, handler); offset += md_incremental_refresh_limits_banding_section_1::size;
    tmp::call(handler, md_incremental_refresh_limits_banding_section_1_.template get<match_event_indicator>());
    offset += parse_incremental_refresh_limits_banding_groups(data + offset, bound - offset, handler);
    return offset;
}

// Incremental Refresh Daily Statistics Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_daily_statistics_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_daily_statistics_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Incremental Refresh Daily Statistics: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_incremental_refresh_daily_statistics([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_incremental_refresh_daily_statistics_section_1_ = tmp::read<md_incremental_refresh_daily_statistics_section_1>(data + offset, bound - offset, handler); offset += md_incremental_refresh_daily_statistics_section_1::size;
    tmp::call(handler, md_incremental_refresh_daily_statistics_section_1_.template get<match_event_indicator>());
    offset += parse_incremental_refresh_daily_statistics_groups(data + offset, bound - offset, handler);
    return offset;
}

// Incremental Refresh Trade Summary Order Id Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_trade_summary_order_id_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_8_byte_ = tmp::read<group_size_8_byte>(data + offset, bound - offset, handler); offset += group_size_8_byte::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_8_byte_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_8_byte_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_trade_summary_order_id_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Incremental Refresh Trade Summary Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_trade_summary_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_trade_summary_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Incremental Refresh Trade Summary: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_incremental_refresh_trade_summary([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_incremental_refresh_trade_summary_section_1_ = tmp::read<md_incremental_refresh_trade_summary_section_1>(data + offset, bound - offset, handler); offset += md_incremental_refresh_trade_summary_section_1::size;
    tmp::call(handler, md_incremental_refresh_trade_summary_section_1_.template get<match_event_indicator>());
    offset += parse_incremental_refresh_trade_summary_groups(data + offset, bound - offset, handler);
    offset += parse_incremental_refresh_trade_summary_order_id_groups(data + offset, bound - offset, handler);
    return offset;
}

// Incremental Refresh Order Book Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_order_book_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_order_book_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Incremental Refresh Order Book: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_incremental_refresh_order_book([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_incremental_refresh_order_book_section_1_ = tmp::read<md_incremental_refresh_order_book_section_1>(data + offset, bound - offset, handler); offset += md_incremental_refresh_order_book_section_1::size;
    tmp::call(handler, md_incremental_refresh_order_book_section_1_.template get<match_event_indicator>());
    offset += parse_incremental_refresh_order_book_groups(data + offset, bound - offset, handler);
    return offset;
}

// Incremental Refresh Book Order Id Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_book_order_id_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_8_byte_ = tmp::read<group_size_8_byte>(data + offset, bound - offset, handler); offset += group_size_8_byte::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_8_byte_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_8_byte_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_book_order_id_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Incremental Refresh Book Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_book_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_book_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Incremental Refresh Book: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_incremental_refresh_book([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_incremental_refresh_book_section_1_ = tmp::read<md_incremental_refresh_book_section_1>(data + offset, bound - offset, handler); offset += md_incremental_refresh_book_section_1::size;
    tmp::call(handler, md_incremental_refresh_book_section_1_.template get<match_event_indicator>());
    offset += parse_incremental_refresh_book_groups(data + offset, bound - offset, handler);
    offset += parse_incremental_refresh_book_order_id_groups(data + offset, bound - offset, handler);
    return offset;
}

// Snapshot Full Refresh Order Book Legacy Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_snapshot_full_refresh_order_book_legacy_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<snapshot_full_refresh_order_book_legacy_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Snapshot Full Refresh Order Book Legacy: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_snapshot_full_refresh_order_book_legacy([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& snapshot_full_refresh_order_book_legacy_section_1_ = tmp::read<snapshot_full_refresh_order_book_legacy_section_1>(data + offset, bound - offset, handler); offset += snapshot_full_refresh_order_book_legacy_section_1::size;
    offset += parse_snapshot_full_refresh_order_book_legacy_groups(data + offset, bound - offset, handler);
    return offset;
}

// Incremental Refresh Order Book Legacy Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_order_book_legacy_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_order_book_legacy_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Incremental Refresh Order Book Legacy: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_incremental_refresh_order_book_legacy([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_incremental_refresh_order_book_legacy_section_1_ = tmp::read<md_incremental_refresh_order_book_legacy_section_1>(data + offset, bound - offset, handler); offset += md_incremental_refresh_order_book_legacy_section_1::size;
    tmp::call(handler, md_incremental_refresh_order_book_legacy_section_1_.template get<match_event_indicator>());
    offset += parse_incremental_refresh_order_book_legacy_groups(data + offset, bound - offset, handler);
    return offset;
}

// Incremental Refresh Trade Summary Legacy Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_trade_summary_legacy_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_trade_summary_legacy_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Incremental Refresh Trade Summary Legacy: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_incremental_refresh_trade_summary_legacy([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_incremental_refresh_trade_summary_legacy_section_1_ = tmp::read<md_incremental_refresh_trade_summary_legacy_section_1>(data + offset, bound - offset, handler); offset += md_incremental_refresh_trade_summary_legacy_section_1::size;
    tmp::call(handler, md_incremental_refresh_trade_summary_legacy_section_1_.template get<match_event_indicator>());
    offset += parse_incremental_refresh_trade_summary_legacy_groups(data + offset, bound - offset, handler);
    offset += parse_incremental_refresh_trade_summary_order_id_groups(data + offset, bound - offset, handler);
    return offset;
}

// Md Instrument Definition Option Legacy: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_instrument_definition_option_legacy([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_instrument_definition_option_legacy_section_1_ = tmp::read<md_instrument_definition_option_legacy_section_1>(data + offset, bound - offset, handler); offset += md_instrument_definition_option_legacy_section_1::size;
    tmp::call(handler, md_instrument_definition_option_legacy_section_1_.template get<match_event_indicator>());
    tmp::call(handler, md_instrument_definition_option_legacy_section_1_.template get<maturity_month_year>());
    tmp::call(handler, md_instrument_definition_option_legacy_section_1_.template get<settl_price_type>());
    offset += parse_events_groups(data + offset, bound - offset, handler);
    offset += parse_feed_types_groups(data + offset, bound - offset, handler);
    offset += parse_inst_attrib_groups(data + offset, bound - offset, handler);
    offset += parse_lot_type_rules_groups(data + offset, bound - offset, handler);
    offset += parse_option_underlyings_groups(data + offset, bound - offset, handler);
    offset += parse_option_related_instruments_groups(data + offset, bound - offset, handler);
    return offset;
}

// Related Sym Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_related_sym_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<related_sym_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Quote Request: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_quote_request([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& quote_request_section_1_ = tmp::read<quote_request_section_1>(data + offset, bound - offset, handler); offset += quote_request_section_1::size;
    tmp::call(handler, quote_request_section_1_.template get<match_event_indicator>());
    offset += parse_related_sym_groups(data + offset, bound - offset, handler);
    return offset;
}

// Snapshot Full Refresh Legacy Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_snapshot_full_refresh_legacy_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<snapshot_full_refresh_legacy_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Snapshot Full Refresh Legacy: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_snapshot_full_refresh_legacy([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& snapshot_full_refresh_legacy_section_1_ = tmp::read<snapshot_full_refresh_legacy_section_1>(data + offset, bound - offset, handler); offset += snapshot_full_refresh_legacy_section_1::size;
    offset += parse_snapshot_full_refresh_legacy_groups(data + offset, bound - offset, handler);
    return offset;
}

// Incremental Refresh Volume Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_volume_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_volume_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Incremental Refresh Volume: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_incremental_refresh_volume([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_incremental_refresh_volume_section_1_ = tmp::read<md_incremental_refresh_volume_section_1>(data + offset, bound - offset, handler); offset += md_incremental_refresh_volume_section_1::size;
    tmp::call(handler, md_incremental_refresh_volume_section_1_.template get<match_event_indicator>());
    offset += parse_incremental_refresh_volume_groups(data + offset, bound - offset, handler);
    return offset;
}

// Incremental Refresh Session Statistics Legacy Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_session_statistics_legacy_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_session_statistics_legacy_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Incremental Refresh Session Statistics Legacy: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_incremental_refresh_session_statistics_legacy([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_incremental_refresh_session_statistics_legacy_section_1_ = tmp::read<md_incremental_refresh_session_statistics_legacy_section_1>(data + offset, bound - offset, handler); offset += md_incremental_refresh_session_statistics_legacy_section_1::size;
    tmp::call(handler, md_incremental_refresh_session_statistics_legacy_section_1_.template get<match_event_indicator>());
    offset += parse_incremental_refresh_session_statistics_legacy_groups(data + offset, bound - offset, handler);
    return offset;
}

// Incremental Refresh Limits Banding Legacy Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_limits_banding_legacy_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_limits_banding_legacy_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Incremental Refresh Limits Banding Legacy: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_incremental_refresh_limits_banding_legacy([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_incremental_refresh_limits_banding_legacy_section_1_ = tmp::read<md_incremental_refresh_limits_banding_legacy_section_1>(data + offset, bound - offset, handler); offset += md_incremental_refresh_limits_banding_legacy_section_1::size;
    tmp::call(handler, md_incremental_refresh_limits_banding_legacy_section_1_.template get<match_event_indicator>());
    offset += parse_incremental_refresh_limits_banding_legacy_groups(data + offset, bound - offset, handler);
    return offset;
}

// Incremental Refresh Daily Statistics Legacy Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_daily_statistics_legacy_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_daily_statistics_legacy_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Incremental Refresh Daily Statistics Legacy: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_incremental_refresh_daily_statistics_legacy([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_incremental_refresh_daily_statistics_legacy_section_1_ = tmp::read<md_incremental_refresh_daily_statistics_legacy_section_1>(data + offset, bound - offset, handler); offset += md_incremental_refresh_daily_statistics_legacy_section_1::size;
    tmp::call(handler, md_incremental_refresh_daily_statistics_legacy_section_1_.template get<match_event_indicator>());
    offset += parse_incremental_refresh_daily_statistics_legacy_groups(data + offset, bound - offset, handler);
    return offset;
}

// Incremental Refresh Book Legacy Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_book_legacy_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_book_legacy_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Incremental Refresh Book Legacy: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_incremental_refresh_book_legacy([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_incremental_refresh_book_legacy_section_1_ = tmp::read<md_incremental_refresh_book_legacy_section_1>(data + offset, bound - offset, handler); offset += md_incremental_refresh_book_legacy_section_1::size;
    tmp::call(handler, md_incremental_refresh_book_legacy_section_1_.template get<match_event_indicator>());
    offset += parse_incremental_refresh_book_legacy_groups(data + offset, bound - offset, handler);
    offset += parse_incremental_refresh_book_order_id_groups(data + offset, bound - offset, handler);
    return offset;
}

// Legacy Legs Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_legacy_legs_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<legacy_legs_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Instrument Definition Spread Legacy: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_instrument_definition_spread_legacy([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_instrument_definition_spread_legacy_section_1_ = tmp::read<md_instrument_definition_spread_legacy_section_1>(data + offset, bound - offset, handler); offset += md_instrument_definition_spread_legacy_section_1::size;
    tmp::call(handler, md_instrument_definition_spread_legacy_section_1_.template get<match_event_indicator>());
    tmp::call(handler, md_instrument_definition_spread_legacy_section_1_.template get<maturity_month_year>());
    tmp::call(handler, md_instrument_definition_spread_legacy_section_1_.template get<settl_price_type>());
    offset += parse_events_groups(data + offset, bound - offset, handler);
    offset += parse_feed_types_groups(data + offset, bound - offset, handler);
    offset += parse_inst_attrib_groups(data + offset, bound - offset, handler);
    offset += parse_lot_type_rules_groups(data + offset, bound - offset, handler);
    offset += parse_legacy_legs_groups(data + offset, bound - offset, handler);
    return offset;
}

// Md Instrument Definition Future Legacy: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_instrument_definition_future_legacy([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_instrument_definition_future_legacy_section_1_ = tmp::read<md_instrument_definition_future_legacy_section_1>(data + offset, bound - offset, handler); offset += md_instrument_definition_future_legacy_section_1::size;
    tmp::call(handler, md_instrument_definition_future_legacy_section_1_.template get<match_event_indicator>());
    tmp::call(handler, md_instrument_definition_future_legacy_section_1_.template get<maturity_month_year>());
    tmp::call(handler, md_instrument_definition_future_legacy_section_1_.template get<settl_price_type>());
    offset += parse_events_groups(data + offset, bound - offset, handler);
    offset += parse_feed_types_groups(data + offset, bound - offset, handler);
    offset += parse_inst_attrib_groups(data + offset, bound - offset, handler);
    offset += parse_lot_type_rules_groups(data + offset, bound - offset, handler);
    return offset;
}

// Channel Reset Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_channel_reset_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<channel_reset_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Channel Reset: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_channel_reset([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& channel_reset_section_1_ = tmp::read<channel_reset_section_1>(data + offset, bound - offset, handler); offset += channel_reset_section_1::size;
    tmp::call(handler, channel_reset_section_1_.template get<match_event_indicator>());
    offset += parse_channel_reset_groups(data + offset, bound - offset, handler);
    return offset;
}

// Server Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_server_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const template_id& template_id_, const block_length& block_length_) {
    if (static_cast<bool>(tmp::rule(template_id_) == 4)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_channel_reset(data + offset, bound - offset, handler);
            tmp::call(handler, channel_reset{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 12)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        tmp::call(handler, admin_heartbeat{});
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 15)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<admin_login>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 16)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<admin_logout>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 27)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_instrument_definition_future_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, md_instrument_definition_future_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 29)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_instrument_definition_spread_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, md_instrument_definition_spread_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 30)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<security_status>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 32)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_book_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_book_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 33)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_daily_statistics_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_daily_statistics_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 34)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_limits_banding_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_limits_banding_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 35)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_session_statistics_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_session_statistics_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 37)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_volume(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_volume{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 38)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_snapshot_full_refresh_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, snapshot_full_refresh_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 39)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_quote_request(data + offset, bound - offset, handler);
            tmp::call(handler, quote_request{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 41)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_instrument_definition_option_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, md_instrument_definition_option_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 42)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_trade_summary_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_trade_summary_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 43)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_order_book_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_order_book_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 44)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_snapshot_full_refresh_order_book_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, snapshot_full_refresh_order_book_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 46)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_book(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_book{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 47)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_order_book(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_order_book{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 48)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_trade_summary(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_trade_summary{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 49)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_daily_statistics(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_daily_statistics{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 50)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_limits_banding(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_limits_banding{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 51)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_session_statistics(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_session_statistics{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 52)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_snapshot_full_refresh(data + offset, bound - offset, handler);
            tmp::call(handler, snapshot_full_refresh{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 53)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_snapshot_full_refresh_order_book(data + offset, bound - offset, handler);
            tmp::call(handler, snapshot_full_refresh_order_book{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 54)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_instrument_definition_future(data + offset, bound - offset, handler);
            tmp::call(handler, md_instrument_definition_future{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 55)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_instrument_definition_option(data + offset, bound - offset, handler);
            tmp::call(handler, md_instrument_definition_option{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 56)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_instrument_definition_spread(data + offset, bound - offset, handler);
            tmp::call(handler, md_instrument_definition_spread{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 201)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<negotiation_reject>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 202)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<negotiation_response>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 203)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<terminate>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 206)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_request_ack(data + offset, bound - offset, handler);
            tmp::call(handler, request_ack{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 207)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<request_reject>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    tmp::unknown(handler, data, length);
    return length;
}

// Server Tcp Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_server_tcp_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& message_header_ = tmp::read<message_header>(data + offset, bound - offset, handler); offset += message_header::size;
    offset += parse_server_payload(data + offset, bound - offset, handler, message_header_.template get<simple_binary_header>().template get<template_id>(), message_header_.template get<simple_binary_header>().template get<block_length>());
    return offset;
}

// Server Tcp Frame: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_server_tcp_frame([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    std::size_t bound = length;
    [[maybe_unused]] const auto& server_technical_header_ = tmp::read<server_technical_header>(data + offset, bound - offset, handler); offset += server_technical_header::size;
    offset += parse_server_tcp_message(data + offset, bound - offset, handler);
    bound = static_cast<std::size_t>(static_cast<std::int64_t>(tmp::count(tmp::rule(tmp::ahead<message_size>(data, length, 14)))) + 14);
    tmp::require(bound, length);
    return bound;
}

// Server Tcp Packet: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_server_tcp_packet([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    while (offset < bound) {
        if (bound - offset < 14 + message_size::size) { return offset; }
        const std::size_t size = static_cast<std::size_t>(static_cast<std::int64_t>(tmp::count(tmp::rule(tmp::at<message_size>(data + offset + 14)))) + 14);
        if (bound - offset < size) { return offset; }
        parse_server_tcp_frame(data + offset, size, handler);
        offset += size;
    }
    return offset;
}

// Security Status Request Related Symbol Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_security_status_request_related_symbol_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<security_status_request_related_symbol_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Security Status Request Security Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_security_status_request_security_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<security_status_request_security_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Security Status Request: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_security_status_request([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& security_status_request_section_1_ = tmp::read<security_status_request_section_1>(data + offset, bound - offset, handler); offset += security_status_request_section_1::size;
    offset += parse_security_status_request_security_groups(data + offset, bound - offset, handler);
    offset += parse_security_status_request_related_symbol_groups(data + offset, bound - offset, handler);
    return offset;
}

// Security List Request Related Symbol Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_security_list_request_related_symbol_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<security_list_request_related_symbol_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Security List Request Security Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_security_list_request_security_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<security_list_request_security_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Security List Request: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_security_list_request([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& security_list_request_section_1_ = tmp::read<security_list_request_section_1>(data + offset, bound - offset, handler); offset += security_list_request_section_1::size;
    offset += parse_security_list_request_security_groups(data + offset, bound - offset, handler);
    offset += parse_security_list_request_related_symbol_groups(data + offset, bound - offset, handler);
    return offset;
}

// Market Data Request Related Symbol Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_market_data_request_related_symbol_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<market_data_request_related_symbol_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Market Data Request Security Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_market_data_request_security_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<market_data_request_security_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Market Data Request: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_market_data_request([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& market_data_request_section_1_ = tmp::read<market_data_request_section_1>(data + offset, bound - offset, handler); offset += market_data_request_section_1::size;
    offset += parse_market_data_request_security_groups(data + offset, bound - offset, handler);
    offset += parse_market_data_request_related_symbol_groups(data + offset, bound - offset, handler);
    return offset;
}

// Client Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_client_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const template_id& template_id_, const block_length& block_length_) {
    if (static_cast<bool>(tmp::rule(template_id_) == 200)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<negotiate>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 203)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<terminate>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 205)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_market_data_request(data + offset, bound - offset, handler);
            tmp::call(handler, market_data_request{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 208)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_security_list_request(data + offset, bound - offset, handler);
            tmp::call(handler, security_list_request{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 209)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_security_status_request(data + offset, bound - offset, handler);
            tmp::call(handler, security_status_request{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 210)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        tmp::call(handler, subscriber_heartbeat{});
        return offset;
    }
    tmp::unknown(handler, data, length);
    return length;
}

// Client Tcp Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_client_tcp_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& message_header_ = tmp::read<message_header>(data + offset, bound - offset, handler); offset += message_header::size;
    offset += parse_client_payload(data + offset, bound - offset, handler, message_header_.template get<simple_binary_header>().template get<template_id>(), message_header_.template get<simple_binary_header>().template get<block_length>());
    return offset;
}

// Client Tcp Frame: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_client_tcp_frame([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    std::size_t bound = length;
    [[maybe_unused]] const auto& client_technical_header_ = tmp::read<client_technical_header>(data + offset, bound - offset, handler); offset += client_technical_header::size;
    offset += parse_client_tcp_message(data + offset, bound - offset, handler);
    bound = static_cast<std::size_t>(static_cast<std::int64_t>(tmp::count(tmp::rule(tmp::ahead<message_size>(data, length, 14)))) + 14);
    tmp::require(bound, length);
    return bound;
}

// Client Tcp Packet: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_client_tcp_packet([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    while (offset < bound) {
        if (bound - offset < 14 + message_size::size) { return offset; }
        const std::size_t size = static_cast<std::size_t>(static_cast<std::int64_t>(tmp::count(tmp::rule(tmp::at<message_size>(data + offset + 14)))) + 14);
        if (bound - offset < size) { return offset; }
        parse_client_tcp_frame(data + offset, size, handler);
        offset += size;
    }
    return offset;
}

// Mdpsessionmgmt Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_mdpsessionmgmt_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const template_id& template_id_, const block_length& block_length_) {
    if (static_cast<bool>(tmp::rule(template_id_) == 200)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<negotiate>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 201)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<negotiation_reject>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 202)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<negotiation_response>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 203)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<terminate>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 205)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_market_data_request(data + offset, bound - offset, handler);
            tmp::call(handler, market_data_request{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 206)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_request_ack(data + offset, bound - offset, handler);
            tmp::call(handler, request_ack{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 207)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<request_reject>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 208)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_security_list_request(data + offset, bound - offset, handler);
            tmp::call(handler, security_list_request{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 209)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_security_status_request(data + offset, bound - offset, handler);
            tmp::call(handler, security_status_request{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 210)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        tmp::call(handler, subscriber_heartbeat{});
        return offset;
    }
    tmp::unknown(handler, data, length);
    return length;
}

// Mdpsessionmgmt Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_mdpsessionmgmt_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const template_id& template_id_, const block_length& block_length_) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    offset += parse_mdpsessionmgmt_payload(data + offset, bound - offset, handler, template_id_, block_length_);
    return offset;
}

// Mktdata Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_mktdata_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const template_id& template_id_, const block_length& block_length_) {
    if (static_cast<bool>(tmp::rule(template_id_) == 4)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_channel_reset(data + offset, bound - offset, handler);
            tmp::call(handler, channel_reset{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 12)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        tmp::call(handler, admin_heartbeat{});
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 15)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<admin_login>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 16)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<admin_logout>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 27)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_instrument_definition_future_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, md_instrument_definition_future_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 29)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_instrument_definition_spread_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, md_instrument_definition_spread_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 30)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<security_status>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 32)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_book_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_book_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 33)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_daily_statistics_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_daily_statistics_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 34)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_limits_banding_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_limits_banding_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 35)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_session_statistics_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_session_statistics_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 37)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_volume(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_volume{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 38)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_snapshot_full_refresh_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, snapshot_full_refresh_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 39)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_quote_request(data + offset, bound - offset, handler);
            tmp::call(handler, quote_request{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 41)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_instrument_definition_option_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, md_instrument_definition_option_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 42)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_trade_summary_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_trade_summary_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 43)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_order_book_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_order_book_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 44)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_snapshot_full_refresh_order_book_legacy(data + offset, bound - offset, handler);
            tmp::call(handler, snapshot_full_refresh_order_book_legacy{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 46)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_book(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_book{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 47)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_order_book(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_order_book{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 48)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_trade_summary(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_trade_summary{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 49)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_daily_statistics(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_daily_statistics{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 50)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_limits_banding(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_limits_banding{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 51)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_session_statistics(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_session_statistics{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 52)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_snapshot_full_refresh(data + offset, bound - offset, handler);
            tmp::call(handler, snapshot_full_refresh{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 53)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_snapshot_full_refresh_order_book(data + offset, bound - offset, handler);
            tmp::call(handler, snapshot_full_refresh_order_book{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 54)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_instrument_definition_future(data + offset, bound - offset, handler);
            tmp::call(handler, md_instrument_definition_future{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 55)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_instrument_definition_option(data + offset, bound - offset, handler);
            tmp::call(handler, md_instrument_definition_option{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 56)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_instrument_definition_spread(data + offset, bound - offset, handler);
            tmp::call(handler, md_instrument_definition_spread{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    tmp::unknown(handler, data, length);
    return length;
}

// Mktdata Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_mktdata_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const template_id& template_id_, const block_length& block_length_) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    offset += parse_mktdata_payload(data + offset, bound - offset, handler, template_id_, block_length_);
    return offset;
}

// Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const schema_id& schema_id_, const template_id& template_id_, const block_length& block_length_) {
    if (static_cast<bool>(tmp::rule(schema_id_) == 1)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_mktdata_message(data + offset, bound - offset, handler, template_id_, block_length_);
        return offset;
    }
    if (static_cast<bool>(tmp::rule(schema_id_) == 2)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_mdpsessionmgmt_message(data + offset, bound - offset, handler, template_id_, block_length_);
        return offset;
    }
    tmp::unknown(handler, data, length);
    return length;
}

// Mdp3 Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_mdp3_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    std::size_t bound = length;
    [[maybe_unused]] const auto& message_header_ = tmp::read<message_header>(data + offset, bound - offset, handler); offset += message_header::size;
    bound = static_cast<std::size_t>(tmp::rule(message_header_.template get<message_size>()));
    tmp::require(bound, length);
    offset += parse_payload(data + offset, bound - offset, handler, message_header_.template get<simple_binary_header>().template get<schema_id>(), message_header_.template get<simple_binary_header>().template get<template_id>(), message_header_.template get<simple_binary_header>().template get<block_length>());
    return bound;
}

// Udp Packet: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_udp_packet([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& binary_packet_header_ = tmp::read<binary_packet_header>(data + offset, bound - offset, handler); offset += binary_packet_header::size;
    {
        const std::size_t end = static_cast<std::size_t>(static_cast<std::int64_t>(bound));
        tmp::require(end, bound);
        while (offset < end) {
            [[maybe_unused]] const std::size_t bound = end;
            offset += parse_mdp3_message(data + offset, bound - offset, handler);
        }
    }
    return offset;
}


} // namespace cme::globex::mdp3::sbe::v1_9

namespace protocol = ::cme::globex::mdp3::sbe::v1_9;

namespace {

// The handler the reading hands each type laid over a datagram's bytes to
struct Reader {
    canonical::Listing values;
    std::size_t index = 0;
    std::string entry;
    std::size_t channel_reset_group_index = 0;
    std::size_t legacy_legs_group_index = 0;
    std::size_t incremental_refresh_book_legacy_group_index = 0;
    std::size_t incremental_refresh_daily_statistics_legacy_group_index = 0;
    std::size_t incremental_refresh_limits_banding_legacy_group_index = 0;
    std::size_t incremental_refresh_session_statistics_legacy_group_index = 0;
    std::size_t incremental_refresh_volume_group_index = 0;
    std::size_t snapshot_full_refresh_legacy_group_index = 0;
    std::size_t related_sym_group_index = 0;
    std::size_t incremental_refresh_trade_summary_legacy_group_index = 0;
    std::size_t incremental_refresh_order_book_legacy_group_index = 0;
    std::size_t snapshot_full_refresh_order_book_legacy_group_index = 0;
    std::size_t incremental_refresh_book_group_index = 0;
    std::size_t incremental_refresh_order_book_group_index = 0;
    std::size_t incremental_refresh_trade_summary_group_index = 0;
    std::size_t incremental_refresh_daily_statistics_group_index = 0;
    std::size_t incremental_refresh_limits_banding_group_index = 0;
    std::size_t incremental_refresh_session_statistics_group_index = 0;
    std::size_t snapshot_full_refresh_group_index = 0;
    std::size_t snapshot_full_refresh_order_book_group_index = 0;
    std::size_t legs_group_index = 0;
    std::size_t market_data_request_security_group_index = 0;
    std::size_t market_data_request_related_symbol_group_index = 0;
    std::size_t request_ack_security_group_index = 0;
    std::size_t request_ack_related_symbol_group_index = 0;
    std::size_t security_list_request_security_group_index = 0;
    std::size_t security_list_request_related_symbol_group_index = 0;
    std::size_t security_status_request_security_group_index = 0;
    std::size_t security_status_request_related_symbol_group_index = 0;

    // a type this test prints no values of
    template <typename T>
    void operator()(const T&) {}

    void operator()(const protocol::binary_packet_header& header) {
        if constexpr (requires { header.template get<protocol::packet_sequence_number>(); }) { values["udppacket.binarypacketheader.packetsequencenumber"] = canonical::number(header.template get<protocol::packet_sequence_number>().value()); }
        if constexpr (requires { header.template get<protocol::sending_time>(); }) { values["udppacket.binarypacketheader.sendingtime"] = canonical::number(header.template get<protocol::sending_time>().value()); }
    }

    void operator()(const protocol::message_header& header) {
        entry = "udppacket.mdp3message[" + std::to_string(index++) + "]";
        channel_reset_group_index = 0;
        legacy_legs_group_index = 0;
        incremental_refresh_book_legacy_group_index = 0;
        incremental_refresh_daily_statistics_legacy_group_index = 0;
        incremental_refresh_limits_banding_legacy_group_index = 0;
        incremental_refresh_session_statistics_legacy_group_index = 0;
        incremental_refresh_volume_group_index = 0;
        snapshot_full_refresh_legacy_group_index = 0;
        related_sym_group_index = 0;
        incremental_refresh_trade_summary_legacy_group_index = 0;
        incremental_refresh_order_book_legacy_group_index = 0;
        snapshot_full_refresh_order_book_legacy_group_index = 0;
        incremental_refresh_book_group_index = 0;
        incremental_refresh_order_book_group_index = 0;
        incremental_refresh_trade_summary_group_index = 0;
        incremental_refresh_daily_statistics_group_index = 0;
        incremental_refresh_limits_banding_group_index = 0;
        incremental_refresh_session_statistics_group_index = 0;
        snapshot_full_refresh_group_index = 0;
        snapshot_full_refresh_order_book_group_index = 0;
        legs_group_index = 0;
        market_data_request_security_group_index = 0;
        market_data_request_related_symbol_group_index = 0;
        request_ack_security_group_index = 0;
        request_ack_related_symbol_group_index = 0;
        security_list_request_security_group_index = 0;
        security_list_request_related_symbol_group_index = 0;
        security_status_request_security_group_index = 0;
        security_status_request_related_symbol_group_index = 0;
        if constexpr (requires { header.template get<protocol::message_size>(); }) { values[entry + ".messageheader.messagesize"] = canonical::number(header.template get<protocol::message_size>().value()); }
        if constexpr (requires { header.template get<protocol::simple_binary_header>().template get<protocol::block_length>(); }) { values[entry + ".messageheader.simplebinaryheader.blocklength"] = canonical::number(header.template get<protocol::simple_binary_header>().template get<protocol::block_length>().value()); }
        if constexpr (requires { header.template get<protocol::simple_binary_header>().template get<protocol::template_id>(); }) { values[entry + ".messageheader.simplebinaryheader.templateid"] = canonical::number(header.template get<protocol::simple_binary_header>().template get<protocol::template_id>().value()); }
        if constexpr (requires { header.template get<protocol::simple_binary_header>().template get<protocol::schema_id>(); }) { values[entry + ".messageheader.simplebinaryheader.schemaid"] = canonical::number(header.template get<protocol::simple_binary_header>().template get<protocol::schema_id>().value()); }
        if constexpr (requires { header.template get<protocol::simple_binary_header>().template get<protocol::version>(); }) { values[entry + ".messageheader.simplebinaryheader.version"] = canonical::number(header.template get<protocol::simple_binary_header>().template get<protocol::version>().value()); }
    }

    void operator()(const protocol::mktdata_message&) {
        values[entry + ".payload"] = "udppacket.mdp3message.payload.mktdatamessage";
    }

    void operator()(const protocol::mdpsessionmgmt_message&) {
        values[entry + ".payload"] = "udppacket.mdp3message.payload.mdpsessionmgmtmessage";
    }

    void operator()(const protocol::channel_reset&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.channelreset";
    }

    void operator()(const protocol::channel_reset_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.channelreset.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.channelreset.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.channelreset.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.channelreset.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.channelreset.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.channelreset.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.channelreset.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.channelreset.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
    }

    void operator()(const protocol::channel_reset_group& read) {
        const std::string channel_reset_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.channelreset.channelresetgroups.channelresetgroup"} + "[" + std::to_string(channel_reset_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::appl_id>(); }) { values[channel_reset_group_at + ".applid"] = canonical::number(read.template get<protocol::appl_id>().value()); }
    }

    void operator()(const protocol::admin_login& message) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.adminlogin";
        if constexpr (requires { message.template get<protocol::heart_bt_int>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.adminlogin.heartbtint"] = canonical::number(message.template get<protocol::heart_bt_int>().value()); }
    }

    void operator()(const protocol::admin_logout& message) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.adminlogout";
        if constexpr (requires { message.template get<protocol::text>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.adminlogout.text"] = canonical::text(std::string(message.template get<protocol::text>().value()), '\0', false); }
    }

    void operator()(const protocol::md_instrument_definition_future_legacy&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy";
    }

    void operator()(const protocol::md_instrument_definition_future_legacy_section_1& section) {
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { section.template get<protocol::tot_num_reports_optional>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.totnumreportsoptional"] = (static_cast<std::uint32_t>(section.template get<protocol::tot_num_reports_optional>().value()) != 0x0FFFFFFFFU ? canonical::number(section.template get<protocol::tot_num_reports_optional>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::security_update_action>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.securityupdateaction"] = canonical::text(canonical::character(section.template get<protocol::security_update_action>().value())); }
        if constexpr (requires { section.template get<protocol::last_update_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.lastupdatetime"] = canonical::number(section.template get<protocol::last_update_time>().value()); }
        if constexpr (requires { section.template get<protocol::md_security_trading_status>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.mdsecuritytradingstatus"] = (static_cast<std::uint8_t>(section.template get<protocol::md_security_trading_status>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::md_security_trading_status>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::appl_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.applid"] = canonical::number(section.template get<protocol::appl_id>().value()); }
        if constexpr (requires { section.template get<protocol::market_segment_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.marketsegmentid"] = canonical::number(section.template get<protocol::market_segment_id>().value()); }
        if constexpr (requires { section.template get<protocol::underlying_product>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.underlyingproduct"] = canonical::number(section.template get<protocol::underlying_product>().value()); }
        if constexpr (requires { section.template get<protocol::security_exchange>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.securityexchange"] = canonical::text(std::string(section.template get<protocol::security_exchange>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::security_group>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.securitygroup"] = canonical::text(std::string(section.template get<protocol::security_group>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::asset>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.asset"] = canonical::text(std::string(section.template get<protocol::asset>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::symbol>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.symbol"] = canonical::text(std::string(section.template get<protocol::symbol>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.securityid"] = canonical::number(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::security_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.securitytype"] = canonical::text(std::string(section.template get<protocol::security_type>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::cfi_code>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.cficode"] = canonical::text(std::string(section.template get<protocol::cfi_code>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::year>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.maturitymonthyear.year"] = (static_cast<std::uint16_t>(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) != 0x0FFFFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::month>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.maturitymonthyear.month"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::day>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.maturitymonthyear.day"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::week>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.maturitymonthyear.week"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::currency>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.currency"] = canonical::text(std::string(section.template get<protocol::currency>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::settl_currency>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.settlcurrency"] = canonical::text(std::string(section.template get<protocol::settl_currency>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::match_algorithm>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.matchalgorithm"] = canonical::text(canonical::character(section.template get<protocol::match_algorithm>().value())); }
        if constexpr (requires { section.template get<protocol::min_trade_vol>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.mintradevol"] = canonical::number(section.template get<protocol::min_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::max_trade_vol>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.maxtradevol"] = canonical::number(section.template get<protocol::max_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::min_price_increment>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.minpriceincrement"] = canonical::scaled(section.template get<protocol::min_price_increment>().value(), -7); }
        if constexpr (requires { section.template get<protocol::display_factor>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.displayfactor"] = canonical::scaled(section.template get<protocol::display_factor>().value(), -7); }
        if constexpr (requires { section.template get<protocol::main_fraction>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.mainfraction"] = (static_cast<std::uint8_t>(section.template get<protocol::main_fraction>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::main_fraction>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::sub_fraction>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.subfraction"] = (static_cast<std::uint8_t>(section.template get<protocol::sub_fraction>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::sub_fraction>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::price_display_format>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.pricedisplayformat"] = (static_cast<std::uint8_t>(section.template get<protocol::price_display_format>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::price_display_format>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::unit_of_measure>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.unitofmeasure"] = canonical::text(std::string(section.template get<protocol::unit_of_measure>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::unit_of_measure_qty>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.unitofmeasureqty"] = (static_cast<std::uint64_t>(section.template get<protocol::unit_of_measure_qty>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::unit_of_measure_qty>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::trading_reference_price>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.tradingreferenceprice"] = (static_cast<std::uint64_t>(section.template get<protocol::trading_reference_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::trading_reference_price>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.settlpricetype.finaldaily"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::final_daily>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.settlpricetype.actual"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::actual>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.settlpricetype.rounded"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::rounded>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.settlpricetype.intraday"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::intraday>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.settlpricetype.nullvalue"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::null_value>())); }
        if constexpr (requires { section.template get<protocol::open_interest_qty>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.openinterestqty"] = (static_cast<std::uint32_t>(section.template get<protocol::open_interest_qty>().value()) != 0x7FFFFFFFU ? canonical::number(section.template get<protocol::open_interest_qty>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::cleared_volume>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.clearedvolume"] = (static_cast<std::uint32_t>(section.template get<protocol::cleared_volume>().value()) != 0x7FFFFFFFU ? canonical::number(section.template get<protocol::cleared_volume>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::high_limit_price>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.highlimitprice"] = (static_cast<std::uint64_t>(section.template get<protocol::high_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::high_limit_price>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::low_limit_price>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.lowlimitprice"] = (static_cast<std::uint64_t>(section.template get<protocol::low_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::low_limit_price>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::max_price_variation>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.maxpricevariation"] = (static_cast<std::uint64_t>(section.template get<protocol::max_price_variation>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::max_price_variation>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::decay_quantity>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.decayquantity"] = (static_cast<std::uint32_t>(section.template get<protocol::decay_quantity>().value()) != 0x7FFFFFFFU ? canonical::number(section.template get<protocol::decay_quantity>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::decay_start_date>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.decaystartdate"] = (static_cast<std::uint16_t>(section.template get<protocol::decay_start_date>().value()) != 0x0FFFFU ? canonical::number(section.template get<protocol::decay_start_date>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::original_contract_size>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.originalcontractsize"] = (static_cast<std::uint32_t>(section.template get<protocol::original_contract_size>().value()) != 0x7FFFFFFFU ? canonical::number(section.template get<protocol::original_contract_size>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::contract_multiplier>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.contractmultiplier"] = (static_cast<std::uint32_t>(section.template get<protocol::contract_multiplier>().value()) != 0x7FFFFFFFU ? canonical::number(section.template get<protocol::contract_multiplier>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::contract_multiplier_unit>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.contractmultiplierunit"] = (static_cast<std::uint8_t>(section.template get<protocol::contract_multiplier_unit>().value()) != 0x7FU ? canonical::number(section.template get<protocol::contract_multiplier_unit>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::flow_schedule_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.flowscheduletype"] = (static_cast<std::uint8_t>(section.template get<protocol::flow_schedule_type>().value()) != 0x7FU ? canonical::number(section.template get<protocol::flow_schedule_type>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::min_price_increment_amount>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.minpriceincrementamount"] = (static_cast<std::uint64_t>(section.template get<protocol::min_price_increment_amount>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::min_price_increment_amount>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::user_defined_instrument>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.userdefinedinstrument"] = canonical::text(canonical::character(section.template get<protocol::user_defined_instrument>().value())); }
        if constexpr (requires { section.template get<protocol::trading_reference_date>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuturelegacy.tradingreferencedate"] = (static_cast<std::uint16_t>(section.template get<protocol::trading_reference_date>().value()) != 0x0FFFFU ? canonical::number(section.template get<protocol::trading_reference_date>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::md_instrument_definition_spread_legacy&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy";
    }

    void operator()(const protocol::md_instrument_definition_spread_legacy_section_1& section) {
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { section.template get<protocol::tot_num_reports_optional>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.totnumreportsoptional"] = (static_cast<std::uint32_t>(section.template get<protocol::tot_num_reports_optional>().value()) != 0x0FFFFFFFFU ? canonical::number(section.template get<protocol::tot_num_reports_optional>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::security_update_action>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.securityupdateaction"] = canonical::text(canonical::character(section.template get<protocol::security_update_action>().value())); }
        if constexpr (requires { section.template get<protocol::last_update_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.lastupdatetime"] = canonical::number(section.template get<protocol::last_update_time>().value()); }
        if constexpr (requires { section.template get<protocol::md_security_trading_status>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.mdsecuritytradingstatus"] = (static_cast<std::uint8_t>(section.template get<protocol::md_security_trading_status>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::md_security_trading_status>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::appl_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.applid"] = canonical::number(section.template get<protocol::appl_id>().value()); }
        if constexpr (requires { section.template get<protocol::market_segment_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.marketsegmentid"] = canonical::number(section.template get<protocol::market_segment_id>().value()); }
        if constexpr (requires { section.template get<protocol::underlying_product_optional>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.underlyingproductoptional"] = (static_cast<std::uint8_t>(section.template get<protocol::underlying_product_optional>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::underlying_product_optional>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::security_exchange>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.securityexchange"] = canonical::text(std::string(section.template get<protocol::security_exchange>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::security_group>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.securitygroup"] = canonical::text(std::string(section.template get<protocol::security_group>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::asset>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.asset"] = canonical::text(std::string(section.template get<protocol::asset>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::symbol>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.symbol"] = canonical::text(std::string(section.template get<protocol::symbol>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.securityid"] = canonical::number(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::security_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.securitytype"] = canonical::text(std::string(section.template get<protocol::security_type>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::cfi_code>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.cficode"] = canonical::text(std::string(section.template get<protocol::cfi_code>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::year>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.maturitymonthyear.year"] = (static_cast<std::uint16_t>(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) != 0x0FFFFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::month>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.maturitymonthyear.month"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::day>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.maturitymonthyear.day"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::week>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.maturitymonthyear.week"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::currency>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.currency"] = canonical::text(std::string(section.template get<protocol::currency>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::security_sub_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.securitysubtype"] = canonical::text(std::string(section.template get<protocol::security_sub_type>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::user_defined_instrument>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.userdefinedinstrument"] = canonical::text(canonical::character(section.template get<protocol::user_defined_instrument>().value())); }
        if constexpr (requires { section.template get<protocol::match_algorithm>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.matchalgorithm"] = canonical::text(canonical::character(section.template get<protocol::match_algorithm>().value())); }
        if constexpr (requires { section.template get<protocol::min_trade_vol>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.mintradevol"] = canonical::number(section.template get<protocol::min_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::max_trade_vol>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.maxtradevol"] = canonical::number(section.template get<protocol::max_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::min_price_increment>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.minpriceincrement"] = canonical::scaled(section.template get<protocol::min_price_increment>().value(), -7); }
        if constexpr (requires { section.template get<protocol::display_factor>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.displayfactor"] = canonical::scaled(section.template get<protocol::display_factor>().value(), -7); }
        if constexpr (requires { section.template get<protocol::price_display_format>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.pricedisplayformat"] = (static_cast<std::uint8_t>(section.template get<protocol::price_display_format>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::price_display_format>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::price_ratio>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.priceratio"] = (static_cast<std::uint64_t>(section.template get<protocol::price_ratio>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::price_ratio>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::tick_rule>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.tickrule"] = (static_cast<std::uint8_t>(section.template get<protocol::tick_rule>().value()) != 0x7FU ? canonical::number(section.template get<protocol::tick_rule>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::unit_of_measure>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.unitofmeasure"] = canonical::text(std::string(section.template get<protocol::unit_of_measure>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::trading_reference_price>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.tradingreferenceprice"] = (static_cast<std::uint64_t>(section.template get<protocol::trading_reference_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::trading_reference_price>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.settlpricetype.finaldaily"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::final_daily>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.settlpricetype.actual"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::actual>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.settlpricetype.rounded"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::rounded>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.settlpricetype.intraday"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::intraday>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.settlpricetype.nullvalue"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::null_value>())); }
        if constexpr (requires { section.template get<protocol::open_interest_qty>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.openinterestqty"] = (static_cast<std::uint32_t>(section.template get<protocol::open_interest_qty>().value()) != 0x7FFFFFFFU ? canonical::number(section.template get<protocol::open_interest_qty>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::cleared_volume>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.clearedvolume"] = (static_cast<std::uint32_t>(section.template get<protocol::cleared_volume>().value()) != 0x7FFFFFFFU ? canonical::number(section.template get<protocol::cleared_volume>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::high_limit_price>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.highlimitprice"] = (static_cast<std::uint64_t>(section.template get<protocol::high_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::high_limit_price>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::low_limit_price>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.lowlimitprice"] = (static_cast<std::uint64_t>(section.template get<protocol::low_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::low_limit_price>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::max_price_variation>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.maxpricevariation"] = (static_cast<std::uint64_t>(section.template get<protocol::max_price_variation>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::max_price_variation>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::main_fraction>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.mainfraction"] = (static_cast<std::uint8_t>(section.template get<protocol::main_fraction>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::main_fraction>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::sub_fraction>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.subfraction"] = (static_cast<std::uint8_t>(section.template get<protocol::sub_fraction>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::sub_fraction>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::trading_reference_date>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.tradingreferencedate"] = (static_cast<std::uint16_t>(section.template get<protocol::trading_reference_date>().value()) != 0x0FFFFU ? canonical::number(section.template get<protocol::trading_reference_date>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::legacy_legs_group& read) {
        const std::string legacy_legs_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspreadlegacy.legacylegsgroups.legacylegsgroup"} + "[" + std::to_string(legacy_legs_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::leg_security_id>(); }) { values[legacy_legs_group_at + ".legsecurityid"] = canonical::number(read.template get<protocol::leg_security_id>().value()); }
        if constexpr (requires { read.template get<protocol::leg_side>(); }) { values[legacy_legs_group_at + ".legside"] = canonical::number(read.template get<protocol::leg_side>().value()); }
        if constexpr (requires { read.template get<protocol::leg_ratio_qty>(); }) { values[legacy_legs_group_at + ".legratioqty"] = canonical::number(read.template get<protocol::leg_ratio_qty>().value()); }
        if constexpr (requires { read.template get<protocol::leg_price>(); }) { values[legacy_legs_group_at + ".legprice"] = (static_cast<std::uint64_t>(read.template get<protocol::leg_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(read.template get<protocol::leg_price>().value(), -7) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::leg_option_delta>(); }) { values[legacy_legs_group_at + ".legoptiondelta"] = (static_cast<std::uint32_t>(read.template get<protocol::leg_option_delta>().value()) != 0x7FFFFFFFU ? canonical::scaled(read.template get<protocol::leg_option_delta>().value(), -4) : canonical::absent()); }
    }

    void operator()(const protocol::security_status& message) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.securitystatus";
        if constexpr (requires { message.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.securitystatus.transacttime"] = canonical::number(message.template get<protocol::transact_time>().value()); }
        if constexpr (requires { message.template get<protocol::security_group>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.securitystatus.securitygroup"] = canonical::text(std::string(message.template get<protocol::security_group>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::asset>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.securitystatus.asset"] = canonical::text(std::string(message.template get<protocol::asset>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::security_id_optional>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.securitystatus.securityidoptional"] = (static_cast<std::uint32_t>(message.template get<protocol::security_id_optional>().value()) != 0x7FFFFFFFU ? canonical::number(message.template get<protocol::security_id_optional>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::trade_date>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.securitystatus.tradedate"] = (static_cast<std::uint16_t>(message.template get<protocol::trade_date>().value()) != 0x0FFFFU ? canonical::number(message.template get<protocol::trade_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.securitystatus.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.securitystatus.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.securitystatus.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.securitystatus.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.securitystatus.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.securitystatus.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.securitystatus.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::security_trading_status>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.securitystatus.securitytradingstatus"] = (static_cast<std::uint8_t>(message.template get<protocol::security_trading_status>().value()) != 0x0FFU ? canonical::number(message.template get<protocol::security_trading_status>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::halt_reason>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.securitystatus.haltreason"] = canonical::number(message.template get<protocol::halt_reason>().value()); }
        if constexpr (requires { message.template get<protocol::security_trading_event>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.securitystatus.securitytradingevent"] = canonical::number(message.template get<protocol::security_trading_event>().value()); }
    }

    void operator()(const protocol::md_incremental_refresh_book_legacy&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbooklegacy";
    }

    void operator()(const protocol::md_incremental_refresh_book_legacy_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbooklegacy.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbooklegacy.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbooklegacy.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbooklegacy.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbooklegacy.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbooklegacy.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbooklegacy.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbooklegacy.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
    }

    void operator()(const protocol::incremental_refresh_book_legacy_group& read) {
        const std::string incremental_refresh_book_legacy_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbooklegacy.incrementalrefreshbooklegacygroups.incrementalrefreshbooklegacygroup"} + "[" + std::to_string(incremental_refresh_book_legacy_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::md_entry_px_optional>(); }) { values[incremental_refresh_book_legacy_group_at + ".mdentrypxoptional"] = (static_cast<std::uint64_t>(read.template get<protocol::md_entry_px_optional>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(read.template get<protocol::md_entry_px_optional>().value(), -7) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_entry_size_short_optional>(); }) { values[incremental_refresh_book_legacy_group_at + ".mdentrysizeshortoptional"] = (static_cast<std::uint32_t>(read.template get<protocol::md_entry_size_short_optional>().value()) != 0x7FFFFFFFU ? canonical::number(read.template get<protocol::md_entry_size_short_optional>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { values[incremental_refresh_book_legacy_group_at + ".securityid"] = canonical::number(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { values[incremental_refresh_book_legacy_group_at + ".rptseq"] = canonical::number(read.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { read.template get<protocol::number_of_orders_optional>(); }) { values[incremental_refresh_book_legacy_group_at + ".numberofordersoptional"] = (static_cast<std::uint32_t>(read.template get<protocol::number_of_orders_optional>().value()) != 0x7FFFFFFFU ? canonical::number(read.template get<protocol::number_of_orders_optional>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_price_level>(); }) { values[incremental_refresh_book_legacy_group_at + ".mdpricelevel"] = canonical::number(read.template get<protocol::md_price_level>().value()); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { values[incremental_refresh_book_legacy_group_at + ".mdupdateaction"] = canonical::number(read.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type_book>(); }) { values[incremental_refresh_book_legacy_group_at + ".mdentrytypebook"] = canonical::text(canonical::character(read.template get<protocol::md_entry_type_book>().value())); }
    }

    void operator()(const protocol::md_incremental_refresh_daily_statistics_legacy&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatisticslegacy";
    }

    void operator()(const protocol::md_incremental_refresh_daily_statistics_legacy_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatisticslegacy.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatisticslegacy.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatisticslegacy.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatisticslegacy.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatisticslegacy.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatisticslegacy.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatisticslegacy.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatisticslegacy.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
    }

    void operator()(const protocol::incremental_refresh_daily_statistics_legacy_group& read) {
        const std::string incremental_refresh_daily_statistics_legacy_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatisticslegacy.incrementalrefreshdailystatisticslegacygroups.incrementalrefreshdailystatisticslegacygroup"} + "[" + std::to_string(incremental_refresh_daily_statistics_legacy_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::md_entry_px_optional>(); }) { values[incremental_refresh_daily_statistics_legacy_group_at + ".mdentrypxoptional"] = (static_cast<std::uint64_t>(read.template get<protocol::md_entry_px_optional>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(read.template get<protocol::md_entry_px_optional>().value(), -7) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_entry_size_short_optional>(); }) { values[incremental_refresh_daily_statistics_legacy_group_at + ".mdentrysizeshortoptional"] = (static_cast<std::uint32_t>(read.template get<protocol::md_entry_size_short_optional>().value()) != 0x7FFFFFFFU ? canonical::number(read.template get<protocol::md_entry_size_short_optional>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { values[incremental_refresh_daily_statistics_legacy_group_at + ".securityid"] = canonical::number(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { values[incremental_refresh_daily_statistics_legacy_group_at + ".rptseq"] = canonical::number(read.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { read.template get<protocol::trading_reference_date>(); }) { values[incremental_refresh_daily_statistics_legacy_group_at + ".tradingreferencedate"] = (static_cast<std::uint16_t>(read.template get<protocol::trading_reference_date>().value()) != 0x0FFFFU ? canonical::number(read.template get<protocol::trading_reference_date>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[incremental_refresh_daily_statistics_legacy_group_at + ".settlpricetype.finaldaily"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::final_daily>())); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[incremental_refresh_daily_statistics_legacy_group_at + ".settlpricetype.actual"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::actual>())); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[incremental_refresh_daily_statistics_legacy_group_at + ".settlpricetype.rounded"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::rounded>())); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[incremental_refresh_daily_statistics_legacy_group_at + ".settlpricetype.intraday"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::intraday>())); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[incremental_refresh_daily_statistics_legacy_group_at + ".settlpricetype.nullvalue"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::null_value>())); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { values[incremental_refresh_daily_statistics_legacy_group_at + ".mdupdateaction"] = canonical::number(read.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type_daily_statistics>(); }) { values[incremental_refresh_daily_statistics_legacy_group_at + ".mdentrytypedailystatistics"] = canonical::text(canonical::character(read.template get<protocol::md_entry_type_daily_statistics>().value())); }
    }

    void operator()(const protocol::md_incremental_refresh_limits_banding_legacy&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbandinglegacy";
    }

    void operator()(const protocol::md_incremental_refresh_limits_banding_legacy_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbandinglegacy.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbandinglegacy.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbandinglegacy.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbandinglegacy.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbandinglegacy.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbandinglegacy.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbandinglegacy.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbandinglegacy.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
    }

    void operator()(const protocol::incremental_refresh_limits_banding_legacy_group& read) {
        const std::string incremental_refresh_limits_banding_legacy_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbandinglegacy.incrementalrefreshlimitsbandinglegacygroups.incrementalrefreshlimitsbandinglegacygroup"} + "[" + std::to_string(incremental_refresh_limits_banding_legacy_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::high_limit_price>(); }) { values[incremental_refresh_limits_banding_legacy_group_at + ".highlimitprice"] = (static_cast<std::uint64_t>(read.template get<protocol::high_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(read.template get<protocol::high_limit_price>().value(), -7) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::low_limit_price>(); }) { values[incremental_refresh_limits_banding_legacy_group_at + ".lowlimitprice"] = (static_cast<std::uint64_t>(read.template get<protocol::low_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(read.template get<protocol::low_limit_price>().value(), -7) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::max_price_variation>(); }) { values[incremental_refresh_limits_banding_legacy_group_at + ".maxpricevariation"] = (static_cast<std::uint64_t>(read.template get<protocol::max_price_variation>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(read.template get<protocol::max_price_variation>().value(), -7) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { values[incremental_refresh_limits_banding_legacy_group_at + ".securityid"] = canonical::number(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { values[incremental_refresh_limits_banding_legacy_group_at + ".rptseq"] = canonical::number(read.template get<protocol::rpt_seq>().value()); }
    }

    void operator()(const protocol::md_incremental_refresh_session_statistics_legacy&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatisticslegacy";
    }

    void operator()(const protocol::md_incremental_refresh_session_statistics_legacy_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatisticslegacy.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatisticslegacy.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatisticslegacy.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatisticslegacy.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatisticslegacy.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatisticslegacy.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatisticslegacy.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatisticslegacy.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
    }

    void operator()(const protocol::incremental_refresh_session_statistics_legacy_group& read) {
        const std::string incremental_refresh_session_statistics_legacy_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatisticslegacy.incrementalrefreshsessionstatisticslegacygroups.incrementalrefreshsessionstatisticslegacygroup"} + "[" + std::to_string(incremental_refresh_session_statistics_legacy_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::md_entry_px>(); }) { values[incremental_refresh_session_statistics_legacy_group_at + ".mdentrypx"] = canonical::scaled(read.template get<protocol::md_entry_px>().value(), -7); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { values[incremental_refresh_session_statistics_legacy_group_at + ".securityid"] = canonical::number(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { values[incremental_refresh_session_statistics_legacy_group_at + ".rptseq"] = canonical::number(read.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { read.template get<protocol::open_close_settl_flag>(); }) { values[incremental_refresh_session_statistics_legacy_group_at + ".openclosesettlflag"] = (static_cast<std::uint8_t>(read.template get<protocol::open_close_settl_flag>().value()) != 0x0FFU ? canonical::number(read.template get<protocol::open_close_settl_flag>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { values[incremental_refresh_session_statistics_legacy_group_at + ".mdupdateaction"] = canonical::number(read.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type_statistics>(); }) { values[incremental_refresh_session_statistics_legacy_group_at + ".mdentrytypestatistics"] = canonical::text(canonical::character(read.template get<protocol::md_entry_type_statistics>().value())); }
        if constexpr (requires { read.template get<protocol::md_entry_size_short_optional>(); }) { values[incremental_refresh_session_statistics_legacy_group_at + ".mdentrysizeshortoptional"] = (static_cast<std::uint32_t>(read.template get<protocol::md_entry_size_short_optional>().value()) != 0x7FFFFFFFU ? canonical::number(read.template get<protocol::md_entry_size_short_optional>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::md_incremental_refresh_volume&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdincrementalrefreshvolume";
    }

    void operator()(const protocol::md_incremental_refresh_volume_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshvolume.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshvolume.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshvolume.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshvolume.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshvolume.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshvolume.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshvolume.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshvolume.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
    }

    void operator()(const protocol::incremental_refresh_volume_group& read) {
        const std::string incremental_refresh_volume_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshvolume.incrementalrefreshvolumegroups.incrementalrefreshvolumegroup"} + "[" + std::to_string(incremental_refresh_volume_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::md_entry_size_short>(); }) { values[incremental_refresh_volume_group_at + ".mdentrysizeshort"] = canonical::number(read.template get<protocol::md_entry_size_short>().value()); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { values[incremental_refresh_volume_group_at + ".securityid"] = canonical::number(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { values[incremental_refresh_volume_group_at + ".rptseq"] = canonical::number(read.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { values[incremental_refresh_volume_group_at + ".mdupdateaction"] = canonical::number(read.template get<protocol::md_update_action>().value()); }
    }

    void operator()(const protocol::snapshot_full_refresh_legacy&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.snapshotfullrefreshlegacy";
    }

    void operator()(const protocol::snapshot_full_refresh_legacy_section_1& section) {
        if constexpr (requires { section.template get<protocol::last_msg_seq_num_processed>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshlegacy.lastmsgseqnumprocessed"] = canonical::number(section.template get<protocol::last_msg_seq_num_processed>().value()); }
        if constexpr (requires { section.template get<protocol::tot_num_reports>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshlegacy.totnumreports"] = canonical::number(section.template get<protocol::tot_num_reports>().value()); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshlegacy.securityid"] = canonical::number(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshlegacy.rptseq"] = canonical::number(section.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshlegacy.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::last_update_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshlegacy.lastupdatetime"] = canonical::number(section.template get<protocol::last_update_time>().value()); }
        if constexpr (requires { section.template get<protocol::trade_date>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshlegacy.tradedate"] = (static_cast<std::uint16_t>(section.template get<protocol::trade_date>().value()) != 0x0FFFFU ? canonical::number(section.template get<protocol::trade_date>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::md_security_trading_status>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshlegacy.mdsecuritytradingstatus"] = (static_cast<std::uint8_t>(section.template get<protocol::md_security_trading_status>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::md_security_trading_status>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::high_limit_price>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshlegacy.highlimitprice"] = (static_cast<std::uint64_t>(section.template get<protocol::high_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::high_limit_price>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::low_limit_price>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshlegacy.lowlimitprice"] = (static_cast<std::uint64_t>(section.template get<protocol::low_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::low_limit_price>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::max_price_variation>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshlegacy.maxpricevariation"] = (static_cast<std::uint64_t>(section.template get<protocol::max_price_variation>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::max_price_variation>().value(), -7) : canonical::absent()); }
    }

    void operator()(const protocol::snapshot_full_refresh_legacy_group& read) {
        const std::string snapshot_full_refresh_legacy_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshlegacy.snapshotfullrefreshlegacygroups.snapshotfullrefreshlegacygroup"} + "[" + std::to_string(snapshot_full_refresh_legacy_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::md_entry_px_optional>(); }) { values[snapshot_full_refresh_legacy_group_at + ".mdentrypxoptional"] = (static_cast<std::uint64_t>(read.template get<protocol::md_entry_px_optional>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(read.template get<protocol::md_entry_px_optional>().value(), -7) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_entry_size_short_optional>(); }) { values[snapshot_full_refresh_legacy_group_at + ".mdentrysizeshortoptional"] = (static_cast<std::uint32_t>(read.template get<protocol::md_entry_size_short_optional>().value()) != 0x7FFFFFFFU ? canonical::number(read.template get<protocol::md_entry_size_short_optional>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::number_of_orders_optional>(); }) { values[snapshot_full_refresh_legacy_group_at + ".numberofordersoptional"] = (static_cast<std::uint32_t>(read.template get<protocol::number_of_orders_optional>().value()) != 0x7FFFFFFFU ? canonical::number(read.template get<protocol::number_of_orders_optional>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_price_level_optional>(); }) { values[snapshot_full_refresh_legacy_group_at + ".mdpriceleveloptional"] = (static_cast<std::uint8_t>(read.template get<protocol::md_price_level_optional>().value()) != 0x7FU ? canonical::number(read.template get<protocol::md_price_level_optional>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::trading_reference_date>(); }) { values[snapshot_full_refresh_legacy_group_at + ".tradingreferencedate"] = (static_cast<std::uint16_t>(read.template get<protocol::trading_reference_date>().value()) != 0x0FFFFU ? canonical::number(read.template get<protocol::trading_reference_date>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::open_close_settl_flag>(); }) { values[snapshot_full_refresh_legacy_group_at + ".openclosesettlflag"] = (static_cast<std::uint8_t>(read.template get<protocol::open_close_settl_flag>().value()) != 0x0FFU ? canonical::number(read.template get<protocol::open_close_settl_flag>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[snapshot_full_refresh_legacy_group_at + ".settlpricetype.finaldaily"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::final_daily>())); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[snapshot_full_refresh_legacy_group_at + ".settlpricetype.actual"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::actual>())); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[snapshot_full_refresh_legacy_group_at + ".settlpricetype.rounded"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::rounded>())); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[snapshot_full_refresh_legacy_group_at + ".settlpricetype.intraday"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::intraday>())); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[snapshot_full_refresh_legacy_group_at + ".settlpricetype.nullvalue"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::null_value>())); }
        if constexpr (requires { read.template get<protocol::md_entry_type>(); }) { values[snapshot_full_refresh_legacy_group_at + ".mdentrytype"] = canonical::text(canonical::character(read.template get<protocol::md_entry_type>().value())); }
    }

    void operator()(const protocol::quote_request&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.quoterequest";
    }

    void operator()(const protocol::quote_request_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.quoterequest.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::quote_req_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.quoterequest.quotereqid"] = canonical::text(std::string(section.template get<protocol::quote_req_id>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.quoterequest.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.quoterequest.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.quoterequest.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.quoterequest.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.quoterequest.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.quoterequest.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.quoterequest.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
    }

    void operator()(const protocol::related_sym_group& read) {
        const std::string related_sym_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.quoterequest.relatedsymgroups.relatedsymgroup"} + "[" + std::to_string(related_sym_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::symbol>(); }) { values[related_sym_group_at + ".symbol"] = canonical::text(std::string(read.template get<protocol::symbol>().value()), '\0', false); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { values[related_sym_group_at + ".securityid"] = canonical::number(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::order_qty>(); }) { values[related_sym_group_at + ".orderqty"] = (static_cast<std::uint32_t>(read.template get<protocol::order_qty>().value()) != 0x7FFFFFFFU ? canonical::number(read.template get<protocol::order_qty>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::quote_type>(); }) { values[related_sym_group_at + ".quotetype"] = canonical::number(read.template get<protocol::quote_type>().value()); }
        if constexpr (requires { read.template get<protocol::side>(); }) { values[related_sym_group_at + ".side"] = (static_cast<std::uint8_t>(read.template get<protocol::side>().value()) != 0x7FU ? canonical::number(read.template get<protocol::side>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::md_instrument_definition_option_legacy&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy";
    }

    void operator()(const protocol::md_instrument_definition_option_legacy_section_1& section) {
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { section.template get<protocol::tot_num_reports_optional>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.totnumreportsoptional"] = (static_cast<std::uint32_t>(section.template get<protocol::tot_num_reports_optional>().value()) != 0x0FFFFFFFFU ? canonical::number(section.template get<protocol::tot_num_reports_optional>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::security_update_action>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.securityupdateaction"] = canonical::text(canonical::character(section.template get<protocol::security_update_action>().value())); }
        if constexpr (requires { section.template get<protocol::last_update_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.lastupdatetime"] = canonical::number(section.template get<protocol::last_update_time>().value()); }
        if constexpr (requires { section.template get<protocol::md_security_trading_status>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.mdsecuritytradingstatus"] = (static_cast<std::uint8_t>(section.template get<protocol::md_security_trading_status>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::md_security_trading_status>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::appl_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.applid"] = canonical::number(section.template get<protocol::appl_id>().value()); }
        if constexpr (requires { section.template get<protocol::market_segment_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.marketsegmentid"] = canonical::number(section.template get<protocol::market_segment_id>().value()); }
        if constexpr (requires { section.template get<protocol::underlying_product>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.underlyingproduct"] = canonical::number(section.template get<protocol::underlying_product>().value()); }
        if constexpr (requires { section.template get<protocol::security_exchange>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.securityexchange"] = canonical::text(std::string(section.template get<protocol::security_exchange>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::security_group>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.securitygroup"] = canonical::text(std::string(section.template get<protocol::security_group>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::asset>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.asset"] = canonical::text(std::string(section.template get<protocol::asset>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::symbol>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.symbol"] = canonical::text(std::string(section.template get<protocol::symbol>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.securityid"] = canonical::number(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::security_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.securitytype"] = canonical::text(std::string(section.template get<protocol::security_type>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::cfi_code>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.cficode"] = canonical::text(std::string(section.template get<protocol::cfi_code>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::put_or_call>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.putorcall"] = canonical::number(section.template get<protocol::put_or_call>().value()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::year>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.maturitymonthyear.year"] = (static_cast<std::uint16_t>(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) != 0x0FFFFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::month>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.maturitymonthyear.month"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::day>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.maturitymonthyear.day"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::week>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.maturitymonthyear.week"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::currency>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.currency"] = canonical::text(std::string(section.template get<protocol::currency>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::strike_price>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.strikeprice"] = (static_cast<std::uint64_t>(section.template get<protocol::strike_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::strike_price>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::strike_currency>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.strikecurrency"] = canonical::text(std::string(section.template get<protocol::strike_currency>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::settl_currency>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.settlcurrency"] = canonical::text(std::string(section.template get<protocol::settl_currency>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::min_cab_price>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.mincabprice"] = (static_cast<std::uint64_t>(section.template get<protocol::min_cab_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::min_cab_price>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::match_algorithm>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.matchalgorithm"] = canonical::text(canonical::character(section.template get<protocol::match_algorithm>().value())); }
        if constexpr (requires { section.template get<protocol::min_trade_vol>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.mintradevol"] = canonical::number(section.template get<protocol::min_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::max_trade_vol>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.maxtradevol"] = canonical::number(section.template get<protocol::max_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::min_price_increment_optional>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.minpriceincrementoptional"] = (static_cast<std::uint64_t>(section.template get<protocol::min_price_increment_optional>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::min_price_increment_optional>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::min_price_increment_amount>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.minpriceincrementamount"] = (static_cast<std::uint64_t>(section.template get<protocol::min_price_increment_amount>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::min_price_increment_amount>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::display_factor>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.displayfactor"] = canonical::scaled(section.template get<protocol::display_factor>().value(), -7); }
        if constexpr (requires { section.template get<protocol::tick_rule>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.tickrule"] = (static_cast<std::uint8_t>(section.template get<protocol::tick_rule>().value()) != 0x7FU ? canonical::number(section.template get<protocol::tick_rule>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::main_fraction>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.mainfraction"] = (static_cast<std::uint8_t>(section.template get<protocol::main_fraction>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::main_fraction>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::sub_fraction>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.subfraction"] = (static_cast<std::uint8_t>(section.template get<protocol::sub_fraction>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::sub_fraction>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::price_display_format>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.pricedisplayformat"] = (static_cast<std::uint8_t>(section.template get<protocol::price_display_format>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::price_display_format>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::unit_of_measure>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.unitofmeasure"] = canonical::text(std::string(section.template get<protocol::unit_of_measure>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::unit_of_measure_qty>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.unitofmeasureqty"] = (static_cast<std::uint64_t>(section.template get<protocol::unit_of_measure_qty>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::unit_of_measure_qty>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::trading_reference_price>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.tradingreferenceprice"] = (static_cast<std::uint64_t>(section.template get<protocol::trading_reference_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::trading_reference_price>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.settlpricetype.finaldaily"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::final_daily>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.settlpricetype.actual"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::actual>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.settlpricetype.rounded"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::rounded>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.settlpricetype.intraday"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::intraday>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.settlpricetype.nullvalue"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::null_value>())); }
        if constexpr (requires { section.template get<protocol::cleared_volume>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.clearedvolume"] = (static_cast<std::uint32_t>(section.template get<protocol::cleared_volume>().value()) != 0x7FFFFFFFU ? canonical::number(section.template get<protocol::cleared_volume>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::open_interest_qty>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.openinterestqty"] = (static_cast<std::uint32_t>(section.template get<protocol::open_interest_qty>().value()) != 0x7FFFFFFFU ? canonical::number(section.template get<protocol::open_interest_qty>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::low_limit_price>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.lowlimitprice"] = (static_cast<std::uint64_t>(section.template get<protocol::low_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::low_limit_price>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::high_limit_price>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.highlimitprice"] = (static_cast<std::uint64_t>(section.template get<protocol::high_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::high_limit_price>().value(), -7) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::user_defined_instrument>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.userdefinedinstrument"] = canonical::text(canonical::character(section.template get<protocol::user_defined_instrument>().value())); }
        if constexpr (requires { section.template get<protocol::trading_reference_date>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoptionlegacy.tradingreferencedate"] = (static_cast<std::uint16_t>(section.template get<protocol::trading_reference_date>().value()) != 0x0FFFFU ? canonical::number(section.template get<protocol::trading_reference_date>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::md_incremental_refresh_trade_summary_legacy&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummarylegacy";
    }

    void operator()(const protocol::md_incremental_refresh_trade_summary_legacy_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummarylegacy.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummarylegacy.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummarylegacy.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummarylegacy.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummarylegacy.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummarylegacy.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummarylegacy.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummarylegacy.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
    }

    void operator()(const protocol::incremental_refresh_trade_summary_legacy_group& read) {
        const std::string incremental_refresh_trade_summary_legacy_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummarylegacy.incrementalrefreshtradesummarylegacygroups.incrementalrefreshtradesummarylegacygroup"} + "[" + std::to_string(incremental_refresh_trade_summary_legacy_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::md_entry_px>(); }) { values[incremental_refresh_trade_summary_legacy_group_at + ".mdentrypx"] = canonical::scaled(read.template get<protocol::md_entry_px>().value(), -7); }
        if constexpr (requires { read.template get<protocol::md_entry_size_short>(); }) { values[incremental_refresh_trade_summary_legacy_group_at + ".mdentrysizeshort"] = canonical::number(read.template get<protocol::md_entry_size_short>().value()); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { values[incremental_refresh_trade_summary_legacy_group_at + ".securityid"] = canonical::number(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { values[incremental_refresh_trade_summary_legacy_group_at + ".rptseq"] = canonical::number(read.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { read.template get<protocol::number_of_orders_optional>(); }) { values[incremental_refresh_trade_summary_legacy_group_at + ".numberofordersoptional"] = (static_cast<std::uint32_t>(read.template get<protocol::number_of_orders_optional>().value()) != 0x7FFFFFFFU ? canonical::number(read.template get<protocol::number_of_orders_optional>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::aggressor_side>(); }) { values[incremental_refresh_trade_summary_legacy_group_at + ".aggressorside"] = (static_cast<std::uint8_t>(read.template get<protocol::aggressor_side>().value()) != 0x0FFU ? canonical::number(read.template get<protocol::aggressor_side>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { values[incremental_refresh_trade_summary_legacy_group_at + ".mdupdateaction"] = canonical::number(read.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { read.template get<protocol::md_trade_entry_id>(); }) { values[incremental_refresh_trade_summary_legacy_group_at + ".mdtradeentryid"] = (static_cast<std::uint32_t>(read.template get<protocol::md_trade_entry_id>().value()) != 0x0FFFFFFFFU ? canonical::number(read.template get<protocol::md_trade_entry_id>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::md_incremental_refresh_order_book_legacy&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbooklegacy";
    }

    void operator()(const protocol::md_incremental_refresh_order_book_legacy_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbooklegacy.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbooklegacy.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbooklegacy.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbooklegacy.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbooklegacy.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbooklegacy.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbooklegacy.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbooklegacy.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
    }

    void operator()(const protocol::incremental_refresh_order_book_legacy_group& read) {
        const std::string incremental_refresh_order_book_legacy_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbooklegacy.incrementalrefreshorderbooklegacygroups.incrementalrefreshorderbooklegacygroup"} + "[" + std::to_string(incremental_refresh_order_book_legacy_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::order_id_optional>(); }) { values[incremental_refresh_order_book_legacy_group_at + ".orderidoptional"] = (static_cast<std::uint64_t>(read.template get<protocol::order_id_optional>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? canonical::number(read.template get<protocol::order_id_optional>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_order_priority>(); }) { values[incremental_refresh_order_book_legacy_group_at + ".mdorderpriority"] = (static_cast<std::uint64_t>(read.template get<protocol::md_order_priority>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? canonical::number(read.template get<protocol::md_order_priority>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_entry_px_optional>(); }) { values[incremental_refresh_order_book_legacy_group_at + ".mdentrypxoptional"] = (static_cast<std::uint64_t>(read.template get<protocol::md_entry_px_optional>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(read.template get<protocol::md_entry_px_optional>().value(), -7) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_display_qty_optional>(); }) { values[incremental_refresh_order_book_legacy_group_at + ".mddisplayqtyoptional"] = (static_cast<std::uint32_t>(read.template get<protocol::md_display_qty_optional>().value()) != 0x7FFFFFFFU ? canonical::number(read.template get<protocol::md_display_qty_optional>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { values[incremental_refresh_order_book_legacy_group_at + ".securityid"] = canonical::number(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { values[incremental_refresh_order_book_legacy_group_at + ".mdupdateaction"] = canonical::number(read.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type_book>(); }) { values[incremental_refresh_order_book_legacy_group_at + ".mdentrytypebook"] = canonical::text(canonical::character(read.template get<protocol::md_entry_type_book>().value())); }
    }

    void operator()(const protocol::snapshot_full_refresh_order_book_legacy&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.snapshotfullrefreshorderbooklegacy";
    }

    void operator()(const protocol::snapshot_full_refresh_order_book_legacy_section_1& section) {
        if constexpr (requires { section.template get<protocol::last_msg_seq_num_processed>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshorderbooklegacy.lastmsgseqnumprocessed"] = canonical::number(section.template get<protocol::last_msg_seq_num_processed>().value()); }
        if constexpr (requires { section.template get<protocol::tot_num_reports>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshorderbooklegacy.totnumreports"] = canonical::number(section.template get<protocol::tot_num_reports>().value()); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshorderbooklegacy.securityid"] = canonical::number(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::no_chunks>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshorderbooklegacy.nochunks"] = canonical::number(section.template get<protocol::no_chunks>().value()); }
        if constexpr (requires { section.template get<protocol::current_chunk>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshorderbooklegacy.currentchunk"] = canonical::number(section.template get<protocol::current_chunk>().value()); }
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshorderbooklegacy.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
    }

    void operator()(const protocol::snapshot_full_refresh_order_book_legacy_group& read) {
        const std::string snapshot_full_refresh_order_book_legacy_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshorderbooklegacy.snapshotfullrefreshorderbooklegacygroups.snapshotfullrefreshorderbooklegacygroup"} + "[" + std::to_string(snapshot_full_refresh_order_book_legacy_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::order_id>(); }) { values[snapshot_full_refresh_order_book_legacy_group_at + ".orderid"] = canonical::number(read.template get<protocol::order_id>().value()); }
        if constexpr (requires { read.template get<protocol::md_order_priority>(); }) { values[snapshot_full_refresh_order_book_legacy_group_at + ".mdorderpriority"] = (static_cast<std::uint64_t>(read.template get<protocol::md_order_priority>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? canonical::number(read.template get<protocol::md_order_priority>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_entry_px>(); }) { values[snapshot_full_refresh_order_book_legacy_group_at + ".mdentrypx"] = canonical::scaled(read.template get<protocol::md_entry_px>().value(), -7); }
        if constexpr (requires { read.template get<protocol::md_display_qty>(); }) { values[snapshot_full_refresh_order_book_legacy_group_at + ".mddisplayqty"] = canonical::number(read.template get<protocol::md_display_qty>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type_book>(); }) { values[snapshot_full_refresh_order_book_legacy_group_at + ".mdentrytypebook"] = canonical::text(canonical::character(read.template get<protocol::md_entry_type_book>().value())); }
    }

    void operator()(const protocol::md_incremental_refresh_book&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbook";
    }

    void operator()(const protocol::md_incremental_refresh_book_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbook.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbook.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbook.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbook.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbook.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbook.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbook.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbook.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
    }

    void operator()(const protocol::incremental_refresh_book_group& read) {
        const std::string incremental_refresh_book_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshbook.incrementalrefreshbookgroups.incrementalrefreshbookgroup"} + "[" + std::to_string(incremental_refresh_book_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::md_entry_px_optional_ex>(); }) { values[incremental_refresh_book_group_at + ".mdentrypxoptionalex"] = (static_cast<std::uint64_t>(read.template get<protocol::md_entry_px_optional_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(read.template get<protocol::md_entry_px_optional_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_entry_size_short_optional>(); }) { values[incremental_refresh_book_group_at + ".mdentrysizeshortoptional"] = (static_cast<std::uint32_t>(read.template get<protocol::md_entry_size_short_optional>().value()) != 0x7FFFFFFFU ? canonical::number(read.template get<protocol::md_entry_size_short_optional>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { values[incremental_refresh_book_group_at + ".securityid"] = canonical::number(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { values[incremental_refresh_book_group_at + ".rptseq"] = canonical::number(read.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { read.template get<protocol::number_of_orders_optional>(); }) { values[incremental_refresh_book_group_at + ".numberofordersoptional"] = (static_cast<std::uint32_t>(read.template get<protocol::number_of_orders_optional>().value()) != 0x7FFFFFFFU ? canonical::number(read.template get<protocol::number_of_orders_optional>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_price_level>(); }) { values[incremental_refresh_book_group_at + ".mdpricelevel"] = canonical::number(read.template get<protocol::md_price_level>().value()); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { values[incremental_refresh_book_group_at + ".mdupdateaction"] = canonical::number(read.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type_book>(); }) { values[incremental_refresh_book_group_at + ".mdentrytypebook"] = canonical::text(canonical::character(read.template get<protocol::md_entry_type_book>().value())); }
    }

    void operator()(const protocol::md_incremental_refresh_order_book&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbook";
    }

    void operator()(const protocol::md_incremental_refresh_order_book_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbook.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbook.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbook.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbook.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbook.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbook.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbook.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbook.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
    }

    void operator()(const protocol::incremental_refresh_order_book_group& read) {
        const std::string incremental_refresh_order_book_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshorderbook.incrementalrefreshorderbookgroups.incrementalrefreshorderbookgroup"} + "[" + std::to_string(incremental_refresh_order_book_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::order_id_optional>(); }) { values[incremental_refresh_order_book_group_at + ".orderidoptional"] = (static_cast<std::uint64_t>(read.template get<protocol::order_id_optional>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? canonical::number(read.template get<protocol::order_id_optional>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_order_priority>(); }) { values[incremental_refresh_order_book_group_at + ".mdorderpriority"] = (static_cast<std::uint64_t>(read.template get<protocol::md_order_priority>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? canonical::number(read.template get<protocol::md_order_priority>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_entry_px_optional_ex>(); }) { values[incremental_refresh_order_book_group_at + ".mdentrypxoptionalex"] = (static_cast<std::uint64_t>(read.template get<protocol::md_entry_px_optional_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(read.template get<protocol::md_entry_px_optional_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_display_qty_optional>(); }) { values[incremental_refresh_order_book_group_at + ".mddisplayqtyoptional"] = (static_cast<std::uint32_t>(read.template get<protocol::md_display_qty_optional>().value()) != 0x7FFFFFFFU ? canonical::number(read.template get<protocol::md_display_qty_optional>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { values[incremental_refresh_order_book_group_at + ".securityid"] = canonical::number(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { values[incremental_refresh_order_book_group_at + ".mdupdateaction"] = canonical::number(read.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type_book>(); }) { values[incremental_refresh_order_book_group_at + ".mdentrytypebook"] = canonical::text(canonical::character(read.template get<protocol::md_entry_type_book>().value())); }
    }

    void operator()(const protocol::md_incremental_refresh_trade_summary&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummary";
    }

    void operator()(const protocol::md_incremental_refresh_trade_summary_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummary.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummary.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummary.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummary.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummary.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummary.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummary.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummary.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
    }

    void operator()(const protocol::incremental_refresh_trade_summary_group& read) {
        const std::string incremental_refresh_trade_summary_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshtradesummary.incrementalrefreshtradesummarygroups.incrementalrefreshtradesummarygroup"} + "[" + std::to_string(incremental_refresh_trade_summary_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::md_entry_px_ex>(); }) { values[incremental_refresh_trade_summary_group_at + ".mdentrypxex"] = canonical::scaled(read.template get<protocol::md_entry_px_ex>().value(), -9); }
        if constexpr (requires { read.template get<protocol::md_entry_size_short>(); }) { values[incremental_refresh_trade_summary_group_at + ".mdentrysizeshort"] = canonical::number(read.template get<protocol::md_entry_size_short>().value()); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { values[incremental_refresh_trade_summary_group_at + ".securityid"] = canonical::number(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { values[incremental_refresh_trade_summary_group_at + ".rptseq"] = canonical::number(read.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { read.template get<protocol::number_of_orders>(); }) { values[incremental_refresh_trade_summary_group_at + ".numberoforders"] = canonical::number(read.template get<protocol::number_of_orders>().value()); }
        if constexpr (requires { read.template get<protocol::aggressor_side>(); }) { values[incremental_refresh_trade_summary_group_at + ".aggressorside"] = (static_cast<std::uint8_t>(read.template get<protocol::aggressor_side>().value()) != 0x0FFU ? canonical::number(read.template get<protocol::aggressor_side>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { values[incremental_refresh_trade_summary_group_at + ".mdupdateaction"] = canonical::number(read.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { read.template get<protocol::md_trade_entry_id>(); }) { values[incremental_refresh_trade_summary_group_at + ".mdtradeentryid"] = (static_cast<std::uint32_t>(read.template get<protocol::md_trade_entry_id>().value()) != 0x0FFFFFFFFU ? canonical::number(read.template get<protocol::md_trade_entry_id>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::md_incremental_refresh_daily_statistics&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatistics";
    }

    void operator()(const protocol::md_incremental_refresh_daily_statistics_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatistics.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatistics.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatistics.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatistics.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatistics.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatistics.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatistics.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatistics.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
    }

    void operator()(const protocol::incremental_refresh_daily_statistics_group& read) {
        const std::string incremental_refresh_daily_statistics_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshdailystatistics.incrementalrefreshdailystatisticsgroups.incrementalrefreshdailystatisticsgroup"} + "[" + std::to_string(incremental_refresh_daily_statistics_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::md_entry_px_optional_ex>(); }) { values[incremental_refresh_daily_statistics_group_at + ".mdentrypxoptionalex"] = (static_cast<std::uint64_t>(read.template get<protocol::md_entry_px_optional_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(read.template get<protocol::md_entry_px_optional_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_entry_size_short_optional>(); }) { values[incremental_refresh_daily_statistics_group_at + ".mdentrysizeshortoptional"] = (static_cast<std::uint32_t>(read.template get<protocol::md_entry_size_short_optional>().value()) != 0x7FFFFFFFU ? canonical::number(read.template get<protocol::md_entry_size_short_optional>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { values[incremental_refresh_daily_statistics_group_at + ".securityid"] = canonical::number(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { values[incremental_refresh_daily_statistics_group_at + ".rptseq"] = canonical::number(read.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { read.template get<protocol::trading_reference_date>(); }) { values[incremental_refresh_daily_statistics_group_at + ".tradingreferencedate"] = (static_cast<std::uint16_t>(read.template get<protocol::trading_reference_date>().value()) != 0x0FFFFU ? canonical::number(read.template get<protocol::trading_reference_date>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[incremental_refresh_daily_statistics_group_at + ".settlpricetype.finaldaily"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::final_daily>())); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[incremental_refresh_daily_statistics_group_at + ".settlpricetype.actual"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::actual>())); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[incremental_refresh_daily_statistics_group_at + ".settlpricetype.rounded"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::rounded>())); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[incremental_refresh_daily_statistics_group_at + ".settlpricetype.intraday"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::intraday>())); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[incremental_refresh_daily_statistics_group_at + ".settlpricetype.nullvalue"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::null_value>())); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { values[incremental_refresh_daily_statistics_group_at + ".mdupdateaction"] = canonical::number(read.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type_daily_statistics>(); }) { values[incremental_refresh_daily_statistics_group_at + ".mdentrytypedailystatistics"] = canonical::text(canonical::character(read.template get<protocol::md_entry_type_daily_statistics>().value())); }
    }

    void operator()(const protocol::md_incremental_refresh_limits_banding&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbanding";
    }

    void operator()(const protocol::md_incremental_refresh_limits_banding_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbanding.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbanding.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbanding.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbanding.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbanding.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbanding.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbanding.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbanding.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
    }

    void operator()(const protocol::incremental_refresh_limits_banding_group& read) {
        const std::string incremental_refresh_limits_banding_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshlimitsbanding.incrementalrefreshlimitsbandinggroups.incrementalrefreshlimitsbandinggroup"} + "[" + std::to_string(incremental_refresh_limits_banding_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::high_limit_price_ex>(); }) { values[incremental_refresh_limits_banding_group_at + ".highlimitpriceex"] = (static_cast<std::uint64_t>(read.template get<protocol::high_limit_price_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(read.template get<protocol::high_limit_price_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::low_limit_price_ex>(); }) { values[incremental_refresh_limits_banding_group_at + ".lowlimitpriceex"] = (static_cast<std::uint64_t>(read.template get<protocol::low_limit_price_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(read.template get<protocol::low_limit_price_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::max_price_variation_ex>(); }) { values[incremental_refresh_limits_banding_group_at + ".maxpricevariationex"] = (static_cast<std::uint64_t>(read.template get<protocol::max_price_variation_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(read.template get<protocol::max_price_variation_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { values[incremental_refresh_limits_banding_group_at + ".securityid"] = canonical::number(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { values[incremental_refresh_limits_banding_group_at + ".rptseq"] = canonical::number(read.template get<protocol::rpt_seq>().value()); }
    }

    void operator()(const protocol::md_incremental_refresh_session_statistics&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatistics";
    }

    void operator()(const protocol::md_incremental_refresh_session_statistics_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatistics.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatistics.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatistics.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatistics.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatistics.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatistics.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatistics.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatistics.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
    }

    void operator()(const protocol::incremental_refresh_session_statistics_group& read) {
        const std::string incremental_refresh_session_statistics_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.mdincrementalrefreshsessionstatistics.incrementalrefreshsessionstatisticsgroups.incrementalrefreshsessionstatisticsgroup"} + "[" + std::to_string(incremental_refresh_session_statistics_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::md_entry_px_ex>(); }) { values[incremental_refresh_session_statistics_group_at + ".mdentrypxex"] = canonical::scaled(read.template get<protocol::md_entry_px_ex>().value(), -9); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { values[incremental_refresh_session_statistics_group_at + ".securityid"] = canonical::number(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { values[incremental_refresh_session_statistics_group_at + ".rptseq"] = canonical::number(read.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { read.template get<protocol::open_close_settl_flag>(); }) { values[incremental_refresh_session_statistics_group_at + ".openclosesettlflag"] = (static_cast<std::uint8_t>(read.template get<protocol::open_close_settl_flag>().value()) != 0x0FFU ? canonical::number(read.template get<protocol::open_close_settl_flag>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { values[incremental_refresh_session_statistics_group_at + ".mdupdateaction"] = canonical::number(read.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type_statistics>(); }) { values[incremental_refresh_session_statistics_group_at + ".mdentrytypestatistics"] = canonical::text(canonical::character(read.template get<protocol::md_entry_type_statistics>().value())); }
        if constexpr (requires { read.template get<protocol::md_entry_size_short_optional>(); }) { values[incremental_refresh_session_statistics_group_at + ".mdentrysizeshortoptional"] = (static_cast<std::uint32_t>(read.template get<protocol::md_entry_size_short_optional>().value()) != 0x7FFFFFFFU ? canonical::number(read.template get<protocol::md_entry_size_short_optional>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::snapshot_full_refresh&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.snapshotfullrefresh";
    }

    void operator()(const protocol::snapshot_full_refresh_section_1& section) {
        if constexpr (requires { section.template get<protocol::last_msg_seq_num_processed>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefresh.lastmsgseqnumprocessed"] = canonical::number(section.template get<protocol::last_msg_seq_num_processed>().value()); }
        if constexpr (requires { section.template get<protocol::tot_num_reports>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefresh.totnumreports"] = canonical::number(section.template get<protocol::tot_num_reports>().value()); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefresh.securityid"] = canonical::number(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefresh.rptseq"] = canonical::number(section.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefresh.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::last_update_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefresh.lastupdatetime"] = canonical::number(section.template get<protocol::last_update_time>().value()); }
        if constexpr (requires { section.template get<protocol::trade_date>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefresh.tradedate"] = (static_cast<std::uint16_t>(section.template get<protocol::trade_date>().value()) != 0x0FFFFU ? canonical::number(section.template get<protocol::trade_date>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::md_security_trading_status>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefresh.mdsecuritytradingstatus"] = (static_cast<std::uint8_t>(section.template get<protocol::md_security_trading_status>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::md_security_trading_status>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::high_limit_price_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefresh.highlimitpriceex"] = (static_cast<std::uint64_t>(section.template get<protocol::high_limit_price_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::high_limit_price_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::low_limit_price_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefresh.lowlimitpriceex"] = (static_cast<std::uint64_t>(section.template get<protocol::low_limit_price_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::low_limit_price_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::max_price_variation_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefresh.maxpricevariationex"] = (static_cast<std::uint64_t>(section.template get<protocol::max_price_variation_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::max_price_variation_ex>().value(), -9) : canonical::absent()); }
    }

    void operator()(const protocol::snapshot_full_refresh_group& read) {
        const std::string snapshot_full_refresh_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefresh.snapshotfullrefreshgroups.snapshotfullrefreshgroup"} + "[" + std::to_string(snapshot_full_refresh_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::md_entry_px_optional_ex>(); }) { values[snapshot_full_refresh_group_at + ".mdentrypxoptionalex"] = (static_cast<std::uint64_t>(read.template get<protocol::md_entry_px_optional_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(read.template get<protocol::md_entry_px_optional_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_entry_size_short_optional>(); }) { values[snapshot_full_refresh_group_at + ".mdentrysizeshortoptional"] = (static_cast<std::uint32_t>(read.template get<protocol::md_entry_size_short_optional>().value()) != 0x7FFFFFFFU ? canonical::number(read.template get<protocol::md_entry_size_short_optional>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::number_of_orders_optional>(); }) { values[snapshot_full_refresh_group_at + ".numberofordersoptional"] = (static_cast<std::uint32_t>(read.template get<protocol::number_of_orders_optional>().value()) != 0x7FFFFFFFU ? canonical::number(read.template get<protocol::number_of_orders_optional>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_price_level_optional>(); }) { values[snapshot_full_refresh_group_at + ".mdpriceleveloptional"] = (static_cast<std::uint8_t>(read.template get<protocol::md_price_level_optional>().value()) != 0x7FU ? canonical::number(read.template get<protocol::md_price_level_optional>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::trading_reference_date>(); }) { values[snapshot_full_refresh_group_at + ".tradingreferencedate"] = (static_cast<std::uint16_t>(read.template get<protocol::trading_reference_date>().value()) != 0x0FFFFU ? canonical::number(read.template get<protocol::trading_reference_date>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::open_close_settl_flag>(); }) { values[snapshot_full_refresh_group_at + ".openclosesettlflag"] = (static_cast<std::uint8_t>(read.template get<protocol::open_close_settl_flag>().value()) != 0x0FFU ? canonical::number(read.template get<protocol::open_close_settl_flag>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[snapshot_full_refresh_group_at + ".settlpricetype.finaldaily"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::final_daily>())); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[snapshot_full_refresh_group_at + ".settlpricetype.actual"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::actual>())); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[snapshot_full_refresh_group_at + ".settlpricetype.rounded"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::rounded>())); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[snapshot_full_refresh_group_at + ".settlpricetype.intraday"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::intraday>())); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { values[snapshot_full_refresh_group_at + ".settlpricetype.nullvalue"] = canonical::number(static_cast<std::uint64_t>(read.template get<protocol::settl_price_type>().template get<protocol::null_value>())); }
        if constexpr (requires { read.template get<protocol::md_entry_type>(); }) { values[snapshot_full_refresh_group_at + ".mdentrytype"] = canonical::text(canonical::character(read.template get<protocol::md_entry_type>().value())); }
    }

    void operator()(const protocol::snapshot_full_refresh_order_book&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.snapshotfullrefreshorderbook";
    }

    void operator()(const protocol::snapshot_full_refresh_order_book_section_1& section) {
        if constexpr (requires { section.template get<protocol::last_msg_seq_num_processed>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshorderbook.lastmsgseqnumprocessed"] = canonical::number(section.template get<protocol::last_msg_seq_num_processed>().value()); }
        if constexpr (requires { section.template get<protocol::tot_num_reports>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshorderbook.totnumreports"] = canonical::number(section.template get<protocol::tot_num_reports>().value()); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshorderbook.securityid"] = canonical::number(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::no_chunks>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshorderbook.nochunks"] = canonical::number(section.template get<protocol::no_chunks>().value()); }
        if constexpr (requires { section.template get<protocol::current_chunk>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshorderbook.currentchunk"] = canonical::number(section.template get<protocol::current_chunk>().value()); }
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshorderbook.transacttime"] = canonical::number(section.template get<protocol::transact_time>().value()); }
    }

    void operator()(const protocol::snapshot_full_refresh_order_book_group& read) {
        const std::string snapshot_full_refresh_order_book_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.snapshotfullrefreshorderbook.snapshotfullrefreshorderbookgroups.snapshotfullrefreshorderbookgroup"} + "[" + std::to_string(snapshot_full_refresh_order_book_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::order_id>(); }) { values[snapshot_full_refresh_order_book_group_at + ".orderid"] = canonical::number(read.template get<protocol::order_id>().value()); }
        if constexpr (requires { read.template get<protocol::md_order_priority>(); }) { values[snapshot_full_refresh_order_book_group_at + ".mdorderpriority"] = (static_cast<std::uint64_t>(read.template get<protocol::md_order_priority>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? canonical::number(read.template get<protocol::md_order_priority>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_entry_px_ex>(); }) { values[snapshot_full_refresh_order_book_group_at + ".mdentrypxex"] = canonical::scaled(read.template get<protocol::md_entry_px_ex>().value(), -9); }
        if constexpr (requires { read.template get<protocol::md_display_qty>(); }) { values[snapshot_full_refresh_order_book_group_at + ".mddisplayqty"] = canonical::number(read.template get<protocol::md_display_qty>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type_book>(); }) { values[snapshot_full_refresh_order_book_group_at + ".mdentrytypebook"] = canonical::text(canonical::character(read.template get<protocol::md_entry_type_book>().value())); }
    }

    void operator()(const protocol::md_instrument_definition_future&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture";
    }

    void operator()(const protocol::md_instrument_definition_future_section_1& section) {
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { section.template get<protocol::tot_num_reports_optional>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.totnumreportsoptional"] = (static_cast<std::uint32_t>(section.template get<protocol::tot_num_reports_optional>().value()) != 0x0FFFFFFFFU ? canonical::number(section.template get<protocol::tot_num_reports_optional>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::security_update_action>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.securityupdateaction"] = canonical::text(canonical::character(section.template get<protocol::security_update_action>().value())); }
        if constexpr (requires { section.template get<protocol::last_update_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.lastupdatetime"] = canonical::number(section.template get<protocol::last_update_time>().value()); }
        if constexpr (requires { section.template get<protocol::md_security_trading_status>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.mdsecuritytradingstatus"] = (static_cast<std::uint8_t>(section.template get<protocol::md_security_trading_status>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::md_security_trading_status>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::appl_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.applid"] = canonical::number(section.template get<protocol::appl_id>().value()); }
        if constexpr (requires { section.template get<protocol::market_segment_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.marketsegmentid"] = canonical::number(section.template get<protocol::market_segment_id>().value()); }
        if constexpr (requires { section.template get<protocol::underlying_product>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.underlyingproduct"] = canonical::number(section.template get<protocol::underlying_product>().value()); }
        if constexpr (requires { section.template get<protocol::security_exchange>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.securityexchange"] = canonical::text(std::string(section.template get<protocol::security_exchange>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::security_group>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.securitygroup"] = canonical::text(std::string(section.template get<protocol::security_group>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::asset>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.asset"] = canonical::text(std::string(section.template get<protocol::asset>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::symbol>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.symbol"] = canonical::text(std::string(section.template get<protocol::symbol>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.securityid"] = canonical::number(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::security_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.securitytype"] = canonical::text(std::string(section.template get<protocol::security_type>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::cfi_code>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.cficode"] = canonical::text(std::string(section.template get<protocol::cfi_code>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::year>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.maturitymonthyear.year"] = (static_cast<std::uint16_t>(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) != 0x0FFFFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::month>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.maturitymonthyear.month"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::day>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.maturitymonthyear.day"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::week>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.maturitymonthyear.week"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::currency>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.currency"] = canonical::text(std::string(section.template get<protocol::currency>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::settl_currency>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.settlcurrency"] = canonical::text(std::string(section.template get<protocol::settl_currency>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::match_algorithm>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.matchalgorithm"] = canonical::text(canonical::character(section.template get<protocol::match_algorithm>().value())); }
        if constexpr (requires { section.template get<protocol::min_trade_vol>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.mintradevol"] = canonical::number(section.template get<protocol::min_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::max_trade_vol>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.maxtradevol"] = canonical::number(section.template get<protocol::max_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::min_price_increment_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.minpriceincrementex"] = canonical::scaled(section.template get<protocol::min_price_increment_ex>().value(), -9); }
        if constexpr (requires { section.template get<protocol::display_factor_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.displayfactorex"] = canonical::scaled(section.template get<protocol::display_factor_ex>().value(), -9); }
        if constexpr (requires { section.template get<protocol::main_fraction>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.mainfraction"] = (static_cast<std::uint8_t>(section.template get<protocol::main_fraction>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::main_fraction>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::sub_fraction>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.subfraction"] = (static_cast<std::uint8_t>(section.template get<protocol::sub_fraction>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::sub_fraction>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::price_display_format>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.pricedisplayformat"] = (static_cast<std::uint8_t>(section.template get<protocol::price_display_format>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::price_display_format>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::unit_of_measure>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.unitofmeasure"] = canonical::text(std::string(section.template get<protocol::unit_of_measure>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::unit_of_measure_qty_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.unitofmeasureqtyex"] = (static_cast<std::uint64_t>(section.template get<protocol::unit_of_measure_qty_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::unit_of_measure_qty_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::trading_reference_price_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.tradingreferencepriceex"] = (static_cast<std::uint64_t>(section.template get<protocol::trading_reference_price_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::trading_reference_price_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.settlpricetype.finaldaily"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::final_daily>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.settlpricetype.actual"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::actual>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.settlpricetype.rounded"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::rounded>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.settlpricetype.intraday"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::intraday>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.settlpricetype.nullvalue"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::null_value>())); }
        if constexpr (requires { section.template get<protocol::open_interest_qty>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.openinterestqty"] = (static_cast<std::uint32_t>(section.template get<protocol::open_interest_qty>().value()) != 0x7FFFFFFFU ? canonical::number(section.template get<protocol::open_interest_qty>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::cleared_volume>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.clearedvolume"] = (static_cast<std::uint32_t>(section.template get<protocol::cleared_volume>().value()) != 0x7FFFFFFFU ? canonical::number(section.template get<protocol::cleared_volume>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::high_limit_price_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.highlimitpriceex"] = (static_cast<std::uint64_t>(section.template get<protocol::high_limit_price_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::high_limit_price_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::low_limit_price_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.lowlimitpriceex"] = (static_cast<std::uint64_t>(section.template get<protocol::low_limit_price_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::low_limit_price_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::max_price_variation_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.maxpricevariationex"] = (static_cast<std::uint64_t>(section.template get<protocol::max_price_variation_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::max_price_variation_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::decay_quantity>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.decayquantity"] = (static_cast<std::uint32_t>(section.template get<protocol::decay_quantity>().value()) != 0x7FFFFFFFU ? canonical::number(section.template get<protocol::decay_quantity>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::decay_start_date>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.decaystartdate"] = (static_cast<std::uint16_t>(section.template get<protocol::decay_start_date>().value()) != 0x0FFFFU ? canonical::number(section.template get<protocol::decay_start_date>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::original_contract_size>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.originalcontractsize"] = (static_cast<std::uint32_t>(section.template get<protocol::original_contract_size>().value()) != 0x7FFFFFFFU ? canonical::number(section.template get<protocol::original_contract_size>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::contract_multiplier>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.contractmultiplier"] = (static_cast<std::uint32_t>(section.template get<protocol::contract_multiplier>().value()) != 0x7FFFFFFFU ? canonical::number(section.template get<protocol::contract_multiplier>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::contract_multiplier_unit>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.contractmultiplierunit"] = (static_cast<std::uint8_t>(section.template get<protocol::contract_multiplier_unit>().value()) != 0x7FU ? canonical::number(section.template get<protocol::contract_multiplier_unit>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::flow_schedule_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.flowscheduletype"] = (static_cast<std::uint8_t>(section.template get<protocol::flow_schedule_type>().value()) != 0x7FU ? canonical::number(section.template get<protocol::flow_schedule_type>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::min_price_increment_amount_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.minpriceincrementamountex"] = (static_cast<std::uint64_t>(section.template get<protocol::min_price_increment_amount_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::min_price_increment_amount_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::user_defined_instrument>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.userdefinedinstrument"] = canonical::text(canonical::character(section.template get<protocol::user_defined_instrument>().value())); }
        if constexpr (requires { section.template get<protocol::trading_reference_date>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionfuture.tradingreferencedate"] = (static_cast<std::uint16_t>(section.template get<protocol::trading_reference_date>().value()) != 0x0FFFFU ? canonical::number(section.template get<protocol::trading_reference_date>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::md_instrument_definition_option&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption";
    }

    void operator()(const protocol::md_instrument_definition_option_section_1& section) {
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { section.template get<protocol::tot_num_reports_optional>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.totnumreportsoptional"] = (static_cast<std::uint32_t>(section.template get<protocol::tot_num_reports_optional>().value()) != 0x0FFFFFFFFU ? canonical::number(section.template get<protocol::tot_num_reports_optional>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::security_update_action>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.securityupdateaction"] = canonical::text(canonical::character(section.template get<protocol::security_update_action>().value())); }
        if constexpr (requires { section.template get<protocol::last_update_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.lastupdatetime"] = canonical::number(section.template get<protocol::last_update_time>().value()); }
        if constexpr (requires { section.template get<protocol::md_security_trading_status>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.mdsecuritytradingstatus"] = (static_cast<std::uint8_t>(section.template get<protocol::md_security_trading_status>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::md_security_trading_status>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::appl_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.applid"] = canonical::number(section.template get<protocol::appl_id>().value()); }
        if constexpr (requires { section.template get<protocol::market_segment_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.marketsegmentid"] = canonical::number(section.template get<protocol::market_segment_id>().value()); }
        if constexpr (requires { section.template get<protocol::underlying_product>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.underlyingproduct"] = canonical::number(section.template get<protocol::underlying_product>().value()); }
        if constexpr (requires { section.template get<protocol::security_exchange>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.securityexchange"] = canonical::text(std::string(section.template get<protocol::security_exchange>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::security_group>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.securitygroup"] = canonical::text(std::string(section.template get<protocol::security_group>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::asset>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.asset"] = canonical::text(std::string(section.template get<protocol::asset>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::symbol>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.symbol"] = canonical::text(std::string(section.template get<protocol::symbol>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.securityid"] = canonical::number(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::security_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.securitytype"] = canonical::text(std::string(section.template get<protocol::security_type>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::cfi_code>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.cficode"] = canonical::text(std::string(section.template get<protocol::cfi_code>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::put_or_call>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.putorcall"] = canonical::number(section.template get<protocol::put_or_call>().value()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::year>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.maturitymonthyear.year"] = (static_cast<std::uint16_t>(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) != 0x0FFFFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::month>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.maturitymonthyear.month"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::day>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.maturitymonthyear.day"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::week>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.maturitymonthyear.week"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::currency>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.currency"] = canonical::text(std::string(section.template get<protocol::currency>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::strike_price_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.strikepriceex"] = (static_cast<std::uint64_t>(section.template get<protocol::strike_price_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::strike_price_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::strike_currency>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.strikecurrency"] = canonical::text(std::string(section.template get<protocol::strike_currency>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::settl_currency>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.settlcurrency"] = canonical::text(std::string(section.template get<protocol::settl_currency>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::min_cab_price_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.mincabpriceex"] = (static_cast<std::uint64_t>(section.template get<protocol::min_cab_price_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::min_cab_price_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::match_algorithm>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.matchalgorithm"] = canonical::text(canonical::character(section.template get<protocol::match_algorithm>().value())); }
        if constexpr (requires { section.template get<protocol::min_trade_vol>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.mintradevol"] = canonical::number(section.template get<protocol::min_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::max_trade_vol>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.maxtradevol"] = canonical::number(section.template get<protocol::max_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::min_price_increment_optional_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.minpriceincrementoptionalex"] = (static_cast<std::uint64_t>(section.template get<protocol::min_price_increment_optional_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::min_price_increment_optional_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::min_price_increment_amount_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.minpriceincrementamountex"] = (static_cast<std::uint64_t>(section.template get<protocol::min_price_increment_amount_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::min_price_increment_amount_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::display_factor_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.displayfactorex"] = canonical::scaled(section.template get<protocol::display_factor_ex>().value(), -9); }
        if constexpr (requires { section.template get<protocol::tick_rule>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.tickrule"] = (static_cast<std::uint8_t>(section.template get<protocol::tick_rule>().value()) != 0x7FU ? canonical::number(section.template get<protocol::tick_rule>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::main_fraction>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.mainfraction"] = (static_cast<std::uint8_t>(section.template get<protocol::main_fraction>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::main_fraction>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::sub_fraction>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.subfraction"] = (static_cast<std::uint8_t>(section.template get<protocol::sub_fraction>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::sub_fraction>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::price_display_format>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.pricedisplayformat"] = (static_cast<std::uint8_t>(section.template get<protocol::price_display_format>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::price_display_format>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::unit_of_measure>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.unitofmeasure"] = canonical::text(std::string(section.template get<protocol::unit_of_measure>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::unit_of_measure_qty_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.unitofmeasureqtyex"] = (static_cast<std::uint64_t>(section.template get<protocol::unit_of_measure_qty_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::unit_of_measure_qty_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::trading_reference_price_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.tradingreferencepriceex"] = (static_cast<std::uint64_t>(section.template get<protocol::trading_reference_price_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::trading_reference_price_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.settlpricetype.finaldaily"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::final_daily>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.settlpricetype.actual"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::actual>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.settlpricetype.rounded"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::rounded>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.settlpricetype.intraday"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::intraday>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.settlpricetype.nullvalue"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::null_value>())); }
        if constexpr (requires { section.template get<protocol::cleared_volume>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.clearedvolume"] = (static_cast<std::uint32_t>(section.template get<protocol::cleared_volume>().value()) != 0x7FFFFFFFU ? canonical::number(section.template get<protocol::cleared_volume>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::open_interest_qty>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.openinterestqty"] = (static_cast<std::uint32_t>(section.template get<protocol::open_interest_qty>().value()) != 0x7FFFFFFFU ? canonical::number(section.template get<protocol::open_interest_qty>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::low_limit_price_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.lowlimitpriceex"] = (static_cast<std::uint64_t>(section.template get<protocol::low_limit_price_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::low_limit_price_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::high_limit_price_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.highlimitpriceex"] = (static_cast<std::uint64_t>(section.template get<protocol::high_limit_price_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::high_limit_price_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::user_defined_instrument>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.userdefinedinstrument"] = canonical::text(canonical::character(section.template get<protocol::user_defined_instrument>().value())); }
        if constexpr (requires { section.template get<protocol::trading_reference_date>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionoption.tradingreferencedate"] = (static_cast<std::uint16_t>(section.template get<protocol::trading_reference_date>().value()) != 0x0FFFFU ? canonical::number(section.template get<protocol::trading_reference_date>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::md_instrument_definition_spread&) {
        values[entry + ".payload.mktdatamessage.mktdatapayload"] = "udppacket.mdp3message.payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread";
    }

    void operator()(const protocol::md_instrument_definition_spread_section_1& section) {
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { section.template get<protocol::tot_num_reports_optional>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.totnumreportsoptional"] = (static_cast<std::uint32_t>(section.template get<protocol::tot_num_reports_optional>().value()) != 0x0FFFFFFFFU ? canonical::number(section.template get<protocol::tot_num_reports_optional>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::security_update_action>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.securityupdateaction"] = canonical::text(canonical::character(section.template get<protocol::security_update_action>().value())); }
        if constexpr (requires { section.template get<protocol::last_update_time>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.lastupdatetime"] = canonical::number(section.template get<protocol::last_update_time>().value()); }
        if constexpr (requires { section.template get<protocol::md_security_trading_status>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.mdsecuritytradingstatus"] = (static_cast<std::uint8_t>(section.template get<protocol::md_security_trading_status>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::md_security_trading_status>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::appl_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.applid"] = canonical::number(section.template get<protocol::appl_id>().value()); }
        if constexpr (requires { section.template get<protocol::market_segment_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.marketsegmentid"] = canonical::number(section.template get<protocol::market_segment_id>().value()); }
        if constexpr (requires { section.template get<protocol::underlying_product_optional>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.underlyingproductoptional"] = (static_cast<std::uint8_t>(section.template get<protocol::underlying_product_optional>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::underlying_product_optional>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::security_exchange>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.securityexchange"] = canonical::text(std::string(section.template get<protocol::security_exchange>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::security_group>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.securitygroup"] = canonical::text(std::string(section.template get<protocol::security_group>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::asset>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.asset"] = canonical::text(std::string(section.template get<protocol::asset>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::symbol>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.symbol"] = canonical::text(std::string(section.template get<protocol::symbol>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.securityid"] = canonical::number(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::security_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.securitytype"] = canonical::text(std::string(section.template get<protocol::security_type>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::cfi_code>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.cficode"] = canonical::text(std::string(section.template get<protocol::cfi_code>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::year>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.maturitymonthyear.year"] = (static_cast<std::uint16_t>(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) != 0x0FFFFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::month>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.maturitymonthyear.month"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::day>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.maturitymonthyear.day"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::week>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.maturitymonthyear.week"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::currency>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.currency"] = canonical::text(std::string(section.template get<protocol::currency>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::security_sub_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.securitysubtype"] = canonical::text(std::string(section.template get<protocol::security_sub_type>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::user_defined_instrument>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.userdefinedinstrument"] = canonical::text(canonical::character(section.template get<protocol::user_defined_instrument>().value())); }
        if constexpr (requires { section.template get<protocol::match_algorithm>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.matchalgorithm"] = canonical::text(canonical::character(section.template get<protocol::match_algorithm>().value())); }
        if constexpr (requires { section.template get<protocol::min_trade_vol>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.mintradevol"] = canonical::number(section.template get<protocol::min_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::max_trade_vol>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.maxtradevol"] = canonical::number(section.template get<protocol::max_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::min_price_increment_optional_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.minpriceincrementoptionalex"] = (static_cast<std::uint64_t>(section.template get<protocol::min_price_increment_optional_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::min_price_increment_optional_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::display_factor_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.displayfactorex"] = canonical::scaled(section.template get<protocol::display_factor_ex>().value(), -9); }
        if constexpr (requires { section.template get<protocol::price_display_format>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.pricedisplayformat"] = (static_cast<std::uint8_t>(section.template get<protocol::price_display_format>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::price_display_format>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::price_ratio_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.priceratioex"] = (static_cast<std::uint64_t>(section.template get<protocol::price_ratio_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::price_ratio_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::tick_rule>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.tickrule"] = (static_cast<std::uint8_t>(section.template get<protocol::tick_rule>().value()) != 0x7FU ? canonical::number(section.template get<protocol::tick_rule>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::unit_of_measure>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.unitofmeasure"] = canonical::text(std::string(section.template get<protocol::unit_of_measure>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::trading_reference_price_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.tradingreferencepriceex"] = (static_cast<std::uint64_t>(section.template get<protocol::trading_reference_price_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::trading_reference_price_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.settlpricetype.finaldaily"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::final_daily>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.settlpricetype.actual"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::actual>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.settlpricetype.rounded"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::rounded>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.settlpricetype.intraday"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::intraday>())); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.settlpricetype.nullvalue"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::settl_price_type>().template get<protocol::null_value>())); }
        if constexpr (requires { section.template get<protocol::open_interest_qty>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.openinterestqty"] = (static_cast<std::uint32_t>(section.template get<protocol::open_interest_qty>().value()) != 0x7FFFFFFFU ? canonical::number(section.template get<protocol::open_interest_qty>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::cleared_volume>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.clearedvolume"] = (static_cast<std::uint32_t>(section.template get<protocol::cleared_volume>().value()) != 0x7FFFFFFFU ? canonical::number(section.template get<protocol::cleared_volume>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::high_limit_price_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.highlimitpriceex"] = (static_cast<std::uint64_t>(section.template get<protocol::high_limit_price_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::high_limit_price_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::low_limit_price_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.lowlimitpriceex"] = (static_cast<std::uint64_t>(section.template get<protocol::low_limit_price_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::low_limit_price_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::max_price_variation_ex>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.maxpricevariationex"] = (static_cast<std::uint64_t>(section.template get<protocol::max_price_variation_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(section.template get<protocol::max_price_variation_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::main_fraction>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.mainfraction"] = (static_cast<std::uint8_t>(section.template get<protocol::main_fraction>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::main_fraction>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::sub_fraction>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.subfraction"] = (static_cast<std::uint8_t>(section.template get<protocol::sub_fraction>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::sub_fraction>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::trading_reference_date>(); }) { values[entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.tradingreferencedate"] = (static_cast<std::uint16_t>(section.template get<protocol::trading_reference_date>().value()) != 0x0FFFFU ? canonical::number(section.template get<protocol::trading_reference_date>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::legs_group& read) {
        const std::string legs_group_at = std::string{entry + ".payload.mktdatamessage.mktdatapayload.mdinstrumentdefinitionspread.legsgroups.legsgroup"} + "[" + std::to_string(legs_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::leg_security_id>(); }) { values[legs_group_at + ".legsecurityid"] = canonical::number(read.template get<protocol::leg_security_id>().value()); }
        if constexpr (requires { read.template get<protocol::leg_side>(); }) { values[legs_group_at + ".legside"] = canonical::number(read.template get<protocol::leg_side>().value()); }
        if constexpr (requires { read.template get<protocol::leg_ratio_qty>(); }) { values[legs_group_at + ".legratioqty"] = canonical::number(read.template get<protocol::leg_ratio_qty>().value()); }
        if constexpr (requires { read.template get<protocol::leg_price_ex>(); }) { values[legs_group_at + ".legpriceex"] = (static_cast<std::uint64_t>(read.template get<protocol::leg_price_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? canonical::scaled(read.template get<protocol::leg_price_ex>().value(), -9) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::leg_option_delta>(); }) { values[legs_group_at + ".legoptiondelta"] = (static_cast<std::uint32_t>(read.template get<protocol::leg_option_delta>().value()) != 0x7FFFFFFFU ? canonical::scaled(read.template get<protocol::leg_option_delta>().value(), -4) : canonical::absent()); }
    }

    void operator()(const protocol::negotiate& message) {
        values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload"] = "udppacket.mdp3message.payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.negotiate";
        if constexpr (requires { message.template get<protocol::hmac_signature>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.negotiate.hmacsignature"] = canonical::text(std::string(message.template get<protocol::hmac_signature>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::access_key_id>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.negotiate.accesskeyid"] = canonical::text(std::string(message.template get<protocol::access_key_id>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::uuid>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.negotiate.uuid"] = canonical::number(message.template get<protocol::uuid>().value()); }
        if constexpr (requires { message.template get<protocol::request_timestamp>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.negotiate.requesttimestamp"] = canonical::number(message.template get<protocol::request_timestamp>().value()); }
        if constexpr (requires { message.template get<protocol::session>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.negotiate.session"] = canonical::text(std::string(message.template get<protocol::session>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::firm>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.negotiate.firm"] = canonical::text(std::string(message.template get<protocol::firm>().value()), '\0', false); }
    }

    void operator()(const protocol::negotiation_reject& message) {
        values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload"] = "udppacket.mdp3message.payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.negotiationreject";
        if constexpr (requires { message.template get<protocol::reason>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.negotiationreject.reason"] = canonical::text(std::string(message.template get<protocol::reason>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::uuid>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.negotiationreject.uuid"] = canonical::number(message.template get<protocol::uuid>().value()); }
        if constexpr (requires { message.template get<protocol::request_timestamp>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.negotiationreject.requesttimestamp"] = canonical::number(message.template get<protocol::request_timestamp>().value()); }
        if constexpr (requires { message.template get<protocol::error_codes>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.negotiationreject.errorcodes"] = canonical::number(message.template get<protocol::error_codes>().value()); }
    }

    void operator()(const protocol::negotiation_response& message) {
        values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload"] = "udppacket.mdp3message.payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.negotiationresponse";
        if constexpr (requires { message.template get<protocol::uuid>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.negotiationresponse.uuid"] = canonical::number(message.template get<protocol::uuid>().value()); }
        if constexpr (requires { message.template get<protocol::request_timestamp>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.negotiationresponse.requesttimestamp"] = canonical::number(message.template get<protocol::request_timestamp>().value()); }
        if constexpr (requires { message.template get<protocol::secret_key_secure_id_expiration>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.negotiationresponse.secretkeysecureidexpiration"] = (static_cast<std::uint16_t>(message.template get<protocol::secret_key_secure_id_expiration>().value()) != 0x0FFFFU ? canonical::number(message.template get<protocol::secret_key_secure_id_expiration>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::terminate& message) {
        values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload"] = "udppacket.mdp3message.payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.terminate";
        if constexpr (requires { message.template get<protocol::reason>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.terminate.reason"] = canonical::text(std::string(message.template get<protocol::reason>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::uuid>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.terminate.uuid"] = canonical::number(message.template get<protocol::uuid>().value()); }
        if constexpr (requires { message.template get<protocol::request_timestamp>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.terminate.requesttimestamp"] = canonical::number(message.template get<protocol::request_timestamp>().value()); }
        if constexpr (requires { message.template get<protocol::error_codes>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.terminate.errorcodes"] = canonical::number(message.template get<protocol::error_codes>().value()); }
    }

    void operator()(const protocol::market_data_request&) {
        values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload"] = "udppacket.mdp3message.payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.marketdatarequest";
    }

    void operator()(const protocol::market_data_request_section_1& section) {
        if constexpr (requires { section.template get<protocol::md_req_id>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.marketdatarequest.mdreqid"] = canonical::number(section.template get<protocol::md_req_id>().value()); }
        if constexpr (requires { section.template get<protocol::subscription_req_type>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.marketdatarequest.subscriptionreqtype"] = canonical::number(section.template get<protocol::subscription_req_type>().value()); }
    }

    void operator()(const protocol::market_data_request_security_group& read) {
        const std::string market_data_request_security_group_at = std::string{entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.marketdatarequest.marketdatarequestsecuritygroups.marketdatarequestsecuritygroup"} + "[" + std::to_string(market_data_request_security_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::security_group>(); }) { values[market_data_request_security_group_at + ".securitygroup"] = canonical::text(std::string(read.template get<protocol::security_group>().value()), '\0', false); }
    }

    void operator()(const protocol::market_data_request_related_symbol_group& read) {
        const std::string market_data_request_related_symbol_group_at = std::string{entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.marketdatarequest.marketdatarequestrelatedsymbolgroups.marketdatarequestrelatedsymbolgroup"} + "[" + std::to_string(market_data_request_related_symbol_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::security_id>(); }) { values[market_data_request_related_symbol_group_at + ".securityid"] = canonical::number(read.template get<protocol::security_id>().value()); }
    }

    void operator()(const protocol::request_ack&) {
        values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload"] = "udppacket.mdp3message.payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.requestack";
    }

    void operator()(const protocol::request_ack_section_1& section) {
        if constexpr (requires { section.template get<protocol::md_req_id>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.requestack.mdreqid"] = canonical::number(section.template get<protocol::md_req_id>().value()); }
        if constexpr (requires { section.template get<protocol::subscription_req_type>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.requestack.subscriptionreqtype"] = canonical::number(section.template get<protocol::subscription_req_type>().value()); }
        if constexpr (requires { section.template get<protocol::md_req_id_status>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.requestack.mdreqidstatus"] = canonical::number(section.template get<protocol::md_req_id_status>().value()); }
    }

    void operator()(const protocol::request_ack_security_group& read) {
        const std::string request_ack_security_group_at = std::string{entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.requestack.requestacksecuritygroups.requestacksecuritygroup"} + "[" + std::to_string(request_ack_security_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::security_group>(); }) { values[request_ack_security_group_at + ".securitygroup"] = canonical::text(std::string(read.template get<protocol::security_group>().value()), '\0', false); }
    }

    void operator()(const protocol::request_ack_related_symbol_group& read) {
        const std::string request_ack_related_symbol_group_at = std::string{entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.requestack.requestackrelatedsymbolgroups.requestackrelatedsymbolgroup"} + "[" + std::to_string(request_ack_related_symbol_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::security_id>(); }) { values[request_ack_related_symbol_group_at + ".securityid"] = canonical::number(read.template get<protocol::security_id>().value()); }
    }

    void operator()(const protocol::request_reject& message) {
        values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload"] = "udppacket.mdp3message.payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.requestreject";
        if constexpr (requires { message.template get<protocol::md_req_id_optional>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.requestreject.mdreqidoptional"] = (static_cast<std::uint32_t>(message.template get<protocol::md_req_id_optional>().value()) != 0x0FFFFFFFFU ? canonical::number(message.template get<protocol::md_req_id_optional>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::md_req_rej_reason>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.requestreject.mdreqrejreason"] = canonical::number(message.template get<protocol::md_req_rej_reason>().value()); }
        if constexpr (requires { message.template get<protocol::session_text>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.requestreject.sessiontext"] = canonical::text(std::string(message.template get<protocol::session_text>().value()), '\0', false); }
    }

    void operator()(const protocol::security_list_request&) {
        values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload"] = "udppacket.mdp3message.payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.securitylistrequest";
    }

    void operator()(const protocol::security_list_request_section_1& section) {
        if constexpr (requires { section.template get<protocol::md_req_id>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.securitylistrequest.mdreqid"] = canonical::number(section.template get<protocol::md_req_id>().value()); }
        if constexpr (requires { section.template get<protocol::subscription_req_type>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.securitylistrequest.subscriptionreqtype"] = canonical::number(section.template get<protocol::subscription_req_type>().value()); }
    }

    void operator()(const protocol::security_list_request_security_group& read) {
        const std::string security_list_request_security_group_at = std::string{entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.securitylistrequest.securitylistrequestsecuritygroups.securitylistrequestsecuritygroup"} + "[" + std::to_string(security_list_request_security_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::security_group>(); }) { values[security_list_request_security_group_at + ".securitygroup"] = canonical::text(std::string(read.template get<protocol::security_group>().value()), '\0', false); }
    }

    void operator()(const protocol::security_list_request_related_symbol_group& read) {
        const std::string security_list_request_related_symbol_group_at = std::string{entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.securitylistrequest.securitylistrequestrelatedsymbolgroups.securitylistrequestrelatedsymbolgroup"} + "[" + std::to_string(security_list_request_related_symbol_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::security_id>(); }) { values[security_list_request_related_symbol_group_at + ".securityid"] = canonical::number(read.template get<protocol::security_id>().value()); }
    }

    void operator()(const protocol::security_status_request&) {
        values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload"] = "udppacket.mdp3message.payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.securitystatusrequest";
    }

    void operator()(const protocol::security_status_request_section_1& section) {
        if constexpr (requires { section.template get<protocol::md_req_id>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.securitystatusrequest.mdreqid"] = canonical::number(section.template get<protocol::md_req_id>().value()); }
        if constexpr (requires { section.template get<protocol::subscription_req_type>(); }) { values[entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.securitystatusrequest.subscriptionreqtype"] = canonical::number(section.template get<protocol::subscription_req_type>().value()); }
    }

    void operator()(const protocol::security_status_request_security_group& read) {
        const std::string security_status_request_security_group_at = std::string{entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.securitystatusrequest.securitystatusrequestsecuritygroups.securitystatusrequestsecuritygroup"} + "[" + std::to_string(security_status_request_security_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::security_group>(); }) { values[security_status_request_security_group_at + ".securitygroup"] = canonical::text(std::string(read.template get<protocol::security_group>().value()), '\0', false); }
    }

    void operator()(const protocol::security_status_request_related_symbol_group& read) {
        const std::string security_status_request_related_symbol_group_at = std::string{entry + ".payload.mdpsessionmgmtmessage.mdpsessionmgmtpayload.securitystatusrequest.securitystatusrequestrelatedsymbolgroups.securitystatusrequestrelatedsymbolgroup"} + "[" + std::to_string(security_status_request_related_symbol_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::security_id>(); }) { values[security_status_request_related_symbol_group_at + ".securityid"] = canonical::number(read.template get<protocol::security_id>().value()); }
    }
};

// The values the Tmp reading reads from one datagram, by indexed address. A datagram it cannot read
// is a value the model never reads, so it fails rather than passing with nothing compared.
canonical::Listing read(const packet::Frame& frame) {
    Reader reader;

    try {
        protocol::parse_udp_packet(frame.payload, frame.payload_len, reader);
    } catch (const std::exception& error) {
        reader.values["(does not decode)"] = error.what();
    }

    return reader.values;
}

// Read each datagram of a sample with Tmp and hold it to the model's values
int check(const char* name, const char* capture, const char* expected) {
    const char* packets = std::getenv("OMI_PACKETS_DIR");

    if (packets == nullptr) {
        std::printf("FAIL: OMI_PACKETS_DIR is not set\n");
        return 1;
    }

    const auto model = canonical::load(canonical::root() + "/" + expected);
    std::vector<std::pair<std::string, std::int64_t>> sources;
    sources.emplace_back(std::string{packets} + "/" + capture, 0);

    packet::PcapIterator captures(sources);
    std::size_t datagram = 0;
    int differences = 0;

    while (captures.advance()) {
        const packet::Frame frame(captures.data(), captures.length());

        if (!frame.valid() || !frame.is_udp()) { continue; }

        if (datagram >= model.size()) {
            std::printf("FAIL %s: more datagrams than the model read\n", name);
            return 1;
        }

        differences += canonical::compare(name, datagram, model[datagram], read(frame));
        ++datagram;
    }

    if (datagram != model.size()) {
        std::printf("FAIL %s: %zu datagrams, the model read %zu\n", name, datagram, model.size());
        return 1;
    }

    if (differences == 0) {
        std::printf("ok   %s: %zu datagrams\n", name, datagram);
    }

    return differences == 0 ? 0 : 1;
}

}

int main() {
    std::printf("== Cme.Globex.Mdp3.Sbe.v1.9 (tmp values)\n");
    int failures = 0;
    failures += check("AdminHeartbeat", "Cme/Globex.Mdp3.Sbe.v1.9/AdminHeartbeat.pcap", "cme/globex/mdp3/sbe/v1.9/AdminHeartbeat.values");
    failures += check("MdIncrementalRefreshBook", "Cme/Globex.Mdp3.Sbe.v1.9/MdIncrementalRefreshBook.pcap", "cme/globex/mdp3/sbe/v1.9/MdIncrementalRefreshBook.values");
    failures += check("MdIncrementalRefreshLimitsBanding", "Cme/Globex.Mdp3.Sbe.v1.9/MdIncrementalRefreshLimitsBanding.pcap", "cme/globex/mdp3/sbe/v1.9/MdIncrementalRefreshLimitsBanding.values");
    failures += check("MdIncrementalRefreshOrderBook", "Cme/Globex.Mdp3.Sbe.v1.9/MdIncrementalRefreshOrderBook.pcap", "cme/globex/mdp3/sbe/v1.9/MdIncrementalRefreshOrderBook.values");
    failures += check("MdIncrementalRefreshSessionStatistics", "Cme/Globex.Mdp3.Sbe.v1.9/MdIncrementalRefreshSessionStatistics.pcap", "cme/globex/mdp3/sbe/v1.9/MdIncrementalRefreshSessionStatistics.values");
    failures += check("MdIncrementalRefreshTradeSummary", "Cme/Globex.Mdp3.Sbe.v1.9/MdIncrementalRefreshTradeSummary.pcap", "cme/globex/mdp3/sbe/v1.9/MdIncrementalRefreshTradeSummary.values");
    failures += check("MdIncrementalRefreshVolume", "Cme/Globex.Mdp3.Sbe.v1.9/MdIncrementalRefreshVolume.pcap", "cme/globex/mdp3/sbe/v1.9/MdIncrementalRefreshVolume.values");
    failures += check("MdInstrumentDefinitionSpread", "Cme/Globex.Mdp3.Sbe.v1.9/MdInstrumentDefinitionSpread.pcap", "cme/globex/mdp3/sbe/v1.9/MdInstrumentDefinitionSpread.values");
    failures += check("QuoteRequest", "Cme/Globex.Mdp3.Sbe.v1.9/QuoteRequest.pcap", "cme/globex/mdp3/sbe/v1.9/QuoteRequest.values");
    failures += check("SecurityStatus", "Cme/Globex.Mdp3.Sbe.v1.9/SecurityStatus.pcap", "cme/globex/mdp3/sbe/v1.9/SecurityStatus.values");
    return failures == 0 ? 0 : 1;
}
