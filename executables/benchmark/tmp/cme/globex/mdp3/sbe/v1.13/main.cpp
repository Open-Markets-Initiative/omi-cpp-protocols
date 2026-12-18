// Cme.Globex.Mdp3.Sbe.v1.13: main.cpp
// Cme.Globex.Mdp3.Sbe.v1.13 benchmark, through the Tmp header: every value it reads from every message of the simulated
// sequence (tests/simulated/cme/globex/mdp3/sbe/v1.13.pcap), folded into a checksum and timed by executables/benchmark/Benchmark.hpp.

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
#include "executables/benchmark/Benchmark.hpp"
#include "cpp/binary/tmp/cme/globex/mdp3/sbe/v1.13/cme_globex_mdp3_sbe_v1_13.hpp"

// Cme Globex Mdp3 Sbe 1.13: the reading of its packets, through its Template Meta Programming header
namespace cme::globex::mdp3::sbe::v1_13 {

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

// Snapshot Full Refresh Long Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_snapshot_full_refresh_long_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<snapshot_full_refresh_long_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Snapshot Full Refresh Long Qty: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_snapshot_full_refresh_long_qty([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& snapshot_full_refresh_long_qty_section_1_ = tmp::read<snapshot_full_refresh_long_qty_section_1>(data + offset, bound - offset, handler); offset += snapshot_full_refresh_long_qty_section_1::size;
    offset += parse_snapshot_full_refresh_long_groups(data + offset, bound - offset, handler);
    return offset;
}

// Snapshotfull Refresh Tcp Long Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_snapshotfull_refresh_tcp_long_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<snapshotfull_refresh_tcp_long_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Snapshot Full Refresh Tcp Long Qty: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_snapshot_full_refresh_tcp_long_qty([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& snapshot_full_refresh_tcp_long_qty_section_1_ = tmp::read<snapshot_full_refresh_tcp_long_qty_section_1>(data + offset, bound - offset, handler); offset += snapshot_full_refresh_tcp_long_qty_section_1::size;
    tmp::call(handler, snapshot_full_refresh_tcp_long_qty_section_1_.template get<match_event_indicator>());
    offset += parse_snapshotfull_refresh_tcp_long_groups(data + offset, bound - offset, handler);
    return offset;
}

// Incremental Refresh Session Statistics Long Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_session_statistics_long_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_session_statistics_long_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Incremental Refresh Session Statistics Long Qty: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_incremental_refresh_session_statistics_long_qty([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_incremental_refresh_session_statistics_long_qty_section_1_ = tmp::read<md_incremental_refresh_session_statistics_long_qty_section_1>(data + offset, bound - offset, handler); offset += md_incremental_refresh_session_statistics_long_qty_section_1::size;
    tmp::call(handler, md_incremental_refresh_session_statistics_long_qty_section_1_.template get<match_event_indicator>());
    offset += parse_incremental_refresh_session_statistics_long_groups(data + offset, bound - offset, handler);
    return offset;
}

// Incremental Refresh Volume Long Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_volume_long_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_volume_long_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Incremental Refresh Volume Long Qty: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_incremental_refresh_volume_long_qty([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_incremental_refresh_volume_long_qty_section_1_ = tmp::read<md_incremental_refresh_volume_long_qty_section_1>(data + offset, bound - offset, handler); offset += md_incremental_refresh_volume_long_qty_section_1::size;
    tmp::call(handler, md_incremental_refresh_volume_long_qty_section_1_.template get<match_event_indicator>());
    offset += parse_incremental_refresh_volume_long_groups(data + offset, bound - offset, handler);
    return offset;
}

// Incremental Refresh Trade Summary Long Order Id Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_trade_summary_long_order_id_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_8_byte_ = tmp::read<group_size_8_byte>(data + offset, bound - offset, handler); offset += group_size_8_byte::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_8_byte_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_8_byte_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_trade_summary_long_order_id_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Incremental Refresh Trade Summary Long Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_trade_summary_long_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_trade_summary_long_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Incremental Refresh Trade Summary Long Qty: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_incremental_refresh_trade_summary_long_qty([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_incremental_refresh_trade_summary_long_qty_section_1_ = tmp::read<md_incremental_refresh_trade_summary_long_qty_section_1>(data + offset, bound - offset, handler); offset += md_incremental_refresh_trade_summary_long_qty_section_1::size;
    tmp::call(handler, md_incremental_refresh_trade_summary_long_qty_section_1_.template get<match_event_indicator>());
    offset += parse_incremental_refresh_trade_summary_long_groups(data + offset, bound - offset, handler);
    offset += parse_incremental_refresh_trade_summary_long_order_id_groups(data + offset, bound - offset, handler);
    return offset;
}

// Incremental Refresh Book Long Order Id Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_book_long_order_id_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_8_byte_ = tmp::read<group_size_8_byte>(data + offset, bound - offset, handler); offset += group_size_8_byte::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_8_byte_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_8_byte_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_book_long_order_id_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Incremental Refresh Book Long Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_incremental_refresh_book_long_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<incremental_refresh_book_long_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Md Incremental Refresh Book Long Qty: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_incremental_refresh_book_long_qty([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_incremental_refresh_book_long_qty_section_1_ = tmp::read<md_incremental_refresh_book_long_qty_section_1>(data + offset, bound - offset, handler); offset += md_incremental_refresh_book_long_qty_section_1::size;
    tmp::call(handler, md_incremental_refresh_book_long_qty_section_1_.template get<match_event_indicator>());
    offset += parse_incremental_refresh_book_long_groups(data + offset, bound - offset, handler);
    offset += parse_incremental_refresh_book_long_order_id_groups(data + offset, bound - offset, handler);
    return offset;
}

// Trading Sessions Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_trading_sessions_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<trading_sessions_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Fx Lot Type Rules Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_fx_lot_type_rules_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<fx_lot_type_rules_group>(data + offset, bound - offset, handler);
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

// Md Instrument Definition Fx: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_instrument_definition_fx([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_instrument_definition_fx_section_1_ = tmp::read<md_instrument_definition_fx_section_1>(data + offset, bound - offset, handler); offset += md_instrument_definition_fx_section_1::size;
    tmp::call(handler, md_instrument_definition_fx_section_1_.template get<match_event_indicator>());
    tmp::call(handler, md_instrument_definition_fx_section_1_.template get<maturity_month_year>());
    offset += parse_events_groups(data + offset, bound - offset, handler);
    offset += parse_feed_types_groups(data + offset, bound - offset, handler);
    offset += parse_inst_attrib_groups(data + offset, bound - offset, handler);
    offset += parse_fx_lot_type_rules_groups(data + offset, bound - offset, handler);
    offset += parse_trading_sessions_groups(data + offset, bound - offset, handler);
    return offset;
}

// Collateral Market Value Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_collateral_market_value_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<collateral_market_value_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Collateral Market Value: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_collateral_market_value([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& collateral_market_value_section_1_ = tmp::read<collateral_market_value_section_1>(data + offset, bound - offset, handler); offset += collateral_market_value_section_1::size;
    tmp::call(handler, collateral_market_value_section_1_.template get<match_event_indicator>());
    offset += parse_collateral_market_value_groups(data + offset, bound - offset, handler);
    return offset;
}

// Snapshot Full Refresh Tcp Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_snapshot_full_refresh_tcp_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<snapshot_full_refresh_tcp_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Snapshot Full Refresh Tcp: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_snapshot_full_refresh_tcp([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& snapshot_full_refresh_tcp_section_1_ = tmp::read<snapshot_full_refresh_tcp_section_1>(data + offset, bound - offset, handler); offset += snapshot_full_refresh_tcp_section_1::size;
    tmp::call(handler, snapshot_full_refresh_tcp_section_1_.template get<match_event_indicator>());
    offset += parse_snapshot_full_refresh_tcp_groups(data + offset, bound - offset, handler);
    return offset;
}

// Security Status Workup Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_security_status_workup_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<security_status_workup_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Security Status Workup: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_security_status_workup([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& security_status_workup_section_1_ = tmp::read<security_status_workup_section_1>(data + offset, bound - offset, handler); offset += security_status_workup_section_1::size;
    tmp::call(handler, security_status_workup_section_1_.template get<match_event_indicator>());
    offset += parse_security_status_workup_groups(data + offset, bound - offset, handler);
    return offset;
}

// Snapshot Refresh Top Orders Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_snapshot_refresh_top_orders_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<snapshot_refresh_top_orders_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Snapshot Refresh Top Orders: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_snapshot_refresh_top_orders([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& snapshot_refresh_top_orders_section_1_ = tmp::read<snapshot_refresh_top_orders_section_1>(data + offset, bound - offset, handler); offset += snapshot_refresh_top_orders_section_1::size;
    tmp::call(handler, snapshot_refresh_top_orders_section_1_.template get<match_event_indicator>());
    offset += parse_snapshot_refresh_top_orders_groups(data + offset, bound - offset, handler);
    return offset;
}

// Broken Dates Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_broken_dates_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<broken_dates_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Repo Related Instruments Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_repo_related_instruments_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<repo_related_instruments_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Repo Underlyings Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_repo_underlyings_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_ = tmp::read<group_size>(data + offset, bound - offset, handler); offset += group_size::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<repo_underlyings_group>(data + offset, bound - offset, handler);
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

// Md Instrument Definition Repo: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_instrument_definition_repo([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_instrument_definition_repo_section_1_ = tmp::read<md_instrument_definition_repo_section_1>(data + offset, bound - offset, handler); offset += md_instrument_definition_repo_section_1::size;
    tmp::call(handler, md_instrument_definition_repo_section_1_.template get<match_event_indicator>());
    offset += parse_events_groups(data + offset, bound - offset, handler);
    offset += parse_feed_types_groups(data + offset, bound - offset, handler);
    offset += parse_inst_attrib_groups(data + offset, bound - offset, handler);
    offset += parse_lot_type_rules_groups(data + offset, bound - offset, handler);
    offset += parse_repo_underlyings_groups(data + offset, bound - offset, handler);
    offset += parse_repo_related_instruments_groups(data + offset, bound - offset, handler);
    offset += parse_broken_dates_groups(data + offset, bound - offset, handler);
    return offset;
}

// Md Instrument Definition Fixed Income: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_instrument_definition_fixed_income([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& md_instrument_definition_fixed_income_section_1_ = tmp::read<md_instrument_definition_fixed_income_section_1>(data + offset, bound - offset, handler); offset += md_instrument_definition_fixed_income_section_1::size;
    tmp::call(handler, md_instrument_definition_fixed_income_section_1_.template get<match_event_indicator>());
    offset += parse_events_groups(data + offset, bound - offset, handler);
    offset += parse_feed_types_groups(data + offset, bound - offset, handler);
    offset += parse_inst_attrib_groups(data + offset, bound - offset, handler);
    offset += parse_lot_type_rules_groups(data + offset, bound - offset, handler);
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
    if (static_cast<bool>(tmp::rule(template_id_) == 57)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_instrument_definition_fixed_income(data + offset, bound - offset, handler);
            tmp::call(handler, md_instrument_definition_fixed_income{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 58)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_instrument_definition_repo(data + offset, bound - offset, handler);
            tmp::call(handler, md_instrument_definition_repo{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 59)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_snapshot_refresh_top_orders(data + offset, bound - offset, handler);
            tmp::call(handler, snapshot_refresh_top_orders{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 60)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_security_status_workup(data + offset, bound - offset, handler);
            tmp::call(handler, security_status_workup{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 61)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_snapshot_full_refresh_tcp(data + offset, bound - offset, handler);
            tmp::call(handler, snapshot_full_refresh_tcp{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 62)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_collateral_market_value(data + offset, bound - offset, handler);
            tmp::call(handler, collateral_market_value{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 63)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_instrument_definition_fx(data + offset, bound - offset, handler);
            tmp::call(handler, md_instrument_definition_fx{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 64)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_book_long_qty(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_book_long_qty{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 65)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_trade_summary_long_qty(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_trade_summary_long_qty{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 66)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_volume_long_qty(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_volume_long_qty{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 67)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_session_statistics_long_qty(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_session_statistics_long_qty{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 68)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_snapshot_full_refresh_tcp_long_qty(data + offset, bound - offset, handler);
            tmp::call(handler, snapshot_full_refresh_tcp_long_qty{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 69)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_snapshot_full_refresh_long_qty(data + offset, bound - offset, handler);
            tmp::call(handler, snapshot_full_refresh_long_qty{});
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
    if (static_cast<bool>(tmp::rule(template_id_) == 57)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_instrument_definition_fixed_income(data + offset, bound - offset, handler);
            tmp::call(handler, md_instrument_definition_fixed_income{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 58)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_instrument_definition_repo(data + offset, bound - offset, handler);
            tmp::call(handler, md_instrument_definition_repo{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 59)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_snapshot_refresh_top_orders(data + offset, bound - offset, handler);
            tmp::call(handler, snapshot_refresh_top_orders{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 60)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_security_status_workup(data + offset, bound - offset, handler);
            tmp::call(handler, security_status_workup{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 61)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_snapshot_full_refresh_tcp(data + offset, bound - offset, handler);
            tmp::call(handler, snapshot_full_refresh_tcp{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 62)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_collateral_market_value(data + offset, bound - offset, handler);
            tmp::call(handler, collateral_market_value{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 63)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_instrument_definition_fx(data + offset, bound - offset, handler);
            tmp::call(handler, md_instrument_definition_fx{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 64)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_book_long_qty(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_book_long_qty{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 65)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_trade_summary_long_qty(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_trade_summary_long_qty{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 66)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_volume_long_qty(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_volume_long_qty{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 67)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_md_incremental_refresh_session_statistics_long_qty(data + offset, bound - offset, handler);
            tmp::call(handler, md_incremental_refresh_session_statistics_long_qty{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 68)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_snapshot_full_refresh_tcp_long_qty(data + offset, bound - offset, handler);
            tmp::call(handler, snapshot_full_refresh_tcp_long_qty{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 69)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_snapshot_full_refresh_long_qty(data + offset, bound - offset, handler);
            tmp::call(handler, snapshot_full_refresh_long_qty{});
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


} // namespace cme::globex::mdp3::sbe::v1_13

namespace protocol = ::cme::globex::mdp3::sbe::v1_13;

namespace {

// The handler the reading hands each type laid over a datagram's bytes to
struct Reader {
    std::uint64_t checksum = 0;
    std::size_t index = 0;
    std::size_t channel_reset_group_index = 0;
    std::size_t incremental_refresh_volume_group_index = 0;
    std::size_t related_sym_group_index = 0;
    std::size_t incremental_refresh_book_group_index = 0;
    std::size_t incremental_refresh_book_order_id_group_index = 0;
    std::size_t incremental_refresh_order_book_group_index = 0;
    std::size_t incremental_refresh_trade_summary_group_index = 0;
    std::size_t incremental_refresh_trade_summary_order_id_group_index = 0;
    std::size_t incremental_refresh_daily_statistics_group_index = 0;
    std::size_t incremental_refresh_limits_banding_group_index = 0;
    std::size_t incremental_refresh_session_statistics_group_index = 0;
    std::size_t snapshot_full_refresh_group_index = 0;
    std::size_t snapshot_full_refresh_order_book_group_index = 0;
    std::size_t option_underlyings_group_index = 0;
    std::size_t option_related_instruments_group_index = 0;
    std::size_t legs_group_index = 0;
    std::size_t repo_underlyings_group_index = 0;
    std::size_t repo_related_instruments_group_index = 0;
    std::size_t broken_dates_group_index = 0;
    std::size_t snapshot_refresh_top_orders_group_index = 0;
    std::size_t security_status_workup_group_index = 0;
    std::size_t snapshot_full_refresh_tcp_group_index = 0;
    std::size_t collateral_market_value_group_index = 0;
    std::size_t fx_lot_type_rules_group_index = 0;
    std::size_t trading_sessions_group_index = 0;
    std::size_t incremental_refresh_book_long_group_index = 0;
    std::size_t incremental_refresh_book_long_order_id_group_index = 0;
    std::size_t incremental_refresh_trade_summary_long_group_index = 0;
    std::size_t incremental_refresh_trade_summary_long_order_id_group_index = 0;
    std::size_t incremental_refresh_volume_long_group_index = 0;
    std::size_t incremental_refresh_session_statistics_long_group_index = 0;
    std::size_t snapshotfull_refresh_tcp_long_group_index = 0;
    std::size_t snapshot_full_refresh_long_group_index = 0;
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
        if constexpr (requires { header.template get<protocol::packet_sequence_number>(); }) { checksum += bench::digest(header.template get<protocol::packet_sequence_number>().value()); }
        if constexpr (requires { header.template get<protocol::sending_time>(); }) { checksum += bench::digest(header.template get<protocol::sending_time>().value()); }
    }

    void operator()(const protocol::message_header& header) {
        checksum += index++;
        channel_reset_group_index = 0;
        incremental_refresh_volume_group_index = 0;
        related_sym_group_index = 0;
        incremental_refresh_book_group_index = 0;
        incremental_refresh_book_order_id_group_index = 0;
        incremental_refresh_order_book_group_index = 0;
        incremental_refresh_trade_summary_group_index = 0;
        incremental_refresh_trade_summary_order_id_group_index = 0;
        incremental_refresh_daily_statistics_group_index = 0;
        incremental_refresh_limits_banding_group_index = 0;
        incremental_refresh_session_statistics_group_index = 0;
        snapshot_full_refresh_group_index = 0;
        snapshot_full_refresh_order_book_group_index = 0;
        option_underlyings_group_index = 0;
        option_related_instruments_group_index = 0;
        legs_group_index = 0;
        repo_underlyings_group_index = 0;
        repo_related_instruments_group_index = 0;
        broken_dates_group_index = 0;
        snapshot_refresh_top_orders_group_index = 0;
        security_status_workup_group_index = 0;
        snapshot_full_refresh_tcp_group_index = 0;
        collateral_market_value_group_index = 0;
        fx_lot_type_rules_group_index = 0;
        trading_sessions_group_index = 0;
        incremental_refresh_book_long_group_index = 0;
        incremental_refresh_book_long_order_id_group_index = 0;
        incremental_refresh_trade_summary_long_group_index = 0;
        incremental_refresh_trade_summary_long_order_id_group_index = 0;
        incremental_refresh_volume_long_group_index = 0;
        incremental_refresh_session_statistics_long_group_index = 0;
        snapshotfull_refresh_tcp_long_group_index = 0;
        snapshot_full_refresh_long_group_index = 0;
        market_data_request_security_group_index = 0;
        market_data_request_related_symbol_group_index = 0;
        request_ack_security_group_index = 0;
        request_ack_related_symbol_group_index = 0;
        security_list_request_security_group_index = 0;
        security_list_request_related_symbol_group_index = 0;
        security_status_request_security_group_index = 0;
        security_status_request_related_symbol_group_index = 0;
        if constexpr (requires { header.template get<protocol::message_size>(); }) { checksum += bench::digest(header.template get<protocol::message_size>().value()); }
        if constexpr (requires { header.template get<protocol::simple_binary_header>().template get<protocol::block_length>(); }) { checksum += bench::digest(header.template get<protocol::simple_binary_header>().template get<protocol::block_length>().value()); }
        if constexpr (requires { header.template get<protocol::simple_binary_header>().template get<protocol::template_id>(); }) { checksum += bench::digest(header.template get<protocol::simple_binary_header>().template get<protocol::template_id>().value()); }
        if constexpr (requires { header.template get<protocol::simple_binary_header>().template get<protocol::schema_id>(); }) { checksum += bench::digest(header.template get<protocol::simple_binary_header>().template get<protocol::schema_id>().value()); }
        if constexpr (requires { header.template get<protocol::simple_binary_header>().template get<protocol::version>(); }) { checksum += bench::digest(header.template get<protocol::simple_binary_header>().template get<protocol::version>().value()); }
    }

    void operator()(const protocol::mktdata_message&) {
    }

    void operator()(const protocol::mdpsessionmgmt_message&) {
    }

    void operator()(const protocol::channel_reset&) {
    }

    void operator()(const protocol::channel_reset_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
    }

    void operator()(const protocol::channel_reset_group& read) {
        checksum += channel_reset_group_index++;
        if constexpr (requires { read.template get<protocol::appl_id>(); }) { checksum += bench::digest(read.template get<protocol::appl_id>().value()); }
    }

    void operator()(const protocol::admin_login& message) {
        if constexpr (requires { message.template get<protocol::heart_bt_int>(); }) { checksum += bench::digest(message.template get<protocol::heart_bt_int>().value()); }
    }

    void operator()(const protocol::admin_logout& message) {
        if constexpr (requires { message.template get<protocol::logout_text>(); }) { checksum += bench::digest(message.template get<protocol::logout_text>().value()); }
    }

    void operator()(const protocol::security_status& message) {
        if constexpr (requires { message.template get<protocol::transact_time>(); }) { checksum += bench::digest(message.template get<protocol::transact_time>().value()); }
        if constexpr (requires { message.template get<protocol::security_group>(); }) { checksum += bench::digest(message.template get<protocol::security_group>().value()); }
        if constexpr (requires { message.template get<protocol::asset>(); }) { checksum += bench::digest(message.template get<protocol::asset>().value()); }
        if constexpr (requires { message.template get<protocol::security_id_optional>(); }) { checksum += (static_cast<std::uint32_t>(message.template get<protocol::security_id_optional>().value()) != 0x7FFFFFFFU ? bench::digest(message.template get<protocol::security_id_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { message.template get<protocol::trade_date>(); }) { checksum += (static_cast<std::uint16_t>(message.template get<protocol::trade_date>().value()) != 0x0FFFFU ? bench::digest(message.template get<protocol::trade_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
        if constexpr (requires { message.template get<protocol::security_trading_status>(); }) { checksum += (static_cast<std::uint8_t>(message.template get<protocol::security_trading_status>().value()) != 0x0FFU ? bench::digest(message.template get<protocol::security_trading_status>().value()) : std::uint64_t{0}); }
        if constexpr (requires { message.template get<protocol::halt_reason>(); }) { checksum += bench::digest(message.template get<protocol::halt_reason>().value()); }
        if constexpr (requires { message.template get<protocol::security_trading_event>(); }) { checksum += bench::digest(message.template get<protocol::security_trading_event>().value()); }
    }

    void operator()(const protocol::md_incremental_refresh_volume&) {
    }

    void operator()(const protocol::md_incremental_refresh_volume_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
    }

    void operator()(const protocol::incremental_refresh_volume_group& read) {
        checksum += incremental_refresh_volume_group_index++;
        if constexpr (requires { read.template get<protocol::md_entry_size_short>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_size_short>().value()); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { checksum += bench::digest(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { checksum += bench::digest(read.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { checksum += bench::digest(read.template get<protocol::md_update_action>().value()); }
    }

    void operator()(const protocol::quote_request&) {
    }

    void operator()(const protocol::quote_request_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::quote_req_id>(); }) { checksum += bench::digest(section.template get<protocol::quote_req_id>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
    }

    void operator()(const protocol::related_sym_group& read) {
        checksum += related_sym_group_index++;
        if constexpr (requires { read.template get<protocol::symbol>(); }) { checksum += bench::digest(read.template get<protocol::symbol>().value()); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { checksum += bench::digest(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::order_qty>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::order_qty>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::order_qty>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::quote_type>(); }) { checksum += bench::digest(read.template get<protocol::quote_type>().value()); }
        if constexpr (requires { read.template get<protocol::side_optional>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::side_optional>().value()) != 0x7FU ? bench::digest(read.template get<protocol::side_optional>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::md_incremental_refresh_book&) {
    }

    void operator()(const protocol::md_incremental_refresh_book_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
    }

    void operator()(const protocol::incremental_refresh_book_group& read) {
        checksum += incremental_refresh_book_group_index++;
        if constexpr (requires { read.template get<protocol::md_entry_px_optional_ex>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::md_entry_px_optional_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::md_entry_px_optional_ex>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_entry_size_short_optional>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::md_entry_size_short_optional>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::md_entry_size_short_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { checksum += bench::digest(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { checksum += bench::digest(read.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { read.template get<protocol::number_of_orders_optional>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::number_of_orders_optional>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::number_of_orders_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_price_level>(); }) { checksum += bench::digest(read.template get<protocol::md_price_level>().value()); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { checksum += bench::digest(read.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type_book>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_type_book>().value()); }
        if constexpr (requires { read.template get<protocol::tradeable_size>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::tradeable_size>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::tradeable_size>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::incremental_refresh_book_order_id_group& read) {
        checksum += incremental_refresh_book_order_id_group_index++;
        if constexpr (requires { read.template get<protocol::order_id>(); }) { checksum += bench::digest(read.template get<protocol::order_id>().value()); }
        if constexpr (requires { read.template get<protocol::md_order_priority_optional>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::md_order_priority_optional>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::md_order_priority_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_display_qty_optional>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::md_display_qty_optional>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::md_display_qty_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::reference_id>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::reference_id>().value()) != 0x0FFU ? bench::digest(read.template get<protocol::reference_id>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::order_update_action>(); }) { checksum += bench::digest(read.template get<protocol::order_update_action>().value()); }
    }

    void operator()(const protocol::md_incremental_refresh_order_book&) {
    }

    void operator()(const protocol::md_incremental_refresh_order_book_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
    }

    void operator()(const protocol::incremental_refresh_order_book_group& read) {
        checksum += incremental_refresh_order_book_group_index++;
        if constexpr (requires { read.template get<protocol::order_id_optional>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::order_id_optional>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::order_id_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_order_priority_optional>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::md_order_priority_optional>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::md_order_priority_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_entry_px_optional_ex>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::md_entry_px_optional_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::md_entry_px_optional_ex>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_display_qty_optional>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::md_display_qty_optional>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::md_display_qty_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { checksum += bench::digest(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { checksum += bench::digest(read.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type_book>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_type_book>().value()); }
    }

    void operator()(const protocol::md_incremental_refresh_trade_summary&) {
    }

    void operator()(const protocol::md_incremental_refresh_trade_summary_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
    }

    void operator()(const protocol::incremental_refresh_trade_summary_group& read) {
        checksum += incremental_refresh_trade_summary_group_index++;
        if constexpr (requires { read.template get<protocol::md_entry_px_ex>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_px_ex>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_size_short>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_size_short>().value()); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { checksum += bench::digest(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { checksum += bench::digest(read.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { read.template get<protocol::number_of_orders>(); }) { checksum += bench::digest(read.template get<protocol::number_of_orders>().value()); }
        if constexpr (requires { read.template get<protocol::aggressor_side>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::aggressor_side>().value()) != 0x0FFU ? bench::digest(read.template get<protocol::aggressor_side>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { checksum += bench::digest(read.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { read.template get<protocol::md_trade_entry_optional>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::md_trade_entry_optional>().value()) != 0x0FFFFFFFFU ? bench::digest(read.template get<protocol::md_trade_entry_optional>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::incremental_refresh_trade_summary_order_id_group& read) {
        checksum += incremental_refresh_trade_summary_order_id_group_index++;
        if constexpr (requires { read.template get<protocol::order_id>(); }) { checksum += bench::digest(read.template get<protocol::order_id>().value()); }
        if constexpr (requires { read.template get<protocol::last_qty>(); }) { checksum += bench::digest(read.template get<protocol::last_qty>().value()); }
    }

    void operator()(const protocol::md_incremental_refresh_daily_statistics&) {
    }

    void operator()(const protocol::md_incremental_refresh_daily_statistics_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
    }

    void operator()(const protocol::incremental_refresh_daily_statistics_group& read) {
        checksum += incremental_refresh_daily_statistics_group_index++;
        if constexpr (requires { read.template get<protocol::md_entry_px_optional_ex>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::md_entry_px_optional_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::md_entry_px_optional_ex>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_entry_size_short_optional>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::md_entry_size_short_optional>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::md_entry_size_short_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { checksum += bench::digest(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { checksum += bench::digest(read.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { read.template get<protocol::trading_reference_date>(); }) { checksum += (static_cast<std::uint16_t>(read.template get<protocol::trading_reference_date>().value()) != 0x0FFFFU ? bench::digest(read.template get<protocol::trading_reference_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(read.template get<protocol::settl_price_type>().template get<protocol::final_daily>()); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(read.template get<protocol::settl_price_type>().template get<protocol::actual>()); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(read.template get<protocol::settl_price_type>().template get<protocol::rounded>()); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(read.template get<protocol::settl_price_type>().template get<protocol::intraday>()); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(read.template get<protocol::settl_price_type>().template get<protocol::null_value>()); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { checksum += bench::digest(read.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type_daily_statistics>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_type_daily_statistics>().value()); }
    }

    void operator()(const protocol::md_incremental_refresh_limits_banding&) {
    }

    void operator()(const protocol::md_incremental_refresh_limits_banding_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
    }

    void operator()(const protocol::incremental_refresh_limits_banding_group& read) {
        checksum += incremental_refresh_limits_banding_group_index++;
        if constexpr (requires { read.template get<protocol::high_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::high_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::high_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::low_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::low_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::low_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::max_price_variation>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::max_price_variation>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::max_price_variation>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { checksum += bench::digest(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { checksum += bench::digest(read.template get<protocol::rpt_seq>().value()); }
    }

    void operator()(const protocol::md_incremental_refresh_session_statistics&) {
    }

    void operator()(const protocol::md_incremental_refresh_session_statistics_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
    }

    void operator()(const protocol::incremental_refresh_session_statistics_group& read) {
        checksum += incremental_refresh_session_statistics_group_index++;
        if constexpr (requires { read.template get<protocol::md_entry_px_ex>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_px_ex>().value()); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { checksum += bench::digest(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { checksum += bench::digest(read.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { read.template get<protocol::open_close_settl_flag>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::open_close_settl_flag>().value()) != 0x0FFU ? bench::digest(read.template get<protocol::open_close_settl_flag>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { checksum += bench::digest(read.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type_statistics>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_type_statistics>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_size_short_optional>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::md_entry_size_short_optional>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::md_entry_size_short_optional>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::snapshot_full_refresh&) {
    }

    void operator()(const protocol::snapshot_full_refresh_section_1& section) {
        if constexpr (requires { section.template get<protocol::last_msg_seq_num_processed>(); }) { checksum += bench::digest(section.template get<protocol::last_msg_seq_num_processed>().value()); }
        if constexpr (requires { section.template get<protocol::tot_num_reports>(); }) { checksum += bench::digest(section.template get<protocol::tot_num_reports>().value()); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { checksum += bench::digest(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::rpt_seq>(); }) { checksum += bench::digest(section.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::last_update_time>(); }) { checksum += bench::digest(section.template get<protocol::last_update_time>().value()); }
        if constexpr (requires { section.template get<protocol::trade_date>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::trade_date>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::trade_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::md_security_trading_status>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::md_security_trading_status>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::md_security_trading_status>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::high_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::high_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::high_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::low_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::low_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::low_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::max_price_variation>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::max_price_variation>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::max_price_variation>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::snapshot_full_refresh_group& read) {
        checksum += snapshot_full_refresh_group_index++;
        if constexpr (requires { read.template get<protocol::md_entry_px_optional_ex>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::md_entry_px_optional_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::md_entry_px_optional_ex>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_entry_size_short_optional>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::md_entry_size_short_optional>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::md_entry_size_short_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::number_of_orders_optional>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::number_of_orders_optional>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::number_of_orders_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_price_level_optional>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::md_price_level_optional>().value()) != 0x7FU ? bench::digest(read.template get<protocol::md_price_level_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::trading_reference_date>(); }) { checksum += (static_cast<std::uint16_t>(read.template get<protocol::trading_reference_date>().value()) != 0x0FFFFU ? bench::digest(read.template get<protocol::trading_reference_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::open_close_settl_flag>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::open_close_settl_flag>().value()) != 0x0FFU ? bench::digest(read.template get<protocol::open_close_settl_flag>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(read.template get<protocol::settl_price_type>().template get<protocol::final_daily>()); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(read.template get<protocol::settl_price_type>().template get<protocol::actual>()); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(read.template get<protocol::settl_price_type>().template get<protocol::rounded>()); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(read.template get<protocol::settl_price_type>().template get<protocol::intraday>()); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(read.template get<protocol::settl_price_type>().template get<protocol::null_value>()); }
        if constexpr (requires { read.template get<protocol::md_entry_type>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_type>().value()); }
    }

    void operator()(const protocol::snapshot_full_refresh_order_book&) {
    }

    void operator()(const protocol::snapshot_full_refresh_order_book_section_1& section) {
        if constexpr (requires { section.template get<protocol::last_msg_seq_num_processed>(); }) { checksum += bench::digest(section.template get<protocol::last_msg_seq_num_processed>().value()); }
        if constexpr (requires { section.template get<protocol::tot_num_reports>(); }) { checksum += bench::digest(section.template get<protocol::tot_num_reports>().value()); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { checksum += bench::digest(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::no_chunks>(); }) { checksum += bench::digest(section.template get<protocol::no_chunks>().value()); }
        if constexpr (requires { section.template get<protocol::current_chunk>(); }) { checksum += bench::digest(section.template get<protocol::current_chunk>().value()); }
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
    }

    void operator()(const protocol::snapshot_full_refresh_order_book_group& read) {
        checksum += snapshot_full_refresh_order_book_group_index++;
        if constexpr (requires { read.template get<protocol::order_id>(); }) { checksum += bench::digest(read.template get<protocol::order_id>().value()); }
        if constexpr (requires { read.template get<protocol::md_order_priority_optional>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::md_order_priority_optional>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::md_order_priority_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_entry_px_ex>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_px_ex>().value()); }
        if constexpr (requires { read.template get<protocol::md_display_qty>(); }) { checksum += bench::digest(read.template get<protocol::md_display_qty>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type_book>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_type_book>().value()); }
    }

    void operator()(const protocol::md_instrument_definition_future&) {
    }

    void operator()(const protocol::md_instrument_definition_future_section_1& section) {
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
        if constexpr (requires { section.template get<protocol::tot_num_reports_optional>(); }) { checksum += (static_cast<std::uint32_t>(section.template get<protocol::tot_num_reports_optional>().value()) != 0x0FFFFFFFFU ? bench::digest(section.template get<protocol::tot_num_reports_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::security_update_action>(); }) { checksum += bench::digest(section.template get<protocol::security_update_action>().value()); }
        if constexpr (requires { section.template get<protocol::last_update_time>(); }) { checksum += bench::digest(section.template get<protocol::last_update_time>().value()); }
        if constexpr (requires { section.template get<protocol::md_security_trading_status>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::md_security_trading_status>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::md_security_trading_status>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::appl_id>(); }) { checksum += bench::digest(section.template get<protocol::appl_id>().value()); }
        if constexpr (requires { section.template get<protocol::market_segment_id>(); }) { checksum += bench::digest(section.template get<protocol::market_segment_id>().value()); }
        if constexpr (requires { section.template get<protocol::underlying_product>(); }) { checksum += bench::digest(section.template get<protocol::underlying_product>().value()); }
        if constexpr (requires { section.template get<protocol::security_exchange>(); }) { checksum += bench::digest(section.template get<protocol::security_exchange>().value()); }
        if constexpr (requires { section.template get<protocol::security_group>(); }) { checksum += bench::digest(section.template get<protocol::security_group>().value()); }
        if constexpr (requires { section.template get<protocol::asset>(); }) { checksum += bench::digest(section.template get<protocol::asset>().value()); }
        if constexpr (requires { section.template get<protocol::symbol>(); }) { checksum += bench::digest(section.template get<protocol::symbol>().value()); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { checksum += bench::digest(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::security_type>(); }) { checksum += bench::digest(section.template get<protocol::security_type>().value()); }
        if constexpr (requires { section.template get<protocol::cfi_code>(); }) { checksum += bench::digest(section.template get<protocol::cfi_code>().value()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::year>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::month>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::day>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::week>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::currency>(); }) { checksum += bench::digest(section.template get<protocol::currency>().value()); }
        if constexpr (requires { section.template get<protocol::settl_currency>(); }) { checksum += bench::digest(section.template get<protocol::settl_currency>().value()); }
        if constexpr (requires { section.template get<protocol::match_algorithm>(); }) { checksum += bench::digest(section.template get<protocol::match_algorithm>().value()); }
        if constexpr (requires { section.template get<protocol::min_trade_vol>(); }) { checksum += bench::digest(section.template get<protocol::min_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::max_trade_vol>(); }) { checksum += bench::digest(section.template get<protocol::max_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::min_price_increment_ex>(); }) { checksum += bench::digest(section.template get<protocol::min_price_increment_ex>().value()); }
        if constexpr (requires { section.template get<protocol::display_factor>(); }) { checksum += bench::digest(section.template get<protocol::display_factor>().value()); }
        if constexpr (requires { section.template get<protocol::main_fraction>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::main_fraction>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::main_fraction>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::sub_fraction>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::sub_fraction>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::sub_fraction>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::price_display_format>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::price_display_format>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::price_display_format>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::unit_of_measure>(); }) { checksum += bench::digest(section.template get<protocol::unit_of_measure>().value()); }
        if constexpr (requires { section.template get<protocol::unit_of_measure_qty>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::unit_of_measure_qty>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::unit_of_measure_qty>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::trading_reference_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::trading_reference_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::trading_reference_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(section.template get<protocol::settl_price_type>().template get<protocol::final_daily>()); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(section.template get<protocol::settl_price_type>().template get<protocol::actual>()); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(section.template get<protocol::settl_price_type>().template get<protocol::rounded>()); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(section.template get<protocol::settl_price_type>().template get<protocol::intraday>()); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(section.template get<protocol::settl_price_type>().template get<protocol::null_value>()); }
        if constexpr (requires { section.template get<protocol::open_interest_qty>(); }) { checksum += (static_cast<std::uint32_t>(section.template get<protocol::open_interest_qty>().value()) != 0x7FFFFFFFU ? bench::digest(section.template get<protocol::open_interest_qty>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::cleared_volume>(); }) { checksum += (static_cast<std::uint32_t>(section.template get<protocol::cleared_volume>().value()) != 0x7FFFFFFFU ? bench::digest(section.template get<protocol::cleared_volume>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::high_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::high_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::high_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::low_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::low_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::low_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::max_price_variation>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::max_price_variation>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::max_price_variation>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::decay_quantity>(); }) { checksum += (static_cast<std::uint32_t>(section.template get<protocol::decay_quantity>().value()) != 0x7FFFFFFFU ? bench::digest(section.template get<protocol::decay_quantity>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::decay_start_date>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::decay_start_date>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::decay_start_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::original_contract_size>(); }) { checksum += (static_cast<std::uint32_t>(section.template get<protocol::original_contract_size>().value()) != 0x7FFFFFFFU ? bench::digest(section.template get<protocol::original_contract_size>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::contract_multiplier>(); }) { checksum += (static_cast<std::uint32_t>(section.template get<protocol::contract_multiplier>().value()) != 0x7FFFFFFFU ? bench::digest(section.template get<protocol::contract_multiplier>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::contract_multiplier_unit>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::contract_multiplier_unit>().value()) != 0x7FU ? bench::digest(section.template get<protocol::contract_multiplier_unit>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::flow_schedule_type>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::flow_schedule_type>().value()) != 0x7FU ? bench::digest(section.template get<protocol::flow_schedule_type>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::min_price_increment_amount>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::min_price_increment_amount>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::min_price_increment_amount>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::user_defined_instrument>(); }) { checksum += bench::digest(section.template get<protocol::user_defined_instrument>().value()); }
        if constexpr (requires { section.template get<protocol::trading_reference_date>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::trading_reference_date>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::trading_reference_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::instrument_guid>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::instrument_guid>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::instrument_guid>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::md_instrument_definition_option&) {
    }

    void operator()(const protocol::md_instrument_definition_option_section_1& section) {
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
        if constexpr (requires { section.template get<protocol::tot_num_reports_optional>(); }) { checksum += (static_cast<std::uint32_t>(section.template get<protocol::tot_num_reports_optional>().value()) != 0x0FFFFFFFFU ? bench::digest(section.template get<protocol::tot_num_reports_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::security_update_action>(); }) { checksum += bench::digest(section.template get<protocol::security_update_action>().value()); }
        if constexpr (requires { section.template get<protocol::last_update_time>(); }) { checksum += bench::digest(section.template get<protocol::last_update_time>().value()); }
        if constexpr (requires { section.template get<protocol::md_security_trading_status>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::md_security_trading_status>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::md_security_trading_status>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::appl_id>(); }) { checksum += bench::digest(section.template get<protocol::appl_id>().value()); }
        if constexpr (requires { section.template get<protocol::market_segment_id>(); }) { checksum += bench::digest(section.template get<protocol::market_segment_id>().value()); }
        if constexpr (requires { section.template get<protocol::underlying_product>(); }) { checksum += bench::digest(section.template get<protocol::underlying_product>().value()); }
        if constexpr (requires { section.template get<protocol::security_exchange>(); }) { checksum += bench::digest(section.template get<protocol::security_exchange>().value()); }
        if constexpr (requires { section.template get<protocol::security_group>(); }) { checksum += bench::digest(section.template get<protocol::security_group>().value()); }
        if constexpr (requires { section.template get<protocol::asset>(); }) { checksum += bench::digest(section.template get<protocol::asset>().value()); }
        if constexpr (requires { section.template get<protocol::symbol>(); }) { checksum += bench::digest(section.template get<protocol::symbol>().value()); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { checksum += bench::digest(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::security_type>(); }) { checksum += bench::digest(section.template get<protocol::security_type>().value()); }
        if constexpr (requires { section.template get<protocol::cfi_code>(); }) { checksum += bench::digest(section.template get<protocol::cfi_code>().value()); }
        if constexpr (requires { section.template get<protocol::put_or_call>(); }) { checksum += bench::digest(section.template get<protocol::put_or_call>().value()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::year>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::month>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::day>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::week>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::currency>(); }) { checksum += bench::digest(section.template get<protocol::currency>().value()); }
        if constexpr (requires { section.template get<protocol::strike_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::strike_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::strike_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::strike_currency>(); }) { checksum += bench::digest(section.template get<protocol::strike_currency>().value()); }
        if constexpr (requires { section.template get<protocol::settl_currency>(); }) { checksum += bench::digest(section.template get<protocol::settl_currency>().value()); }
        if constexpr (requires { section.template get<protocol::min_cab_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::min_cab_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::min_cab_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::match_algorithm>(); }) { checksum += bench::digest(section.template get<protocol::match_algorithm>().value()); }
        if constexpr (requires { section.template get<protocol::min_trade_vol>(); }) { checksum += bench::digest(section.template get<protocol::min_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::max_trade_vol>(); }) { checksum += bench::digest(section.template get<protocol::max_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::min_price_increment_optional_ex>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::min_price_increment_optional_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::min_price_increment_optional_ex>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::min_price_increment_amount>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::min_price_increment_amount>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::min_price_increment_amount>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::display_factor>(); }) { checksum += bench::digest(section.template get<protocol::display_factor>().value()); }
        if constexpr (requires { section.template get<protocol::tick_rule>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::tick_rule>().value()) != 0x7FU ? bench::digest(section.template get<protocol::tick_rule>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::main_fraction>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::main_fraction>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::main_fraction>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::sub_fraction>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::sub_fraction>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::sub_fraction>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::price_display_format>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::price_display_format>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::price_display_format>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::unit_of_measure>(); }) { checksum += bench::digest(section.template get<protocol::unit_of_measure>().value()); }
        if constexpr (requires { section.template get<protocol::unit_of_measure_qty>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::unit_of_measure_qty>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::unit_of_measure_qty>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::trading_reference_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::trading_reference_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::trading_reference_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(section.template get<protocol::settl_price_type>().template get<protocol::final_daily>()); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(section.template get<protocol::settl_price_type>().template get<protocol::actual>()); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(section.template get<protocol::settl_price_type>().template get<protocol::rounded>()); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(section.template get<protocol::settl_price_type>().template get<protocol::intraday>()); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(section.template get<protocol::settl_price_type>().template get<protocol::null_value>()); }
        if constexpr (requires { section.template get<protocol::cleared_volume>(); }) { checksum += (static_cast<std::uint32_t>(section.template get<protocol::cleared_volume>().value()) != 0x7FFFFFFFU ? bench::digest(section.template get<protocol::cleared_volume>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::open_interest_qty>(); }) { checksum += (static_cast<std::uint32_t>(section.template get<protocol::open_interest_qty>().value()) != 0x7FFFFFFFU ? bench::digest(section.template get<protocol::open_interest_qty>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::low_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::low_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::low_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::high_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::high_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::high_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::user_defined_instrument>(); }) { checksum += bench::digest(section.template get<protocol::user_defined_instrument>().value()); }
        if constexpr (requires { section.template get<protocol::trading_reference_date>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::trading_reference_date>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::trading_reference_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::instrument_guid>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::instrument_guid>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::instrument_guid>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::option_underlyings_group& read) {
        checksum += option_underlyings_group_index++;
        if constexpr (requires { read.template get<protocol::underlying_security_id>(); }) { checksum += bench::digest(read.template get<protocol::underlying_security_id>().value()); }
        if constexpr (requires { read.template get<protocol::underlying_symbol>(); }) { checksum += bench::digest(read.template get<protocol::underlying_symbol>().value()); }
    }

    void operator()(const protocol::option_related_instruments_group& read) {
        checksum += option_related_instruments_group_index++;
        if constexpr (requires { read.template get<protocol::related_security_id>(); }) { checksum += bench::digest(read.template get<protocol::related_security_id>().value()); }
        if constexpr (requires { read.template get<protocol::related_symbol>(); }) { checksum += bench::digest(read.template get<protocol::related_symbol>().value()); }
    }

    void operator()(const protocol::md_instrument_definition_spread&) {
    }

    void operator()(const protocol::md_instrument_definition_spread_section_1& section) {
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
        if constexpr (requires { section.template get<protocol::tot_num_reports_optional>(); }) { checksum += (static_cast<std::uint32_t>(section.template get<protocol::tot_num_reports_optional>().value()) != 0x0FFFFFFFFU ? bench::digest(section.template get<protocol::tot_num_reports_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::security_update_action>(); }) { checksum += bench::digest(section.template get<protocol::security_update_action>().value()); }
        if constexpr (requires { section.template get<protocol::last_update_time>(); }) { checksum += bench::digest(section.template get<protocol::last_update_time>().value()); }
        if constexpr (requires { section.template get<protocol::md_security_trading_status>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::md_security_trading_status>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::md_security_trading_status>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::appl_id>(); }) { checksum += bench::digest(section.template get<protocol::appl_id>().value()); }
        if constexpr (requires { section.template get<protocol::market_segment_id>(); }) { checksum += bench::digest(section.template get<protocol::market_segment_id>().value()); }
        if constexpr (requires { section.template get<protocol::underlying_product_optional>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::underlying_product_optional>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::underlying_product_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::security_exchange>(); }) { checksum += bench::digest(section.template get<protocol::security_exchange>().value()); }
        if constexpr (requires { section.template get<protocol::security_group>(); }) { checksum += bench::digest(section.template get<protocol::security_group>().value()); }
        if constexpr (requires { section.template get<protocol::asset>(); }) { checksum += bench::digest(section.template get<protocol::asset>().value()); }
        if constexpr (requires { section.template get<protocol::symbol>(); }) { checksum += bench::digest(section.template get<protocol::symbol>().value()); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { checksum += bench::digest(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::security_type>(); }) { checksum += bench::digest(section.template get<protocol::security_type>().value()); }
        if constexpr (requires { section.template get<protocol::cfi_code>(); }) { checksum += bench::digest(section.template get<protocol::cfi_code>().value()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::year>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::month>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::day>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::week>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::currency>(); }) { checksum += bench::digest(section.template get<protocol::currency>().value()); }
        if constexpr (requires { section.template get<protocol::security_sub_type>(); }) { checksum += bench::digest(section.template get<protocol::security_sub_type>().value()); }
        if constexpr (requires { section.template get<protocol::user_defined_instrument>(); }) { checksum += bench::digest(section.template get<protocol::user_defined_instrument>().value()); }
        if constexpr (requires { section.template get<protocol::match_algorithm>(); }) { checksum += bench::digest(section.template get<protocol::match_algorithm>().value()); }
        if constexpr (requires { section.template get<protocol::min_trade_vol>(); }) { checksum += bench::digest(section.template get<protocol::min_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::max_trade_vol>(); }) { checksum += bench::digest(section.template get<protocol::max_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::min_price_increment_optional_ex>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::min_price_increment_optional_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::min_price_increment_optional_ex>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::display_factor>(); }) { checksum += bench::digest(section.template get<protocol::display_factor>().value()); }
        if constexpr (requires { section.template get<protocol::price_display_format>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::price_display_format>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::price_display_format>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::price_ratio>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::price_ratio>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::price_ratio>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::tick_rule>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::tick_rule>().value()) != 0x7FU ? bench::digest(section.template get<protocol::tick_rule>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::unit_of_measure>(); }) { checksum += bench::digest(section.template get<protocol::unit_of_measure>().value()); }
        if constexpr (requires { section.template get<protocol::trading_reference_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::trading_reference_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::trading_reference_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(section.template get<protocol::settl_price_type>().template get<protocol::final_daily>()); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(section.template get<protocol::settl_price_type>().template get<protocol::actual>()); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(section.template get<protocol::settl_price_type>().template get<protocol::rounded>()); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(section.template get<protocol::settl_price_type>().template get<protocol::intraday>()); }
        if constexpr (requires { section.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(section.template get<protocol::settl_price_type>().template get<protocol::null_value>()); }
        if constexpr (requires { section.template get<protocol::open_interest_qty>(); }) { checksum += (static_cast<std::uint32_t>(section.template get<protocol::open_interest_qty>().value()) != 0x7FFFFFFFU ? bench::digest(section.template get<protocol::open_interest_qty>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::cleared_volume>(); }) { checksum += (static_cast<std::uint32_t>(section.template get<protocol::cleared_volume>().value()) != 0x7FFFFFFFU ? bench::digest(section.template get<protocol::cleared_volume>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::high_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::high_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::high_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::low_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::low_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::low_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::max_price_variation>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::max_price_variation>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::max_price_variation>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::main_fraction>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::main_fraction>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::main_fraction>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::sub_fraction>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::sub_fraction>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::sub_fraction>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::trading_reference_date>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::trading_reference_date>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::trading_reference_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::price_quote_method>(); }) { checksum += bench::digest(section.template get<protocol::price_quote_method>().value()); }
        if constexpr (requires { section.template get<protocol::risk_set>(); }) { checksum += bench::digest(section.template get<protocol::risk_set>().value()); }
        if constexpr (requires { section.template get<protocol::market_set>(); }) { checksum += bench::digest(section.template get<protocol::market_set>().value()); }
        if constexpr (requires { section.template get<protocol::instrument_guid>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::instrument_guid>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::instrument_guid>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::financial_instrument_full_name>(); }) { checksum += bench::digest(section.template get<protocol::financial_instrument_full_name>().value()); }
    }

    void operator()(const protocol::legs_group& read) {
        checksum += legs_group_index++;
        if constexpr (requires { read.template get<protocol::leg_security_id>(); }) { checksum += bench::digest(read.template get<protocol::leg_security_id>().value()); }
        if constexpr (requires { read.template get<protocol::leg_side>(); }) { checksum += bench::digest(read.template get<protocol::leg_side>().value()); }
        if constexpr (requires { read.template get<protocol::leg_ratio_qty>(); }) { checksum += bench::digest(read.template get<protocol::leg_ratio_qty>().value()); }
        if constexpr (requires { read.template get<protocol::leg_price>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::leg_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::leg_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::leg_option_delta>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::leg_option_delta>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::leg_option_delta>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::md_instrument_definition_fixed_income&) {
    }

    void operator()(const protocol::md_instrument_definition_fixed_income_section_1& section) {
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
        if constexpr (requires { section.template get<protocol::tot_num_reports_optional>(); }) { checksum += (static_cast<std::uint32_t>(section.template get<protocol::tot_num_reports_optional>().value()) != 0x0FFFFFFFFU ? bench::digest(section.template get<protocol::tot_num_reports_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::security_update_action>(); }) { checksum += bench::digest(section.template get<protocol::security_update_action>().value()); }
        if constexpr (requires { section.template get<protocol::last_update_time>(); }) { checksum += bench::digest(section.template get<protocol::last_update_time>().value()); }
        if constexpr (requires { section.template get<protocol::md_security_trading_status>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::md_security_trading_status>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::md_security_trading_status>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::appl_id>(); }) { checksum += bench::digest(section.template get<protocol::appl_id>().value()); }
        if constexpr (requires { section.template get<protocol::market_segment_id>(); }) { checksum += bench::digest(section.template get<protocol::market_segment_id>().value()); }
        if constexpr (requires { section.template get<protocol::underlying_product>(); }) { checksum += bench::digest(section.template get<protocol::underlying_product>().value()); }
        if constexpr (requires { section.template get<protocol::security_exchange>(); }) { checksum += bench::digest(section.template get<protocol::security_exchange>().value()); }
        if constexpr (requires { section.template get<protocol::security_group>(); }) { checksum += bench::digest(section.template get<protocol::security_group>().value()); }
        if constexpr (requires { section.template get<protocol::asset>(); }) { checksum += bench::digest(section.template get<protocol::asset>().value()); }
        if constexpr (requires { section.template get<protocol::symbol>(); }) { checksum += bench::digest(section.template get<protocol::symbol>().value()); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { checksum += bench::digest(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::security_type>(); }) { checksum += bench::digest(section.template get<protocol::security_type>().value()); }
        if constexpr (requires { section.template get<protocol::cfi_code>(); }) { checksum += bench::digest(section.template get<protocol::cfi_code>().value()); }
        if constexpr (requires { section.template get<protocol::currency>(); }) { checksum += bench::digest(section.template get<protocol::currency>().value()); }
        if constexpr (requires { section.template get<protocol::settl_currency>(); }) { checksum += bench::digest(section.template get<protocol::settl_currency>().value()); }
        if constexpr (requires { section.template get<protocol::match_algorithm>(); }) { checksum += bench::digest(section.template get<protocol::match_algorithm>().value()); }
        if constexpr (requires { section.template get<protocol::min_trade_vol>(); }) { checksum += bench::digest(section.template get<protocol::min_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::max_trade_vol>(); }) { checksum += bench::digest(section.template get<protocol::max_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::min_price_increment_optional_ex>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::min_price_increment_optional_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::min_price_increment_optional_ex>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::display_factor>(); }) { checksum += bench::digest(section.template get<protocol::display_factor>().value()); }
        if constexpr (requires { section.template get<protocol::main_fraction>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::main_fraction>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::main_fraction>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::sub_fraction>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::sub_fraction>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::sub_fraction>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::price_display_format>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::price_display_format>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::price_display_format>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::unit_of_measure>(); }) { checksum += bench::digest(section.template get<protocol::unit_of_measure>().value()); }
        if constexpr (requires { section.template get<protocol::unit_of_measure_qty>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::unit_of_measure_qty>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::unit_of_measure_qty>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::trading_reference_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::trading_reference_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::trading_reference_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::trading_reference_date>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::trading_reference_date>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::trading_reference_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::high_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::high_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::high_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::low_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::low_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::low_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::max_price_variation>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::max_price_variation>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::max_price_variation>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::min_price_increment_amount>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::min_price_increment_amount>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::min_price_increment_amount>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::issue_date>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::issue_date>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::issue_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::dated_date>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::dated_date>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::dated_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::maturity_date>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::maturity_date>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::maturity_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::coupon_rate>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::coupon_rate>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::coupon_rate>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::par_value>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::par_value>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::par_value>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::coupon_frequency_unit>(); }) { checksum += bench::digest(section.template get<protocol::coupon_frequency_unit>().value()); }
        if constexpr (requires { section.template get<protocol::coupon_frequency_period>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::coupon_frequency_period>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::coupon_frequency_period>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::coupon_day_count>(); }) { checksum += bench::digest(section.template get<protocol::coupon_day_count>().value()); }
        if constexpr (requires { section.template get<protocol::country_of_issue>(); }) { checksum += bench::digest(section.template get<protocol::country_of_issue>().value()); }
        if constexpr (requires { section.template get<protocol::issuer>(); }) { checksum += bench::digest(section.template get<protocol::issuer>().value()); }
        if constexpr (requires { section.template get<protocol::financial_instrument_full_name>(); }) { checksum += bench::digest(section.template get<protocol::financial_instrument_full_name>().value()); }
        if constexpr (requires { section.template get<protocol::security_alt_id>(); }) { checksum += bench::digest(section.template get<protocol::security_alt_id>().value()); }
        if constexpr (requires { section.template get<protocol::security_alt_id_source>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::security_alt_id_source>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::security_alt_id_source>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::price_quote_method>(); }) { checksum += bench::digest(section.template get<protocol::price_quote_method>().value()); }
        if constexpr (requires { section.template get<protocol::party_role_clearing_org>(); }) { checksum += bench::digest(section.template get<protocol::party_role_clearing_org>().value()); }
        if constexpr (requires { section.template get<protocol::user_defined_instrument>(); }) { checksum += bench::digest(section.template get<protocol::user_defined_instrument>().value()); }
        if constexpr (requires { section.template get<protocol::risk_set>(); }) { checksum += bench::digest(section.template get<protocol::risk_set>().value()); }
        if constexpr (requires { section.template get<protocol::market_set>(); }) { checksum += bench::digest(section.template get<protocol::market_set>().value()); }
        if constexpr (requires { section.template get<protocol::instrument_guid>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::instrument_guid>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::instrument_guid>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::md_instrument_definition_repo&) {
    }

    void operator()(const protocol::md_instrument_definition_repo_section_1& section) {
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
        if constexpr (requires { section.template get<protocol::tot_num_reports_optional>(); }) { checksum += (static_cast<std::uint32_t>(section.template get<protocol::tot_num_reports_optional>().value()) != 0x0FFFFFFFFU ? bench::digest(section.template get<protocol::tot_num_reports_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::security_update_action>(); }) { checksum += bench::digest(section.template get<protocol::security_update_action>().value()); }
        if constexpr (requires { section.template get<protocol::last_update_time>(); }) { checksum += bench::digest(section.template get<protocol::last_update_time>().value()); }
        if constexpr (requires { section.template get<protocol::md_security_trading_status>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::md_security_trading_status>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::md_security_trading_status>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::appl_id>(); }) { checksum += bench::digest(section.template get<protocol::appl_id>().value()); }
        if constexpr (requires { section.template get<protocol::market_segment_id>(); }) { checksum += bench::digest(section.template get<protocol::market_segment_id>().value()); }
        if constexpr (requires { section.template get<protocol::underlying_product>(); }) { checksum += bench::digest(section.template get<protocol::underlying_product>().value()); }
        if constexpr (requires { section.template get<protocol::security_exchange>(); }) { checksum += bench::digest(section.template get<protocol::security_exchange>().value()); }
        if constexpr (requires { section.template get<protocol::security_group>(); }) { checksum += bench::digest(section.template get<protocol::security_group>().value()); }
        if constexpr (requires { section.template get<protocol::asset>(); }) { checksum += bench::digest(section.template get<protocol::asset>().value()); }
        if constexpr (requires { section.template get<protocol::symbol>(); }) { checksum += bench::digest(section.template get<protocol::symbol>().value()); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { checksum += bench::digest(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::security_type>(); }) { checksum += bench::digest(section.template get<protocol::security_type>().value()); }
        if constexpr (requires { section.template get<protocol::cfi_code>(); }) { checksum += bench::digest(section.template get<protocol::cfi_code>().value()); }
        if constexpr (requires { section.template get<protocol::currency>(); }) { checksum += bench::digest(section.template get<protocol::currency>().value()); }
        if constexpr (requires { section.template get<protocol::settl_currency>(); }) { checksum += bench::digest(section.template get<protocol::settl_currency>().value()); }
        if constexpr (requires { section.template get<protocol::match_algorithm>(); }) { checksum += bench::digest(section.template get<protocol::match_algorithm>().value()); }
        if constexpr (requires { section.template get<protocol::min_trade_vol>(); }) { checksum += bench::digest(section.template get<protocol::min_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::max_trade_vol>(); }) { checksum += bench::digest(section.template get<protocol::max_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::min_price_increment_ex>(); }) { checksum += bench::digest(section.template get<protocol::min_price_increment_ex>().value()); }
        if constexpr (requires { section.template get<protocol::display_factor>(); }) { checksum += bench::digest(section.template get<protocol::display_factor>().value()); }
        if constexpr (requires { section.template get<protocol::unit_of_measure>(); }) { checksum += bench::digest(section.template get<protocol::unit_of_measure>().value()); }
        if constexpr (requires { section.template get<protocol::unit_of_measure_qty>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::unit_of_measure_qty>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::unit_of_measure_qty>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::trading_reference_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::trading_reference_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::trading_reference_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::trading_reference_date>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::trading_reference_date>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::trading_reference_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::high_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::high_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::high_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::low_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::low_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::low_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::max_price_variation>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::max_price_variation>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::max_price_variation>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::financial_instrument_full_name>(); }) { checksum += bench::digest(section.template get<protocol::financial_instrument_full_name>().value()); }
        if constexpr (requires { section.template get<protocol::party_role_clearing_org>(); }) { checksum += bench::digest(section.template get<protocol::party_role_clearing_org>().value()); }
        if constexpr (requires { section.template get<protocol::start_date>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::start_date>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::start_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::end_date>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::end_date>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::end_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::termination_type>(); }) { checksum += bench::digest(section.template get<protocol::termination_type>().value()); }
        if constexpr (requires { section.template get<protocol::repo_sub_type>(); }) { checksum += bench::digest(section.template get<protocol::repo_sub_type>().value()); }
        if constexpr (requires { section.template get<protocol::money_or_par>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::money_or_par>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::money_or_par>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::max_no_of_substitutions>(); }) { checksum += bench::digest(section.template get<protocol::max_no_of_substitutions>().value()); }
        if constexpr (requires { section.template get<protocol::price_quote_method>(); }) { checksum += bench::digest(section.template get<protocol::price_quote_method>().value()); }
        if constexpr (requires { section.template get<protocol::user_defined_instrument>(); }) { checksum += bench::digest(section.template get<protocol::user_defined_instrument>().value()); }
        if constexpr (requires { section.template get<protocol::risk_set>(); }) { checksum += bench::digest(section.template get<protocol::risk_set>().value()); }
        if constexpr (requires { section.template get<protocol::market_set>(); }) { checksum += bench::digest(section.template get<protocol::market_set>().value()); }
        if constexpr (requires { section.template get<protocol::instrument_guid>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::instrument_guid>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::instrument_guid>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::term_code>(); }) { checksum += bench::digest(section.template get<protocol::term_code>().value()); }
        if constexpr (requires { section.template get<protocol::broken_date_term_type>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::broken_date_term_type>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::broken_date_term_type>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::repo_underlyings_group& read) {
        checksum += repo_underlyings_group_index++;
        if constexpr (requires { read.template get<protocol::underlying_symbol>(); }) { checksum += bench::digest(read.template get<protocol::underlying_symbol>().value()); }
        if constexpr (requires { read.template get<protocol::underlying_security_id_optional>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::underlying_security_id_optional>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::underlying_security_id_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::underlying_security_alt_id>(); }) { checksum += bench::digest(read.template get<protocol::underlying_security_alt_id>().value()); }
        if constexpr (requires { read.template get<protocol::underlying_security_alt_id_source>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::underlying_security_alt_id_source>().value()) != 0x0FFU ? bench::digest(read.template get<protocol::underlying_security_alt_id_source>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::underlying_financial_instrument_full_name>(); }) { checksum += bench::digest(read.template get<protocol::underlying_financial_instrument_full_name>().value()); }
        if constexpr (requires { read.template get<protocol::underlying_security_type>(); }) { checksum += bench::digest(read.template get<protocol::underlying_security_type>().value()); }
        if constexpr (requires { read.template get<protocol::underlying_country_of_issue>(); }) { checksum += bench::digest(read.template get<protocol::underlying_country_of_issue>().value()); }
        if constexpr (requires { read.template get<protocol::underlying_issuer>(); }) { checksum += bench::digest(read.template get<protocol::underlying_issuer>().value()); }
        if constexpr (requires { read.template get<protocol::underlying_max_life_time>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::underlying_max_life_time>().value()) != 0x0FFU ? bench::digest(read.template get<protocol::underlying_max_life_time>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::underlying_min_days_to_maturity>(); }) { checksum += (static_cast<std::uint16_t>(read.template get<protocol::underlying_min_days_to_maturity>().value()) != 0x0FFFFU ? bench::digest(read.template get<protocol::underlying_min_days_to_maturity>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::underlying_instrument_guid_optional>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::underlying_instrument_guid_optional>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::underlying_instrument_guid_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::underlying_maturity_date>(); }) { checksum += (static_cast<std::uint16_t>(read.template get<protocol::underlying_maturity_date>().value()) != 0x0FFFFU ? bench::digest(read.template get<protocol::underlying_maturity_date>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::repo_related_instruments_group& read) {
        checksum += repo_related_instruments_group_index++;
        if constexpr (requires { read.template get<protocol::related_security_id>(); }) { checksum += bench::digest(read.template get<protocol::related_security_id>().value()); }
        if constexpr (requires { read.template get<protocol::related_symbol>(); }) { checksum += bench::digest(read.template get<protocol::related_symbol>().value()); }
        if constexpr (requires { read.template get<protocol::related_instrument_guid>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::related_instrument_guid>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::related_instrument_guid>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::broken_dates_group& read) {
        checksum += broken_dates_group_index++;
        if constexpr (requires { read.template get<protocol::broken_date_guid>(); }) { checksum += bench::digest(read.template get<protocol::broken_date_guid>().value()); }
        if constexpr (requires { read.template get<protocol::broken_date_security_id>(); }) { checksum += bench::digest(read.template get<protocol::broken_date_security_id>().value()); }
        if constexpr (requires { read.template get<protocol::broken_date_start>(); }) { checksum += (static_cast<std::uint16_t>(read.template get<protocol::broken_date_start>().value()) != 0x0FFFFU ? bench::digest(read.template get<protocol::broken_date_start>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::broken_date_end>(); }) { checksum += (static_cast<std::uint16_t>(read.template get<protocol::broken_date_end>().value()) != 0x0FFFFU ? bench::digest(read.template get<protocol::broken_date_end>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::snapshot_refresh_top_orders&) {
    }

    void operator()(const protocol::snapshot_refresh_top_orders_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { checksum += bench::digest(section.template get<protocol::security_id>().value()); }
    }

    void operator()(const protocol::snapshot_refresh_top_orders_group& read) {
        checksum += snapshot_refresh_top_orders_group_index++;
        if constexpr (requires { read.template get<protocol::order_id>(); }) { checksum += bench::digest(read.template get<protocol::order_id>().value()); }
        if constexpr (requires { read.template get<protocol::md_order_priority>(); }) { checksum += bench::digest(read.template get<protocol::md_order_priority>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_px_ex>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_px_ex>().value()); }
        if constexpr (requires { read.template get<protocol::md_display_qty>(); }) { checksum += bench::digest(read.template get<protocol::md_display_qty>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type_book>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_type_book>().value()); }
    }

    void operator()(const protocol::security_status_workup&) {
    }

    void operator()(const protocol::security_status_workup_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::md_entry_px_optional_ex>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::md_entry_px_optional_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::md_entry_px_optional_ex>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { checksum += bench::digest(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
        if constexpr (requires { section.template get<protocol::trade_date>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::trade_date>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::trade_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::trade_link_id>(); }) { checksum += bench::digest(section.template get<protocol::trade_link_id>().value()); }
        if constexpr (requires { section.template get<protocol::workup_trading_status>(); }) { checksum += bench::digest(section.template get<protocol::workup_trading_status>().value()); }
        if constexpr (requires { section.template get<protocol::halt_reason>(); }) { checksum += bench::digest(section.template get<protocol::halt_reason>().value()); }
        if constexpr (requires { section.template get<protocol::security_trading_event>(); }) { checksum += bench::digest(section.template get<protocol::security_trading_event>().value()); }
    }

    void operator()(const protocol::security_status_workup_group& read) {
        checksum += security_status_workup_group_index++;
        if constexpr (requires { read.template get<protocol::order_id>(); }) { checksum += bench::digest(read.template get<protocol::order_id>().value()); }
        if constexpr (requires { read.template get<protocol::side>(); }) { checksum += bench::digest(read.template get<protocol::side>().value()); }
        if constexpr (requires { read.template get<protocol::aggressor_indicator>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::aggressor_indicator>().value()) != 0x0FFU ? bench::digest(read.template get<protocol::aggressor_indicator>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::snapshot_full_refresh_tcp&) {
    }

    void operator()(const protocol::snapshot_full_refresh_tcp_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { checksum += bench::digest(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::high_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::high_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::high_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::low_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::low_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::low_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::max_price_variation>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::max_price_variation>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::max_price_variation>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::snapshot_full_refresh_tcp_group& read) {
        checksum += snapshot_full_refresh_tcp_group_index++;
        if constexpr (requires { read.template get<protocol::md_entry_px_optional_ex>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::md_entry_px_optional_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::md_entry_px_optional_ex>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_entry_size_short_optional>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::md_entry_size_short_optional>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::md_entry_size_short_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::tradeable_size>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::tradeable_size>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::tradeable_size>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::number_of_orders_optional>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::number_of_orders_optional>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::number_of_orders_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_price_level_optional>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::md_price_level_optional>().value()) != 0x7FU ? bench::digest(read.template get<protocol::md_price_level_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::open_close_settl_flag>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::open_close_settl_flag>().value()) != 0x0FFU ? bench::digest(read.template get<protocol::open_close_settl_flag>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_entry_type>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_type>().value()); }
        if constexpr (requires { read.template get<protocol::trading_reference_date>(); }) { checksum += (static_cast<std::uint16_t>(read.template get<protocol::trading_reference_date>().value()) != 0x0FFFFU ? bench::digest(read.template get<protocol::trading_reference_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(read.template get<protocol::settl_price_type>().template get<protocol::final_daily>()); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(read.template get<protocol::settl_price_type>().template get<protocol::actual>()); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(read.template get<protocol::settl_price_type>().template get<protocol::rounded>()); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(read.template get<protocol::settl_price_type>().template get<protocol::intraday>()); }
        if constexpr (requires { read.template get<protocol::settl_price_type>(); }) { checksum += bench::digest(read.template get<protocol::settl_price_type>().template get<protocol::null_value>()); }
    }

    void operator()(const protocol::collateral_market_value&) {
    }

    void operator()(const protocol::collateral_market_value_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
    }

    void operator()(const protocol::collateral_market_value_group& read) {
        checksum += collateral_market_value_group_index++;
        if constexpr (requires { read.template get<protocol::underlying_security_alt_id>(); }) { checksum += bench::digest(read.template get<protocol::underlying_security_alt_id>().value()); }
        if constexpr (requires { read.template get<protocol::underlying_security_alt_id_source>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::underlying_security_alt_id_source>().value()) != 0x0FFU ? bench::digest(read.template get<protocol::underlying_security_alt_id_source>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::collateral_market_price>(); }) { checksum += bench::digest(read.template get<protocol::collateral_market_price>().value()); }
        if constexpr (requires { read.template get<protocol::dirty_price>(); }) { checksum += bench::digest(read.template get<protocol::dirty_price>().value()); }
        if constexpr (requires { read.template get<protocol::underlying_instrument_guid>(); }) { checksum += bench::digest(read.template get<protocol::underlying_instrument_guid>().value()); }
        if constexpr (requires { read.template get<protocol::md_stream_id>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::md_stream_id>().value()) != 0x0FFU ? bench::digest(read.template get<protocol::md_stream_id>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::md_instrument_definition_fx&) {
    }

    void operator()(const protocol::md_instrument_definition_fx_section_1& section) {
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
        if constexpr (requires { section.template get<protocol::tot_num_reports_optional>(); }) { checksum += (static_cast<std::uint32_t>(section.template get<protocol::tot_num_reports_optional>().value()) != 0x0FFFFFFFFU ? bench::digest(section.template get<protocol::tot_num_reports_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::security_update_action>(); }) { checksum += bench::digest(section.template get<protocol::security_update_action>().value()); }
        if constexpr (requires { section.template get<protocol::last_update_time>(); }) { checksum += bench::digest(section.template get<protocol::last_update_time>().value()); }
        if constexpr (requires { section.template get<protocol::md_security_trading_status>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::md_security_trading_status>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::md_security_trading_status>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::appl_id>(); }) { checksum += bench::digest(section.template get<protocol::appl_id>().value()); }
        if constexpr (requires { section.template get<protocol::market_segment_id>(); }) { checksum += bench::digest(section.template get<protocol::market_segment_id>().value()); }
        if constexpr (requires { section.template get<protocol::underlying_product>(); }) { checksum += bench::digest(section.template get<protocol::underlying_product>().value()); }
        if constexpr (requires { section.template get<protocol::security_exchange>(); }) { checksum += bench::digest(section.template get<protocol::security_exchange>().value()); }
        if constexpr (requires { section.template get<protocol::security_group>(); }) { checksum += bench::digest(section.template get<protocol::security_group>().value()); }
        if constexpr (requires { section.template get<protocol::asset>(); }) { checksum += bench::digest(section.template get<protocol::asset>().value()); }
        if constexpr (requires { section.template get<protocol::symbol>(); }) { checksum += bench::digest(section.template get<protocol::symbol>().value()); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { checksum += bench::digest(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::security_type>(); }) { checksum += bench::digest(section.template get<protocol::security_type>().value()); }
        if constexpr (requires { section.template get<protocol::cfi_code>(); }) { checksum += bench::digest(section.template get<protocol::cfi_code>().value()); }
        if constexpr (requires { section.template get<protocol::currency>(); }) { checksum += bench::digest(section.template get<protocol::currency>().value()); }
        if constexpr (requires { section.template get<protocol::settl_currency>(); }) { checksum += bench::digest(section.template get<protocol::settl_currency>().value()); }
        if constexpr (requires { section.template get<protocol::price_quote_currency>(); }) { checksum += bench::digest(section.template get<protocol::price_quote_currency>().value()); }
        if constexpr (requires { section.template get<protocol::match_algorithm>(); }) { checksum += bench::digest(section.template get<protocol::match_algorithm>().value()); }
        if constexpr (requires { section.template get<protocol::min_trade_vol>(); }) { checksum += bench::digest(section.template get<protocol::min_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::max_trade_vol>(); }) { checksum += bench::digest(section.template get<protocol::max_trade_vol>().value()); }
        if constexpr (requires { section.template get<protocol::min_price_increment_ex>(); }) { checksum += bench::digest(section.template get<protocol::min_price_increment_ex>().value()); }
        if constexpr (requires { section.template get<protocol::display_factor>(); }) { checksum += bench::digest(section.template get<protocol::display_factor>().value()); }
        if constexpr (requires { section.template get<protocol::price_precision>(); }) { checksum += bench::digest(section.template get<protocol::price_precision>().value()); }
        if constexpr (requires { section.template get<protocol::unit_of_measure>(); }) { checksum += bench::digest(section.template get<protocol::unit_of_measure>().value()); }
        if constexpr (requires { section.template get<protocol::unit_of_measure_qty>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::unit_of_measure_qty>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::unit_of_measure_qty>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::high_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::high_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::high_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::low_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::low_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::low_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::max_price_variation>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::max_price_variation>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::max_price_variation>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::user_defined_instrument>(); }) { checksum += bench::digest(section.template get<protocol::user_defined_instrument>().value()); }
        if constexpr (requires { section.template get<protocol::financial_instrument_full_name>(); }) { checksum += bench::digest(section.template get<protocol::financial_instrument_full_name>().value()); }
        if constexpr (requires { section.template get<protocol::fx_currency_symbol>(); }) { checksum += bench::digest(section.template get<protocol::fx_currency_symbol>().value()); }
        if constexpr (requires { section.template get<protocol::settl_type>(); }) { checksum += bench::digest(section.template get<protocol::settl_type>().value()); }
        if constexpr (requires { section.template get<protocol::intervening_days>(); }) { checksum += bench::digest(section.template get<protocol::intervening_days>().value()); }
        if constexpr (requires { section.template get<protocol::fx_benchmark_rate_fix>(); }) { checksum += bench::digest(section.template get<protocol::fx_benchmark_rate_fix>().value()); }
        if constexpr (requires { section.template get<protocol::rate_source>(); }) { checksum += bench::digest(section.template get<protocol::rate_source>().value()); }
        if constexpr (requires { section.template get<protocol::fix_rate_local_time>(); }) { checksum += bench::digest(section.template get<protocol::fix_rate_local_time>().value()); }
        if constexpr (requires { section.template get<protocol::fix_rate_local_time_zone>(); }) { checksum += bench::digest(section.template get<protocol::fix_rate_local_time_zone>().value()); }
        if constexpr (requires { section.template get<protocol::min_quote_life>(); }) { checksum += bench::digest(section.template get<protocol::min_quote_life>().value()); }
        if constexpr (requires { section.template get<protocol::max_price_discretion_offset>(); }) { checksum += bench::digest(section.template get<protocol::max_price_discretion_offset>().value()); }
        if constexpr (requires { section.template get<protocol::instrument_guid>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::instrument_guid>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::instrument_guid>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::year>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::month>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::day>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::week>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::settlement_locale>(); }) { checksum += bench::digest(section.template get<protocol::settlement_locale>().value()); }
        if constexpr (requires { section.template get<protocol::alt_min_price_increment>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::alt_min_price_increment>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::alt_min_price_increment>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::alt_min_quote_life>(); }) { checksum += (static_cast<std::uint32_t>(section.template get<protocol::alt_min_quote_life>().value()) != 0x0FFFFFFFFU ? bench::digest(section.template get<protocol::alt_min_quote_life>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::alt_price_increment_constraint>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::alt_price_increment_constraint>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::alt_price_increment_constraint>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::max_bid_ask_constraint>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::max_bid_ask_constraint>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::max_bid_ask_constraint>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::fx_lot_type_rules_group& read) {
        checksum += fx_lot_type_rules_group_index++;
        if constexpr (requires { read.template get<protocol::lot_type>(); }) { checksum += bench::digest(read.template get<protocol::lot_type>().value()); }
        if constexpr (requires { read.template get<protocol::fx_min_lot_size>(); }) { checksum += bench::digest(read.template get<protocol::fx_min_lot_size>().value()); }
    }

    void operator()(const protocol::trading_sessions_group& read) {
        checksum += trading_sessions_group_index++;
        if constexpr (requires { read.template get<protocol::trade_date>(); }) { checksum += (static_cast<std::uint16_t>(read.template get<protocol::trade_date>().value()) != 0x0FFFFU ? bench::digest(read.template get<protocol::trade_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::settl_date>(); }) { checksum += (static_cast<std::uint16_t>(read.template get<protocol::settl_date>().value()) != 0x0FFFFU ? bench::digest(read.template get<protocol::settl_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::maturity_date>(); }) { checksum += (static_cast<std::uint16_t>(read.template get<protocol::maturity_date>().value()) != 0x0FFFFU ? bench::digest(read.template get<protocol::maturity_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::security_alt_id>(); }) { checksum += bench::digest(read.template get<protocol::security_alt_id>().value()); }
    }

    void operator()(const protocol::md_incremental_refresh_book_long_qty&) {
    }

    void operator()(const protocol::md_incremental_refresh_book_long_qty_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
    }

    void operator()(const protocol::incremental_refresh_book_long_group& read) {
        checksum += incremental_refresh_book_long_group_index++;
        if constexpr (requires { read.template get<protocol::md_entry_px_optional_ex>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::md_entry_px_optional_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::md_entry_px_optional_ex>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_entry_size_optional>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::md_entry_size_optional>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::md_entry_size_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { checksum += bench::digest(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { checksum += bench::digest(read.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { read.template get<protocol::number_of_orders_optional>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::number_of_orders_optional>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::number_of_orders_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_price_level>(); }) { checksum += bench::digest(read.template get<protocol::md_price_level>().value()); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { checksum += bench::digest(read.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type_book>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_type_book>().value()); }
    }

    void operator()(const protocol::incremental_refresh_book_long_order_id_group& read) {
        checksum += incremental_refresh_book_long_order_id_group_index++;
        if constexpr (requires { read.template get<protocol::order_id>(); }) { checksum += bench::digest(read.template get<protocol::order_id>().value()); }
        if constexpr (requires { read.template get<protocol::md_order_priority_optional>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::md_order_priority_optional>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::md_order_priority_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_display_qty_optional>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::md_display_qty_optional>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::md_display_qty_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::reference_id>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::reference_id>().value()) != 0x0FFU ? bench::digest(read.template get<protocol::reference_id>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::order_update_action>(); }) { checksum += bench::digest(read.template get<protocol::order_update_action>().value()); }
    }

    void operator()(const protocol::md_incremental_refresh_trade_summary_long_qty&) {
    }

    void operator()(const protocol::md_incremental_refresh_trade_summary_long_qty_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
    }

    void operator()(const protocol::incremental_refresh_trade_summary_long_group& read) {
        checksum += incremental_refresh_trade_summary_long_group_index++;
        if constexpr (requires { read.template get<protocol::md_entry_px_ex>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_px_ex>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_size>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_size>().value()); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { checksum += bench::digest(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { checksum += bench::digest(read.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { read.template get<protocol::number_of_orders>(); }) { checksum += bench::digest(read.template get<protocol::number_of_orders>().value()); }
        if constexpr (requires { read.template get<protocol::md_trade_entry>(); }) { checksum += bench::digest(read.template get<protocol::md_trade_entry>().value()); }
        if constexpr (requires { read.template get<protocol::aggressor_side>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::aggressor_side>().value()) != 0x0FFU ? bench::digest(read.template get<protocol::aggressor_side>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { checksum += bench::digest(read.template get<protocol::md_update_action>().value()); }
    }

    void operator()(const protocol::incremental_refresh_trade_summary_long_order_id_group& read) {
        checksum += incremental_refresh_trade_summary_long_order_id_group_index++;
        if constexpr (requires { read.template get<protocol::order_id>(); }) { checksum += bench::digest(read.template get<protocol::order_id>().value()); }
        if constexpr (requires { read.template get<protocol::last_qty>(); }) { checksum += bench::digest(read.template get<protocol::last_qty>().value()); }
    }

    void operator()(const protocol::md_incremental_refresh_volume_long_qty&) {
    }

    void operator()(const protocol::md_incremental_refresh_volume_long_qty_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
    }

    void operator()(const protocol::incremental_refresh_volume_long_group& read) {
        checksum += incremental_refresh_volume_long_group_index++;
        if constexpr (requires { read.template get<protocol::md_entry_size>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_size>().value()); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { checksum += bench::digest(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { checksum += bench::digest(read.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { checksum += bench::digest(read.template get<protocol::md_update_action>().value()); }
    }

    void operator()(const protocol::md_incremental_refresh_session_statistics_long_qty&) {
    }

    void operator()(const protocol::md_incremental_refresh_session_statistics_long_qty_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
    }

    void operator()(const protocol::incremental_refresh_session_statistics_long_group& read) {
        checksum += incremental_refresh_session_statistics_long_group_index++;
        if constexpr (requires { read.template get<protocol::md_entry_px_ex>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_px_ex>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_size_optional>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::md_entry_size_optional>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::md_entry_size_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::security_id>(); }) { checksum += bench::digest(read.template get<protocol::security_id>().value()); }
        if constexpr (requires { read.template get<protocol::rpt_seq>(); }) { checksum += bench::digest(read.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { read.template get<protocol::open_close_settl_flag>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::open_close_settl_flag>().value()) != 0x0FFU ? bench::digest(read.template get<protocol::open_close_settl_flag>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_update_action>(); }) { checksum += bench::digest(read.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type_statistics>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_type_statistics>().value()); }
    }

    void operator()(const protocol::snapshot_full_refresh_tcp_long_qty&) {
    }

    void operator()(const protocol::snapshot_full_refresh_tcp_long_qty_section_1& section) {
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { checksum += bench::digest(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>()); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { checksum += bench::digest(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::high_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::high_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::high_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::low_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::low_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::low_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::max_price_variation>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::max_price_variation>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::max_price_variation>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::snapshotfull_refresh_tcp_long_group& read) {
        checksum += snapshotfull_refresh_tcp_long_group_index++;
        if constexpr (requires { read.template get<protocol::md_entry_px_optional_ex>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::md_entry_px_optional_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::md_entry_px_optional_ex>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_entry_size_optional>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::md_entry_size_optional>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::md_entry_size_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::number_of_orders_optional>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::number_of_orders_optional>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::number_of_orders_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_price_level_unsigned_optional>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::md_price_level_unsigned_optional>().value()) != 0x0FFU ? bench::digest(read.template get<protocol::md_price_level_unsigned_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::open_close_settl_flag>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::open_close_settl_flag>().value()) != 0x0FFU ? bench::digest(read.template get<protocol::open_close_settl_flag>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_entry_type>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_type>().value()); }
    }

    void operator()(const protocol::snapshot_full_refresh_long_qty&) {
    }

    void operator()(const protocol::snapshot_full_refresh_long_qty_section_1& section) {
        if constexpr (requires { section.template get<protocol::last_msg_seq_num_processed>(); }) { checksum += bench::digest(section.template get<protocol::last_msg_seq_num_processed>().value()); }
        if constexpr (requires { section.template get<protocol::tot_num_reports>(); }) { checksum += bench::digest(section.template get<protocol::tot_num_reports>().value()); }
        if constexpr (requires { section.template get<protocol::security_id>(); }) { checksum += bench::digest(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::rpt_seq>(); }) { checksum += bench::digest(section.template get<protocol::rpt_seq>().value()); }
        if constexpr (requires { section.template get<protocol::transact_time>(); }) { checksum += bench::digest(section.template get<protocol::transact_time>().value()); }
        if constexpr (requires { section.template get<protocol::last_update_time>(); }) { checksum += bench::digest(section.template get<protocol::last_update_time>().value()); }
        if constexpr (requires { section.template get<protocol::trade_date>(); }) { checksum += (static_cast<std::uint16_t>(section.template get<protocol::trade_date>().value()) != 0x0FFFFU ? bench::digest(section.template get<protocol::trade_date>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::md_security_trading_status>(); }) { checksum += (static_cast<std::uint8_t>(section.template get<protocol::md_security_trading_status>().value()) != 0x0FFU ? bench::digest(section.template get<protocol::md_security_trading_status>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::high_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::high_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::high_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::low_limit_price>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::low_limit_price>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::low_limit_price>().value()) : std::uint64_t{0}); }
        if constexpr (requires { section.template get<protocol::max_price_variation>(); }) { checksum += (static_cast<std::uint64_t>(section.template get<protocol::max_price_variation>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(section.template get<protocol::max_price_variation>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::snapshot_full_refresh_long_group& read) {
        checksum += snapshot_full_refresh_long_group_index++;
        if constexpr (requires { read.template get<protocol::md_entry_px_optional_ex>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::md_entry_px_optional_ex>().value()) != 0x7FFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::md_entry_px_optional_ex>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_entry_size_optional>(); }) { checksum += (static_cast<std::uint64_t>(read.template get<protocol::md_entry_size_optional>().value()) != 0x0FFFFFFFFFFFFFFFFULL ? bench::digest(read.template get<protocol::md_entry_size_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::number_of_orders_optional>(); }) { checksum += (static_cast<std::uint32_t>(read.template get<protocol::number_of_orders_optional>().value()) != 0x7FFFFFFFU ? bench::digest(read.template get<protocol::number_of_orders_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_price_level_unsigned_optional>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::md_price_level_unsigned_optional>().value()) != 0x0FFU ? bench::digest(read.template get<protocol::md_price_level_unsigned_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::open_close_settl_flag>(); }) { checksum += (static_cast<std::uint8_t>(read.template get<protocol::open_close_settl_flag>().value()) != 0x0FFU ? bench::digest(read.template get<protocol::open_close_settl_flag>().value()) : std::uint64_t{0}); }
        if constexpr (requires { read.template get<protocol::md_entry_type>(); }) { checksum += bench::digest(read.template get<protocol::md_entry_type>().value()); }
    }

    void operator()(const protocol::negotiate& message) {
        if constexpr (requires { message.template get<protocol::hmac_signature>(); }) { checksum += bench::digest(message.template get<protocol::hmac_signature>().value()); }
        if constexpr (requires { message.template get<protocol::access_key_id>(); }) { checksum += bench::digest(message.template get<protocol::access_key_id>().value()); }
        if constexpr (requires { message.template get<protocol::uuid>(); }) { checksum += bench::digest(message.template get<protocol::uuid>().value()); }
        if constexpr (requires { message.template get<protocol::request_timestamp>(); }) { checksum += bench::digest(message.template get<protocol::request_timestamp>().value()); }
        if constexpr (requires { message.template get<protocol::session>(); }) { checksum += bench::digest(message.template get<protocol::session>().value()); }
        if constexpr (requires { message.template get<protocol::firm>(); }) { checksum += bench::digest(message.template get<protocol::firm>().value()); }
    }

    void operator()(const protocol::negotiation_reject& message) {
        if constexpr (requires { message.template get<protocol::reason>(); }) { checksum += bench::digest(message.template get<protocol::reason>().value()); }
        if constexpr (requires { message.template get<protocol::uuid>(); }) { checksum += bench::digest(message.template get<protocol::uuid>().value()); }
        if constexpr (requires { message.template get<protocol::request_timestamp>(); }) { checksum += bench::digest(message.template get<protocol::request_timestamp>().value()); }
        if constexpr (requires { message.template get<protocol::error_codes>(); }) { checksum += bench::digest(message.template get<protocol::error_codes>().value()); }
    }

    void operator()(const protocol::negotiation_response& message) {
        if constexpr (requires { message.template get<protocol::uuid>(); }) { checksum += bench::digest(message.template get<protocol::uuid>().value()); }
        if constexpr (requires { message.template get<protocol::request_timestamp>(); }) { checksum += bench::digest(message.template get<protocol::request_timestamp>().value()); }
        if constexpr (requires { message.template get<protocol::secret_key_secure_id_expiration>(); }) { checksum += (static_cast<std::uint16_t>(message.template get<protocol::secret_key_secure_id_expiration>().value()) != 0x0FFFFU ? bench::digest(message.template get<protocol::secret_key_secure_id_expiration>().value()) : std::uint64_t{0}); }
    }

    void operator()(const protocol::terminate& message) {
        if constexpr (requires { message.template get<protocol::reason>(); }) { checksum += bench::digest(message.template get<protocol::reason>().value()); }
        if constexpr (requires { message.template get<protocol::uuid>(); }) { checksum += bench::digest(message.template get<protocol::uuid>().value()); }
        if constexpr (requires { message.template get<protocol::request_timestamp>(); }) { checksum += bench::digest(message.template get<protocol::request_timestamp>().value()); }
        if constexpr (requires { message.template get<protocol::error_codes>(); }) { checksum += bench::digest(message.template get<protocol::error_codes>().value()); }
    }

    void operator()(const protocol::market_data_request&) {
    }

    void operator()(const protocol::market_data_request_section_1& section) {
        if constexpr (requires { section.template get<protocol::md_req_id>(); }) { checksum += bench::digest(section.template get<protocol::md_req_id>().value()); }
        if constexpr (requires { section.template get<protocol::subscription_req_type>(); }) { checksum += bench::digest(section.template get<protocol::subscription_req_type>().value()); }
    }

    void operator()(const protocol::market_data_request_security_group& read) {
        checksum += market_data_request_security_group_index++;
        if constexpr (requires { read.template get<protocol::security_group>(); }) { checksum += bench::digest(read.template get<protocol::security_group>().value()); }
    }

    void operator()(const protocol::market_data_request_related_symbol_group& read) {
        checksum += market_data_request_related_symbol_group_index++;
        if constexpr (requires { read.template get<protocol::security_id>(); }) { checksum += bench::digest(read.template get<protocol::security_id>().value()); }
    }

    void operator()(const protocol::request_ack&) {
    }

    void operator()(const protocol::request_ack_section_1& section) {
        if constexpr (requires { section.template get<protocol::md_req_id>(); }) { checksum += bench::digest(section.template get<protocol::md_req_id>().value()); }
        if constexpr (requires { section.template get<protocol::subscription_req_type>(); }) { checksum += bench::digest(section.template get<protocol::subscription_req_type>().value()); }
        if constexpr (requires { section.template get<protocol::md_req_id_status>(); }) { checksum += bench::digest(section.template get<protocol::md_req_id_status>().value()); }
    }

    void operator()(const protocol::request_ack_security_group& read) {
        checksum += request_ack_security_group_index++;
        if constexpr (requires { read.template get<protocol::security_group>(); }) { checksum += bench::digest(read.template get<protocol::security_group>().value()); }
    }

    void operator()(const protocol::request_ack_related_symbol_group& read) {
        checksum += request_ack_related_symbol_group_index++;
        if constexpr (requires { read.template get<protocol::security_id>(); }) { checksum += bench::digest(read.template get<protocol::security_id>().value()); }
    }

    void operator()(const protocol::request_reject& message) {
        if constexpr (requires { message.template get<protocol::md_req_id_optional>(); }) { checksum += (static_cast<std::uint32_t>(message.template get<protocol::md_req_id_optional>().value()) != 0x0FFFFFFFFU ? bench::digest(message.template get<protocol::md_req_id_optional>().value()) : std::uint64_t{0}); }
        if constexpr (requires { message.template get<protocol::md_req_rej_reason>(); }) { checksum += bench::digest(message.template get<protocol::md_req_rej_reason>().value()); }
        if constexpr (requires { message.template get<protocol::session_text>(); }) { checksum += bench::digest(message.template get<protocol::session_text>().value()); }
    }

    void operator()(const protocol::security_list_request&) {
    }

    void operator()(const protocol::security_list_request_section_1& section) {
        if constexpr (requires { section.template get<protocol::md_req_id>(); }) { checksum += bench::digest(section.template get<protocol::md_req_id>().value()); }
        if constexpr (requires { section.template get<protocol::subscription_req_type>(); }) { checksum += bench::digest(section.template get<protocol::subscription_req_type>().value()); }
    }

    void operator()(const protocol::security_list_request_security_group& read) {
        checksum += security_list_request_security_group_index++;
        if constexpr (requires { read.template get<protocol::security_group>(); }) { checksum += bench::digest(read.template get<protocol::security_group>().value()); }
    }

    void operator()(const protocol::security_list_request_related_symbol_group& read) {
        checksum += security_list_request_related_symbol_group_index++;
        if constexpr (requires { read.template get<protocol::security_id>(); }) { checksum += bench::digest(read.template get<protocol::security_id>().value()); }
    }

    void operator()(const protocol::security_status_request&) {
    }

    void operator()(const protocol::security_status_request_section_1& section) {
        if constexpr (requires { section.template get<protocol::md_req_id>(); }) { checksum += bench::digest(section.template get<protocol::md_req_id>().value()); }
        if constexpr (requires { section.template get<protocol::subscription_req_type>(); }) { checksum += bench::digest(section.template get<protocol::subscription_req_type>().value()); }
    }

    void operator()(const protocol::security_status_request_security_group& read) {
        checksum += security_status_request_security_group_index++;
        if constexpr (requires { read.template get<protocol::security_group>(); }) { checksum += bench::digest(read.template get<protocol::security_group>().value()); }
    }

    void operator()(const protocol::security_status_request_related_symbol_group& read) {
        checksum += security_status_request_related_symbol_group_index++;
        if constexpr (requires { read.template get<protocol::security_id>(); }) { checksum += bench::digest(read.template get<protocol::security_id>().value()); }
    }
};

// The values the Tmp reading reads from one datagram, folded into a checksum. A datagram it cannot read
// is a value the model never reads, so the benchmark refuses to time it.
std::uint64_t read(const packet::Frame& frame) {
    Reader reader;

    try {
        protocol::parse_udp_packet(frame.payload, frame.payload_len, reader);
    } catch (const std::exception& error) {
        throw;
    }

    return reader.checksum;
}

}

int main(int argc, char** argv) {
    // read named through a call, as POSIX declares a read of its own
    return bench::run("Cme.Globex.Mdp3.Sbe.v1.13", "tmp", argc, argv, [](const packet::Frame& frame) { return read(frame); });
}
