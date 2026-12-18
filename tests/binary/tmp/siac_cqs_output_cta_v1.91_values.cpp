// Siac.Cqs.Output.Cta.v1.91 canonical values, through the Tmp header: every value the Tmp reading hands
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
#include "cpp/binary/tmp/siac/cqs/output/cta/v1.91/siac_cqs_output_cta_v1_91.hpp"

// Siac Cqs Output Cta 1.91: the reading of its packets, through its Template Meta Programming header
namespace siac::cqs::output::cta::v1_91 {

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

// Special Long Quote Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_special_long_quote_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& special_long_quote_message_section_1_ = tmp::read<special_long_quote_message_section_1>(data + offset, bound - offset, handler); offset += special_long_quote_message_section_1::size;
    tmp::call(handler, special_long_quote_message_section_1_.template get<participant_timestamp>());
    tmp::call(handler, special_long_quote_message_section_1_.template get<adf_timestamp>());
    if (static_cast<bool>(tmp::rule(special_long_quote_message_section_1_.template get<national_bbo_indicator>()) == 'U')) {
        offset += tmp::take<national_best_bid_long_appendage>(data + offset, bound - offset, handler);
    }
    if (static_cast<bool>(tmp::rule(special_long_quote_message_section_1_.template get<national_bbo_indicator>()) == 'U')) {
        offset += tmp::take<national_best_offer_long_appendage>(data + offset, bound - offset, handler);
    }
    if (static_cast<bool>(tmp::rule(special_long_quote_message_section_1_.template get<national_bbo_indicator>()) == 'T')) {
        offset += tmp::take<national_best_bid_short_appendage>(data + offset, bound - offset, handler);
    }
    if (static_cast<bool>(tmp::rule(special_long_quote_message_section_1_.template get<national_bbo_indicator>()) == 'T')) {
        offset += tmp::take<national_best_offer_short_appendage>(data + offset, bound - offset, handler);
    }
    return offset;
}

// Short Quote Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_short_quote_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& short_quote_message_section_1_ = tmp::read<short_quote_message_section_1>(data + offset, bound - offset, handler); offset += short_quote_message_section_1::size;
    tmp::call(handler, short_quote_message_section_1_.template get<participant_timestamp>());
    if (static_cast<bool>(tmp::rule(short_quote_message_section_1_.template get<national_bbo_indicator>()) == 'U')) {
        offset += tmp::take<national_best_bid_long_appendage>(data + offset, bound - offset, handler);
    }
    if (static_cast<bool>(tmp::rule(short_quote_message_section_1_.template get<national_bbo_indicator>()) == 'U')) {
        offset += tmp::take<national_best_offer_long_appendage>(data + offset, bound - offset, handler);
    }
    if (static_cast<bool>(tmp::rule(short_quote_message_section_1_.template get<national_bbo_indicator>()) == 'T')) {
        offset += tmp::take<national_best_bid_short_appendage>(data + offset, bound - offset, handler);
    }
    if (static_cast<bool>(tmp::rule(short_quote_message_section_1_.template get<national_bbo_indicator>()) == 'T')) {
        offset += tmp::take<national_best_offer_short_appendage>(data + offset, bound - offset, handler);
    }
    return offset;
}

// Long Quote Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_long_quote_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& long_quote_message_section_1_ = tmp::read<long_quote_message_section_1>(data + offset, bound - offset, handler); offset += long_quote_message_section_1::size;
    tmp::call(handler, long_quote_message_section_1_.template get<participant_timestamp>());
    tmp::call(handler, long_quote_message_section_1_.template get<adf_timestamp>());
    if (static_cast<bool>(tmp::rule(long_quote_message_section_1_.template get<national_bbo_indicator>()) == 'U')) {
        offset += tmp::take<national_best_bid_long_appendage>(data + offset, bound - offset, handler);
    }
    if (static_cast<bool>(tmp::rule(long_quote_message_section_1_.template get<national_bbo_indicator>()) == 'U')) {
        offset += tmp::take<national_best_offer_long_appendage>(data + offset, bound - offset, handler);
    }
    if (static_cast<bool>(tmp::rule(long_quote_message_section_1_.template get<national_bbo_indicator>()) == 'T')) {
        offset += tmp::take<national_best_bid_short_appendage>(data + offset, bound - offset, handler);
    }
    if (static_cast<bool>(tmp::rule(long_quote_message_section_1_.template get<national_bbo_indicator>()) == 'T')) {
        offset += tmp::take<national_best_offer_short_appendage>(data + offset, bound - offset, handler);
    }
    return offset;
}

// Quote Message Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_quote_message_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const quote_message_type& quote_message_type_) {
    if (static_cast<bool>(tmp::rule(quote_message_type_) == 'A')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& auction_status_message_ = tmp::read<auction_status_message>(data + offset, bound - offset, handler); offset += auction_status_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(quote_message_type_) == 'L')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_long_quote_message(data + offset, bound - offset, handler);
        tmp::call(handler, long_quote_message{});
        return offset;
    }
    if (static_cast<bool>(tmp::rule(quote_message_type_) == 'Q')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_short_quote_message(data + offset, bound - offset, handler);
        tmp::call(handler, short_quote_message{});
        return offset;
    }
    if (static_cast<bool>(tmp::rule(quote_message_type_) == 'S')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_special_long_quote_message(data + offset, bound - offset, handler);
        tmp::call(handler, special_long_quote_message{});
        return offset;
    }
    tmp::unknown(handler, data, length);
    return length;
}

// Quote Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_quote_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& quote_message_section_1_ = tmp::read<quote_message_section_1>(data + offset, bound - offset, handler); offset += quote_message_section_1::size;
    offset += parse_quote_message_payload(data + offset, bound - offset, handler, quote_message_section_1_.template get<quote_message_type>());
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

// Control Message Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_control_message_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const control_message_type& control_message_type_) {
    if (static_cast<bool>(tmp::rule(control_message_type_) == 'A')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& start_of_day_message_ = tmp::read<start_of_day_message>(data + offset, bound - offset, handler); offset += start_of_day_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(control_message_type_) == 'C')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& finra_close_message_ = tmp::read<finra_close_message>(data + offset, bound - offset, handler); offset += finra_close_message::size;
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
    if (static_cast<bool>(tmp::rule(control_message_type_) == 'O')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& finra_open_message_ = tmp::read<finra_open_message>(data + offset, bound - offset, handler); offset += finra_open_message::size;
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
    if (static_cast<bool>(tmp::rule(message_category_) == 'M')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_market_status_message(data + offset, bound - offset, handler);
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_category_) == 'Q')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_quote_message(data + offset, bound - offset, handler);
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


} // namespace siac::cqs::output::cta::v1_91

namespace protocol = ::siac::cqs::output::cta::v1_91;

namespace {

// The handler the reading hands each type laid over a datagram's bytes to
struct Reader {
    canonical::Listing values;
    std::size_t index = 0;
    std::string entry;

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

    void operator()(const protocol::market_status_message&) {
        values[entry + ".categorypayload"] = "packet.message.categorypayload.marketstatusmessage";
    }

    void operator()(const protocol::quote_message&) {
        values[entry + ".categorypayload"] = "packet.message.categorypayload.quotemessage";
    }

    void operator()(const protocol::message_section_1& section) {
        entry = "packet.message[" + std::to_string(index++) + "]";
        if constexpr (requires { section.template get<protocol::message_length>(); }) { values[entry + ".messagelength"] = canonical::number(section.template get<protocol::message_length>().value()); }
        if constexpr (requires { section.template get<protocol::message_category>(); }) { values[entry + ".messagecategory"] = canonical::text(canonical::character(section.template get<protocol::message_category>().value())); }
    }

    void operator()(const protocol::administrative_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::administrative_message_type>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagetype"] = canonical::text(canonical::character(section.template get<protocol::administrative_message_type>().value())); }
    }

    void operator()(const protocol::administrative_unformatted_message& message) {
        values[entry + ".categorypayload.administrativemessage.administrativemessagepayload"] = "packet.message.categorypayload.administrativemessage.administrativemessagepayload.administrativeunformattedmessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.administrativeunformattedmessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.administrativeunformattedmessage.participanttimestamp.seconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.administrativemessage.administrativemessagepayload.administrativeunformattedmessage.participanttimestamp.nanoseconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>().value()); }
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
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startofdaymessage.participanttimestamp.seconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startofdaymessage.participanttimestamp.nanoseconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startofdaymessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startofdaymessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startofdaymessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::finra_close_message& message) {
        values[entry + ".categorypayload.controlmessage.controlmessagepayload"] = "packet.message.categorypayload.controlmessage.controlmessagepayload.finraclosemessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.finraclosemessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.finraclosemessage.participanttimestamp.seconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.finraclosemessage.participanttimestamp.nanoseconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.finraclosemessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.finraclosemessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.finraclosemessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::reset_block_sequence_number_message& message) {
        values[entry + ".categorypayload.controlmessage.controlmessagepayload"] = "packet.message.categorypayload.controlmessage.controlmessagepayload.resetblocksequencenumbermessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.resetblocksequencenumbermessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.resetblocksequencenumbermessage.participanttimestamp.seconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.resetblocksequencenumbermessage.participanttimestamp.nanoseconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.resetblocksequencenumbermessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.resetblocksequencenumbermessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.resetblocksequencenumbermessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::start_of_test_cycle_message& message) {
        values[entry + ".categorypayload.controlmessage.controlmessagepayload"] = "packet.message.categorypayload.controlmessage.controlmessagepayload.startoftestcyclemessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startoftestcyclemessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startoftestcyclemessage.participanttimestamp.seconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startoftestcyclemessage.participanttimestamp.nanoseconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startoftestcyclemessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startoftestcyclemessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.startoftestcyclemessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::end_of_test_cycle_message& message) {
        values[entry + ".categorypayload.controlmessage.controlmessagepayload"] = "packet.message.categorypayload.controlmessage.controlmessagepayload.endoftestcyclemessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endoftestcyclemessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endoftestcyclemessage.participanttimestamp.seconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endoftestcyclemessage.participanttimestamp.nanoseconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endoftestcyclemessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endoftestcyclemessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endoftestcyclemessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::finra_open_message& message) {
        values[entry + ".categorypayload.controlmessage.controlmessagepayload"] = "packet.message.categorypayload.controlmessage.controlmessagepayload.finraopenmessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.finraopenmessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.finraopenmessage.participanttimestamp.seconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.finraopenmessage.participanttimestamp.nanoseconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.finraopenmessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.finraopenmessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.finraopenmessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::disaster_recovery_data_center_activation_message& message) {
        values[entry + ".categorypayload.controlmessage.controlmessagepayload"] = "packet.message.categorypayload.controlmessage.controlmessagepayload.disasterrecoverydatacenteractivationmessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.disasterrecoverydatacenteractivationmessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.disasterrecoverydatacenteractivationmessage.participanttimestamp.seconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.disasterrecoverydatacenteractivationmessage.participanttimestamp.nanoseconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.disasterrecoverydatacenteractivationmessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.disasterrecoverydatacenteractivationmessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.disasterrecoverydatacenteractivationmessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::line_integrity_message& message) {
        values[entry + ".categorypayload.controlmessage.controlmessagepayload"] = "packet.message.categorypayload.controlmessage.controlmessagepayload.lineintegritymessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.lineintegritymessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.lineintegritymessage.participanttimestamp.seconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.lineintegritymessage.participanttimestamp.nanoseconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.lineintegritymessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.lineintegritymessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.lineintegritymessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::end_of_day_message& message) {
        values[entry + ".categorypayload.controlmessage.controlmessagepayload"] = "packet.message.categorypayload.controlmessage.controlmessagepayload.endofdaymessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endofdaymessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endofdaymessage.participanttimestamp.seconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endofdaymessage.participanttimestamp.nanoseconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endofdaymessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endofdaymessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.controlmessage.controlmessagepayload.endofdaymessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
    }

    void operator()(const protocol::market_status_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::market_status_message_type>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagetype"] = canonical::text(canonical::character(section.template get<protocol::market_status_message_type>().value())); }
    }

    void operator()(const protocol::market_wide_circuit_breaker_decline_level_status_message& message) {
        values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload"] = "packet.message.categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerdeclinelevelstatusmessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerdeclinelevelstatusmessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerdeclinelevelstatusmessage.participanttimestamp.seconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerdeclinelevelstatusmessage.participanttimestamp.nanoseconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>().value()); }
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
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerstatusmessage.participanttimestamp.seconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerstatusmessage.participanttimestamp.nanoseconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerstatusmessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerstatusmessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerstatusmessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::market_wide_circuit_breaker_level_indicator>(); }) { values[entry + ".categorypayload.marketstatusmessage.marketstatusmessagepayload.marketwidecircuitbreakerstatusmessage.marketwidecircuitbreakerlevelindicator"] = canonical::text(canonical::character(message.template get<protocol::market_wide_circuit_breaker_level_indicator>().value())); }
    }

    void operator()(const protocol::quote_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::quote_message_type>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagetype"] = canonical::text(canonical::character(section.template get<protocol::quote_message_type>().value())); }
    }

    void operator()(const protocol::auction_status_message& message) {
        values[entry + ".categorypayload.quotemessage.quotemessagepayload"] = "packet.message.categorypayload.quotemessage.quotemessagepayload.auctionstatusmessage";
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.auctionstatusmessage.participantid"] = canonical::text(canonical::character(message.template get<protocol::participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.auctionstatusmessage.participanttimestamp.seconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.auctionstatusmessage.participanttimestamp.nanoseconds"] = canonical::number(message.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { message.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.auctionstatusmessage.messageid"] = canonical::number(message.template get<protocol::message_id>().value()); }
        if constexpr (requires { message.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.auctionstatusmessage.transactionid"] = canonical::number(message.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { message.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.auctionstatusmessage.participantreferencenumber"] = canonical::number(message.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { message.template get<protocol::security_symbol_long>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.auctionstatusmessage.securitysymbollong"] = canonical::text(std::string(message.template get<protocol::security_symbol_long>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.auctionstatusmessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { message.template get<protocol::auction_collar_reference_price>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.auctionstatusmessage.auctioncollarreferenceprice"] = (static_cast<std::uint64_t>(message.template get<protocol::auction_collar_reference_price>().value()) != 0x0ULL ? canonical::scaled(message.template get<protocol::auction_collar_reference_price>().value(), -6) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::auction_collar_upper_threshold_price>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.auctionstatusmessage.auctioncollarupperthresholdprice"] = (static_cast<std::uint64_t>(message.template get<protocol::auction_collar_upper_threshold_price>().value()) != 0x0ULL ? canonical::scaled(message.template get<protocol::auction_collar_upper_threshold_price>().value(), -6) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::auction_collar_lower_threshold_price>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.auctionstatusmessage.auctioncollarlowerthresholdprice"] = (static_cast<std::uint64_t>(message.template get<protocol::auction_collar_lower_threshold_price>().value()) != 0x0ULL ? canonical::scaled(message.template get<protocol::auction_collar_lower_threshold_price>().value(), -6) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::number_of_extensions>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.auctionstatusmessage.numberofextensions"] = canonical::number(message.template get<protocol::number_of_extensions>().value()); }
        if constexpr (requires { message.template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.auctionstatusmessage.shortsalerestrictionindicator"] = canonical::text(canonical::character(message.template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::primary_listing_market_participant_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.auctionstatusmessage.primarylistingmarketparticipantid"] = canonical::text(canonical::character(message.template get<protocol::primary_listing_market_participant_id>().value())); }
        if constexpr (requires { message.template get<protocol::financial_status_indicator>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.auctionstatusmessage.financialstatusindicator"] = canonical::text(canonical::character(message.template get<protocol::financial_status_indicator>().value())); }
        if constexpr (requires { message.template get<protocol::future>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.auctionstatusmessage.future"] = canonical::text(canonical::character(message.template get<protocol::future>().value()), ' ', false); }
    }

    void operator()(const protocol::long_quote_message&) {
        values[entry + ".categorypayload.quotemessage.quotemessagepayload"] = "packet.message.categorypayload.quotemessage.quotemessagepayload.longquotemessage";
    }

    void operator()(const protocol::long_quote_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.participantid"] = canonical::text(canonical::character(section.template get<protocol::participant_id>().value())); }
        if constexpr (requires { section.template get<protocol::participant_timestamp>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.participanttimestamp.seconds"] = canonical::number(section.template get<protocol::participant_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { section.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.participanttimestamp.nanoseconds"] = canonical::number(section.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { section.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.messageid"] = canonical::number(section.template get<protocol::message_id>().value()); }
        if constexpr (requires { section.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.transactionid"] = canonical::number(section.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { section.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.participantreferencenumber"] = canonical::number(section.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { section.template get<protocol::security_symbol_long>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.securitysymbollong"] = canonical::text(std::string(section.template get<protocol::security_symbol_long>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.instrumenttype"] = canonical::text(canonical::character(section.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { section.template get<protocol::quote_condition>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.quotecondition"] = canonical::text(canonical::character(section.template get<protocol::quote_condition>().value())); }
        if constexpr (requires { section.template get<protocol::security_status_indicator>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.securitystatusindicator"] = canonical::text(canonical::character(section.template get<protocol::security_status_indicator>().value())); }
        if constexpr (requires { section.template get<protocol::bid_price_lower_limit_price_band>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.bidpricelowerlimitpriceband"] = canonical::scaled(section.template get<protocol::bid_price_lower_limit_price_band>().value(), -6); }
        if constexpr (requires { section.template get<protocol::bid_size_long>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.bidsizelong"] = canonical::number(section.template get<protocol::bid_size_long>().value()); }
        if constexpr (requires { section.template get<protocol::offer_price_upper_limit_price_band>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.offerpriceupperlimitpriceband"] = canonical::scaled(section.template get<protocol::offer_price_upper_limit_price_band>().value(), -6); }
        if constexpr (requires { section.template get<protocol::offer_size_long>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.offersizelong"] = canonical::number(section.template get<protocol::offer_size_long>().value()); }
        if constexpr (requires { section.template get<protocol::retail_interest_indicator>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.retailinterestindicator"] = canonical::text(canonical::character(section.template get<protocol::retail_interest_indicator>().value())); }
        if constexpr (requires { section.template get<protocol::settlement_condition>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.settlementcondition"] = canonical::text(canonical::character(section.template get<protocol::settlement_condition>().value())); }
        if constexpr (requires { section.template get<protocol::market_condition>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.marketcondition"] = canonical::text(canonical::character(section.template get<protocol::market_condition>().value())); }
        if constexpr (requires { section.template get<protocol::finra_market_maker_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.finramarketmakerid"] = canonical::text(std::string(section.template get<protocol::finra_market_maker_id>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::finra_bbo_indicator>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.finrabboindicator"] = canonical::text(canonical::character(section.template get<protocol::finra_bbo_indicator>().value())); }
        if constexpr (requires { section.template get<protocol::adf_timestamp>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.adftimestamp.seconds"] = canonical::number(section.template get<protocol::adf_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { section.template get<protocol::adf_timestamp>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.adftimestamp.nanoseconds"] = canonical::number(section.template get<protocol::adf_timestamp>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { section.template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.shortsalerestrictionindicator"] = canonical::text(canonical::character(section.template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { section.template get<protocol::primary_listing_market_participant_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.primarylistingmarketparticipantid"] = canonical::text(canonical::character(section.template get<protocol::primary_listing_market_participant_id>().value())); }
        if constexpr (requires { section.template get<protocol::financial_status_indicator>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.financialstatusindicator"] = canonical::text(canonical::character(section.template get<protocol::financial_status_indicator>().value())); }
        if constexpr (requires { section.template get<protocol::sip_generated_message_identifier>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.sipgeneratedmessageidentifier"] = canonical::text(canonical::character(section.template get<protocol::sip_generated_message_identifier>().value())); }
        if constexpr (requires { section.template get<protocol::luld_indicator>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.luldindicator"] = canonical::text(canonical::character(section.template get<protocol::luld_indicator>().value())); }
        if constexpr (requires { section.template get<protocol::national_bbo_luld_indicator>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.nationalbboluldindicator"] = canonical::text(canonical::character(section.template get<protocol::national_bbo_luld_indicator>().value())); }
        if constexpr (requires { section.template get<protocol::national_bbo_indicator>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.longquotemessage.nationalbboindicator"] = canonical::text(canonical::character(section.template get<protocol::national_bbo_indicator>().value())); }
    }

    void operator()(const protocol::short_quote_message&) {
        values[entry + ".categorypayload.quotemessage.quotemessagepayload"] = "packet.message.categorypayload.quotemessage.quotemessagepayload.shortquotemessage";
    }

    void operator()(const protocol::short_quote_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.shortquotemessage.participantid"] = canonical::text(canonical::character(section.template get<protocol::participant_id>().value())); }
        if constexpr (requires { section.template get<protocol::participant_timestamp>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.shortquotemessage.participanttimestamp.seconds"] = canonical::number(section.template get<protocol::participant_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { section.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.shortquotemessage.participanttimestamp.nanoseconds"] = canonical::number(section.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { section.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.shortquotemessage.messageid"] = canonical::number(section.template get<protocol::message_id>().value()); }
        if constexpr (requires { section.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.shortquotemessage.transactionid"] = canonical::number(section.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { section.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.shortquotemessage.participantreferencenumber"] = canonical::number(section.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { section.template get<protocol::security_symbol_short>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.shortquotemessage.securitysymbolshort"] = canonical::text(std::string(section.template get<protocol::security_symbol_short>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::bid_price_short>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.shortquotemessage.bidpriceshort"] = canonical::scaled(section.template get<protocol::bid_price_short>().value(), -2); }
        if constexpr (requires { section.template get<protocol::bid_size_short>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.shortquotemessage.bidsizeshort"] = canonical::number(section.template get<protocol::bid_size_short>().value()); }
        if constexpr (requires { section.template get<protocol::offer_price_short>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.shortquotemessage.offerpriceshort"] = canonical::scaled(section.template get<protocol::offer_price_short>().value(), -2); }
        if constexpr (requires { section.template get<protocol::offer_size_short>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.shortquotemessage.offersizeshort"] = canonical::number(section.template get<protocol::offer_size_short>().value()); }
        if constexpr (requires { section.template get<protocol::primary_listing_market_participant_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.shortquotemessage.primarylistingmarketparticipantid"] = canonical::text(canonical::character(section.template get<protocol::primary_listing_market_participant_id>().value())); }
        if constexpr (requires { section.template get<protocol::national_bbo_indicator>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.shortquotemessage.nationalbboindicator"] = canonical::text(canonical::character(section.template get<protocol::national_bbo_indicator>().value())); }
    }

    void operator()(const protocol::special_long_quote_message&) {
        values[entry + ".categorypayload.quotemessage.quotemessagepayload"] = "packet.message.categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage";
    }

    void operator()(const protocol::special_long_quote_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::participant_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.participantid"] = canonical::text(canonical::character(section.template get<protocol::participant_id>().value())); }
        if constexpr (requires { section.template get<protocol::participant_timestamp>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.participanttimestamp.seconds"] = canonical::number(section.template get<protocol::participant_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { section.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.participanttimestamp.nanoseconds"] = canonical::number(section.template get<protocol::participant_timestamp>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { section.template get<protocol::message_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.messageid"] = canonical::number(section.template get<protocol::message_id>().value()); }
        if constexpr (requires { section.template get<protocol::transaction_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.transactionid"] = canonical::number(section.template get<protocol::transaction_id>().value()); }
        if constexpr (requires { section.template get<protocol::participant_reference_number>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.participantreferencenumber"] = canonical::number(section.template get<protocol::participant_reference_number>().value()); }
        if constexpr (requires { section.template get<protocol::security_symbol_long>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.securitysymbollong"] = canonical::text(std::string(section.template get<protocol::security_symbol_long>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::instrument_type>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.instrumenttype"] = canonical::text(canonical::character(section.template get<protocol::instrument_type>().value())); }
        if constexpr (requires { section.template get<protocol::quote_condition>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.quotecondition"] = canonical::text(canonical::character(section.template get<protocol::quote_condition>().value())); }
        if constexpr (requires { section.template get<protocol::security_status_indicator>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.securitystatusindicator"] = canonical::text(canonical::character(section.template get<protocol::security_status_indicator>().value())); }
        if constexpr (requires { section.template get<protocol::bid_price_long>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.bidpricelong"] = canonical::scaled(section.template get<protocol::bid_price_long>().value(), -6); }
        if constexpr (requires { section.template get<protocol::bid_size_long>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.bidsizelong"] = canonical::number(section.template get<protocol::bid_size_long>().value()); }
        if constexpr (requires { section.template get<protocol::offer_price_long>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.offerpricelong"] = canonical::scaled(section.template get<protocol::offer_price_long>().value(), -6); }
        if constexpr (requires { section.template get<protocol::offer_size_long>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.offersizelong"] = canonical::number(section.template get<protocol::offer_size_long>().value()); }
        if constexpr (requires { section.template get<protocol::retail_interest_indicator>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.retailinterestindicator"] = canonical::text(canonical::character(section.template get<protocol::retail_interest_indicator>().value())); }
        if constexpr (requires { section.template get<protocol::settlement_condition>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.settlementcondition"] = canonical::text(canonical::character(section.template get<protocol::settlement_condition>().value())); }
        if constexpr (requires { section.template get<protocol::market_condition>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.marketcondition"] = canonical::text(canonical::character(section.template get<protocol::market_condition>().value())); }
        if constexpr (requires { section.template get<protocol::finra_market_maker_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.finramarketmakerid"] = canonical::text(std::string(section.template get<protocol::finra_market_maker_id>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::finra_best_bid_quote_condition>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.finrabestbidquotecondition"] = canonical::text(canonical::character(section.template get<protocol::finra_best_bid_quote_condition>().value())); }
        if constexpr (requires { section.template get<protocol::finra_best_bid_price>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.finrabestbidprice"] = canonical::scaled(section.template get<protocol::finra_best_bid_price>().value(), -6); }
        if constexpr (requires { section.template get<protocol::finra_best_bid_size>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.finrabestbidsize"] = canonical::number(section.template get<protocol::finra_best_bid_size>().value()); }
        if constexpr (requires { section.template get<protocol::finra_best_bid_market_maker_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.finrabestbidmarketmakerid"] = canonical::text(std::string(section.template get<protocol::finra_best_bid_market_maker_id>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::finra_best_offer_quote_condition>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.finrabestofferquotecondition"] = canonical::text(canonical::character(section.template get<protocol::finra_best_offer_quote_condition>().value())); }
        if constexpr (requires { section.template get<protocol::finra_best_offer_price>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.finrabestofferprice"] = canonical::scaled(section.template get<protocol::finra_best_offer_price>().value(), -6); }
        if constexpr (requires { section.template get<protocol::finra_best_offer_size>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.finrabestoffersize"] = canonical::number(section.template get<protocol::finra_best_offer_size>().value()); }
        if constexpr (requires { section.template get<protocol::finra_best_offer_market_maker_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.finrabestoffermarketmakerid"] = canonical::text(std::string(section.template get<protocol::finra_best_offer_market_maker_id>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::adf_timestamp>().template get<protocol::seconds>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.adftimestamp.seconds"] = canonical::number(section.template get<protocol::adf_timestamp>().template get<protocol::seconds>().value()); }
        if constexpr (requires { section.template get<protocol::adf_timestamp>().template get<protocol::nanoseconds>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.adftimestamp.nanoseconds"] = canonical::number(section.template get<protocol::adf_timestamp>().template get<protocol::nanoseconds>().value()); }
        if constexpr (requires { section.template get<protocol::short_sale_restriction_indicator>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.shortsalerestrictionindicator"] = canonical::text(canonical::character(section.template get<protocol::short_sale_restriction_indicator>().value())); }
        if constexpr (requires { section.template get<protocol::primary_listing_market_participant_id>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.primarylistingmarketparticipantid"] = canonical::text(canonical::character(section.template get<protocol::primary_listing_market_participant_id>().value())); }
        if constexpr (requires { section.template get<protocol::financial_status_indicator>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.financialstatusindicator"] = canonical::text(canonical::character(section.template get<protocol::financial_status_indicator>().value())); }
        if constexpr (requires { section.template get<protocol::sip_generated_message_identifier>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.sipgeneratedmessageidentifier"] = canonical::text(canonical::character(section.template get<protocol::sip_generated_message_identifier>().value())); }
        if constexpr (requires { section.template get<protocol::finra_bbo_luld_indicator>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.finrabboluldindicator"] = canonical::text(canonical::character(section.template get<protocol::finra_bbo_luld_indicator>().value())); }
        if constexpr (requires { section.template get<protocol::national_bbo_luld_indicator>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.nationalbboluldindicator"] = canonical::text(canonical::character(section.template get<protocol::national_bbo_luld_indicator>().value())); }
        if constexpr (requires { section.template get<protocol::national_bbo_indicator>(); }) { values[entry + ".categorypayload.quotemessage.quotemessagepayload.speciallongquotemessage.nationalbboindicator"] = canonical::text(canonical::character(section.template get<protocol::national_bbo_indicator>().value())); }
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
    std::printf("== Siac.Cqs.Output.Cta.v1.91 (tmp values)\n");
    int failures = 0;
    failures += check("LongQuoteMessage", "Siac/Cqs.Output.Cta.v1.91/LongQuoteMessage.pcap", "siac/cqs/output/cta/v1.91/LongQuoteMessage.values");
    return failures == 0 ? 0 : 1;
}
