// Miax.OnyxFutures.TopOfMarket.Mach.v1.0.b canonical values, through the Tmp header: every value the Tmp reading hands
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
#include "cpp/binary/tmp/miax/onyxfutures/topofmarket/mach/v1.0.b/miax_onyxfutures_topofmarket_mach_v1_0_b.hpp"

// Miax OnyxFutures TopOfMarket Mach 1.0.b: the reading of its packets, through its Template Meta Programming header
namespace miax::onyxfutures::topofmarket::mach::v1_0_b {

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

// Complex Instrument Definition Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_complex_instrument_definition_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& complex_instrument_definition_message_section_1_ = tmp::read<complex_instrument_definition_message_section_1>(data + offset, bound - offset, handler); offset += complex_instrument_definition_message_section_1::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(complex_instrument_definition_message_section_1_.template get<number_of_legs>()));
        while (count-- > 0) {
            offset += tmp::take<instrument_leg>(data + offset, bound - offset, handler);
        }
    }
    return offset;
}

// Data: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_data_type([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const message_type& message_type_) {
    if (static_cast<bool>(tmp::rule(message_type_) == 1)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& simple_instrument_definition_message_ = tmp::read<simple_instrument_definition_message>(data + offset, bound - offset, handler); offset += simple_instrument_definition_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 2)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        offset += parse_complex_instrument_definition_message(data + offset, bound - offset, handler);
        tmp::call(handler, complex_instrument_definition_message{});
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 3)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& system_state_message_ = tmp::read<system_state_message>(data + offset, bound - offset, handler); offset += system_state_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 4)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& instrument_trading_status_notification_message_ = tmp::read<instrument_trading_status_notification_message>(data + offset, bound - offset, handler); offset += instrument_trading_status_notification_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 15)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& best_bid_and_offer_message_ = tmp::read<best_bid_and_offer_message>(data + offset, bound - offset, handler); offset += best_bid_and_offer_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 16)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& last_sale_message_ = tmp::read<last_sale_message>(data + offset, bound - offset, handler); offset += last_sale_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 14)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& trade_cancel_message_ = tmp::read<trade_cancel_message>(data + offset, bound - offset, handler); offset += trade_cancel_message::size;
        return offset;
    }
    tmp::unknown(handler, data, length);
    return length;
}

// Application Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_application_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& application_message_section_1_ = tmp::read<application_message_section_1>(data + offset, bound - offset, handler); offset += application_message_section_1::size;
    offset += parse_data_type(data + offset, bound - offset, handler, application_message_section_1_.template get<message_type>());
    return offset;
}

// Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const packet_type& packet_type_, const packet_length& packet_length_) {
    if (static_cast<bool>(tmp::rule(packet_type_) == 3)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t size = static_cast<std::size_t>(static_cast<std::int64_t>(tmp::count(tmp::rule(packet_length_))) - 12);
            tmp::require(offset + size, bound);
            parse_application_message(data + offset, size, handler);
            offset += size;
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(packet_type_) == 0)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        tmp::call(handler, heartbeat{});
        return offset;
    }
    if (static_cast<bool>(tmp::rule(packet_type_) == 1)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        tmp::call(handler, start_of_session{});
        return offset;
    }
    if (static_cast<bool>(tmp::rule(packet_type_) == 2)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        tmp::call(handler, end_of_session{});
        return offset;
    }
    tmp::unknown(handler, data, length);
    return length;
}

// Mach Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_mach_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    std::size_t bound = length;
    [[maybe_unused]] const auto& mach_packet_header_ = tmp::read<mach_packet_header>(data + offset, bound - offset, handler); offset += mach_packet_header::size;
    bound = static_cast<std::size_t>(tmp::rule(mach_packet_header_.template get<packet_length>()));
    tmp::require(bound, length);
    offset += parse_payload(data + offset, bound - offset, handler, mach_packet_header_.template get<packet_type>(), mach_packet_header_.template get<packet_length>());
    return bound;
}

// Packet: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_packet([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    {
        const std::size_t end = static_cast<std::size_t>(static_cast<std::int64_t>(bound));
        tmp::require(end, bound);
        while (offset < end) {
            [[maybe_unused]] const std::size_t bound = end;
            offset += parse_mach_message(data + offset, bound - offset, handler);
        }
    }
    return offset;
}


} // namespace miax::onyxfutures::topofmarket::mach::v1_0_b

namespace protocol = ::miax::onyxfutures::topofmarket::mach::v1_0_b;

namespace {

// The handler the reading hands each type laid over a datagram's bytes to
struct Reader {
    canonical::Listing values;
    std::size_t index = 0;
    std::string entry;
    std::size_t instrument_leg_index = 0;

    // a type this test prints no values of
    template <typename T>
    void operator()(const T&) {}

    void operator()(const protocol::mach_packet_header& header) {
        entry = "packet.machmessage[" + std::to_string(index++) + "]";
        instrument_leg_index = 0;
        if constexpr (requires { header.template get<protocol::sequence_number>(); }) { values[entry + ".machpacketheader.sequencenumber"] = canonical::number(header.template get<protocol::sequence_number>().value()); }
        if constexpr (requires { header.template get<protocol::packet_length>(); }) { values[entry + ".machpacketheader.packetlength"] = canonical::number(header.template get<protocol::packet_length>().value()); }
        if constexpr (requires { header.template get<protocol::packet_type>(); }) { values[entry + ".machpacketheader.packettype"] = canonical::number(header.template get<protocol::packet_type>().value()); }
        if constexpr (requires { header.template get<protocol::session_number>(); }) { values[entry + ".machpacketheader.sessionnumber"] = canonical::number(header.template get<protocol::session_number>().value()); }
    }

    void operator()(const protocol::application_message&) {
        values[entry + ".payload"] = "packet.machmessage.payload.applicationmessage";
    }

    void operator()(const protocol::application_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::message_type>(); }) { values[entry + ".payload.applicationmessage.messagetype"] = canonical::number(section.template get<protocol::message_type>().value()); }
    }

    void operator()(const protocol::simple_instrument_definition_message& message) {
        values[entry + ".payload.applicationmessage.data"] = "packet.machmessage.payload.applicationmessage.data.simpleinstrumentdefinitionmessage";
        if constexpr (requires { message.template get<protocol::timestamp>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.timestamp"] = canonical::number(message.template get<protocol::timestamp>().value()); }
        if constexpr (requires { message.template get<protocol::instrument_id>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.instrumentid"] = canonical::number(message.template get<protocol::instrument_id>().value()); }
        if constexpr (requires { message.template get<protocol::underlying_asset_type>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.underlyingassettype"] = canonical::text(canonical::character(message.template get<protocol::underlying_asset_type>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::underlying_asset>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.underlyingasset"] = canonical::text(std::string(message.template get<protocol::underlying_asset>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::product_group_code>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.productgroupcode"] = canonical::text(std::string(message.template get<protocol::product_group_code>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::exchange>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.exchange"] = canonical::text(std::string(message.template get<protocol::exchange>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_id_source>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.instrumentidsource"] = canonical::text(canonical::character(message.template get<protocol::instrument_id_source>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::instrument_type>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.instrumenttype"] = canonical::text(canonical::character(message.template get<protocol::instrument_type>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::maturity_month_year>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.maturitymonthyear"] = canonical::number(message.template get<protocol::maturity_month_year>().value()); }
        if constexpr (requires { message.template get<protocol::currency>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.currency"] = canonical::text(canonical::character(message.template get<protocol::currency>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::settlement_currency>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.settlementcurrency"] = canonical::text(canonical::character(message.template get<protocol::settlement_currency>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::match_algorithm>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.matchalgorithm"] = canonical::text(canonical::character(message.template get<protocol::match_algorithm>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::minimum_size>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.minimumsize"] = canonical::number(message.template get<protocol::minimum_size>().value()); }
        if constexpr (requires { message.template get<protocol::maximum_size>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.maximumsize"] = canonical::number(message.template get<protocol::maximum_size>().value()); }
        if constexpr (requires { message.template get<protocol::tick>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.tick"] = canonical::scaled(message.template get<protocol::tick>().value(), -9); }
        if constexpr (requires { message.template get<protocol::unit_of_measure>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.unitofmeasure"] = canonical::text(std::string(message.template get<protocol::unit_of_measure>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::unit_of_measure_quantity>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.unitofmeasurequantity"] = canonical::number(message.template get<protocol::unit_of_measure_quantity>().value()); }
        if constexpr (requires { message.template get<protocol::settlement_price>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.settlementprice"] = canonical::scaled(message.template get<protocol::settlement_price>().value(), -9); }
        if constexpr (requires { message.template get<protocol::settlement_price_type_calc_method>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.settlementpricetypecalcmethod"] = canonical::text(canonical::character(message.template get<protocol::settlement_price_type_calc_method>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::total_volume>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.totalvolume"] = canonical::number(message.template get<protocol::total_volume>().value()); }
        if constexpr (requires { message.template get<protocol::open_interest_quantity>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.openinterestquantity"] = canonical::number(message.template get<protocol::open_interest_quantity>().value()); }
        if constexpr (requires { message.template get<protocol::high_limit_price>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.highlimitprice"] = canonical::scaled(message.template get<protocol::high_limit_price>().value(), -9); }
        if constexpr (requires { message.template get<protocol::low_limit_price>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.lowlimitprice"] = canonical::scaled(message.template get<protocol::low_limit_price>().value(), -9); }
        if constexpr (requires { message.template get<protocol::trading_collar_variation_type>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.tradingcollarvariationtype"] = canonical::text(canonical::character(message.template get<protocol::trading_collar_variation_type>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::trading_collar_variation>(); }) { values[entry + ".payload.applicationmessage.data.simpleinstrumentdefinitionmessage.tradingcollarvariation"] = canonical::scaled(message.template get<protocol::trading_collar_variation>().value(), -9); }
    }

    void operator()(const protocol::complex_instrument_definition_message&) {
        values[entry + ".payload.applicationmessage.data"] = "packet.machmessage.payload.applicationmessage.data.complexinstrumentdefinitionmessage";
    }

    void operator()(const protocol::complex_instrument_definition_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::timestamp>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.timestamp"] = canonical::number(section.template get<protocol::timestamp>().value()); }
        if constexpr (requires { section.template get<protocol::strategy_id>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.strategyid"] = canonical::number(section.template get<protocol::strategy_id>().value()); }
        if constexpr (requires { section.template get<protocol::underlying_asset_type>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.underlyingassettype"] = canonical::text(canonical::character(section.template get<protocol::underlying_asset_type>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::underlying_asset>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.underlyingasset"] = canonical::text(std::string(section.template get<protocol::underlying_asset>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::product_group_code>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.productgroupcode"] = canonical::text(std::string(section.template get<protocol::product_group_code>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::spread_type>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.spreadtype"] = canonical::text(canonical::character(section.template get<protocol::spread_type>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::exchange>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.exchange"] = canonical::text(std::string(section.template get<protocol::exchange>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::instrument_id_source>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.instrumentidsource"] = canonical::text(canonical::character(section.template get<protocol::instrument_id_source>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::instrument_type>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.instrumenttype"] = canonical::text(canonical::character(section.template get<protocol::instrument_type>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::currency>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.currency"] = canonical::text(canonical::character(section.template get<protocol::currency>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::settlement_currency>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.settlementcurrency"] = canonical::text(canonical::character(section.template get<protocol::settlement_currency>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::match_algorithm>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.matchalgorithm"] = canonical::text(canonical::character(section.template get<protocol::match_algorithm>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::minimum_size>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.minimumsize"] = canonical::number(section.template get<protocol::minimum_size>().value()); }
        if constexpr (requires { section.template get<protocol::maximum_size>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.maximumsize"] = canonical::number(section.template get<protocol::maximum_size>().value()); }
        if constexpr (requires { section.template get<protocol::tick>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.tick"] = canonical::scaled(section.template get<protocol::tick>().value(), -9); }
        if constexpr (requires { section.template get<protocol::unit_of_measure>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.unitofmeasure"] = canonical::text(std::string(section.template get<protocol::unit_of_measure>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::unit_of_measure_quantity>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.unitofmeasurequantity"] = canonical::number(section.template get<protocol::unit_of_measure_quantity>().value()); }
        if constexpr (requires { section.template get<protocol::trading_collar_variation_type>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.tradingcollarvariationtype"] = canonical::text(canonical::character(section.template get<protocol::trading_collar_variation_type>().value()), ' ', false); }
        if constexpr (requires { section.template get<protocol::trading_collar_variation>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.tradingcollarvariation"] = canonical::scaled(section.template get<protocol::trading_collar_variation>().value(), -9); }
        if constexpr (requires { section.template get<protocol::number_of_legs>(); }) { values[entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.numberoflegs"] = canonical::number(section.template get<protocol::number_of_legs>().value()); }
    }

    void operator()(const protocol::instrument_leg& read) {
        const std::string instrument_leg_at = std::string{entry + ".payload.applicationmessage.data.complexinstrumentdefinitionmessage.instrumentleg"} + "[" + std::to_string(instrument_leg_index++) + "]";
        if constexpr (requires { read.template get<protocol::instrument_id>(); }) { values[instrument_leg_at + ".instrumentid"] = canonical::number(read.template get<protocol::instrument_id>().value()); }
        if constexpr (requires { read.template get<protocol::leg_ratio_and_side>(); }) { values[instrument_leg_at + ".legratioandside"] = canonical::number(read.template get<protocol::leg_ratio_and_side>().value()); }
        if constexpr (requires { read.template get<protocol::maturity_month_year>(); }) { values[instrument_leg_at + ".maturitymonthyear"] = canonical::number(read.template get<protocol::maturity_month_year>().value()); }
    }

    void operator()(const protocol::system_state_message& message) {
        values[entry + ".payload.applicationmessage.data"] = "packet.machmessage.payload.applicationmessage.data.systemstatemessage";
        if constexpr (requires { message.template get<protocol::timestamp>(); }) { values[entry + ".payload.applicationmessage.data.systemstatemessage.timestamp"] = canonical::number(message.template get<protocol::timestamp>().value()); }
        if constexpr (requires { message.template get<protocol::tom_version>(); }) { values[entry + ".payload.applicationmessage.data.systemstatemessage.tomversion"] = canonical::text(std::string(message.template get<protocol::tom_version>().value()), ' ', false); }
        if constexpr (requires { message.template get<protocol::session_id>(); }) { values[entry + ".payload.applicationmessage.data.systemstatemessage.sessionid"] = canonical::number(message.template get<protocol::session_id>().value()); }
        if constexpr (requires { message.template get<protocol::system_status>(); }) { values[entry + ".payload.applicationmessage.data.systemstatemessage.systemstatus"] = canonical::text(canonical::character(message.template get<protocol::system_status>().value()), ' ', false); }
    }

    void operator()(const protocol::instrument_trading_status_notification_message& message) {
        values[entry + ".payload.applicationmessage.data"] = "packet.machmessage.payload.applicationmessage.data.instrumenttradingstatusnotificationmessage";
        if constexpr (requires { message.template get<protocol::timestamp>(); }) { values[entry + ".payload.applicationmessage.data.instrumenttradingstatusnotificationmessage.timestamp"] = canonical::number(message.template get<protocol::timestamp>().value()); }
        if constexpr (requires { message.template get<protocol::instrument_id>(); }) { values[entry + ".payload.applicationmessage.data.instrumenttradingstatusnotificationmessage.instrumentid"] = canonical::number(message.template get<protocol::instrument_id>().value()); }
        if constexpr (requires { message.template get<protocol::trading_status>(); }) { values[entry + ".payload.applicationmessage.data.instrumenttradingstatusnotificationmessage.tradingstatus"] = canonical::number(message.template get<protocol::trading_status>().value()); }
        if constexpr (requires { message.template get<protocol::market_state>(); }) { values[entry + ".payload.applicationmessage.data.instrumenttradingstatusnotificationmessage.marketstate"] = canonical::number(message.template get<protocol::market_state>().value()); }
    }

    void operator()(const protocol::best_bid_and_offer_message& message) {
        values[entry + ".payload.applicationmessage.data"] = "packet.machmessage.payload.applicationmessage.data.bestbidandoffermessage";
        if constexpr (requires { message.template get<protocol::timestamp>(); }) { values[entry + ".payload.applicationmessage.data.bestbidandoffermessage.timestamp"] = canonical::number(message.template get<protocol::timestamp>().value()); }
        if constexpr (requires { message.template get<protocol::instrument_id>(); }) { values[entry + ".payload.applicationmessage.data.bestbidandoffermessage.instrumentid"] = canonical::number(message.template get<protocol::instrument_id>().value()); }
        if constexpr (requires { message.template get<protocol::mbb_price>(); }) { values[entry + ".payload.applicationmessage.data.bestbidandoffermessage.mbbprice"] = (static_cast<std::uint64_t>(message.template get<protocol::mbb_price>().value()) != 0x0F21F494C589C0001ULL ? canonical::scaled(message.template get<protocol::mbb_price>().value(), -9) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::mbb_size>(); }) { values[entry + ".payload.applicationmessage.data.bestbidandoffermessage.mbbsize"] = canonical::number(message.template get<protocol::mbb_size>().value()); }
        if constexpr (requires { message.template get<protocol::mbo_price>(); }) { values[entry + ".payload.applicationmessage.data.bestbidandoffermessage.mboprice"] = (static_cast<std::uint64_t>(message.template get<protocol::mbo_price>().value()) != 0x0DE0B6B3A763FFFFULL ? canonical::scaled(message.template get<protocol::mbo_price>().value(), -9) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::mbo_size>(); }) { values[entry + ".payload.applicationmessage.data.bestbidandoffermessage.mbosize"] = canonical::number(message.template get<protocol::mbo_size>().value()); }
    }

    void operator()(const protocol::last_sale_message& message) {
        values[entry + ".payload.applicationmessage.data"] = "packet.machmessage.payload.applicationmessage.data.lastsalemessage";
        if constexpr (requires { message.template get<protocol::timestamp>(); }) { values[entry + ".payload.applicationmessage.data.lastsalemessage.timestamp"] = canonical::number(message.template get<protocol::timestamp>().value()); }
        if constexpr (requires { message.template get<protocol::instrument_id>(); }) { values[entry + ".payload.applicationmessage.data.lastsalemessage.instrumentid"] = canonical::number(message.template get<protocol::instrument_id>().value()); }
        if constexpr (requires { message.template get<protocol::trade_id>(); }) { values[entry + ".payload.applicationmessage.data.lastsalemessage.tradeid"] = canonical::number(message.template get<protocol::trade_id>().value()); }
        if constexpr (requires { message.template get<protocol::price>(); }) { values[entry + ".payload.applicationmessage.data.lastsalemessage.price"] = canonical::scaled(message.template get<protocol::price>().value(), -9); }
        if constexpr (requires { message.template get<protocol::size_type>(); }) { values[entry + ".payload.applicationmessage.data.lastsalemessage.size"] = canonical::number(message.template get<protocol::size_type>().value()); }
    }

    void operator()(const protocol::trade_cancel_message& message) {
        values[entry + ".payload.applicationmessage.data"] = "packet.machmessage.payload.applicationmessage.data.tradecancelmessage";
        if constexpr (requires { message.template get<protocol::timestamp>(); }) { values[entry + ".payload.applicationmessage.data.tradecancelmessage.timestamp"] = canonical::number(message.template get<protocol::timestamp>().value()); }
        if constexpr (requires { message.template get<protocol::trade_date>(); }) { values[entry + ".payload.applicationmessage.data.tradecancelmessage.tradedate"] = canonical::number(message.template get<protocol::trade_date>().value()); }
        if constexpr (requires { message.template get<protocol::instrument_id>(); }) { values[entry + ".payload.applicationmessage.data.tradecancelmessage.instrumentid"] = canonical::number(message.template get<protocol::instrument_id>().value()); }
        if constexpr (requires { message.template get<protocol::trade_id>(); }) { values[entry + ".payload.applicationmessage.data.tradecancelmessage.tradeid"] = canonical::number(message.template get<protocol::trade_id>().value()); }
        if constexpr (requires { message.template get<protocol::correction_number>(); }) { values[entry + ".payload.applicationmessage.data.tradecancelmessage.correctionnumber"] = canonical::number(message.template get<protocol::correction_number>().value()); }
        if constexpr (requires { message.template get<protocol::price>(); }) { values[entry + ".payload.applicationmessage.data.tradecancelmessage.price"] = canonical::scaled(message.template get<protocol::price>().value(), -9); }
        if constexpr (requires { message.template get<protocol::size_type>(); }) { values[entry + ".payload.applicationmessage.data.tradecancelmessage.size"] = canonical::number(message.template get<protocol::size_type>().value()); }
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
    std::printf("== Miax.OnyxFutures.TopOfMarket.Mach.v1.0.b (tmp values)\n");
    int failures = 0;
    failures += check("BestBidAndOfferMessage", "Miax/OnyxFutures.TopOfMarket.Mach.v1.0.b/BestBidAndOfferMessage.pcap", "miax/onyxfutures/topofmarket/mach/v1.0.b/BestBidAndOfferMessage.values");
    failures += check("Heartbeat", "Miax/OnyxFutures.TopOfMarket.Mach.v1.0.b/Heartbeat.pcap", "miax/onyxfutures/topofmarket/mach/v1.0.b/Heartbeat.values");
    failures += check("InstrumentTradingStatusNotificationMessage", "Miax/OnyxFutures.TopOfMarket.Mach.v1.0.b/InstrumentTradingStatusNotificationMessage.pcap", "miax/onyxfutures/topofmarket/mach/v1.0.b/InstrumentTradingStatusNotificationMessage.values");
    failures += check("SystemStateMessage", "Miax/OnyxFutures.TopOfMarket.Mach.v1.0.b/SystemStateMessage.pcap", "miax/onyxfutures/topofmarket/mach/v1.0.b/SystemStateMessage.values");
    return failures == 0 ? 0 : 1;
}
