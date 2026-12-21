// Siac.Cts.Output.Cta.v1.91 canonical values, through the Tmp header: every value the Tmp reading hands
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
#include "cpp/binary/tmp/siac/cts/output/cta/v1.91/siac_cts_output_cta_v1_91.hpp"

// Siac Cts Output Cta 1.91: the reading of its packets, through its Template Meta Programming header
namespace siac::cts::output::cta::v1_91 {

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
    if (static_cast<bool>(tmp::rule(trade_message_type_) == 'L')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& long_trade_message_ = tmp::read<long_trade_message>(data + offset, bound - offset, handler); offset += long_trade_message::size;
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
    if (static_cast<bool>(tmp::rule(trade_message_type_) == 'X')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& trade_cancel_error_message_ = tmp::read<trade_cancel_error_message>(data + offset, bound - offset, handler); offset += trade_cancel_error_message::size;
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
    if (static_cast<bool>(tmp::rule(summary_message_type_) == 'D')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& participant_end_of_day_summary_message_ = tmp::read<participant_end_of_day_summary_message>(data + offset, bound - offset, handler); offset += participant_end_of_day_summary_message::size;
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
    if (static_cast<bool>(tmp::rule(prior_day_message_type_) == 'T')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& prior_day_trade_message_ = tmp::read<prior_day_trade_message>(data + offset, bound - offset, handler); offset += prior_day_trade_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(prior_day_message_type_) == 'X')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& prior_day_trade_cancel_error_message_ = tmp::read<prior_day_trade_cancel_error_message>(data + offset, bound - offset, handler); offset += prior_day_trade_cancel_error_message::size;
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
    if (static_cast<bool>(tmp::rule(control_message_type_) == 'M')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& start_of_test_cycle_message_ = tmp::read<start_of_test_cycle_message>(data + offset, bound - offset, handler); offset += start_of_test_cycle_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(control_message_type_) == 'N')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& end_of_test_cycle_message_ = tmp::read<end_of_test_cycle_message>(data + offset, bound - offset, handler); offset += end_of_test_cycle_message::size;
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
    if (static_cast<bool>(tmp::rule(administrative_message_type_) == 'H')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& administrative_unformatted_message_ = tmp::read<administrative_unformatted_message>(data + offset, bound - offset, handler); offset += administrative_unformatted_message::size;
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


} // namespace siac::cts::output::cta::v1_91

namespace protocol = ::siac::cts::output::cta::v1_91;

namespace {

// The handler the reading hands each type laid over a datagram's bytes to
struct Reader {
    canonical::Listing values;
    std::size_t index = 0;
    std::string entry;
    std::size_t participants_index = 0;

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

    void operator()(const protocol::administrative_unformatted_message& message) {
        values[entry + ".categorypayload.administrativemessage.administrativemessagepayload"] = "packet.message.categorypayload.administrativemessage.administrativemessagepayload.administrativeunformattedmessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.administrativeunformattedmessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.administrativeunformattedmessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.administrativeunformattedmessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.administrativeunformattedmessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.administrativeunformattedmessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.administrativeunformattedmessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::text>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.administrativeunformattedmessage.text"] = canonical::text(std::string(message.template get<protocol::text>().value()), ' ', false); }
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

    void operator()(const protocol::start_of_test_cycle_message& message) {
        values[entry + ".categorypayload.controlmessage.controlmessagepayload"] = "packet.message.categorypayload.controlmessage.controlmessagepayload.startoftestcyclemessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startoftestcyclemessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startoftestcyclemessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startoftestcyclemessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startoftestcyclemessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startoftestcyclemessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startoftestcyclemessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::end_of_test_cycle_message& message) {
        values[entry + ".categorypayload.controlmessage.controlmessagepayload"] = "packet.message.categorypayload.controlmessage.controlmessagepayload.endoftestcyclemessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endoftestcyclemessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endoftestcyclemessage.timestamp1.seconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endoftestcyclemessage.timestamp1.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_1>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endoftestcyclemessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endoftestcyclemessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endoftestcyclemessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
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
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::category_1>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.correctedtrade.saleconditions.category1"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::category_1>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::category_2>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.correctedtrade.saleconditions.category2"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::category_2>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::category_3>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.correctedtrade.saleconditions.category3"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::category_3>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::category_4>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.correctedtrade.saleconditions.category4"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::category_4>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::trade_price_long>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.correctedtrade.tradepricelong"] = canonical::scaled(message.template get<protocol::corrected_trade>().template get<protocol::trade_price_long>().value(), -6); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::trade_volume_long>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.correctedtrade.tradevolumelong"] = canonical::number(message.template get<protocol::corrected_trade>().template get<protocol::trade_volume_long>().value()); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.correctedtrade.sellerssaledays"] = canonical::number(message.template get<protocol::corrected_trade>().template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.correctedtrade.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.correctedtrade.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.correctedtrade.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.correctedtrade.priordaytradedateandtime.seconds"] = canonical::number(message.template get<protocol::corrected_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.correctedtrade.priordaytradedateandtime.nanoseconds"] = canonical::number(message.template get<protocol::corrected_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::trade_reporting_facility_id>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.tradereportingfacilityid"] = canonical::text(canonical::character(message.template get<protocol::trade_reporting_facility_id>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::category_1>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.originaltrade.saleconditions.category1"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::category_1>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::category_2>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.originaltrade.saleconditions.category2"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::category_2>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::category_3>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.originaltrade.saleconditions.category3"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::category_3>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::category_4>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.originaltrade.saleconditions.category4"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::category_4>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::trade_price_long>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.originaltrade.tradepricelong"] = canonical::scaled(message.template get<protocol::original_trade>().template get<protocol::trade_price_long>().value(), -6); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::trade_volume_long>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.originaltrade.tradevolumelong"] = canonical::number(message.template get<protocol::original_trade>().template get<protocol::trade_volume_long>().value()); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.originaltrade.sellerssaledays"] = canonical::number(message.template get<protocol::original_trade>().template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.originaltrade.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.originaltrade.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.originaltrade.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.originaltrade.priordaytradedateandtime.seconds"] = canonical::number(message.template get<protocol::original_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecorrectionmessage.originaltrade.priordaytradedateandtime.nanoseconds"] = canonical::number(message.template get<protocol::original_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>().value()); }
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
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::category_1>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.saleconditions.category1"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::category_1>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::category_2>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.saleconditions.category2"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::category_2>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::category_3>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.saleconditions.category3"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::category_3>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::category_4>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytrademessage.saleconditions.category4"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::category_4>().value())); }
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
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::category_1>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.saleconditions.category1"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::category_1>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::category_2>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.saleconditions.category2"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::category_2>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::category_3>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.saleconditions.category3"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::category_3>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::category_4>(); }) { values[entry + ".categorypayload.priordaymessage.priordaymessagepayload.priordaytradecancelerrormessage.saleconditions.category4"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::category_4>().value())); }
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
        if constexpr (requires { message.template get<protocol::summary_participant_id>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.summaryparticipantid"] = canonical::text(canonical::character(message.template get<protocol::summary_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::previous_close_price_date>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.previousclosepricedate"] = (static_cast<std::uint32_t>(message.template get<protocol::previous_close_price_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::previous_close_price_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::last_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.lastprice"] = canonical::scaled(message.template get<protocol::last_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::high_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.highprice"] = canonical::scaled(message.template get<protocol::high_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::low_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.lowprice"] = canonical::scaled(message.template get<protocol::low_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::open_price>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.openprice"] = canonical::scaled(message.template get<protocol::open_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::total_volume>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.totalvolume"] = canonical::number(message.template get<protocol::total_volume>().value()); }
        if constexpr (requires { message.template get<protocol::tick>(); }) { values[entry + ".categorypayload.summarymessage.summarymessagepayload.participantendofdaysummarymessage.tick"] = canonical::text(canonical::character(message.template get<protocol::tick>().value())); }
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
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::category_1>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.saleconditions.category1"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::category_1>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::category_2>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.saleconditions.category2"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::category_2>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::category_3>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.saleconditions.category3"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::category_3>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::category_4>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.saleconditions.category4"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::sale_conditions>().template get<protocol::category_4>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::trade_price_long>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.tradepricelong"] = canonical::scaled(message.template get<protocol::corrected_trade>().template get<protocol::trade_price_long>().value(), -6); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::trade_volume_long>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.tradevolumelong"] = canonical::number(message.template get<protocol::corrected_trade>().template get<protocol::trade_volume_long>().value()); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.sellerssaledays"] = canonical::number(message.template get<protocol::corrected_trade>().template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::corrected_trade>().template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.priordaytradedateandtime.seconds"] = canonical::number(message.template get<protocol::corrected_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::corrected_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.correctedtrade.priordaytradedateandtime.nanoseconds"] = canonical::number(message.template get<protocol::corrected_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::trade_reporting_facility_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.tradereportingfacilityid"] = canonical::text(canonical::character(message.template get<protocol::trade_reporting_facility_id>().value())); }
        if constexpr (requires { message.template get<protocol::timestamp_2>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.timestamp2.seconds"] = canonical::number(message.template get<protocol::timestamp_2>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::timestamp_2>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.timestamp2.nanoseconds"] = canonical::number(message.template get<protocol::timestamp_2>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::original_participant_reference_number>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originalparticipantreferencenumber"] = canonical::number(message.template get<protocol::original_participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::category_1>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.saleconditions.category1"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::category_1>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::category_2>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.saleconditions.category2"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::category_2>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::category_3>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.saleconditions.category3"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::category_3>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::category_4>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.saleconditions.category4"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::sale_conditions>().template get<protocol::category_4>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::trade_price_long>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.tradepricelong"] = canonical::scaled(message.template get<protocol::original_trade>().template get<protocol::trade_price_long>().value(), -6); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::trade_volume_long>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.tradevolumelong"] = canonical::number(message.template get<protocol::original_trade>().template get<protocol::trade_volume_long>().value()); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::sellers_sale_days>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.sellerssaledays"] = canonical::number(message.template get<protocol::original_trade>().template get<protocol::sellers_sale_days>().value()); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::stop_stock_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.stopstockindicator"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::stop_stock_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::trade_through_exempt_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.tradethroughexemptindicator"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::trade_through_exempt_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::original_trade>().template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.priordaytradedateandtime.seconds"] = canonical::number(message.template get<protocol::original_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::original_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.originaltrade.priordaytradedateandtime.nanoseconds"] = canonical::number(message.template get<protocol::original_trade>().template get<protocol::prior_day_trade_date_and_time>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::primary_listing_market_participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.primarylistingmarketparticipantid"] = canonical::text(canonical::character(message.template get<protocol::primary_listing_market_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::financial_status_indicator>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.financialstatusindicator"] = canonical::text(canonical::character(message.template get<protocol::financial_status_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::previous_close_price_date>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.consolidateddata.previousclosepricedate"] = (static_cast<std::uint32_t>(message.template get<protocol::consolidated_data>().template get<protocol::previous_close_price_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::consolidated_data>().template get<protocol::previous_close_price_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::last_participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.consolidateddata.lastparticipantid"] = canonical::text(canonical::character(message.template get<protocol::consolidated_data>().template get<protocol::last_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::last_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.consolidateddata.lastprice"] = canonical::scaled(message.template get<protocol::consolidated_data>().template get<protocol::last_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::high_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.consolidateddata.highprice"] = canonical::scaled(message.template get<protocol::consolidated_data>().template get<protocol::high_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::low_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.consolidateddata.lowprice"] = canonical::scaled(message.template get<protocol::consolidated_data>().template get<protocol::low_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::total_volume>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.consolidateddata.totalvolume"] = canonical::number(message.template get<protocol::consolidated_data>().template get<protocol::total_volume>().value()); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::tick>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.consolidateddata.tick"] = canonical::text(canonical::character(message.template get<protocol::consolidated_data>().template get<protocol::tick>().value())); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::previous_close_price_date>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.participantdata.previousclosepricedate"] = (static_cast<std::uint32_t>(message.template get<protocol::participant_data>().template get<protocol::previous_close_price_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::participant_data>().template get<protocol::previous_close_price_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::last_participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.participantdata.lastparticipantid"] = canonical::text(canonical::character(message.template get<protocol::participant_data>().template get<protocol::last_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::last_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.participantdata.lastprice"] = canonical::scaled(message.template get<protocol::participant_data>().template get<protocol::last_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::high_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.participantdata.highprice"] = canonical::scaled(message.template get<protocol::participant_data>().template get<protocol::high_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::low_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.participantdata.lowprice"] = canonical::scaled(message.template get<protocol::participant_data>().template get<protocol::low_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::total_volume>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.participantdata.totalvolume"] = canonical::number(message.template get<protocol::participant_data>().template get<protocol::total_volume>().value()); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::tick>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecorrectionmessage.participantdata.tick"] = canonical::text(canonical::character(message.template get<protocol::participant_data>().template get<protocol::tick>().value())); }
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
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::category_1>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.saleconditions.category1"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::category_1>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::category_2>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.saleconditions.category2"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::category_2>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::category_3>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.saleconditions.category3"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::category_3>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::category_4>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.longtrademessage.saleconditions.category4"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::category_4>().value())); }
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
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::category_1>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.saleconditions.category1"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::category_1>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::category_2>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.saleconditions.category2"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::category_2>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::category_3>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.saleconditions.category3"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::category_3>().value())); }
        if constexpr (requires { message.template get<protocol::sale_conditions>().template get<protocol::category_4>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.saleconditions.category4"] = canonical::text(canonical::character(message.template get<protocol::sale_conditions>().template get<protocol::category_4>().value())); }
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
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::total_volume>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.consolidateddata.totalvolume"] = canonical::number(message.template get<protocol::consolidated_data>().template get<protocol::total_volume>().value()); }
        if constexpr (requires { message.template get<protocol::consolidated_data>().template get<protocol::tick>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.consolidateddata.tick"] = canonical::text(canonical::character(message.template get<protocol::consolidated_data>().template get<protocol::tick>().value())); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::previous_close_price_date>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.participantdata.previousclosepricedate"] = (static_cast<std::uint32_t>(message.template get<protocol::participant_data>().template get<protocol::previous_close_price_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::participant_data>().template get<protocol::previous_close_price_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::last_participant_id>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.participantdata.lastparticipantid"] = canonical::text(canonical::character(message.template get<protocol::participant_data>().template get<protocol::last_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::last_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.participantdata.lastprice"] = canonical::scaled(message.template get<protocol::participant_data>().template get<protocol::last_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::high_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.participantdata.highprice"] = canonical::scaled(message.template get<protocol::participant_data>().template get<protocol::high_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::low_price>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.participantdata.lowprice"] = canonical::scaled(message.template get<protocol::participant_data>().template get<protocol::low_price>().value(), -6); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::total_volume>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.participantdata.totalvolume"] = canonical::number(message.template get<protocol::participant_data>().template get<protocol::total_volume>().value()); }
        if constexpr (requires { message.template get<protocol::participant_data>().template get<protocol::tick>(); }) { values[entry + ".categorypayload.trademessage.trademessagepayload.tradecancelerrormessage.participantdata.tick"] = canonical::text(canonical::character(message.template get<protocol::participant_data>().template get<protocol::tick>().value())); }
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
    std::printf("== Siac.Cts.Output.Cta.v1.91 (tmp values)\n");
    int failures = 0;
    failures += check("IndexMessage", "Siac/Cts.Output.Cta.v1.91/IndexMessage.pcap", "siac/cts/output/cta/v1.91/IndexMessage.values");
    failures += check("LineIntegrityMessage", "Siac/Cts.Output.Cta.v1.91/LineIntegrityMessage.pcap", "siac/cts/output/cta/v1.91/LineIntegrityMessage.values");
    failures += check("LongTradeMessage", "Siac/Cts.Output.Cta.v1.91/LongTradeMessage.pcap", "siac/cts/output/cta/v1.91/LongTradeMessage.values");
    failures += check("ShortTradeMessage", "Siac/Cts.Output.Cta.v1.91/ShortTradeMessage.pcap", "siac/cts/output/cta/v1.91/ShortTradeMessage.values");
    failures += check("TradingStatusMessage", "Siac/Cts.Output.Cta.v1.91/TradingStatusMessage.pcap", "siac/cts/output/cta/v1.91/TradingStatusMessage.values");
    return failures == 0 ? 0 : 1;
}
