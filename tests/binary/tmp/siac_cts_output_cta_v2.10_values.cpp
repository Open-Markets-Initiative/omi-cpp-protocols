// Siac.Cts.Output.Cta.v2.10 canonical values, through the Tmp header: every value the Tmp reading hands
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
#include "cpp/binary/tmp/siac/cts/output/cta/v2.10/siac_cts_output_cta_v2_10.hpp"

// Siac Cts Output Cta 2.10: the reading of its packets, through its Template Meta Programming header
namespace siac::cts::output::cta::v2_10 {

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

// Trade Message Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_trade_message_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const trade_message_type& trade_message_type_) {
    if (static_cast<bool>(tmp::rule(trade_message_type_) == 'A')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& auction_status_message_ = tmp::read<auction_status_message>(data + offset, bound - offset, handler); offset += auction_status_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(trade_message_type_) == 'C')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& trade_correction_message_ = tmp::read<trade_correction_message>(data + offset, bound - offset, handler); offset += trade_correction_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(trade_message_type_) == 'O')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& fractional_trade_correction_message_ = tmp::read<fractional_trade_correction_message>(data + offset, bound - offset, handler); offset += fractional_trade_correction_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(trade_message_type_) == 'L')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& long_trade_message_ = tmp::read<long_trade_message>(data + offset, bound - offset, handler); offset += long_trade_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(trade_message_type_) == 'R')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& fractional_long_trade_message_ = tmp::read<fractional_long_trade_message>(data + offset, bound - offset, handler); offset += fractional_long_trade_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(trade_message_type_) == 'S')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& trading_status_message_ = tmp::read<trading_status_message>(data + offset, bound - offset, handler); offset += trading_status_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(trade_message_type_) == 'T')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& short_trade_message_ = tmp::read<short_trade_message>(data + offset, bound - offset, handler); offset += short_trade_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(trade_message_type_) == 'H')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& fractional_short_trade_message_ = tmp::read<fractional_short_trade_message>(data + offset, bound - offset, handler); offset += fractional_short_trade_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(trade_message_type_) == 'X')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& trade_cancel_error_message_ = tmp::read<trade_cancel_error_message>(data + offset, bound - offset, handler); offset += trade_cancel_error_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(trade_message_type_) == 'E')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& fractional_trade_cancel_error_message_ = tmp::read<fractional_trade_cancel_error_message>(data + offset, bound - offset, handler); offset += fractional_trade_cancel_error_message::size;
        return offset;
    }
    tmp::unknown(handler, data, length);
    return length;
}

// Trade Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_trade_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& trade_message_section_1_ = tmp::read<trade_message_section_1>(data + offset, bound - offset, handler); offset += trade_message_section_1::size;
    offset += parse_trade_message_payload(data + offset, bound - offset, handler, trade_message_section_1_.template get<trade_message_type>());
    return offset;
}

// Summary Message Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_summary_message_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const summary_message_type& summary_message_type_) {
    if (static_cast<bool>(tmp::rule(summary_message_type_) == 'A')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& consolidated_start_of_day_summary_message_ = tmp::read<consolidated_start_of_day_summary_message>(data + offset, bound - offset, handler); offset += consolidated_start_of_day_summary_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(summary_message_type_) == 'B')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& participant_start_of_day_summary_message_ = tmp::read<participant_start_of_day_summary_message>(data + offset, bound - offset, handler); offset += participant_start_of_day_summary_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(summary_message_type_) == 'C')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& consolidated_end_of_day_summary_message_ = tmp::read<consolidated_end_of_day_summary_message>(data + offset, bound - offset, handler); offset += consolidated_end_of_day_summary_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(summary_message_type_) == 'T')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& fractional_consolidated_end_of_day_summary_message_ = tmp::read<fractional_consolidated_end_of_day_summary_message>(data + offset, bound - offset, handler); offset += fractional_consolidated_end_of_day_summary_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(summary_message_type_) == 'D')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& participant_end_of_day_summary_message_ = tmp::read<participant_end_of_day_summary_message>(data + offset, bound - offset, handler); offset += participant_end_of_day_summary_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(summary_message_type_) == 'P')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& fractional_participant_end_of_day_summary_message_ = tmp::read<fractional_participant_end_of_day_summary_message>(data + offset, bound - offset, handler); offset += fractional_participant_end_of_day_summary_message::size;
        return offset;
    }
    tmp::unknown(handler, data, length);
    return length;
}

// Summary Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_summary_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& summary_message_section_1_ = tmp::read<summary_message_section_1>(data + offset, bound - offset, handler); offset += summary_message_section_1::size;
    offset += parse_summary_message_payload(data + offset, bound - offset, handler, summary_message_section_1_.template get<summary_message_type>());
    return offset;
}

// Prior Day Message Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_prior_day_message_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const prior_day_message_type& prior_day_message_type_) {
    if (static_cast<bool>(tmp::rule(prior_day_message_type_) == 'C')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& prior_day_trade_correction_message_ = tmp::read<prior_day_trade_correction_message>(data + offset, bound - offset, handler); offset += prior_day_trade_correction_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(prior_day_message_type_) == 'O')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& fractional_prior_day_trade_correction_message_ = tmp::read<fractional_prior_day_trade_correction_message>(data + offset, bound - offset, handler); offset += fractional_prior_day_trade_correction_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(prior_day_message_type_) == 'T')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& prior_day_trade_message_ = tmp::read<prior_day_trade_message>(data + offset, bound - offset, handler); offset += prior_day_trade_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(prior_day_message_type_) == 'R')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& fractional_prior_day_trade_message_ = tmp::read<fractional_prior_day_trade_message>(data + offset, bound - offset, handler); offset += fractional_prior_day_trade_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(prior_day_message_type_) == 'X')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& prior_day_trade_cancel_error_message_ = tmp::read<prior_day_trade_cancel_error_message>(data + offset, bound - offset, handler); offset += prior_day_trade_cancel_error_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(prior_day_message_type_) == 'E')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& fractional_prior_day_trade_cancel_error_message_ = tmp::read<fractional_prior_day_trade_cancel_error_message>(data + offset, bound - offset, handler); offset += fractional_prior_day_trade_cancel_error_message::size;
        return offset;
    }
    tmp::unknown(handler, data, length);
    return length;
}

// Prior Day Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_prior_day_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& prior_day_message_section_1_ = tmp::read<prior_day_message_section_1>(data + offset, bound - offset, handler); offset += prior_day_message_section_1::size;
    offset += parse_prior_day_message_payload(data + offset, bound - offset, handler, prior_day_message_section_1_.template get<prior_day_message_type>());
    return offset;
}

// Fractional Approximate Adjusted Volume Market Center Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_fractional_approximate_adjusted_volume_market_center_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& fractional_approximate_adjusted_volume_market_center_message_section_1_ = tmp::read<fractional_approximate_adjusted_volume_market_center_message_section_1>(data + offset, bound - offset, handler); offset += fractional_approximate_adjusted_volume_market_center_message_section_1::size;
    tmp::call(handler, fractional_approximate_adjusted_volume_market_center_message_section_1_.template get<timestamp_1>());
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(fractional_approximate_adjusted_volume_market_center_message_section_1_.template get<number_of_participants>()));
        while (count-- > 0) {
            offset += tmp::take<fractional_participants>(data + offset, bound - offset, handler);
        }
    }
    return offset;
}

// Approximate Adjusted Volume Market Center Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_approximate_adjusted_volume_market_center_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& approximate_adjusted_volume_market_center_message_section_1_ = tmp::read<approximate_adjusted_volume_market_center_message_section_1>(data + offset, bound - offset, handler); offset += approximate_adjusted_volume_market_center_message_section_1::size;
    tmp::call(handler, approximate_adjusted_volume_market_center_message_section_1_.template get<timestamp_1>());
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(approximate_adjusted_volume_market_center_message_section_1_.template get<number_of_participants>()));
        while (count-- > 0) {
            offset += tmp::take<participants>(data + offset, bound - offset, handler);
        }
    }
    return offset;
}

// Market Status Message Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_market_status_message_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const market_status_message_type& market_status_message_type_) {
    if (static_cast<bool>(tmp::rule(market_status_message_type_) == 'K')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& market_wide_circuit_breaker_decline_level_status_message_ = tmp::read<market_wide_circuit_breaker_decline_level_status_message>(data + offset, bound - offset, handler); offset += market_wide_circuit_breaker_decline_level_status_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(market_status_message_type_) == 'L')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& market_wide_circuit_breaker_status_message_ = tmp::read<market_wide_circuit_breaker_status_message>(data + offset, bound - offset, handler); offset += market_wide_circuit_breaker_status_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(market_status_message_type_) == 'N')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_approximate_adjusted_volume_market_center_message(data + offset, bound - offset, handler);
        tmp::call(handler, approximate_adjusted_volume_market_center_message{});
        return offset;
    }
    if (static_cast<bool>(tmp::rule(market_status_message_type_) == 'V')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_fractional_approximate_adjusted_volume_market_center_message(data + offset, bound - offset, handler);
        tmp::call(handler, fractional_approximate_adjusted_volume_market_center_message{});
        return offset;
    }
    if (static_cast<bool>(tmp::rule(market_status_message_type_) == 'O')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& approximate_trades_and_total_dollar_value_message_ = tmp::read<approximate_trades_and_total_dollar_value_message>(data + offset, bound - offset, handler); offset += approximate_trades_and_total_dollar_value_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(market_status_message_type_) == 'P')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& crossing_session_summary_message_ = tmp::read<crossing_session_summary_message>(data + offset, bound - offset, handler); offset += crossing_session_summary_message::size;
        return offset;
    }
    tmp::unknown(handler, data, length);
    return length;
}

// Market Status Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_market_status_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& market_status_message_section_1_ = tmp::read<market_status_message_section_1>(data + offset, bound - offset, handler); offset += market_status_message_section_1::size;
    offset += parse_market_status_message_payload(data + offset, bound - offset, handler, market_status_message_section_1_.template get<market_status_message_type>());
    return offset;
}

// Indices Message Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_indices_message_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const indices_message_type& indices_message_type_) {
    if (static_cast<bool>(tmp::rule(indices_message_type_) == 'I')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& index_message_ = tmp::read<index_message>(data + offset, bound - offset, handler); offset += index_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(indices_message_type_) == 'Q')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& bid_and_offer_index_message_ = tmp::read<bid_and_offer_index_message>(data + offset, bound - offset, handler); offset += bid_and_offer_index_message::size;
        return offset;
    }
    tmp::unknown(handler, data, length);
    return length;
}

// Indices Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_indices_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& indices_message_section_1_ = tmp::read<indices_message_section_1>(data + offset, bound - offset, handler); offset += indices_message_section_1::size;
    offset += parse_indices_message_payload(data + offset, bound - offset, handler, indices_message_section_1_.template get<indices_message_type>());
    return offset;
}

// Control Message Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_control_message_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const control_message_type& control_message_type_) {
    if (static_cast<bool>(tmp::rule(control_message_type_) == 'A')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& start_of_day_message_ = tmp::read<start_of_day_message>(data + offset, bound - offset, handler); offset += start_of_day_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(control_message_type_) == 'L')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& reset_block_sequence_number_message_ = tmp::read<reset_block_sequence_number_message>(data + offset, bound - offset, handler); offset += reset_block_sequence_number_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(control_message_type_) == 'P')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& disaster_recovery_data_center_activation_message_ = tmp::read<disaster_recovery_data_center_activation_message>(data + offset, bound - offset, handler); offset += disaster_recovery_data_center_activation_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(control_message_type_) == 'T')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& line_integrity_message_ = tmp::read<line_integrity_message>(data + offset, bound - offset, handler); offset += line_integrity_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(control_message_type_) == 'Z')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& end_of_day_message_ = tmp::read<end_of_day_message>(data + offset, bound - offset, handler); offset += end_of_day_message::size;
        return offset;
    }
    tmp::unknown(handler, data, length);
    return length;
}

// Control Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_control_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& control_message_section_1_ = tmp::read<control_message_section_1>(data + offset, bound - offset, handler); offset += control_message_section_1::size;
    offset += parse_control_message_payload(data + offset, bound - offset, handler, control_message_section_1_.template get<control_message_type>());
    return offset;
}

// Administrative Message Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_administrative_message_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const administrative_message_type& administrative_message_type_) {
    if (static_cast<bool>(tmp::rule(administrative_message_type_) == 'A')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& start_of_end_of_day_summary_message_ = tmp::read<start_of_end_of_day_summary_message>(data + offset, bound - offset, handler); offset += start_of_end_of_day_summary_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(administrative_message_type_) == 'B')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& end_of_end_of_day_summary_message_ = tmp::read<end_of_end_of_day_summary_message>(data + offset, bound - offset, handler); offset += end_of_end_of_day_summary_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(administrative_message_type_) == 'C')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& start_of_start_of_day_summary_message_ = tmp::read<start_of_start_of_day_summary_message>(data + offset, bound - offset, handler); offset += start_of_start_of_day_summary_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(administrative_message_type_) == 'D')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& end_of_start_of_day_summary_message_ = tmp::read<end_of_start_of_day_summary_message>(data + offset, bound - offset, handler); offset += end_of_start_of_day_summary_message::size;
        return offset;
    }
    tmp::unknown(handler, data, length);
    return length;
}

// Administrative Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_administrative_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& administrative_message_section_1_ = tmp::read<administrative_message_section_1>(data + offset, bound - offset, handler); offset += administrative_message_section_1::size;
    offset += parse_administrative_message_payload(data + offset, bound - offset, handler, administrative_message_section_1_.template get<administrative_message_type>());
    return offset;
}

// Category Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_category_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const message_category& message_category_) {
    if (static_cast<bool>(tmp::rule(message_category_) == 'A')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_administrative_message(data + offset, bound - offset, handler);
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_category_) == 'C')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_control_message(data + offset, bound - offset, handler);
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_category_) == 'I')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_indices_message(data + offset, bound - offset, handler);
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_category_) == 'M')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_market_status_message(data + offset, bound - offset, handler);
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_category_) == 'P')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_prior_day_message(data + offset, bound - offset, handler);
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_category_) == 'S')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_summary_message(data + offset, bound - offset, handler);
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_category_) == 'T')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_trade_message(data + offset, bound - offset, handler);
        return offset;
    }
    tmp::unknown(handler, data, length);
    return length;
}

// Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    std::size_t bound = length;
    [[maybe_unused]] const auto& message_section_1_ = tmp::read<message_section_1>(data + offset, bound - offset, handler); offset += message_section_1::size;
    bound = static_cast<std::size_t>(tmp::rule(message_section_1_.template get<message_length>()));
    tmp::require(bound, length);
    offset += parse_category_payload(data + offset, bound - offset, handler, message_section_1_.template get<message_category>());
    return bound;
}

// Packet: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_packet([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& block_header_ = tmp::read<block_header>(data + offset, bound - offset, handler); offset += block_header::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(block_header_.template get<messages_in_block>()));
        while (count-- > 0) {
            offset += parse_message(data + offset, bound - offset, handler);
        }
    }
    [[maybe_unused]] const block_pad_byte* block_pad_byte_at = nullptr;
    if (static_cast<bool>((offset % 2 != 0))) {
        block_pad_byte_at = &tmp::read<block_pad_byte>(data + offset, bound - offset, handler); offset += block_pad_byte::size;
    }
    return offset;
}


} // namespace siac::cts::output::cta::v2_10

namespace protocol = ::siac::cts::output::cta::v2_10;

namespace {

// The handler the reading hands each type laid over a datagram's bytes to
struct Reader {
    canonical::Listing values;
    std::size_t index = 0;
    std::string entry;
    std::size_t participants_index = 0;
    std::size_t fractional_participants_index = 0;

    // a type this test prints no values of
    template <typename T>
    void operator()(const T&) {}

    void operator()(const protocol::block_header& header) {
        if constexpr (requires { header.template get<protocol::version>(); }) { values["packet.blockheader.version"] = canonical::number(header.template get<protocol::version>().value()); }
        if constexpr (requires { header.template get<protocol::block_size>(); }) { values["packet.blockheader.blocksize"] = canonical::number(header.template get<protocol::block_size>().value()); }
        if constexpr (requires { header.template get<protocol::data_feed_indicator>(); }) { values["packet.blockheader.datafeedindicator"] = canonical::text(canonical::character(header.template get<protocol::data_feed_indicator>().value())); }
        if constexpr (requires { header.template get<protocol::retransmission_indicator>(); }) { values["packet.blockheader.retransmissionindicator"] = canonical::text(canonical::character(header.template get<protocol::retransmission_indicator>().value())); }
        if constexpr (requires { header.template get<protocol::block_sequence_number>(); }) { values["packet.blockheader.blocksequencenumber"] = canonical::number(header.template get<protocol::block_sequence_number>().value()); }
        if constexpr (requires { header.template get<protocol::messages_in_block>(); }) { values["packet.blockheader.messagesinblock"] = canonical::number(header.template get<protocol::messages_in_block>().value()); }
        if constexpr (requires { header.template get<protocol::sip_block_timestamp>().template get<protocol::seconds>(); }) { values["packet.blockheader.sipblocktimestamp.seconds"] = canonical::number(header.template get<protocol::sip_block_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { header.template get<protocol::sip_block_timestamp>().template get<protocol::nanoseconds>(); }) { values["packet.blockheader.sipblocktimestamp.nanoseconds"] = canonical::number(header.template get<protocol::sip_block_timestamp>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { header.template get<protocol::block_checksum>(); }) { values["packet.blockheader.blockchecksum"] = canonical::number(header.template get<protocol::block_checksum>().value()); }
    }

    void operator()(const protocol::administrative_message&) {
        values[entry + ".categorypayload"] = "packet.message.categorypayload.administrativemessage";
    }

    void operator()(const protocol::control_message&) {
        values[entry + ".categorypayload"] = "packet.message.categorypayload.controlmessage";
    }

    void operator()(const protocol::indices_message&) {
        values[entry + ".categorypayload"] = "packet.message.categorypayload.indicesmessage";
    }

    void operator()(const protocol::market_status_message&) {
        values[entry + ".categorypayload"] = "packet.message.categorypayload.marketstatusmessage";
    }

    void operator()(const protocol::prior_day_message&) {
        values[entry + ".categorypayload"] = "packet.message.categorypayload.priordaymessage";
    }

    void operator()(const protocol::summary_message&) {
        values[entry + ".categorypayload"] = "packet.message.categorypayload.summarymessage";
    }

    void operator()(const protocol::trade_message&) {
        values[entry + ".categorypayload"] = "packet.message.categorypayload.trademessage";
    }

    void operator()(const protocol::message_section_1& section) {
        entry = "packet.message[" + std::to_string(index++) + "]";
        participants_index = 0;
        fractional_participants_index = 0;
        if constexpr (requires { section.template get<protocol::message_length>(); }) { values[entry + ".messagelength"] = canonical::number(section.template get<protocol::message_length>().value()); }
        if constexpr (requires { section.template get<protocol::message_category>(); }) { values[entry + ".messagecategory"] = canonical::text(canonical::character(section.template get<protocol::message_category>().value())); }
    }

    void operator()(const protocol::administrative_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::administrative_message_type>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagetype"] = canonical::text(canonical::character(section.template get<protocol::administrative_message_type>().value())); }
    }

    void operator()(const protocol::start_of_end_of_day_summary_message& message) {
        values[entry + ".categorypayload.administrativemessage.administrativemessagepayload"] = "packet.message.categorypayload.administrativemessage.administrativemessagepayload.startofendofdaysummarymessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.startofendofdaysummarymessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.startofendofdaysummarymessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.startofendofdaysummarymessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.startofendofdaysummarymessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.startofendofdaysummarymessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.startofendofdaysummarymessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::end_of_end_of_day_summary_message& message) {
        values[entry + ".categorypayload.administrativemessage.administrativemessagepayload"] = "packet.message.categorypayload.administrativemessage.administrativemessagepayload.endofendofdaysummarymessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.endofendofdaysummarymessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.endofendofdaysummarymessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.endofendofdaysummarymessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.endofendofdaysummarymessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.endofendofdaysummarymessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.endofendofdaysummarymessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::start_of_start_of_day_summary_message& message) {
        values[entry + ".categorypayload.administrativemessage.administrativemessagepayload"] = "packet.message.categorypayload.administrativemessage.administrativemessagepayload.startofstartofdaysummarymessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.startofstartofdaysummarymessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.startofstartofdaysummarymessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.startofstartofdaysummarymessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.startofstartofdaysummarymessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.startofstartofdaysummarymessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.startofstartofdaysummarymessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::end_of_start_of_day_summary_message& message) {
        values[entry + ".categorypayload.administrativemessage.administrativemessagepayload"] = "packet.message.categorypayload.administrativemessage.administrativemessagepayload.endofstartofdaysummarymessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.endofstartofdaysummarymessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.endofstartofdaysummarymessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.endofstartofdaysummarymessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.endofstartofdaysummarymessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.endofstartofdaysummarymessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.endofstartofdaysummarymessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::control_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::control_message_type>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagetype"] = canonical::text(canonical::character(section.template get<protocol::control_message_type>().value())); }
    }

    void operator()(const protocol::start_of_day_message& message) {
        values[entry + ".categorypayload.controlmessage.controlmessagepayload"] = "packet.message.categorypayload.controlmessage.controlmessagepayload.startofdaymessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startofdaymessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startofdaymessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startofdaymessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startofdaymessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startofdaymessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startofdaymessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::reset_block_sequence_number_message& message) {
        values[entry + ".categorypayload.controlmessage.controlmessagepayload"] = "packet.message.categorypayload.controlmessage.controlmessagepayload.resetblocksequencenumbermessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.resetblocksequencenumbermessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.resetblocksequencenumbermessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.resetblocksequencenumbermessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.resetblocksequencenumbermessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.resetblocksequencenumbermessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.resetblocksequencenumbermessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::disaster_recovery_data_center_activation_message& message) {
        values[entry + ".categorypayload.controlmessage.controlmessagepayload"] = "packet.message.categorypayload.controlmessage.controlmessagepayload.disasterrecoverydatacenteractivationmessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.disasterrecoverydatacenteractivationmessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.disasterrecoverydatacenteractivationmessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.disasterrecoverydatacenteractivationmessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.disasterrecoverydatacenteractivationmessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.disasterrecoverydatacenteractivationmessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.disasterrecoverydatacenteractivationmessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::line_integrity_message& message) {
        values[entry + ".categorypayload.controlmessage.controlmessagepayload"] = "packet.message.categorypayload.controlmessage.controlmessagepayload.lineintegritymessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.lineintegritymessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.lineintegritymessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.lineintegritymessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.lineintegritymessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.lineintegritymessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.lineintegritymessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::end_of_day_message& message) {
        values[entry + ".categorypayload.controlmessage.controlmessagepayload"] = "packet.message.categorypayload.controlmessage.controlmessagepayload.endofdaymessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endofdaymessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endofdaymessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endofdaymessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endofdaymessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endofdaymessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endofdaymessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::indices_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::indices_message_type>(); }) { values[entry + ".categorypayload.indicesmessage.indicesmessagetype"] = canonical::text(canonical::character(section.template get<protocol::indices_message_type>().value())); }
    }

    void operator()(const protocol::index_message& message) {
        values[entry + ".categorypayload.indicesmessage.indicesmessagepayload"] = "packet.message.categorypayload.indicesmessage.indicesmessagepayload.indexmessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.indicesmessage.indicesmessagepayload.indexmessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.indicesmessage.indicesmessagepayload.indexmessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.indicesmessage.indicesmessagepayload.indexmessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.indicesmessage.indicesmessagepayload.indexmessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.indicesmessage.indicesmessagepayload.indexmessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.indicesmessage.indicesmessagepayload.indexmessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::index_symbol>(); }) { values[entry + ".categorypayload.indicesmessage.indicesmessagepayload.indexmessage.indexsymbol"] = canonical::text(std::string(message.template get<protocol::index_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::index_value>(); }) { values[entry + ".categorypayload.indicesmessage.indicesmessagepayload.indexmessage.indexvalue"] = canonical::scaled(message.template get<protocol::index_value>().value(), -6); }
    }

    void operator()(const protocol::bid_and_offer_index_message& message) {
        values[entry + ".categorypayload.indicesmessage.indicesmessagepayload"] = "packet.message.categorypayload.indicesmessage.indicesmessagepayload.bidandofferindexmessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.indicesmessage.indicesmessagepayload.bidandofferindexmessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.indicesmessage.indicesmessagepayload.bidandofferindexmessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.indicesmessage.indicesmessagepayload.bidandofferindexmessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.indicesmessage.indicesmessagepayload.bidandofferindexmessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.indicesmessage.indicesmessagepayload.bidandofferindexmessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.indicesmessage.indicesmessagepayload.bidandofferindexmessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::index_symbol>(); }) { values[entry + ".categorypayload.indicesmessage.indicesmessagepayload.bidandofferindexmessage.indexsymbol"] = canonical::text(std::string(message.template get<protocol::index_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::bid_index_value>(); }) { values[entry + ".categorypayload.indicesmessage.indicesmessagepayload.bidandofferindexmessage.bidindexvalue"] = canonical::scaled(message.template get<protocol::bid_index_value>().value(), -6); }
        if constexpr (requires { message.template get<protocol::offer_index_value>(); }) { values[entry + ".categorypayload.indicesmessage.indicesmessagepayload.bidandofferindexmessage.offerindexvalue"] = canonical::scaled(message.template get<protocol::offer_index_value>().value(), -6); }
    }

    void operator()(const protocol::market_status_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::market_status_message_type>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagetype"] = canonical::text(canonical::character(section.template get<protocol::market_status_message_type>().value())); }
    }

    void operator()(const protocol::market_wide_circuit_breaker_decline_level_status_message& message) {
        values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload"] = "packet.message.categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerdeclinelevelstatusmessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerdeclinelevelstatusmessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerdeclinelevelstatusmessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerdeclinelevelstatusmessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerdeclinelevelstatusmessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerdeclinelevelstatusmessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerdeclinelevelstatusmessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::mwcb_level_1>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerdeclinelevelstatusmessage.mwcblevel1"] = canonical::scaled(message.template get<protocol::mwcb_level_1>().value(), -6); }
        if constexpr (requires { message.template get<protocol::mwcb_level_2>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerdeclinelevelstatusmessage.mwcblevel2"] = canonical::scaled(message.template get<protocol::mwcb_level_2>().value(), -6); }
        if constexpr (requires { message.template get<protocol::mwcb_level_3>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerdeclinelevelstatusmessage.mwcblevel3"] = canonical::scaled(message.template get<protocol::mwcb_level_3>().value(), -6); }
    }

    void operator()(const protocol::market_wide_circuit_breaker_status_message& message) {
        values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload"] = "packet.message.categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerstatusmessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerstatusmessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerstatusmessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerstatusmessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerstatusmessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerstatusmessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerstatusmessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::market_wide_circuit_breaker_level_indicator>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerstatusmessage.marketwidecircuitbreakerlevelindicator"] = canonical::text(canonical::character(message.template get<protocol::market_wide_circuit_breaker_level_indicator>().value())); }
    }

    void operator()(const protocol::approximate_adjusted_volume_market_center_message&) {
        values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload"] = "packet.message.categorypayload.marketstatusmessage.marketstatusmessagepayload.approximateadjustedvolumemarketcentermessage";
    }

    void operator()(const protocol::approximate_adjusted_volume_market_center_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.approximateadjustedvolumemarketcentermessage.participantid"] = canonical::text(canonical::character(section.template get<protocol::participant_id>().value())); }
        if constexpr (requires { section.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.approximateadjustedvolumemarketcentermessage.timestamp1.seconds"] = canonical::number(section.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { section.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.approximateadjustedvolumemarketcentermessage.timestamp1.nanoseconds"] = canonical::number(section.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { section.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.approximateadjustedvolumemarketcentermessage.messageid"] = canonical::number(section.template get<protocol::message_id>().value()); }
        if constexpr (requires { section.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.approximateadjustedvolumemarketcentermessage.transactionid"] = canonical::number(section.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { section.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.approximateadjustedvolumemarketcentermessage.participantreferencenumber"] = canonical::number(section.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { section.template get<protocol::number_of_participants>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.approximateadjustedvolumemarketcentermessage.numberofparticipants"] = canonical::number(section.template get<protocol::number_of_participants>().value()); }
    }

    void operator()(const protocol::participants& read) {
        const std::string participants_at = std::string{entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.approximateadjustedvolumemarketcentermessage.participants"} + "[" + std::to_string(participants_index++) + "]";
        if constexpr (requires { read.template get<protocol::participant_id>(); }) { values[participants_at + ".participantid"] = canonical::text(canonical::character(read.template get<protocol::participant_id>().value())); }
        if constexpr (requires { read.template get<protocol::trade_total_volume>(); }) { values[participants_at + ".tradetotalvolume"] = canonical::number(read.template get<protocol::trade_total_volume>().value()); }
    }

    void operator()(const protocol::fractional_approximate_adjusted_volume_market_center_message&) {
        values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload"] = "packet.message.categorypayload.marketstatusmessage.marketstatusmessagepayload.fractionalapproximateadjustedvolumemarketcentermessage";
    }

    void operator()(const protocol::fractional_approximate_adjusted_volume_market_center_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.fractionalapproximateadjustedvolumemarketcentermessage.participantid"] = canonical::text(canonical::character(section.template get<protocol::participant_id>().value())); }
        if constexpr (requires { section.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.fractionalapproximateadjustedvolumemarketcentermessage.timestamp1.seconds"] = canonical::number(section.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { section.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.fractionalapproximateadjustedvolumemarketcentermessage.timestamp1.nanoseconds"] = canonical::number(section.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { section.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.fractionalapproximateadjustedvolumemarketcentermessage.messageid"] = canonical::number(section.template get<protocol::message_id>().value()); }
        if constexpr (requires { section.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.fractionalapproximateadjustedvolumemarketcentermessage.transactionid"] = canonical::number(section.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { section.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.fractionalapproximateadjustedvolumemarketcentermessage.participantreferencenumber"] = canonical::number(section.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { section.template get<protocol::number_of_participants>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.fractionalapproximateadjustedvolumemarketcentermessage.numberofparticipants"] = canonical::number(section.template get<protocol::number_of_participants>().value()); }
    }

    void operator()(const protocol::fractional_participants& read) {
        const std::string fractional_participants_at = std::string{entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.fractionalapproximateadjustedvolumemarketcentermessage.fractionalparticipants"} + "[" + std::to_string(fractional_participants_index++) + "]";
        if constexpr (requires { read.template get<protocol::participant_id>(); }) { values[fractional_participants_at + ".participantid"] = canonical::text(canonical::character(read.template get<protocol::participant_id>().value())); }
        if constexpr (requires { read.template get<protocol::fractional_trade_total_volume>(); }) { values[fractional_participants_at + ".fractionaltradetotalvolume"] = canonical::scaled(read.template get<protocol::fractional_trade_total_volume>().value(), -6); }
    }

    void operator()(const protocol::approximate_trades_and_total_dollar_value_message& message) {
        values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload"] = "packet.message.categorypayload.marketstatusmessage.marketstatusmessagepayload.approximatetradesandtotaldollarvaluemessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.approximatetradesandtotaldollarvaluemessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.approximatetradesandtotaldollarvaluemessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.approximatetradesandtotaldollarvaluemessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.approximatetradesandtotaldollarvaluemessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.approximatetradesandtotaldollarvaluemessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.approximatetradesandtotaldollarvaluemessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::total_trades>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.approximatetradesandtotaldollarvaluemessage.totaltrades"] = canonical::number(message.template get<protocol::total_trades>().value()); }
        if constexpr (requires { message.template get<protocol::dollar_value>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.approximatetradesandtotaldollarvaluemessage.dollarvalue"] = canonical::scaled(message.template get<protocol::dollar_value>().value(), -6); }
    }

    void operator()(const protocol::crossing_session_summary_message& message) {
        values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload"] = "packet.message.categorypayload.marketstatusmessage.marketstatusmessagepayload.crossingsessionsummarymessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.crossingsessionsummarymessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.crossingsessionsummarymessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.crossingsessionsummarymessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.crossingsessionsummarymessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.crossingsessionsummarymessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.crossingsessionsummarymessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::crossing_session_i_total_trades_volume>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.crossingsessionsummarymessage.crossingsessionitotaltradesvolume"] = canonical::number(message.template get<protocol::crossing_session_i_total_trades_volume>().value()); }
        if constexpr (requires { message.template get<protocol::crossing_session_ii_dollar_value>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.crossingsessionsummarymessage.crossingsessioniidollarvalue"] = canonical::scaled(message.template get<protocol::crossing_session_ii_dollar_value>().value(), -6); }
        if constexpr (requires { message.template get<protocol::crossing_session_ii_total_trades_volume>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.crossingsessionsummarymessage.crossingsessioniitotaltradesvolume"] = canonical::number(message.template get<protocol::crossing_session_ii_total_trades_volume>().value()); }
    }

    void operator()(const protocol::prior_day_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::prior_day_message_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagetype"] = canonical::text(canonical::character(section.template get<protocol::prior_day_message_type>().value())); }
    }

    void operator()(const protocol::prior_day_trade_correction_message& message) {
        values[entry + ".categorypayload.priordaymessage.priordaymessagepayload"] = "packet.message.categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::settlement_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordaycorrectedtrade.saleconditions.settlementtype"] = canonical::text(canonical::character(message.template get<protocol::prior_day_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::settlement_type>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordaycorrectedtrade.saleconditions.tradethroughexemptreason"] = canonical::text(canonical::character(message.template get<protocol::prior_day_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordaycorrectedtrade.saleconditions.extendedhoursorsequencetype"] = canonical::text(canonical::character(message.template get<protocol::prior_day_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordaycorrectedtrade.saleconditions.srotradedetail"] = canonical::text(canonical::character(message.template get<protocol::prior_day_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_corrected_trade>().template get<protocol::trade_price>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordaycorrectedtrade.tradeprice"] = canonical::scaled(message.template get<protocol::prior_day_corrected_trade>().template get<protocol::trade_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::prior_day_corrected_trade>().template get<protocol::trade_volume>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordaycorrectedtrade.tradevolume"] = canonical::number(message.template get<protocol::prior_day_corrected_trade>().template get<protocol::trade_volume>().value()); }
        if constexpr (requires { message.template get<protocol::prior_day_corrected_trade>().template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordaycorrectedtrade.sellerssaledays"] = canonical::number(message.template get<protocol::prior_day_corrected_trade>().template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::prior_day_corrected_trade>().template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordaycorrectedtrade.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::prior_day_corrected_trade>().template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_corrected_trade>().template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordaycorrectedtrade.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::prior_day_corrected_trade>().template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_corrected_trade>().template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordaycorrectedtrade.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::prior_day_corrected_trade>().template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_corrected_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordaycorrectedtrade.priordaytradedateandtime.seconds"] = canonical::number(message.template get<protocol::prior_day_corrected_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::prior_day_corrected_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordaycorrectedtrade.priordaytradedateandtime.nanoseconds"] = canonical::number(message.template get<protocol::prior_day_corrected_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::trade_reporting_facility_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.tradereportingfacilityid"] = canonical::text(canonical::character(message.template get<protocol::trade_reporting_facility_id>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_original_trade>().template get<protocol::sale_conditions>().template get<protocol::settlement_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordayoriginaltrade.saleconditions.settlementtype"] = canonical::text(canonical::character(message.template get<protocol::prior_day_original_trade>().template get<protocol::sale_conditions>().template get<protocol::settlement_type>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_original_trade>().template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordayoriginaltrade.saleconditions.tradethroughexemptreason"] = canonical::text(canonical::character(message.template get<protocol::prior_day_original_trade>().template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_original_trade>().template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordayoriginaltrade.saleconditions.extendedhoursorsequencetype"] = canonical::text(canonical::character(message.template get<protocol::prior_day_original_trade>().template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_original_trade>().template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordayoriginaltrade.saleconditions.srotradedetail"] = canonical::text(canonical::character(message.template get<protocol::prior_day_original_trade>().template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_original_trade>().template get<protocol::trade_price>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordayoriginaltrade.tradeprice"] = canonical::scaled(message.template get<protocol::prior_day_original_trade>().template get<protocol::trade_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::prior_day_original_trade>().template get<protocol::trade_volume>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordayoriginaltrade.tradevolume"] = canonical::number(message.template get<protocol::prior_day_original_trade>().template get<protocol::trade_volume>().value()); }
        if constexpr (requires { message.template get<protocol::prior_day_original_trade>().template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordayoriginaltrade.sellerssaledays"] = canonical::number(message.template get<protocol::prior_day_original_trade>().template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::prior_day_original_trade>().template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordayoriginaltrade.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::prior_day_original_trade>().template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_original_trade>().template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordayoriginaltrade.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::prior_day_original_trade>().template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_original_trade>().template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordayoriginaltrade.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::prior_day_original_trade>().template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_original_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordayoriginaltrade.priordaytradedateandtime.seconds"] = canonical::number(message.template get<protocol::prior_day_original_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::prior_day_original_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.priordayoriginaltrade.priordaytradedateandtime.nanoseconds"] = canonical::number(message.template get<protocol::prior_day_original_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>().value()); }
    }

    void operator()(const protocol::fractional_prior_day_trade_correction_message& message) {
        values[entry + ".categorypayload.priordaymessage.priordaymessagepayload"] = "packet.message.categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::settlement_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordaycorrectedtrade.saleconditions.settlementtype"] = canonical::text(canonical::character(message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::settlement_type>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordaycorrectedtrade.saleconditions.tradethroughexemptreason"] = canonical::text(canonical::character(message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordaycorrectedtrade.saleconditions.extendedhoursorsequencetype"] = canonical::text(canonical::character(message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordaycorrectedtrade.saleconditions.srotradedetail"] = canonical::text(canonical::character(message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::trade_price>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordaycorrectedtrade.tradeprice"] = canonical::scaled(message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::trade_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::fractional_trade_volume>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordaycorrectedtrade.fractionaltradevolume"] = canonical::scaled(message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::fractional_trade_volume>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordaycorrectedtrade.sellerssaledays"] = canonical::number(message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordaycorrectedtrade.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordaycorrectedtrade.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordaycorrectedtrade.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordaycorrectedtrade.priordaytradedateandtime.seconds"] = canonical::number(message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordaycorrectedtrade.priordaytradedateandtime.nanoseconds"] = canonical::number(message.template get<protocol::fractional_prior_day_corrected_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::trade_reporting_facility_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.tradereportingfacilityid"] = canonical::text(canonical::character(message.template get<protocol::trade_reporting_facility_id>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::sale_conditions>().template get<protocol::settlement_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordayoriginaltrade.saleconditions.settlementtype"] = canonical::text(canonical::character(message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::sale_conditions>().template get<protocol::settlement_type>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordayoriginaltrade.saleconditions.tradethroughexemptreason"] = canonical::text(canonical::character(message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordayoriginaltrade.saleconditions.extendedhoursorsequencetype"] = canonical::text(canonical::character(message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordayoriginaltrade.saleconditions.srotradedetail"] = canonical::text(canonical::character(message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::trade_price>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordayoriginaltrade.tradeprice"] = canonical::scaled(message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::trade_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::fractional_trade_volume>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordayoriginaltrade.fractionaltradevolume"] = canonical::scaled(message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::fractional_trade_volume>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordayoriginaltrade.sellerssaledays"] = canonical::number(message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordayoriginaltrade.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordayoriginaltrade.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordayoriginaltrade.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordayoriginaltrade.priordaytradedateandtime.seconds"] = canonical::number(message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecorrectionmessage.fractionalpriordayoriginaltrade.priordaytradedateandtime.nanoseconds"] = canonical::number(message.template get<protocol::fractional_prior_day_original_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>().value()); }
    }

    void operator()(const protocol::prior_day_trade_message& message) {
        values[entry + ".categorypayload.priordaymessage.priordaymessagepayload"] = "packet.message.categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::settlement_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.saleconditions.settlementtype"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::settlement_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.saleconditions.tradethroughexemptreason"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.saleconditions.extendedhoursorsequencetype"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.saleconditions.srotradedetail"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>().value())); }
        if constexpr (requires { message.template get<protocol::trade_price>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.tradeprice"] = canonical::scaled(message.template get<protocol::trade_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::trade_volume>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.tradevolume"] = canonical::number(message.template get<protocol::trade_volume>().value()); }
        if constexpr (requires { message.template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.sellerssaledays"] = canonical::number(message.template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::trade_reporting_facility_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.tradereportingfacilityid"] = canonical::text(canonical::character(message.template get<protocol::trade_reporting_facility_id>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.priordaytradedateandtime.seconds"] = canonical::number(message.template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.priordaytradedateandtime.nanoseconds"] = canonical::number(message.template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>().value()); }
    }

    void operator()(const protocol::fractional_prior_day_trade_message& message) {
        values[entry + ".categorypayload.priordaymessage.priordaymessagepayload"] = "packet.message.categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::settlement_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.saleconditions.settlementtype"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::settlement_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.saleconditions.tradethroughexemptreason"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.saleconditions.extendedhoursorsequencetype"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.saleconditions.srotradedetail"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>().value())); }
        if constexpr (requires { message.template get<protocol::trade_price>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.tradeprice"] = canonical::scaled(message.template get<protocol::trade_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_trade_volume>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.fractionaltradevolume"] = canonical::scaled(message.template get<protocol::fractional_trade_volume>().value(), -6); }
        if constexpr (requires { message.template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.sellerssaledays"] = canonical::number(message.template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::trade_reporting_facility_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.tradereportingfacilityid"] = canonical::text(canonical::character(message.template get<protocol::trade_reporting_facility_id>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.priordaytradedateandtime.seconds"] = canonical::number(message.template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytrademessage.priordaytradedateandtime.nanoseconds"] = canonical::number(message.template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>().value()); }
    }

    void operator()(const protocol::prior_day_trade_cancel_error_message& message) {
        values[entry + ".categorypayload.priordaymessage.priordaymessagepayload"] = "packet.message.categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::settlement_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.saleconditions.settlementtype"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::settlement_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.saleconditions.tradethroughexemptreason"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.saleconditions.extendedhoursorsequencetype"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.saleconditions.srotradedetail"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>().value())); }
        if constexpr (requires { message.template get<protocol::trade_price>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.tradeprice"] = canonical::scaled(message.template get<protocol::trade_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::trade_volume>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.tradevolume"] = canonical::number(message.template get<protocol::trade_volume>().value()); }
        if constexpr (requires { message.template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.sellerssaledays"] = canonical::number(message.template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::trade_reporting_facility_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.tradereportingfacilityid"] = canonical::text(canonical::character(message.template get<protocol::trade_reporting_facility_id>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.priordaytradedateandtime.seconds"] = canonical::number(message.template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.priordaytradedateandtime.nanoseconds"] = canonical::number(message.template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::cancel_error_action>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.cancelerroraction"] = canonical::text(canonical::character(message.template get<protocol::cancel_error_action>().value())); }
    }

    void operator()(const protocol::fractional_prior_day_trade_cancel_error_message& message) {
        values[entry + ".categorypayload.priordaymessage.priordaymessagepayload"] = "packet.message.categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::settlement_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.saleconditions.settlementtype"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::settlement_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.saleconditions.tradethroughexemptreason"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.saleconditions.extendedhoursorsequencetype"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.saleconditions.srotradedetail"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>().value())); }
        if constexpr (requires { message.template get<protocol::trade_price>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.tradeprice"] = canonical::scaled(message.template get<protocol::trade_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_trade_volume>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.fractionaltradevolume"] = canonical::scaled(message.template get<protocol::fractional_trade_volume>().value(), -6); }
        if constexpr (requires { message.template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.sellerssaledays"] = canonical::number(message.template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::trade_reporting_facility_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.tradereportingfacilityid"] = canonical::text(canonical::character(message.template get<protocol::trade_reporting_facility_id>().value())); }
        if constexpr (requires { message.template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.priordaytradedateandtime.seconds"] = canonical::number(message.template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.priordaytradedateandtime.nanoseconds"] = canonical::number(message.template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::cancel_error_action>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.fractionalpriordaytradecancelerrormessage.cancelerroraction"] = canonical::text(canonical::character(message.template get<protocol::cancel_error_action>().value())); }
    }

    void operator()(const protocol::summary_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::summary_message_type>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagetype"] = canonical::text(canonical::character(section.template get<protocol::summary_message_type>().value())); }
    }

    void operator()(const protocol::consolidated_start_of_day_summary_message& message) {
        values[entry + ".categorypayload.summarymessage.summarymessagepayload"] = "packet.message.categorypayload.summarymessage.summarymessagepayload.consolidatedstartofdaysummarymessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedstartofdaysummarymessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedstartofdaysummarymessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedstartofdaysummarymessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedstartofdaysummarymessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedstartofdaysummarymessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedstartofdaysummarymessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedstartofdaysummarymessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedstartofdaysummarymessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::summary_participant_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedstartofdaysummarymessage.summaryparticipantid"] = canonical::text(canonical::character(message.template get<protocol::summary_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::previous_close_price_date>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedstartofdaysummarymessage.previousclosepricedate"] = (static_cast<std::uint32_t>(message.template get<protocol::previous_close_price_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::previous_close_price_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::previous_close_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedstartofdaysummarymessage.previouscloseprice"] = canonical::scaled(message.template get<protocol::previous_close_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedstartofdaysummarymessage.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::primary_listing_market_participant_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedstartofdaysummarymessage.primarylistingmarketparticipantid"] = canonical::text(canonical::character(message.template get<protocol::primary_listing_market_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::financial_status_indicator>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedstartofdaysummarymessage.financialstatusindicator"] = canonical::text(canonical::character(message.template get<protocol::financial_status_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::number_of_participants>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedstartofdaysummarymessage.numberofparticipants"] = canonical::number(message.template get<protocol::number_of_participants>().value()); }
    }

    void operator()(const protocol::participant_start_of_day_summary_message& message) {
        values[entry + ".categorypayload.summarymessage.summarymessagepayload"] = "packet.message.categorypayload.summarymessage.summarymessagepayload.participantstartofdaysummarymessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantstartofdaysummarymessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantstartofdaysummarymessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantstartofdaysummarymessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantstartofdaysummarymessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantstartofdaysummarymessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantstartofdaysummarymessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantstartofdaysummarymessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantstartofdaysummarymessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::summary_participant_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantstartofdaysummarymessage.summaryparticipantid"] = canonical::text(canonical::character(message.template get<protocol::summary_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::previous_close_price_date>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantstartofdaysummarymessage.previousclosepricedate"] = (static_cast<std::uint32_t>(message.template get<protocol::previous_close_price_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::previous_close_price_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::previous_close_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantstartofdaysummarymessage.previouscloseprice"] = canonical::scaled(message.template get<protocol::previous_close_price>().value(), -6); }
    }

    void operator()(const protocol::consolidated_end_of_day_summary_message& message) {
        values[entry + ".categorypayload.summarymessage.summarymessagepayload"] = "packet.message.categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::last_participant_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage.lastparticipantid"] = canonical::text(canonical::character(message.template get<protocol::last_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::previous_close_price_date>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage.previousclosepricedate"] = (static_cast<std::uint32_t>(message.template get<protocol::previous_close_price_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::previous_close_price_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::last_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage.lastprice"] = canonical::scaled(message.template get<protocol::last_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::high_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage.highprice"] = canonical::scaled(message.template get<protocol::high_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::low_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage.lowprice"] = canonical::scaled(message.template get<protocol::low_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::total_volume>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage.totalvolume"] = canonical::number(message.template get<protocol::total_volume>().value()); }
        if constexpr (requires { message.template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::primary_listing_market_participant_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage.primarylistingmarketparticipantid"] = canonical::text(canonical::character(message.template get<protocol::primary_listing_market_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::financial_status_indicator>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage.financialstatusindicator"] = canonical::text(canonical::character(message.template get<protocol::financial_status_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::number_of_participants>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.consolidatedendofdaysummarymessage.numberofparticipants"] = canonical::number(message.template get<protocol::number_of_participants>().value()); }
    }

    void operator()(const protocol::fractional_consolidated_end_of_day_summary_message& message) {
        values[entry + ".categorypayload.summarymessage.summarymessagepayload"] = "packet.message.categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::last_participant_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage.lastparticipantid"] = canonical::text(canonical::character(message.template get<protocol::last_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::previous_close_price_date>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage.previousclosepricedate"] = (static_cast<std::uint32_t>(message.template get<protocol::previous_close_price_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::previous_close_price_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::last_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage.lastprice"] = canonical::scaled(message.template get<protocol::last_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::high_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage.highprice"] = canonical::scaled(message.template get<protocol::high_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::low_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage.lowprice"] = canonical::scaled(message.template get<protocol::low_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_total_volume>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage.fractionaltotalvolume"] = canonical::scaled(message.template get<protocol::fractional_total_volume>().value(), -6); }
        if constexpr (requires { message.template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::primary_listing_market_participant_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage.primarylistingmarketparticipantid"] = canonical::text(canonical::character(message.template get<protocol::primary_listing_market_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::financial_status_indicator>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage.financialstatusindicator"] = canonical::text(canonical::character(message.template get<protocol::financial_status_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::number_of_participants>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalconsolidatedendofdaysummarymessage.numberofparticipants"] = canonical::number(message.template get<protocol::number_of_participants>().value()); }
    }

    void operator()(const protocol::participant_end_of_day_summary_message& message) {
        values[entry + ".categorypayload.summarymessage.summarymessagepayload"] = "packet.message.categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::initiating_participant_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.initiatingparticipantid"] = canonical::text(canonical::character(message.template get<protocol::initiating_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::previous_close_price_date>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.previousclosepricedate"] = (static_cast<std::uint32_t>(message.template get<protocol::previous_close_price_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::previous_close_price_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::last_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.lastprice"] = canonical::scaled(message.template get<protocol::last_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::high_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.highprice"] = canonical::scaled(message.template get<protocol::high_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::low_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.lowprice"] = canonical::scaled(message.template get<protocol::low_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::open_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.openprice"] = canonical::scaled(message.template get<protocol::open_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::total_volume>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.totalvolume"] = canonical::number(message.template get<protocol::total_volume>().value()); }
        if constexpr (requires { message.template get<protocol::tick>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.tick"] = canonical::text(canonical::character(message.template get<protocol::tick>().value())); }
    }

    void operator()(const protocol::fractional_participant_end_of_day_summary_message& message) {
        values[entry + ".categorypayload.summarymessage.summarymessagepayload"] = "packet.message.categorypayload.summarymessage.summarymessagepayload.fractionalparticipantendofdaysummarymessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalparticipantendofdaysummarymessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalparticipantendofdaysummarymessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalparticipantendofdaysummarymessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalparticipantendofdaysummarymessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalparticipantendofdaysummarymessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalparticipantendofdaysummarymessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalparticipantendofdaysummarymessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalparticipantendofdaysummarymessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::initiating_participant_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalparticipantendofdaysummarymessage.initiatingparticipantid"] = canonical::text(canonical::character(message.template get<protocol::initiating_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::previous_close_price_date>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalparticipantendofdaysummarymessage.previousclosepricedate"] = (static_cast<std::uint32_t>(message.template get<protocol::previous_close_price_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::previous_close_price_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::last_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalparticipantendofdaysummarymessage.lastprice"] = canonical::scaled(message.template get<protocol::last_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::high_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalparticipantendofdaysummarymessage.highprice"] = canonical::scaled(message.template get<protocol::high_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::low_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalparticipantendofdaysummarymessage.lowprice"] = canonical::scaled(message.template get<protocol::low_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::open_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalparticipantendofdaysummarymessage.openprice"] = canonical::scaled(message.template get<protocol::open_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_total_volume>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalparticipantendofdaysummarymessage.fractionaltotalvolume"] = canonical::scaled(message.template get<protocol::fractional_total_volume>().value(), -6); }
        if constexpr (requires { message.template get<protocol::tick>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.fractionalparticipantendofdaysummarymessage.tick"] = canonical::text(canonical::character(message.template get<protocol::tick>().value())); }
    }

    void operator()(const protocol::trade_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::trade_message_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagetype"] = canonical::text(canonical::character(section.template get<protocol::trade_message_type>().value())); }
    }

    void operator()(const protocol::auction_status_message& message) {
        values[entry + ".categorypayload.trademessage.trademessagepayload"] = "packet.message.categorypayload.trademessage.trademessagepayload.auctionstatusmessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.auctionstatusmessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.auctionstatusmessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.auctionstatusmessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.auctionstatusmessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.auctionstatusmessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.auctionstatusmessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.auctionstatusmessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.auctionstatusmessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::auction_collar_reference_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.auctionstatusmessage.auctioncollarreferenceprice"] = canonical::scaled(message.template get<protocol::auction_collar_reference_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::auction_collar_upper_threshold_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.auctionstatusmessage.auctioncollarupperthresholdprice"] = canonical::scaled(message.template get<protocol::auction_collar_upper_threshold_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::auction_collar_lower_threshold_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.auctionstatusmessage.auctioncollarlowerthresholdprice"] = canonical::scaled(message.template get<protocol::auction_collar_lower_threshold_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::number_of_extensions>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.auctionstatusmessage.numberofextensions"] = canonical::number(message.template get<protocol::number_of_extensions>().value()); }
        if constexpr (requires { message.template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.auctionstatusmessage.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::primary_listing_market_participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.auctionstatusmessage.primarylistingmarketparticipantid"] = canonical::text(canonical::character(message.template get<protocol::primary_listing_market_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::financial_status_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.auctionstatusmessage.financialstatusindicator"] = canonical::text(canonical::character(message.template get<protocol::financial_status_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::future_use>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.auctionstatusmessage.futureuse"] = canonical::text(std::string(message.template get<protocol::future_use>().value()), ' ', false); }
    }

    void operator()(const protocol::trade_correction_message& message) {
        values[entry + ".categorypayload.trademessage.trademessagepayload"] = "packet.message.categorypayload.trademessage.trademessagepayload.tradecorrectionmessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::settlement_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.saleconditions.settlementtype"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::settlement_type>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.saleconditions.tradethroughexemptreason"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.saleconditions.extendedhoursorsequencetype"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.saleconditions.srotradedetail"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::trade_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.tradeprice"] = canonical::scaled(message.template get<protocol::corrected_trade>().template get<protocol::trade_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::trade_volume>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.tradevolume"] = canonical::number(message.template get<protocol::corrected_trade>().template get<protocol::trade_volume>().value()); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.sellerssaledays"] = canonical::number(message.template get<protocol::corrected_trade>().template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::trade_reporting_facility_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.tradereportingfacilityid"] = canonical::text(canonical::character(message.template get<protocol::trade_reporting_facility_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_2>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.timestamp2.seconds"] = canonical::number(message.template get<protocol::timestamp_2>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_2>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.timestamp2.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_2>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::original_participant_reference_number>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originalparticipantreferencenumber"] = canonical::number(message.template get<protocol::original_participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::settlement_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.saleconditions.settlementtype"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::settlement_type>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.saleconditions.tradethroughexemptreason"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.saleconditions.extendedhoursorsequencetype"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.saleconditions.srotradedetail"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::trade_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.tradeprice"] = canonical::scaled(message.template get<protocol::original_trade>().template get<protocol::trade_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::trade_volume>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.tradevolume"] = canonical::number(message.template get<protocol::original_trade>().template get<protocol::trade_volume>().value()); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.sellerssaledays"] = canonical::number(message.template get<protocol::original_trade>().template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::primary_listing_market_participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.primarylistingmarketparticipantid"] = canonical::text(canonical::character(message.template get<protocol::primary_listing_market_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::financial_status_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.financialstatusindicator"] = canonical::text(canonical::character(message.template get<protocol::financial_status_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::previous_close_price_date>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.consolidateddata.previousclosepricedate"] = (static_cast<std::uint32_t>(message.template get<protocol::consolidated_data>().template get<protocol::previous_close_price_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::consolidated_data>().template get<protocol::previous_close_price_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::last_participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.consolidateddata.lastparticipantid"] = canonical::text(canonical::character(message.template get<protocol::consolidated_data>().template get<protocol::last_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::last_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.consolidateddata.lastprice"] = canonical::scaled(message.template get<protocol::consolidated_data>().template get<protocol::last_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::high_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.consolidateddata.highprice"] = canonical::scaled(message.template get<protocol::consolidated_data>().template get<protocol::high_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::low_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.consolidateddata.lowprice"] = canonical::scaled(message.template get<protocol::consolidated_data>().template get<protocol::low_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::total_volume_short>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.consolidateddata.totalvolumeshort"] = canonical::number(message.template get<protocol::consolidated_data>().template get<protocol::total_volume_short>().value()); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::tick>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.consolidateddata.tick"] = canonical::text(canonical::character(message.template get<protocol::consolidated_data>().template get<protocol::tick>().value())); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::previous_close_price_date>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.participantdata.previousclosepricedate"] = (static_cast<std::uint32_t>(message.template get<protocol::participant_data>().template get<protocol::previous_close_price_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::participant_data>().template get<protocol::previous_close_price_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::last_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.participantdata.lastprice"] = canonical::scaled(message.template get<protocol::participant_data>().template get<protocol::last_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::high_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.participantdata.highprice"] = canonical::scaled(message.template get<protocol::participant_data>().template get<protocol::high_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::low_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.participantdata.lowprice"] = canonical::scaled(message.template get<protocol::participant_data>().template get<protocol::low_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::open_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.participantdata.openprice"] = canonical::scaled(message.template get<protocol::participant_data>().template get<protocol::open_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::total_volume_short>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.participantdata.totalvolumeshort"] = canonical::number(message.template get<protocol::participant_data>().template get<protocol::total_volume_short>().value()); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::tick>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.participantdata.tick"] = canonical::text(canonical::character(message.template get<protocol::participant_data>().template get<protocol::tick>().value())); }
    }

    void operator()(const protocol::fractional_trade_correction_message& message) {
        values[entry + ".categorypayload.trademessage.trademessagepayload"] = "packet.message.categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::settlement_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalcorrectedtrade.saleconditions.settlementtype"] = canonical::text(canonical::character(message.template get<protocol::fractional_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::settlement_type>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalcorrectedtrade.saleconditions.tradethroughexemptreason"] = canonical::text(canonical::character(message.template get<protocol::fractional_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalcorrectedtrade.saleconditions.extendedhoursorsequencetype"] = canonical::text(canonical::character(message.template get<protocol::fractional_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalcorrectedtrade.saleconditions.srotradedetail"] = canonical::text(canonical::character(message.template get<protocol::fractional_corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_corrected_trade>().template get<protocol::trade_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalcorrectedtrade.tradeprice"] = canonical::scaled(message.template get<protocol::fractional_corrected_trade>().template get<protocol::trade_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_corrected_trade>().template get<protocol::fractional_trade_volume>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalcorrectedtrade.fractionaltradevolume"] = canonical::scaled(message.template get<protocol::fractional_corrected_trade>().template get<protocol::fractional_trade_volume>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_corrected_trade>().template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalcorrectedtrade.sellerssaledays"] = canonical::number(message.template get<protocol::fractional_corrected_trade>().template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::fractional_corrected_trade>().template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalcorrectedtrade.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::fractional_corrected_trade>().template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_corrected_trade>().template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalcorrectedtrade.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::fractional_corrected_trade>().template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_corrected_trade>().template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalcorrectedtrade.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::fractional_corrected_trade>().template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::trade_reporting_facility_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.tradereportingfacilityid"] = canonical::text(canonical::character(message.template get<protocol::trade_reporting_facility_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_2>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.timestamp2.seconds"] = canonical::number(message.template get<protocol::timestamp_2>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_2>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.timestamp2.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_2>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::original_participant_reference_number>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.originalparticipantreferencenumber"] = canonical::number(message.template get<protocol::original_participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::fractional_original_trade>().template get<protocol::sale_conditions>().template get<protocol::settlement_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionaloriginaltrade.saleconditions.settlementtype"] = canonical::text(canonical::character(message.template get<protocol::fractional_original_trade>().template get<protocol::sale_conditions>().template get<protocol::settlement_type>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_original_trade>().template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionaloriginaltrade.saleconditions.tradethroughexemptreason"] = canonical::text(canonical::character(message.template get<protocol::fractional_original_trade>().template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_original_trade>().template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionaloriginaltrade.saleconditions.extendedhoursorsequencetype"] = canonical::text(canonical::character(message.template get<protocol::fractional_original_trade>().template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_original_trade>().template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionaloriginaltrade.saleconditions.srotradedetail"] = canonical::text(canonical::character(message.template get<protocol::fractional_original_trade>().template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_original_trade>().template get<protocol::trade_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionaloriginaltrade.tradeprice"] = canonical::scaled(message.template get<protocol::fractional_original_trade>().template get<protocol::trade_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_original_trade>().template get<protocol::fractional_trade_volume>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionaloriginaltrade.fractionaltradevolume"] = canonical::scaled(message.template get<protocol::fractional_original_trade>().template get<protocol::fractional_trade_volume>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_original_trade>().template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionaloriginaltrade.sellerssaledays"] = canonical::number(message.template get<protocol::fractional_original_trade>().template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::fractional_original_trade>().template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionaloriginaltrade.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::fractional_original_trade>().template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_original_trade>().template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionaloriginaltrade.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::fractional_original_trade>().template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_original_trade>().template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionaloriginaltrade.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::fractional_original_trade>().template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::primary_listing_market_participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.primarylistingmarketparticipantid"] = canonical::text(canonical::character(message.template get<protocol::primary_listing_market_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::financial_status_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.financialstatusindicator"] = canonical::text(canonical::character(message.template get<protocol::financial_status_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_consolidated_data>().template get<protocol::previous_close_price_date>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalconsolidateddata.previousclosepricedate"] = (static_cast<std::uint32_t>(message.template get<protocol::fractional_consolidated_data>().template get<protocol::previous_close_price_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::fractional_consolidated_data>().template get<protocol::previous_close_price_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::fractional_consolidated_data>().template get<protocol::last_participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalconsolidateddata.lastparticipantid"] = canonical::text(canonical::character(message.template get<protocol::fractional_consolidated_data>().template get<protocol::last_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_consolidated_data>().template get<protocol::last_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalconsolidateddata.lastprice"] = canonical::scaled(message.template get<protocol::fractional_consolidated_data>().template get<protocol::last_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_consolidated_data>().template get<protocol::high_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalconsolidateddata.highprice"] = canonical::scaled(message.template get<protocol::fractional_consolidated_data>().template get<protocol::high_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_consolidated_data>().template get<protocol::low_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalconsolidateddata.lowprice"] = canonical::scaled(message.template get<protocol::fractional_consolidated_data>().template get<protocol::low_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_consolidated_data>().template get<protocol::fractional_total_volume>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalconsolidateddata.fractionaltotalvolume"] = canonical::scaled(message.template get<protocol::fractional_consolidated_data>().template get<protocol::fractional_total_volume>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_consolidated_data>().template get<protocol::tick>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalconsolidateddata.tick"] = canonical::text(canonical::character(message.template get<protocol::fractional_consolidated_data>().template get<protocol::tick>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_participant_data>().template get<protocol::previous_close_price_date>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalparticipantdata.previousclosepricedate"] = (static_cast<std::uint32_t>(message.template get<protocol::fractional_participant_data>().template get<protocol::previous_close_price_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::fractional_participant_data>().template get<protocol::previous_close_price_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::fractional_participant_data>().template get<protocol::last_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalparticipantdata.lastprice"] = canonical::scaled(message.template get<protocol::fractional_participant_data>().template get<protocol::last_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_participant_data>().template get<protocol::high_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalparticipantdata.highprice"] = canonical::scaled(message.template get<protocol::fractional_participant_data>().template get<protocol::high_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_participant_data>().template get<protocol::low_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalparticipantdata.lowprice"] = canonical::scaled(message.template get<protocol::fractional_participant_data>().template get<protocol::low_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_participant_data>().template get<protocol::open_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalparticipantdata.openprice"] = canonical::scaled(message.template get<protocol::fractional_participant_data>().template get<protocol::open_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_participant_data>().template get<protocol::fractional_total_volume>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalparticipantdata.fractionaltotalvolume"] = canonical::scaled(message.template get<protocol::fractional_participant_data>().template get<protocol::fractional_total_volume>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_participant_data>().template get<protocol::tick>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecorrectionmessage.fractionalparticipantdata.tick"] = canonical::text(canonical::character(message.template get<protocol::fractional_participant_data>().template get<protocol::tick>().value())); }
    }

    void operator()(const protocol::long_trade_message& message) {
        values[entry + ".categorypayload.trademessage.trademessagepayload"] = "packet.message.categorypayload.trademessage.trademessagepayload.longtrademessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::settlement_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.saleconditions.settlementtype"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::settlement_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.saleconditions.tradethroughexemptreason"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.saleconditions.extendedhoursorsequencetype"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.saleconditions.srotradedetail"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>().value())); }
        if constexpr (requires { message.template get<protocol::trade_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.tradeprice"] = canonical::scaled(message.template get<protocol::trade_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::trade_volume>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.tradevolume"] = canonical::number(message.template get<protocol::trade_volume>().value()); }
        if constexpr (requires { message.template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.sellerssaledays"] = canonical::number(message.template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::trade_reporting_facility_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.tradereportingfacilityid"] = canonical::text(canonical::character(message.template get<protocol::trade_reporting_facility_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_2>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.timestamp2.seconds"] = canonical::number(message.template get<protocol::timestamp_2>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_2>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.timestamp2.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_2>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::primary_listing_market_participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.primarylistingmarketparticipantid"] = canonical::text(canonical::character(message.template get<protocol::primary_listing_market_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::financial_status_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.financialstatusindicator"] = canonical::text(canonical::character(message.template get<protocol::financial_status_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::held_trade_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.heldtradeindicator"] = canonical::text(canonical::character(message.template get<protocol::held_trade_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::consolidated_high_low_last_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.consolidatedhighlowlastindicator"] = canonical::text(canonical::character(message.template get<protocol::consolidated_high_low_last_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::participant_open_high_low_last_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.participantopenhighlowlastindicator"] = canonical::text(canonical::character(message.template get<protocol::participant_open_high_low_last_indicator>().value())); }
    }

    void operator()(const protocol::fractional_long_trade_message& message) {
        values[entry + ".categorypayload.trademessage.trademessagepayload"] = "packet.message.categorypayload.trademessage.trademessagepayload.fractionallongtrademessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::settlement_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.saleconditions.settlementtype"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::settlement_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.saleconditions.tradethroughexemptreason"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.saleconditions.extendedhoursorsequencetype"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.saleconditions.srotradedetail"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>().value())); }
        if constexpr (requires { message.template get<protocol::trade_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.tradeprice"] = canonical::scaled(message.template get<protocol::trade_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_trade_volume>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.fractionaltradevolume"] = canonical::scaled(message.template get<protocol::fractional_trade_volume>().value(), -6); }
        if constexpr (requires { message.template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.sellerssaledays"] = canonical::number(message.template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::trade_reporting_facility_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.tradereportingfacilityid"] = canonical::text(canonical::character(message.template get<protocol::trade_reporting_facility_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_2>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.timestamp2.seconds"] = canonical::number(message.template get<protocol::timestamp_2>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_2>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.timestamp2.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_2>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::primary_listing_market_participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.primarylistingmarketparticipantid"] = canonical::text(canonical::character(message.template get<protocol::primary_listing_market_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::financial_status_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.financialstatusindicator"] = canonical::text(canonical::character(message.template get<protocol::financial_status_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::held_trade_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.heldtradeindicator"] = canonical::text(canonical::character(message.template get<protocol::held_trade_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::consolidated_high_low_last_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.consolidatedhighlowlastindicator"] = canonical::text(canonical::character(message.template get<protocol::consolidated_high_low_last_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::participant_open_high_low_last_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionallongtrademessage.participantopenhighlowlastindicator"] = canonical::text(canonical::character(message.template get<protocol::participant_open_high_low_last_indicator>().value())); }
    }

    void operator()(const protocol::trading_status_message& message) {
        values[entry + ".categorypayload.trademessage.trademessagepayload"] = "packet.message.categorypayload.trademessage.trademessagepayload.tradingstatusmessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::last_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.lastprice"] = canonical::scaled(message.template get<protocol::last_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::high_indication_price_upper_limit_price_band>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.highindicationpriceupperlimitpriceband"] = canonical::scaled(message.template get<protocol::high_indication_price_upper_limit_price_band>().value(), -6); }
        if constexpr (requires { message.template get<protocol::low_indication_price_lower_limit_price_band>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.lowindicationpricelowerlimitpriceband"] = canonical::scaled(message.template get<protocol::low_indication_price_lower_limit_price_band>().value(), -6); }
        if constexpr (requires { message.template get<protocol::buy_volume>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.buyvolume"] = canonical::number(message.template get<protocol::buy_volume>().value()); }
        if constexpr (requires { message.template get<protocol::sell_volume>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.sellvolume"] = canonical::number(message.template get<protocol::sell_volume>().value()); }
        if constexpr (requires { message.template get<protocol::security_status>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.securitystatus"] = canonical::text(canonical::character(message.template get<protocol::security_status>().value())); }
        if constexpr (requires { message.template get<protocol::halt_reason>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.haltreason"] = canonical::text(canonical::character(message.template get<protocol::halt_reason>().value())); }
        if constexpr (requires { message.template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::primary_listing_market_participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.primarylistingmarketparticipantid"] = canonical::text(canonical::character(message.template get<protocol::primary_listing_market_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::financial_status_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.financialstatusindicator"] = canonical::text(canonical::character(message.template get<protocol::financial_status_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::limit_up_limit_down_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradingstatusmessage.limituplimitdownindicator"] = canonical::text(canonical::character(message.template get<protocol::limit_up_limit_down_indicator>().value())); }
    }

    void operator()(const protocol::short_trade_message& message) {
        values[entry + ".categorypayload.trademessage.trademessagepayload"] = "packet.message.categorypayload.trademessage.trademessagepayload.shorttrademessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.shorttrademessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.shorttrademessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.shorttrademessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.shorttrademessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.shorttrademessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.shorttrademessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol_short>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.shorttrademessage.securitysymbolshort"] = canonical::text(std::string(message.template get<protocol::security_symbol_short>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::sale_condition>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.shorttrademessage.salecondition"] = canonical::text(canonical::character(message.template get<protocol::sale_condition>().value())); }
        if constexpr (requires { message.template get<protocol::sale_condition_category>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.shorttrademessage.saleconditioncategory"] = canonical::text(canonical::character(message.template get<protocol::sale_condition_category>().value())); }
        if constexpr (requires { message.template get<protocol::trade_price_short>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.shorttrademessage.tradepriceshort"] = canonical::scaled(message.template get<protocol::trade_price_short>().value(), -2); }
        if constexpr (requires { message.template get<protocol::trade_volume_short>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.shorttrademessage.tradevolumeshort"] = canonical::number(message.template get<protocol::trade_volume_short>().value()); }
        if constexpr (requires { message.template get<protocol::primary_listing_market_participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.shorttrademessage.primarylistingmarketparticipantid"] = canonical::text(canonical::character(message.template get<protocol::primary_listing_market_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::consolidated_high_low_last_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.shorttrademessage.consolidatedhighlowlastindicator"] = canonical::text(canonical::character(message.template get<protocol::consolidated_high_low_last_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::participant_open_high_low_last_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.shorttrademessage.participantopenhighlowlastindicator"] = canonical::text(canonical::character(message.template get<protocol::participant_open_high_low_last_indicator>().value())); }
    }

    void operator()(const protocol::fractional_short_trade_message& message) {
        values[entry + ".categorypayload.trademessage.trademessagepayload"] = "packet.message.categorypayload.trademessage.trademessagepayload.fractionalshorttrademessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionalshorttrademessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionalshorttrademessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionalshorttrademessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionalshorttrademessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionalshorttrademessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionalshorttrademessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol_short>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionalshorttrademessage.securitysymbolshort"] = canonical::text(std::string(message.template get<protocol::security_symbol_short>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::sale_condition>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionalshorttrademessage.salecondition"] = canonical::text(canonical::character(message.template get<protocol::sale_condition>().value())); }
        if constexpr (requires { message.template get<protocol::sale_condition_category>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionalshorttrademessage.saleconditioncategory"] = canonical::text(canonical::character(message.template get<protocol::sale_condition_category>().value())); }
        if constexpr (requires { message.template get<protocol::trade_price_short>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionalshorttrademessage.tradepriceshort"] = canonical::scaled(message.template get<protocol::trade_price_short>().value(), -2); }
        if constexpr (requires { message.template get<protocol::fractional_trade_volume_short>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionalshorttrademessage.fractionaltradevolumeshort"] = canonical::scaled(message.template get<protocol::fractional_trade_volume_short>().value(), -6); }
        if constexpr (requires { message.template get<protocol::primary_listing_market_participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionalshorttrademessage.primarylistingmarketparticipantid"] = canonical::text(canonical::character(message.template get<protocol::primary_listing_market_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::consolidated_high_low_last_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionalshorttrademessage.consolidatedhighlowlastindicator"] = canonical::text(canonical::character(message.template get<protocol::consolidated_high_low_last_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::participant_open_high_low_last_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionalshorttrademessage.participantopenhighlowlastindicator"] = canonical::text(canonical::character(message.template get<protocol::participant_open_high_low_last_indicator>().value())); }
    }

    void operator()(const protocol::trade_cancel_error_message& message) {
        values[entry + ".categorypayload.trademessage.trademessagepayload"] = "packet.message.categorypayload.trademessage.trademessagepayload.tradecancelerrormessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::settlement_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.saleconditions.settlementtype"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::settlement_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.saleconditions.tradethroughexemptreason"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.saleconditions.extendedhoursorsequencetype"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.saleconditions.srotradedetail"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>().value())); }
        if constexpr (requires { message.template get<protocol::trade_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.tradeprice"] = canonical::scaled(message.template get<protocol::trade_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::trade_volume>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.tradevolume"] = canonical::number(message.template get<protocol::trade_volume>().value()); }
        if constexpr (requires { message.template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.sellerssaledays"] = canonical::number(message.template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::trade_reporting_facility_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.tradereportingfacilityid"] = canonical::text(canonical::character(message.template get<protocol::trade_reporting_facility_id>().value())); }
        if constexpr (requires { message.template get<protocol::original_participant_reference_number>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.originalparticipantreferencenumber"] = canonical::number(message.template get<protocol::original_participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_2>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.timestamp2.seconds"] = canonical::number(message.template get<protocol::timestamp_2>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_2>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.timestamp2.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_2>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::cancel_error_action>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.cancelerroraction"] = canonical::text(canonical::character(message.template get<protocol::cancel_error_action>().value())); }
        if constexpr (requires { message.template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::primary_listing_market_participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.primarylistingmarketparticipantid"] = canonical::text(canonical::character(message.template get<protocol::primary_listing_market_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::financial_status_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.financialstatusindicator"] = canonical::text(canonical::character(message.template get<protocol::financial_status_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::previous_close_price_date>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.consolidateddata.previousclosepricedate"] = (static_cast<std::uint32_t>(message.template get<protocol::consolidated_data>().template get<protocol::previous_close_price_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::consolidated_data>().template get<protocol::previous_close_price_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::last_participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.consolidateddata.lastparticipantid"] = canonical::text(canonical::character(message.template get<protocol::consolidated_data>().template get<protocol::last_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::last_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.consolidateddata.lastprice"] = canonical::scaled(message.template get<protocol::consolidated_data>().template get<protocol::last_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::high_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.consolidateddata.highprice"] = canonical::scaled(message.template get<protocol::consolidated_data>().template get<protocol::high_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::low_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.consolidateddata.lowprice"] = canonical::scaled(message.template get<protocol::consolidated_data>().template get<protocol::low_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::total_volume_short>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.consolidateddata.totalvolumeshort"] = canonical::number(message.template get<protocol::consolidated_data>().template get<protocol::total_volume_short>().value()); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::tick>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.consolidateddata.tick"] = canonical::text(canonical::character(message.template get<protocol::consolidated_data>().template get<protocol::tick>().value())); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::previous_close_price_date>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.participantdata.previousclosepricedate"] = (static_cast<std::uint32_t>(message.template get<protocol::participant_data>().template get<protocol::previous_close_price_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::participant_data>().template get<protocol::previous_close_price_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::last_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.participantdata.lastprice"] = canonical::scaled(message.template get<protocol::participant_data>().template get<protocol::last_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::high_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.participantdata.highprice"] = canonical::scaled(message.template get<protocol::participant_data>().template get<protocol::high_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::low_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.participantdata.lowprice"] = canonical::scaled(message.template get<protocol::participant_data>().template get<protocol::low_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::open_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.participantdata.openprice"] = canonical::scaled(message.template get<protocol::participant_data>().template get<protocol::open_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::total_volume_short>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.participantdata.totalvolumeshort"] = canonical::number(message.template get<protocol::participant_data>().template get<protocol::total_volume_short>().value()); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::tick>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.participantdata.tick"] = canonical::text(canonical::character(message.template get<protocol::participant_data>().template get<protocol::tick>().value())); }
    }

    void operator()(const protocol::fractional_trade_cancel_error_message& message) {
        values[entry + ".categorypayload.trademessage.trademessagepayload"] = "packet.message.categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.securitysymbol"] = canonical::text(std::string(message.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::settlement_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.saleconditions.settlementtype"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::settlement_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.saleconditions.tradethroughexemptreason"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::trade_through_exempt_reason>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.saleconditions.extendedhoursorsequencetype"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::extended_hours_or_sequence_type>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.saleconditions.srotradedetail"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::sro_trade_detail>().value())); }
        if constexpr (requires { message.template get<protocol::trade_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.tradeprice"] = canonical::scaled(message.template get<protocol::trade_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_trade_volume>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.fractionaltradevolume"] = canonical::scaled(message.template get<protocol::fractional_trade_volume>().value(), -6); }
        if constexpr (requires { message.template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.sellerssaledays"] = canonical::number(message.template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::trade_reporting_facility_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.tradereportingfacilityid"] = canonical::text(canonical::character(message.template get<protocol::trade_reporting_facility_id>().value())); }
        if constexpr (requires { message.template get<protocol::original_participant_reference_number>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.originalparticipantreferencenumber"] = canonical::number(message.template get<protocol::original_participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_2>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.timestamp2.seconds"] = canonical::number(message.template get<protocol::timestamp_2>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_2>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.timestamp2.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_2>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::cancel_error_action>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.cancelerroraction"] = canonical::text(canonical::character(message.template get<protocol::cancel_error_action>().value())); }
        if constexpr (requires { message.template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::primary_listing_market_participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.primarylistingmarketparticipantid"] = canonical::text(canonical::character(message.template get<protocol::primary_listing_market_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::financial_status_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.financialstatusindicator"] = canonical::text(canonical::character(message.template get<protocol::financial_status_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_consolidated_data>().template get<protocol::previous_close_price_date>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.fractionalconsolidateddata.previousclosepricedate"] = (static_cast<std::uint32_t>(message.template get<protocol::fractional_consolidated_data>().template get<protocol::previous_close_price_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::fractional_consolidated_data>().template get<protocol::previous_close_price_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::fractional_consolidated_data>().template get<protocol::last_participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.fractionalconsolidateddata.lastparticipantid"] = canonical::text(canonical::character(message.template get<protocol::fractional_consolidated_data>().template get<protocol::last_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_consolidated_data>().template get<protocol::last_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.fractionalconsolidateddata.lastprice"] = canonical::scaled(message.template get<protocol::fractional_consolidated_data>().template get<protocol::last_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_consolidated_data>().template get<protocol::high_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.fractionalconsolidateddata.highprice"] = canonical::scaled(message.template get<protocol::fractional_consolidated_data>().template get<protocol::high_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_consolidated_data>().template get<protocol::low_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.fractionalconsolidateddata.lowprice"] = canonical::scaled(message.template get<protocol::fractional_consolidated_data>().template get<protocol::low_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_consolidated_data>().template get<protocol::fractional_total_volume>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.fractionalconsolidateddata.fractionaltotalvolume"] = canonical::scaled(message.template get<protocol::fractional_consolidated_data>().template get<protocol::fractional_total_volume>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_consolidated_data>().template get<protocol::tick>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.fractionalconsolidateddata.tick"] = canonical::text(canonical::character(message.template get<protocol::fractional_consolidated_data>().template get<protocol::tick>().value())); }
        if constexpr (requires { message.template get<protocol::fractional_participant_data>().template get<protocol::previous_close_price_date>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.fractionalparticipantdata.previousclosepricedate"] = (static_cast<std::uint32_t>(message.template get<protocol::fractional_participant_data>().template get<protocol::previous_close_price_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::fractional_participant_data>().template get<protocol::previous_close_price_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::fractional_participant_data>().template get<protocol::last_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.fractionalparticipantdata.lastprice"] = canonical::scaled(message.template get<protocol::fractional_participant_data>().template get<protocol::last_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_participant_data>().template get<protocol::high_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.fractionalparticipantdata.highprice"] = canonical::scaled(message.template get<protocol::fractional_participant_data>().template get<protocol::high_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_participant_data>().template get<protocol::low_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.fractionalparticipantdata.lowprice"] = canonical::scaled(message.template get<protocol::fractional_participant_data>().template get<protocol::low_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_participant_data>().template get<protocol::open_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.fractionalparticipantdata.openprice"] = canonical::scaled(message.template get<protocol::fractional_participant_data>().template get<protocol::open_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_participant_data>().template get<protocol::fractional_total_volume>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.fractionalparticipantdata.fractionaltotalvolume"] = canonical::scaled(message.template get<protocol::fractional_participant_data>().template get<protocol::fractional_total_volume>().value(), -6); }
        if constexpr (requires { message.template get<protocol::fractional_participant_data>().template get<protocol::tick>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.fractionaltradecancelerrormessage.fractionalparticipantdata.tick"] = canonical::text(canonical::character(message.template get<protocol::fractional_participant_data>().template get<protocol::tick>().value())); }
    }
};

// The values the Tmp reading reads from one datagram, by indexed address. A datagram it cannot read
// is a value the model never reads, so it fails rather than passing with nothing compared.
canonical::Listing read(const packet::Frame& frame) {
    Reader reader;

    try {
        protocol::parse_packet(frame.payload, frame.payload_len, reader);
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
    std::printf("== Siac.Cts.Output.Cta.v2.10 (tmp values)\n");
    int failures = 0;
    failures += check("TradeCorrectionMessage", "Siac/Cts.Output.Cta.v2.10/TradeCorrectionMessage.pcap", "siac/cts/output/cta/v2.10/TradeCorrectionMessage.values");
    return failures == 0 ? 0 : 1;
}
