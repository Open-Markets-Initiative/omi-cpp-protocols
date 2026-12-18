// Cboe.C1Options.Complex.Pitch.v2.1.18 canonical values, through the Tmp header: every value the Tmp reading hands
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
#include "cpp/binary/tmp/cboe/c1options/complex/pitch/v2.1.18/cboe_c1options_complex_pitch_v2_1_18.hpp"

// Cboe C1Options Complex Pitch 2.1.18: the reading of its packets, through its Template Meta Programming header
namespace cboe::c1options::complex::pitch::v2_1_18 {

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

// Complex Instrument Definition Expanded Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_complex_instrument_definition_expanded_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& complex_instrument_definition_expanded_message_section_1_ = tmp::read<complex_instrument_definition_expanded_message_section_1>(data + offset, bound - offset, handler); offset += complex_instrument_definition_expanded_message_section_1::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(complex_instrument_definition_expanded_message_section_1_.template get<leg_count>()));
        while (count-- > 0) {
            offset += tmp::take<complex_instrument_leg>(data + offset, bound - offset, handler);
        }
    }
    return offset;
}

// Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const message_type& message_type_) {
    if (static_cast<bool>(tmp::rule(message_type_) == 0x20)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& time_message_ = tmp::read<time_message>(data + offset, bound - offset, handler); offset += time_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0x97)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& unit_clear_message_ = tmp::read<unit_clear_message>(data + offset, bound - offset, handler); offset += unit_clear_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0xBC)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& transaction_begin_ = tmp::read<transaction_begin>(data + offset, bound - offset, handler); offset += transaction_begin::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0xBD)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& transaction_end_message_ = tmp::read<transaction_end_message>(data + offset, bound - offset, handler); offset += transaction_end_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0x9A)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_complex_instrument_definition_expanded_message(data + offset, bound - offset, handler);
        tmp::call(handler, complex_instrument_definition_expanded_message{});
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0x2E)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& symbol_mapping_message_ = tmp::read<symbol_mapping_message>(data + offset, bound - offset, handler); offset += symbol_mapping_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0x21)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& add_order_long_message_ = tmp::read<add_order_long_message>(data + offset, bound - offset, handler); offset += add_order_long_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0x22)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& add_order_short_message_ = tmp::read<add_order_short_message>(data + offset, bound - offset, handler); offset += add_order_short_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0x2F)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& add_order_expanded_message_ = tmp::read<add_order_expanded_message>(data + offset, bound - offset, handler); offset += add_order_expanded_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0x23)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& order_executed_message_ = tmp::read<order_executed_message>(data + offset, bound - offset, handler); offset += order_executed_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0x24)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& order_executed_at_price_size_message_ = tmp::read<order_executed_at_price_size_message>(data + offset, bound - offset, handler); offset += order_executed_at_price_size_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0x25)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& reduce_size_long_message_ = tmp::read<reduce_size_long_message>(data + offset, bound - offset, handler); offset += reduce_size_long_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0x26)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& reduce_size_short_message_ = tmp::read<reduce_size_short_message>(data + offset, bound - offset, handler); offset += reduce_size_short_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0x27)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& modify_order_long_message_ = tmp::read<modify_order_long_message>(data + offset, bound - offset, handler); offset += modify_order_long_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0x28)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& modify_order_short_message_ = tmp::read<modify_order_short_message>(data + offset, bound - offset, handler); offset += modify_order_short_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0x29)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& delete_order_message_ = tmp::read<delete_order_message>(data + offset, bound - offset, handler); offset += delete_order_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0x2A)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& trade_long_message_ = tmp::read<trade_long_message>(data + offset, bound - offset, handler); offset += trade_long_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0x2B)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& trade_short_message_ = tmp::read<trade_short_message>(data + offset, bound - offset, handler); offset += trade_short_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0xAD)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& auction_notification_message_ = tmp::read<auction_notification_message>(data + offset, bound - offset, handler); offset += auction_notification_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0xAE)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& auction_cancel_message_ = tmp::read<auction_cancel_message>(data + offset, bound - offset, handler); offset += auction_cancel_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0xAF)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& auction_trade_message_ = tmp::read<auction_trade_message>(data + offset, bound - offset, handler); offset += auction_trade_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0x31)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& trading_status_message_ = tmp::read<trading_status_message>(data + offset, bound - offset, handler); offset += trading_status_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0xD1)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& auction_update_message_ = tmp::read<auction_update_message>(data + offset, bound - offset, handler); offset += auction_update_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0x96)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& auction_summary_message_ = tmp::read<auction_summary_message>(data + offset, bound - offset, handler); offset += auction_summary_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 0x2D)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& end_of_session_message_ = tmp::read<end_of_session_message>(data + offset, bound - offset, handler); offset += end_of_session_message::size;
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
    [[maybe_unused]] const auto& message_header_ = tmp::read<message_header>(data + offset, bound - offset, handler); offset += message_header::size;
    bound = static_cast<std::size_t>(tmp::rule(message_header_.template get<message_length>()));
    tmp::require(bound, length);
    offset += parse_payload(data + offset, bound - offset, handler, message_header_.template get<message_type>());
    return bound;
}

// Messages: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_messages([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const message_count& message_count_) {
    if (static_cast<bool>(tmp::rule(message_count_) == 0)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        tmp::call(handler, heartbeat{});
        return offset;
    }
    {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t end = static_cast<std::size_t>(static_cast<std::int64_t>(bound));
            tmp::require(end, bound);
            while (offset < end) {
                [[maybe_unused]] const std::size_t bound = end;
                offset += parse_message(data + offset, bound - offset, handler);
            }
        }
        return offset;
    }
}

// Packet: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_packet([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& packet_header_ = tmp::read<packet_header>(data + offset, bound - offset, handler); offset += packet_header::size;
    offset += parse_messages(data + offset, bound - offset, handler, packet_header_.template get<message_count>());
    return offset;
}


} // namespace cboe::c1options::complex::pitch::v2_1_18

namespace protocol = ::cboe::c1options::complex::pitch::v2_1_18;

namespace {

// The handler the reading hands each type laid over a datagram's bytes to
struct Reader {
    canonical::Listing values;
    std::size_t index = 0;
    std::string entry;
    std::size_t complex_instrument_leg_index = 0;

    // a type this test prints no values of
    template <typename T>
    void operator()(const T&) {}

    void operator()(const protocol::packet_header& header) {
        if constexpr (requires { header.template get<protocol::length_type>(); }) { values["packet.packetheader.length"] = canonical::number(header.template get<protocol::length_type>().value()); }
        if constexpr (requires { header.template get<protocol::message_count>(); }) { values["packet.packetheader.messagecount"] = canonical::number(header.template get<protocol::message_count>().value()); }
        if constexpr (requires { header.template get<protocol::unit>(); }) { values["packet.packetheader.unit"] = canonical::number(header.template get<protocol::unit>().value()); }
        if constexpr (requires { header.template get<protocol::sequence>(); }) { values["packet.packetheader.sequence"] = canonical::number(header.template get<protocol::sequence>().value()); }
    }

    void operator()(const protocol::message_header& header) {
        entry = "packet.messages.message[" + std::to_string(index++) + "]";
        complex_instrument_leg_index = 0;
        if constexpr (requires { header.template get<protocol::message_length>(); }) { values[entry + ".messageheader.messagelength"] = canonical::number(header.template get<protocol::message_length>().value()); }
        if constexpr (requires { header.template get<protocol::message_type>(); }) { values[entry + ".messageheader.messagetype"] = canonical::number(header.template get<protocol::message_type>().value()); }
    }

    void operator()(const protocol::time_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.timemessage";
        if constexpr (requires { message.template get<protocol::time>(); }) { values[entry + ".payload.timemessage.time"] = canonical::number(message.template get<protocol::time>().value()); }
    }

    void operator()(const protocol::unit_clear_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.unitclearmessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.unitclearmessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
    }

    void operator()(const protocol::transaction_begin& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.transactionbegin";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.transactionbegin.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
    }

    void operator()(const protocol::transaction_end_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.transactionendmessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.transactionendmessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
    }

    void operator()(const protocol::complex_instrument_definition_expanded_message&) {
        values[entry + ".payload"] = "packet.messages.message.payload.complexinstrumentdefinitionexpandedmessage";
    }

    void operator()(const protocol::symbol_mapping_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.symbolmappingmessage";
        if constexpr (requires { message.template get<protocol::feed_symbol>(); }) { values[entry + ".payload.symbolmappingmessage.feedsymbol"] = canonical::text(std::string(message.template get<protocol::feed_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::osi_symbol>(); }) { values[entry + ".payload.symbolmappingmessage.osisymbol"] = canonical::text(std::string(message.template get<protocol::osi_symbol>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::symbol_condition>(); }) { values[entry + ".payload.symbolmappingmessage.symbolcondition"] = canonical::text(canonical::character(message.template get<protocol::symbol_condition>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::underlying>(); }) { values[entry + ".payload.symbolmappingmessage.underlying"] = canonical::opened(std::string(message.template get<protocol::underlying>().value()), ' ', true, canonical::text(std::string(message.template get<protocol::underlying>().value()), ' ', false)); }
    }

    void operator()(const protocol::add_order_long_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.addorderlongmessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.addorderlongmessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
        if constexpr (requires { message.template get<protocol::order_id>(); }) { values[entry + ".payload.addorderlongmessage.orderid"] = canonical::number(message.template get<protocol::order_id>().value()); }
        if constexpr (requires { message.template get<protocol::side_indicator>(); }) { values[entry + ".payload.addorderlongmessage.sideindicator"] = canonical::text(canonical::character(message.template get<protocol::side_indicator>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::quantity>(); }) { values[entry + ".payload.addorderlongmessage.quantity"] = canonical::number(message.template get<protocol::quantity>().value()); }
        if constexpr (requires { message.template get<protocol::complex_instrument_id>(); }) { values[entry + ".payload.addorderlongmessage.complexinstrumentid"] = canonical::text(std::string(message.template get<protocol::complex_instrument_id>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::price>(); }) { values[entry + ".payload.addorderlongmessage.price"] = canonical::scaled(message.template get<protocol::price>().value(), -4); }
    }

    void operator()(const protocol::add_order_short_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.addordershortmessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.addordershortmessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
        if constexpr (requires { message.template get<protocol::order_id>(); }) { values[entry + ".payload.addordershortmessage.orderid"] = canonical::number(message.template get<protocol::order_id>().value()); }
        if constexpr (requires { message.template get<protocol::side_indicator>(); }) { values[entry + ".payload.addordershortmessage.sideindicator"] = canonical::text(canonical::character(message.template get<protocol::side_indicator>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::quantity_short>(); }) { values[entry + ".payload.addordershortmessage.quantityshort"] = canonical::number(message.template get<protocol::quantity_short>().value()); }
        if constexpr (requires { message.template get<protocol::complex_instrument_id>(); }) { values[entry + ".payload.addordershortmessage.complexinstrumentid"] = canonical::text(std::string(message.template get<protocol::complex_instrument_id>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::price_short>(); }) { values[entry + ".payload.addordershortmessage.priceshort"] = canonical::scaled(message.template get<protocol::price_short>().value(), -2); }
    }

    void operator()(const protocol::add_order_expanded_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.addorderexpandedmessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.addorderexpandedmessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
        if constexpr (requires { message.template get<protocol::order_id>(); }) { values[entry + ".payload.addorderexpandedmessage.orderid"] = canonical::number(message.template get<protocol::order_id>().value()); }
        if constexpr (requires { message.template get<protocol::side_indicator>(); }) { values[entry + ".payload.addorderexpandedmessage.sideindicator"] = canonical::text(canonical::character(message.template get<protocol::side_indicator>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::quantity>(); }) { values[entry + ".payload.addorderexpandedmessage.quantity"] = canonical::number(message.template get<protocol::quantity>().value()); }
        if constexpr (requires { message.template get<protocol::complex_instrument_id_8>(); }) { values[entry + ".payload.addorderexpandedmessage.complexinstrumentid8"] = canonical::text(std::string(message.template get<protocol::complex_instrument_id_8>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::price>(); }) { values[entry + ".payload.addorderexpandedmessage.price"] = canonical::scaled(message.template get<protocol::price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".payload.addorderexpandedmessage.participantid"] = canonical::opened(std::string(message.template get<protocol::participant_id>().value()), ' ', true, canonical::text(std::string(message.template get<protocol::participant_id>().value()), ' ', false)); }
        if constexpr (requires { message.template get<protocol::customer_indicator>(); }) { values[entry + ".payload.addorderexpandedmessage.customerindicator"] = canonical::text(canonical::character(message.template get<protocol::customer_indicator>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::client_id>(); }) { values[entry + ".payload.addorderexpandedmessage.clientid"] = canonical::opened(std::string(message.template get<protocol::client_id>().value()), ' ', true, canonical::text(std::string(message.template get<protocol::client_id>().value()), ' ', false)); }
    }

    void operator()(const protocol::order_executed_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.orderexecutedmessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.orderexecutedmessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
        if constexpr (requires { message.template get<protocol::order_id>(); }) { values[entry + ".payload.orderexecutedmessage.orderid"] = canonical::number(message.template get<protocol::order_id>().value()); }
        if constexpr (requires { message.template get<protocol::executed_quantity>(); }) { values[entry + ".payload.orderexecutedmessage.executedquantity"] = canonical::number(message.template get<protocol::executed_quantity>().value()); }
        if constexpr (requires { message.template get<protocol::execution_id>(); }) { values[entry + ".payload.orderexecutedmessage.executionid"] = canonical::number(message.template get<protocol::execution_id>().value()); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.orderexecutedmessage.tradecondition"] = canonical::text(canonical::character(message.template get<protocol::trade_condition>().value()), ' ', false); }
    }

    void operator()(const protocol::order_executed_at_price_size_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.orderexecutedatpricesizemessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.orderexecutedatpricesizemessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
        if constexpr (requires { message.template get<protocol::order_id>(); }) { values[entry + ".payload.orderexecutedatpricesizemessage.orderid"] = canonical::number(message.template get<protocol::order_id>().value()); }
        if constexpr (requires { message.template get<protocol::executed_quantity>(); }) { values[entry + ".payload.orderexecutedatpricesizemessage.executedquantity"] = canonical::number(message.template get<protocol::executed_quantity>().value()); }
        if constexpr (requires { message.template get<protocol::remaining_quantity>(); }) { values[entry + ".payload.orderexecutedatpricesizemessage.remainingquantity"] = canonical::number(message.template get<protocol::remaining_quantity>().value()); }
        if constexpr (requires { message.template get<protocol::execution_id>(); }) { values[entry + ".payload.orderexecutedatpricesizemessage.executionid"] = canonical::number(message.template get<protocol::execution_id>().value()); }
        if constexpr (requires { message.template get<protocol::price>(); }) { values[entry + ".payload.orderexecutedatpricesizemessage.price"] = canonical::scaled(message.template get<protocol::price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.orderexecutedatpricesizemessage.tradecondition"] = canonical::text(canonical::character(message.template get<protocol::trade_condition>().value()), ' ', false); }
    }

    void operator()(const protocol::reduce_size_long_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.reducesizelongmessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.reducesizelongmessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
        if constexpr (requires { message.template get<protocol::order_id>(); }) { values[entry + ".payload.reducesizelongmessage.orderid"] = canonical::number(message.template get<protocol::order_id>().value()); }
        if constexpr (requires { message.template get<protocol::canceled_quantity>(); }) { values[entry + ".payload.reducesizelongmessage.canceledquantity"] = canonical::number(message.template get<protocol::canceled_quantity>().value()); }
    }

    void operator()(const protocol::reduce_size_short_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.reducesizeshortmessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.reducesizeshortmessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
        if constexpr (requires { message.template get<protocol::order_id>(); }) { values[entry + ".payload.reducesizeshortmessage.orderid"] = canonical::number(message.template get<protocol::order_id>().value()); }
        if constexpr (requires { message.template get<protocol::canceled_quantity_short>(); }) { values[entry + ".payload.reducesizeshortmessage.canceledquantityshort"] = canonical::number(message.template get<protocol::canceled_quantity_short>().value()); }
    }

    void operator()(const protocol::modify_order_long_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.modifyorderlongmessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.modifyorderlongmessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
        if constexpr (requires { message.template get<protocol::order_id>(); }) { values[entry + ".payload.modifyorderlongmessage.orderid"] = canonical::number(message.template get<protocol::order_id>().value()); }
        if constexpr (requires { message.template get<protocol::quantity>(); }) { values[entry + ".payload.modifyorderlongmessage.quantity"] = canonical::number(message.template get<protocol::quantity>().value()); }
        if constexpr (requires { message.template get<protocol::price>(); }) { values[entry + ".payload.modifyorderlongmessage.price"] = canonical::scaled(message.template get<protocol::price>().value(), -4); }
    }

    void operator()(const protocol::modify_order_short_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.modifyordershortmessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.modifyordershortmessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
        if constexpr (requires { message.template get<protocol::order_id>(); }) { values[entry + ".payload.modifyordershortmessage.orderid"] = canonical::number(message.template get<protocol::order_id>().value()); }
        if constexpr (requires { message.template get<protocol::quantity_short>(); }) { values[entry + ".payload.modifyordershortmessage.quantityshort"] = canonical::number(message.template get<protocol::quantity_short>().value()); }
        if constexpr (requires { message.template get<protocol::price_short>(); }) { values[entry + ".payload.modifyordershortmessage.priceshort"] = canonical::scaled(message.template get<protocol::price_short>().value(), -2); }
    }

    void operator()(const protocol::delete_order_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.deleteordermessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.deleteordermessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
        if constexpr (requires { message.template get<protocol::order_id>(); }) { values[entry + ".payload.deleteordermessage.orderid"] = canonical::number(message.template get<protocol::order_id>().value()); }
    }

    void operator()(const protocol::trade_long_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.tradelongmessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.tradelongmessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
        if constexpr (requires { message.template get<protocol::order_id>(); }) { values[entry + ".payload.tradelongmessage.orderid"] = canonical::number(message.template get<protocol::order_id>().value()); }
        if constexpr (requires { message.template get<protocol::side_indicator>(); }) { values[entry + ".payload.tradelongmessage.sideindicator"] = canonical::text(canonical::character(message.template get<protocol::side_indicator>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::quantity>(); }) { values[entry + ".payload.tradelongmessage.quantity"] = canonical::number(message.template get<protocol::quantity>().value()); }
        if constexpr (requires { message.template get<protocol::complex_instrument_id>(); }) { values[entry + ".payload.tradelongmessage.complexinstrumentid"] = canonical::text(std::string(message.template get<protocol::complex_instrument_id>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::price>(); }) { values[entry + ".payload.tradelongmessage.price"] = canonical::scaled(message.template get<protocol::price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::execution_id>(); }) { values[entry + ".payload.tradelongmessage.executionid"] = canonical::number(message.template get<protocol::execution_id>().value()); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.tradelongmessage.tradecondition"] = canonical::text(canonical::character(message.template get<protocol::trade_condition>().value()), ' ', false); }
    }

    void operator()(const protocol::trade_short_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.tradeshortmessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.tradeshortmessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
        if constexpr (requires { message.template get<protocol::order_id>(); }) { values[entry + ".payload.tradeshortmessage.orderid"] = canonical::number(message.template get<protocol::order_id>().value()); }
        if constexpr (requires { message.template get<protocol::side_indicator>(); }) { values[entry + ".payload.tradeshortmessage.sideindicator"] = canonical::text(canonical::character(message.template get<protocol::side_indicator>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::quantity_short>(); }) { values[entry + ".payload.tradeshortmessage.quantityshort"] = canonical::number(message.template get<protocol::quantity_short>().value()); }
        if constexpr (requires { message.template get<protocol::complex_instrument_id>(); }) { values[entry + ".payload.tradeshortmessage.complexinstrumentid"] = canonical::text(std::string(message.template get<protocol::complex_instrument_id>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::price_short>(); }) { values[entry + ".payload.tradeshortmessage.priceshort"] = canonical::scaled(message.template get<protocol::price_short>().value(), -2); }
        if constexpr (requires { message.template get<protocol::execution_id>(); }) { values[entry + ".payload.tradeshortmessage.executionid"] = canonical::number(message.template get<protocol::execution_id>().value()); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.tradeshortmessage.tradecondition"] = canonical::text(canonical::character(message.template get<protocol::trade_condition>().value()), ' ', false); }
    }

    void operator()(const protocol::auction_notification_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.auctionnotificationmessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.auctionnotificationmessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
        if constexpr (requires { message.template get<protocol::complex_instrument_id>(); }) { values[entry + ".payload.auctionnotificationmessage.complexinstrumentid"] = canonical::text(std::string(message.template get<protocol::complex_instrument_id>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::auction_id>(); }) { values[entry + ".payload.auctionnotificationmessage.auctionid"] = canonical::number(message.template get<protocol::auction_id>().value()); }
        if constexpr (requires { message.template get<protocol::auction_type>(); }) { values[entry + ".payload.auctionnotificationmessage.auctiontype"] = canonical::text(canonical::character(message.template get<protocol::auction_type>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::side_indicator>(); }) { values[entry + ".payload.auctionnotificationmessage.sideindicator"] = canonical::text(canonical::character(message.template get<protocol::side_indicator>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::price>(); }) { values[entry + ".payload.auctionnotificationmessage.price"] = canonical::scaled(message.template get<protocol::price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::quantity>(); }) { values[entry + ".payload.auctionnotificationmessage.quantity"] = canonical::number(message.template get<protocol::quantity>().value()); }
        if constexpr (requires { message.template get<protocol::customer_indicator>(); }) { values[entry + ".payload.auctionnotificationmessage.customerindicator"] = canonical::text(canonical::character(message.template get<protocol::customer_indicator>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::participant_id>(); }) { values[entry + ".payload.auctionnotificationmessage.participantid"] = canonical::opened(std::string(message.template get<protocol::participant_id>().value()), ' ', true, canonical::text(std::string(message.template get<protocol::participant_id>().value()), ' ', false)); }
        if constexpr (requires { message.template get<protocol::auction_end_offset>(); }) { values[entry + ".payload.auctionnotificationmessage.auctionendoffset"] = canonical::number(message.template get<protocol::auction_end_offset>().value()); }
        if constexpr (requires { message.template get<protocol::client_id>(); }) { values[entry + ".payload.auctionnotificationmessage.clientid"] = canonical::opened(std::string(message.template get<protocol::client_id>().value()), ' ', true, canonical::text(std::string(message.template get<protocol::client_id>().value()), ' ', false)); }
    }

    void operator()(const protocol::auction_cancel_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.auctioncancelmessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.auctioncancelmessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
        if constexpr (requires { message.template get<protocol::auction_id>(); }) { values[entry + ".payload.auctioncancelmessage.auctionid"] = canonical::number(message.template get<protocol::auction_id>().value()); }
    }

    void operator()(const protocol::auction_trade_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.auctiontrademessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.auctiontrademessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
        if constexpr (requires { message.template get<protocol::auction_id>(); }) { values[entry + ".payload.auctiontrademessage.auctionid"] = canonical::number(message.template get<protocol::auction_id>().value()); }
        if constexpr (requires { message.template get<protocol::execution_id>(); }) { values[entry + ".payload.auctiontrademessage.executionid"] = canonical::number(message.template get<protocol::execution_id>().value()); }
        if constexpr (requires { message.template get<protocol::price>(); }) { values[entry + ".payload.auctiontrademessage.price"] = canonical::scaled(message.template get<protocol::price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::quantity>(); }) { values[entry + ".payload.auctiontrademessage.quantity"] = canonical::number(message.template get<protocol::quantity>().value()); }
    }

    void operator()(const protocol::trading_status_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.tradingstatusmessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.tradingstatusmessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
        if constexpr (requires { message.template get<protocol::complex_symbol_id>(); }) { values[entry + ".payload.tradingstatusmessage.complexsymbolid"] = canonical::text(std::string(message.template get<protocol::complex_symbol_id>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::trading_status>(); }) { values[entry + ".payload.tradingstatusmessage.tradingstatus"] = canonical::text(canonical::character(message.template get<protocol::trading_status>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::gth_trading_status>(); }) { values[entry + ".payload.tradingstatusmessage.gthtradingstatus"] = canonical::text(canonical::character(message.template get<protocol::gth_trading_status>().value()), ' ', false); }
    }

    void operator()(const protocol::auction_update_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.auctionupdatemessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.auctionupdatemessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
        if constexpr (requires { message.template get<protocol::complex_instrument_id_8>(); }) { values[entry + ".payload.auctionupdatemessage.complexinstrumentid8"] = canonical::text(std::string(message.template get<protocol::complex_instrument_id_8>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::auction_opening_type>(); }) { values[entry + ".payload.auctionupdatemessage.auctionopeningtype"] = canonical::text(canonical::character(message.template get<protocol::auction_opening_type>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::reference_price>(); }) { values[entry + ".payload.auctionupdatemessage.referenceprice"] = canonical::scaled(message.template get<protocol::reference_price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::buy_contracts>(); }) { values[entry + ".payload.auctionupdatemessage.buycontracts"] = canonical::number(message.template get<protocol::buy_contracts>().value()); }
        if constexpr (requires { message.template get<protocol::sell_contracts>(); }) { values[entry + ".payload.auctionupdatemessage.sellcontracts"] = canonical::number(message.template get<protocol::sell_contracts>().value()); }
        if constexpr (requires { message.template get<protocol::indicative_price>(); }) { values[entry + ".payload.auctionupdatemessage.indicativeprice"] = canonical::scaled(message.template get<protocol::indicative_price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::auction_only_price>(); }) { values[entry + ".payload.auctionupdatemessage.auctiononlyprice"] = canonical::scaled(message.template get<protocol::auction_only_price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::opening_condition>(); }) { values[entry + ".payload.auctionupdatemessage.openingcondition"] = canonical::text(canonical::character(message.template get<protocol::opening_condition>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::composite_market_bid_price>(); }) { values[entry + ".payload.auctionupdatemessage.compositemarketbidprice"] = canonical::scaled(message.template get<protocol::composite_market_bid_price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::composite_market_offer_price>(); }) { values[entry + ".payload.auctionupdatemessage.compositemarketofferprice"] = canonical::scaled(message.template get<protocol::composite_market_offer_price>().value(), -4); }
    }

    void operator()(const protocol::auction_summary_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.auctionsummarymessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.auctionsummarymessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
        if constexpr (requires { message.template get<protocol::complex_instrument_id_8>(); }) { values[entry + ".payload.auctionsummarymessage.complexinstrumentid8"] = canonical::text(std::string(message.template get<protocol::complex_instrument_id_8>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::auction_opening_type>(); }) { values[entry + ".payload.auctionsummarymessage.auctionopeningtype"] = canonical::text(canonical::character(message.template get<protocol::auction_opening_type>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::price>(); }) { values[entry + ".payload.auctionsummarymessage.price"] = canonical::scaled(message.template get<protocol::price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::quantity>(); }) { values[entry + ".payload.auctionsummarymessage.quantity"] = canonical::number(message.template get<protocol::quantity>().value()); }
    }

    void operator()(const protocol::end_of_session_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.endofsessionmessage";
        if constexpr (requires { message.template get<protocol::time_offset>(); }) { values[entry + ".payload.endofsessionmessage.timeoffset"] = canonical::number(message.template get<protocol::time_offset>().value()); }
    }

    void operator()(const protocol::complex_instrument_definition_expanded_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::time_offset>(); }) { values[entry + ".payload.complexinstrumentdefinitionexpandedmessage.timeoffset"] = canonical::number(section.template get<protocol::time_offset>().value()); }
        if constexpr (requires { section.template get<protocol::complex_instrument_id>(); }) { values[entry + ".payload.complexinstrumentdefinitionexpandedmessage.complexinstrumentid"] = canonical::text(std::string(section.template get<protocol::complex_instrument_id>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::complex_instrument_underlying>(); }) { values[entry + ".payload.complexinstrumentdefinitionexpandedmessage.complexinstrumentunderlying"] = canonical::text(std::string(section.template get<protocol::complex_instrument_underlying>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::complex_instrument_type>(); }) { values[entry + ".payload.complexinstrumentdefinitionexpandedmessage.complexinstrumenttype"] = canonical::text(std::string(section.template get<protocol::complex_instrument_type>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::leg_count>(); }) { values[entry + ".payload.complexinstrumentdefinitionexpandedmessage.legcount"] = canonical::number(section.template get<protocol::leg_count>().value()); }
    }

    void operator()(const protocol::complex_instrument_leg& read) {
        const std::string complex_instrument_leg_at = std::string{entry + ".payload.complexinstrumentdefinitionexpandedmessage.complexinstrumentleg"} + "[" + std::to_string(complex_instrument_leg_index++) + "]";
        if constexpr (requires { read.template get<protocol::leg_symbol>(); }) { values[complex_instrument_leg_at + ".legsymbol"] = canonical::text(std::string(read.template get<protocol::leg_symbol>().value()), ' ', false); }
        if constexpr (requires { read.template get<protocol::leg_ratio>(); }) { values[complex_instrument_leg_at + ".legratio"] = canonical::number(read.template get<protocol::leg_ratio>().value()); }
        if constexpr (requires { read.template get<protocol::leg_security_type>(); }) { values[complex_instrument_leg_at + ".legsecuritytype"] = canonical::text(canonical::character(read.template get<protocol::leg_security_type>().value()), ' ', false); }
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
    std::printf("== Cboe.C1Options.Complex.Pitch.v2.1.18 (tmp values)\n");
    int failures = 0;
    failures += check("AuctionCancelMessage", "Cboe/C1Options.Complex.Pitch.v2.1.18/AuctionCancelMessage.pcap", "cboe/c1options/complex/pitch/v2.1.18/AuctionCancelMessage.values");
    failures += check("AuctionNotificationMessage", "Cboe/C1Options.Complex.Pitch.v2.1.18/AuctionNotificationMessage.pcap", "cboe/c1options/complex/pitch/v2.1.18/AuctionNotificationMessage.values");
    failures += check("AuctionUpdateMessage", "Cboe/C1Options.Complex.Pitch.v2.1.18/AuctionUpdateMessage.pcap", "cboe/c1options/complex/pitch/v2.1.18/AuctionUpdateMessage.values");
    failures += check("ComplexInstrumentDefinitionExpandedMessage", "Cboe/C1Options.Complex.Pitch.v2.1.18/ComplexInstrumentDefinitionExpandedMessage.pcap", "cboe/c1options/complex/pitch/v2.1.18/ComplexInstrumentDefinitionExpandedMessage.values");
    failures += check("DeleteOrderMessage", "Cboe/C1Options.Complex.Pitch.v2.1.18/DeleteOrderMessage.pcap", "cboe/c1options/complex/pitch/v2.1.18/DeleteOrderMessage.values");
    failures += check("Heartbeat", "Cboe/C1Options.Complex.Pitch.v2.1.18/Heartbeat.pcap", "cboe/c1options/complex/pitch/v2.1.18/Heartbeat.values");
    failures += check("ModifyOrderShortMessage", "Cboe/C1Options.Complex.Pitch.v2.1.18/ModifyOrderShortMessage.pcap", "cboe/c1options/complex/pitch/v2.1.18/ModifyOrderShortMessage.values");
    failures += check("OrderExecutedMessage", "Cboe/C1Options.Complex.Pitch.v2.1.18/OrderExecutedMessage.pcap", "cboe/c1options/complex/pitch/v2.1.18/OrderExecutedMessage.values");
    failures += check("SymbolMappingMessage", "Cboe/C1Options.Complex.Pitch.v2.1.18/SymbolMappingMessage.pcap", "cboe/c1options/complex/pitch/v2.1.18/SymbolMappingMessage.values");
    failures += check("TimeMessage", "Cboe/C1Options.Complex.Pitch.v2.1.18/TimeMessage.pcap", "cboe/c1options/complex/pitch/v2.1.18/TimeMessage.values");
    return failures == 0 ? 0 : 1;
}
