// Nasdaq.IseOptions.OrderComboFeed.Itch.v1.1 canonical values, through the Tmp header: every value the Tmp reading hands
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
#include "cpp/binary/tmp/nasdaq/iseoptions/ordercombofeed/itch/v1.1/nasdaq_iseoptions_ordercombofeed_itch_v1_1.hpp"

// Nasdaq IseOptions OrderComboFeed Itch 1.1: the reading of its packets, through its Template Meta Programming header
namespace nasdaq::iseoptions::ordercombofeed::itch::v1_1 {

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

// Complex Strategy Auction Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_complex_strategy_auction_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& complex_strategy_auction_message_section_1_ = tmp::read<complex_strategy_auction_message_section_1>(data + offset, bound - offset, handler); offset += complex_strategy_auction_message_section_1::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(complex_strategy_auction_message_section_1_.template get<number_of_responses>()));
        while (count-- > 0) {
            offset += tmp::take<auction_response>(data + offset, bound - offset, handler);
        }
    }
    return offset;
}

// Complex Strategy Directory Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_complex_strategy_directory_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& complex_strategy_directory_message_section_1_ = tmp::read<complex_strategy_directory_message_section_1>(data + offset, bound - offset, handler); offset += complex_strategy_directory_message_section_1::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(complex_strategy_directory_message_section_1_.template get<number_of_legs>()));
        while (count-- > 0) {
            offset += tmp::take<leg_information>(data + offset, bound - offset, handler);
        }
    }
    return offset;
}

// Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const message_type& message_type_) {
    if (static_cast<bool>(tmp::rule(message_type_) == 'S')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& system_event_message_ = tmp::read<system_event_message>(data + offset, bound - offset, handler); offset += system_event_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 'R')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_complex_strategy_directory_message(data + offset, bound - offset, handler);
        tmp::call(handler, complex_strategy_directory_message{});
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 'H')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& strategy_trading_action_message_ = tmp::read<strategy_trading_action_message>(data + offset, bound - offset, handler); offset += strategy_trading_action_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 'O')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& strategy_open_closed_message_ = tmp::read<strategy_open_closed_message>(data + offset, bound - offset, handler); offset += strategy_open_closed_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 'L')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& complex_strategy_order_on_book_message_ = tmp::read<complex_strategy_order_on_book_message>(data + offset, bound - offset, handler); offset += complex_strategy_order_on_book_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 'J')) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_complex_strategy_auction_message(data + offset, bound - offset, handler);
        tmp::call(handler, complex_strategy_auction_message{});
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
    bound = static_cast<std::size_t>(static_cast<std::int64_t>(tmp::count(tmp::rule(message_header_.template get<message_length>()))) + 2);
    tmp::require(bound, length);
    {
        const std::size_t size = static_cast<std::size_t>(static_cast<std::int64_t>(tmp::count(tmp::rule(message_header_.template get<message_length>()))) - 1);
        tmp::require(offset + size, bound);
        parse_payload(data + offset, size, handler, message_header_.template get<message_type>());
        offset += size;
    }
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
    if (static_cast<bool>(tmp::rule(message_count_) == 65535)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        tmp::call(handler, end_of_session{});
        return offset;
    }
    {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            std::size_t count = static_cast<std::size_t>(tmp::rule(message_count_));
            while (count-- > 0) {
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


} // namespace nasdaq::iseoptions::ordercombofeed::itch::v1_1

namespace protocol = ::nasdaq::iseoptions::ordercombofeed::itch::v1_1;

namespace {

// The handler the reading hands each type laid over a datagram's bytes to
struct Reader {
    canonical::Listing values;
    std::size_t index = 0;
    std::string entry;
    std::size_t leg_information_index = 0;
    std::size_t auction_response_index = 0;

    // a type this test prints no values of
    template <typename T>
    void operator()(const T&) {}

    void operator()(const protocol::packet_header& header) {
        if constexpr (requires { header.template get<protocol::session>(); }) { values["packet.packetheader.session"] = canonical::text(std::string(header.template get<protocol::session>().value()), '\0', false); }
        if constexpr (requires { header.template get<protocol::sequence_number>(); }) { values["packet.packetheader.sequencenumber"] = canonical::number(header.template get<protocol::sequence_number>().value()); }
        if constexpr (requires { header.template get<protocol::message_count>(); }) { values["packet.packetheader.messagecount"] = canonical::number(header.template get<protocol::message_count>().value()); }
    }

    void operator()(const protocol::message_header& header) {
        entry = "packet.messages.message[" + std::to_string(index++) + "]";
        leg_information_index = 0;
        auction_response_index = 0;
        if constexpr (requires { header.template get<protocol::message_length>(); }) { values[entry + ".messageheader.messagelength"] = canonical::number(header.template get<protocol::message_length>().value()); }
        if constexpr (requires { header.template get<protocol::message_type>(); }) { values[entry + ".messageheader.messagetype"] = canonical::text(canonical::character(header.template get<protocol::message_type>().value())); }
    }

    void operator()(const protocol::system_event_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.systemeventmessage";
        if constexpr (requires { message.template get<protocol::timestamp>(); }) { values[entry + ".payload.systemeventmessage.timestamp"] = canonical::number(message.template get<protocol::timestamp>().value()); }
        if constexpr (requires { message.template get<protocol::event_code>(); }) { values[entry + ".payload.systemeventmessage.eventcode"] = canonical::text(canonical::character(message.template get<protocol::event_code>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::current_year>(); }) { values[entry + ".payload.systemeventmessage.currentyear"] = canonical::number(message.template get<protocol::current_year>().value()); }
        if constexpr (requires { message.template get<protocol::current_month>(); }) { values[entry + ".payload.systemeventmessage.currentmonth"] = canonical::number(message.template get<protocol::current_month>().value()); }
        if constexpr (requires { message.template get<protocol::current_day>(); }) { values[entry + ".payload.systemeventmessage.currentday"] = canonical::number(message.template get<protocol::current_day>().value()); }
        if constexpr (requires { message.template get<protocol::version>(); }) { values[entry + ".payload.systemeventmessage.version"] = canonical::number(message.template get<protocol::version>().value()); }
        if constexpr (requires { message.template get<protocol::sub_version>(); }) { values[entry + ".payload.systemeventmessage.subversion"] = canonical::number(message.template get<protocol::sub_version>().value()); }
    }

    void operator()(const protocol::complex_strategy_directory_message&) {
        values[entry + ".payload"] = "packet.messages.message.payload.complexstrategydirectorymessage";
    }

    void operator()(const protocol::strategy_trading_action_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.strategytradingactionmessage";
        if constexpr (requires { message.template get<protocol::timestamp>(); }) { values[entry + ".payload.strategytradingactionmessage.timestamp"] = canonical::number(message.template get<protocol::timestamp>().value()); }
        if constexpr (requires { message.template get<protocol::strategy_id>(); }) { values[entry + ".payload.strategytradingactionmessage.strategyid"] = canonical::number(message.template get<protocol::strategy_id>().value()); }
        if constexpr (requires { message.template get<protocol::current_trading_state>(); }) { values[entry + ".payload.strategytradingactionmessage.currenttradingstate"] = canonical::text(canonical::character(message.template get<protocol::current_trading_state>().value()), ' ', false); }
    }

    void operator()(const protocol::strategy_open_closed_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.strategyopenclosedmessage";
        if constexpr (requires { message.template get<protocol::timestamp>(); }) { values[entry + ".payload.strategyopenclosedmessage.timestamp"] = canonical::number(message.template get<protocol::timestamp>().value()); }
        if constexpr (requires { message.template get<protocol::strategy_id>(); }) { values[entry + ".payload.strategyopenclosedmessage.strategyid"] = canonical::number(message.template get<protocol::strategy_id>().value()); }
        if constexpr (requires { message.template get<protocol::open_state>(); }) { values[entry + ".payload.strategyopenclosedmessage.openstate"] = canonical::text(canonical::character(message.template get<protocol::open_state>().value()), ' ', false); }
    }

    void operator()(const protocol::complex_strategy_order_on_book_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.complexstrategyorderonbookmessage";
        if constexpr (requires { message.template get<protocol::timestamp>(); }) { values[entry + ".payload.complexstrategyorderonbookmessage.timestamp"] = canonical::number(message.template get<protocol::timestamp>().value()); }
        if constexpr (requires { message.template get<protocol::strategy_id>(); }) { values[entry + ".payload.complexstrategyorderonbookmessage.strategyid"] = canonical::number(message.template get<protocol::strategy_id>().value()); }
        if constexpr (requires { message.template get<protocol::order_type>(); }) { values[entry + ".payload.complexstrategyorderonbookmessage.ordertype"] = canonical::text(canonical::character(message.template get<protocol::order_type>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::side>(); }) { values[entry + ".payload.complexstrategyorderonbookmessage.side"] = canonical::text(canonical::character(message.template get<protocol::side>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::price>(); }) { values[entry + ".payload.complexstrategyorderonbookmessage.price"] = canonical::scaled(message.template get<protocol::price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::size_type>(); }) { values[entry + ".payload.complexstrategyorderonbookmessage.size"] = canonical::number(message.template get<protocol::size_type>().value()); }
        if constexpr (requires { message.template get<protocol::exec_flag>(); }) { values[entry + ".payload.complexstrategyorderonbookmessage.execflag"] = canonical::text(canonical::character(message.template get<protocol::exec_flag>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::order_capacity>(); }) { values[entry + ".payload.complexstrategyorderonbookmessage.ordercapacity"] = canonical::text(canonical::character(message.template get<protocol::order_capacity>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::scope>(); }) { values[entry + ".payload.complexstrategyorderonbookmessage.scope"] = canonical::text(canonical::character(message.template get<protocol::scope>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::owner_id>(); }) { values[entry + ".payload.complexstrategyorderonbookmessage.ownerid"] = canonical::opened(std::string(message.template get<protocol::owner_id>().value()), ' ', true, canonical::text(std::string(message.template get<protocol::owner_id>().value()), ' ', false)); }
        if constexpr (requires { message.template get<protocol::giveup>(); }) { values[entry + ".payload.complexstrategyorderonbookmessage.giveup"] = canonical::opened(std::string(message.template get<protocol::giveup>().value()), ' ', true, canonical::text(std::string(message.template get<protocol::giveup>().value()), ' ', false)); }
        if constexpr (requires { message.template get<protocol::cmta>(); }) { values[entry + ".payload.complexstrategyorderonbookmessage.cmta"] = canonical::opened(std::string(message.template get<protocol::cmta>().value()), ' ', true, canonical::text(std::string(message.template get<protocol::cmta>().value()), ' ', false)); }
    }

    void operator()(const protocol::complex_strategy_auction_message&) {
        values[entry + ".payload"] = "packet.messages.message.payload.complexstrategyauctionmessage";
    }

    void operator()(const protocol::complex_strategy_directory_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::timestamp>(); }) { values[entry + ".payload.complexstrategydirectorymessage.timestamp"] = canonical::number(section.template get<protocol::timestamp>().value()); }
        if constexpr (requires { section.template get<protocol::strategy_id>(); }) { values[entry + ".payload.complexstrategydirectorymessage.strategyid"] = canonical::number(section.template get<protocol::strategy_id>().value()); }
        if constexpr (requires { section.template get<protocol::strategy_type>(); }) { values[entry + ".payload.complexstrategydirectorymessage.strategytype"] = canonical::text(canonical::character(section.template get<protocol::strategy_type>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::source>(); }) { values[entry + ".payload.complexstrategydirectorymessage.source"] = canonical::number(section.template get<protocol::source>().value()); }
        if constexpr (requires { section.template get<protocol::underlying_symbol>(); }) { values[entry + ".payload.complexstrategydirectorymessage.underlyingsymbol"] = canonical::text(std::string(section.template get<protocol::underlying_symbol>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::number_of_legs>(); }) { values[entry + ".payload.complexstrategydirectorymessage.numberoflegs"] = canonical::number(section.template get<protocol::number_of_legs>().value()); }
    }

    void operator()(const protocol::leg_information& read) {
        const std::string leg_information_at = std::string{entry + ".payload.complexstrategydirectorymessage.leginformation"} + "[" + std::to_string(leg_information_index++) + "]";
        if constexpr (requires { read.template get<protocol::option_id>(); }) { values[leg_information_at + ".optionid"] = canonical::number(read.template get<protocol::option_id>().value()); }
        if constexpr (requires { read.template get<protocol::security_symbol>(); }) { values[leg_information_at + ".securitysymbol"] = canonical::text(std::string(read.template get<protocol::security_symbol>().value()), ' ', false); }
        if constexpr (requires { read.template get<protocol::leg_id>(); }) { values[leg_information_at + ".legid"] = canonical::number(read.template get<protocol::leg_id>().value()); }
        if constexpr (requires { read.template get<protocol::expiration_year>(); }) { values[leg_information_at + ".expirationyear"] = canonical::number(read.template get<protocol::expiration_year>().value()); }
        if constexpr (requires { read.template get<protocol::expiration_month>(); }) { values[leg_information_at + ".expirationmonth"] = canonical::number(read.template get<protocol::expiration_month>().value()); }
        if constexpr (requires { read.template get<protocol::expiration_day>(); }) { values[leg_information_at + ".expirationday"] = canonical::number(read.template get<protocol::expiration_day>().value()); }
        if constexpr (requires { read.template get<protocol::explicit_strike_price>(); }) { values[leg_information_at + ".explicitstrikeprice"] = canonical::scaled(read.template get<protocol::explicit_strike_price>().value(), -8); }
        if constexpr (requires { read.template get<protocol::option_type>(); }) { values[leg_information_at + ".optiontype"] = canonical::text(canonical::character(read.template get<protocol::option_type>().value()), ' ', false); }
        if constexpr (requires { read.template get<protocol::leg_side>(); }) { values[leg_information_at + ".legside"] = canonical::text(canonical::character(read.template get<protocol::leg_side>().value()), ' ', false); }
        if constexpr (requires { read.template get<protocol::leg_ratio>(); }) { values[leg_information_at + ".legratio"] = canonical::number(read.template get<protocol::leg_ratio>().value()); }
    }

    void operator()(const protocol::complex_strategy_auction_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::timestamp>(); }) { values[entry + ".payload.complexstrategyauctionmessage.timestamp"] = canonical::number(section.template get<protocol::timestamp>().value()); }
        if constexpr (requires { section.template get<protocol::strategy_id>(); }) { values[entry + ".payload.complexstrategyauctionmessage.strategyid"] = canonical::number(section.template get<protocol::strategy_id>().value()); }
        if constexpr (requires { section.template get<protocol::auction_id>(); }) { values[entry + ".payload.complexstrategyauctionmessage.auctionid"] = canonical::number(section.template get<protocol::auction_id>().value()); }
        if constexpr (requires { section.template get<protocol::order_type>(); }) { values[entry + ".payload.complexstrategyauctionmessage.ordertype"] = canonical::text(canonical::character(section.template get<protocol::order_type>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::side>(); }) { values[entry + ".payload.complexstrategyauctionmessage.side"] = canonical::text(canonical::character(section.template get<protocol::side>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::price>(); }) { values[entry + ".payload.complexstrategyauctionmessage.price"] = canonical::scaled(section.template get<protocol::price>().value(), -4); }
        if constexpr (requires { section.template get<protocol::size_type>(); }) { values[entry + ".payload.complexstrategyauctionmessage.size"] = canonical::number(section.template get<protocol::size_type>().value()); }
        if constexpr (requires { section.template get<protocol::exec_flag>(); }) { values[entry + ".payload.complexstrategyauctionmessage.execflag"] = canonical::text(canonical::character(section.template get<protocol::exec_flag>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::order_capacity>(); }) { values[entry + ".payload.complexstrategyauctionmessage.ordercapacity"] = canonical::text(canonical::character(section.template get<protocol::order_capacity>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::scope>(); }) { values[entry + ".payload.complexstrategyauctionmessage.scope"] = canonical::text(canonical::character(section.template get<protocol::scope>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::owner_id>(); }) { values[entry + ".payload.complexstrategyauctionmessage.ownerid"] = canonical::opened(std::string(section.template get<protocol::owner_id>().value()), ' ', true, canonical::text(std::string(section.template get<protocol::owner_id>().value()), ' ', false)); }
        if constexpr (requires { section.template get<protocol::giveup>(); }) { values[entry + ".payload.complexstrategyauctionmessage.giveup"] = canonical::opened(std::string(section.template get<protocol::giveup>().value()), ' ', true, canonical::text(std::string(section.template get<protocol::giveup>().value()), ' ', false)); }
        if constexpr (requires { section.template get<protocol::cmta>(); }) { values[entry + ".payload.complexstrategyauctionmessage.cmta"] = canonical::opened(std::string(section.template get<protocol::cmta>().value()), ' ', true, canonical::text(std::string(section.template get<protocol::cmta>().value()), ' ', false)); }
        if constexpr (requires { section.template get<protocol::auction_event>(); }) { values[entry + ".payload.complexstrategyauctionmessage.auctionevent"] = canonical::text(canonical::character(section.template get<protocol::auction_event>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::auction_type>(); }) { values[entry + ".payload.complexstrategyauctionmessage.auctiontype"] = canonical::text(canonical::character(section.template get<protocol::auction_type>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::number_of_responses>(); }) { values[entry + ".payload.complexstrategyauctionmessage.numberofresponses"] = canonical::number(section.template get<protocol::number_of_responses>().value()); }
    }

    void operator()(const protocol::auction_response& read) {
        const std::string auction_response_at = std::string{entry + ".payload.complexstrategyauctionmessage.auctionresponse"} + "[" + std::to_string(auction_response_index++) + "]";
        if constexpr (requires { read.template get<protocol::response_price>(); }) { values[auction_response_at + ".responseprice"] = canonical::scaled(read.template get<protocol::response_price>().value(), -4); }
        if constexpr (requires { read.template get<protocol::response_size>(); }) { values[auction_response_at + ".responsesize"] = canonical::number(read.template get<protocol::response_size>().value()); }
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
    std::printf("== Nasdaq.IseOptions.OrderComboFeed.Itch.v1.1 (tmp values)\n");
    int failures = 0;
    failures += check("ComplexStrategyAuctionMessage", "Nasdaq/IseOptions.OrderComboFeed.Itch.v1.1/ComplexStrategyAuctionMessage.pcap", "nasdaq/iseoptions/ordercombofeed/itch/v1.1/ComplexStrategyAuctionMessage.values");
    failures += check("ComplexStrategyDirectoryMessage", "Nasdaq/IseOptions.OrderComboFeed.Itch.v1.1/ComplexStrategyDirectoryMessage.pcap", "nasdaq/iseoptions/ordercombofeed/itch/v1.1/ComplexStrategyDirectoryMessage.values");
    failures += check("ComplexStrategyOrderOnBookMessage", "Nasdaq/IseOptions.OrderComboFeed.Itch.v1.1/ComplexStrategyOrderOnBookMessage.pcap", "nasdaq/iseoptions/ordercombofeed/itch/v1.1/ComplexStrategyOrderOnBookMessage.values");
    failures += check("Heartbeat", "Nasdaq/IseOptions.OrderComboFeed.Itch.v1.1/Heartbeat.pcap", "nasdaq/iseoptions/ordercombofeed/itch/v1.1/Heartbeat.values");
    failures += check("StrategyOpenClosedMessage", "Nasdaq/IseOptions.OrderComboFeed.Itch.v1.1/StrategyOpenClosedMessage.pcap", "nasdaq/iseoptions/ordercombofeed/itch/v1.1/StrategyOpenClosedMessage.values");
    failures += check("StrategyTradingActionMessage", "Nasdaq/IseOptions.OrderComboFeed.Itch.v1.1/StrategyTradingActionMessage.pcap", "nasdaq/iseoptions/ordercombofeed/itch/v1.1/StrategyTradingActionMessage.values");
    return failures == 0 ? 0 : 1;
}
