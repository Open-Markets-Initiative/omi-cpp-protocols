// Nyse.NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g canonical values, through the Tmp header: every value the Tmp reading hands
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
#include "cpp/binary/tmp/nyse/nyseequities/integratedfeedretransmission/pillar/v2.5.g/nyse_nyseequities_integratedfeedretransmission_pillar_v2_5_g.hpp"

// Nyse NyseEquities IntegratedFeedRetransmission Pillar 2.5.g: the reading of its packets, through its Template Meta Programming header
namespace nyse::nyseequities::integratedfeedretransmission::pillar::v2_5_g {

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

// Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const message_type& message_type_) {
    if (static_cast<bool>(tmp::rule(message_type_) == 1)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& sequence_number_reset_message_ = tmp::read<sequence_number_reset_message>(data + offset, bound - offset, handler); offset += sequence_number_reset_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 2)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& source_time_reference_message_ = tmp::read<source_time_reference_message>(data + offset, bound - offset, handler); offset += source_time_reference_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 3)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& symbol_index_mapping_message_ = tmp::read<symbol_index_mapping_message>(data + offset, bound - offset, handler); offset += symbol_index_mapping_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 32)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& symbol_clear_message_ = tmp::read<symbol_clear_message>(data + offset, bound - offset, handler); offset += symbol_clear_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 34)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& security_status_message_ = tmp::read<security_status_message>(data + offset, bound - offset, handler); offset += security_status_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 31)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& message_unavailable_message_ = tmp::read<message_unavailable_message>(data + offset, bound - offset, handler); offset += message_unavailable_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 100)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& add_order_message_ = tmp::read<add_order_message>(data + offset, bound - offset, handler); offset += add_order_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 101)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& modify_order_message_ = tmp::read<modify_order_message>(data + offset, bound - offset, handler); offset += modify_order_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 102)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& delete_order_message_ = tmp::read<delete_order_message>(data + offset, bound - offset, handler); offset += delete_order_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 103)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& order_execution_message_ = tmp::read<order_execution_message>(data + offset, bound - offset, handler); offset += order_execution_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 104)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& replace_order_message_ = tmp::read<replace_order_message>(data + offset, bound - offset, handler); offset += replace_order_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 105)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& imbalance_message_ = tmp::read<imbalance_message>(data + offset, bound - offset, handler); offset += imbalance_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 106)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& add_order_refresh_message_ = tmp::read<add_order_refresh_message>(data + offset, bound - offset, handler); offset += add_order_refresh_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 110)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& non_displayed_trade_message_ = tmp::read<non_displayed_trade_message>(data + offset, bound - offset, handler); offset += non_displayed_trade_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 111)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& cross_trade_message_ = tmp::read<cross_trade_message>(data + offset, bound - offset, handler); offset += cross_trade_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 112)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& trade_cancel_message_ = tmp::read<trade_cancel_message>(data + offset, bound - offset, handler); offset += trade_cancel_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 113)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& cross_correction_message_ = tmp::read<cross_correction_message>(data + offset, bound - offset, handler); offset += cross_correction_message::size;
        return offset;
    }
    if (static_cast<bool>(tmp::rule(message_type_) == 114)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        [[maybe_unused]] const auto& retail_price_improvement_message_ = tmp::read<retail_price_improvement_message>(data + offset, bound - offset, handler); offset += retail_price_improvement_message::size;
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
    bound = static_cast<std::size_t>(tmp::rule(message_header_.template get<message_size>()));
    tmp::require(bound, length);
    {
        const std::size_t size = static_cast<std::size_t>(static_cast<std::int64_t>(tmp::count(tmp::rule(message_header_.template get<message_size>()))) - 4);
        tmp::require(offset + size, bound);
        parse_payload(data + offset, size, handler, message_header_.template get<message_type>());
        offset += size;
    }
    return bound;
}

// Messages: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_messages([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const delivery_flag& delivery_flag_) {
    if (static_cast<bool>(tmp::rule(delivery_flag_) == 1)) {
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
    offset += parse_messages(data + offset, bound - offset, handler, packet_header_.template get<delivery_flag>());
    return offset;
}


} // namespace nyse::nyseequities::integratedfeedretransmission::pillar::v2_5_g

namespace protocol = ::nyse::nyseequities::integratedfeedretransmission::pillar::v2_5_g;

namespace {

// The handler the reading hands each type laid over a datagram's bytes to
struct Reader {
    canonical::Listing values;
    std::size_t index = 0;
    std::string entry;

    // a type this test prints no values of
    template <typename T>
    void operator()(const T&) {}

    void operator()(const protocol::packet_header& header) {
        if constexpr (requires { header.template get<protocol::pkt_size>(); }) { values["packet.packetheader.pktsize"] = canonical::number(header.template get<protocol::pkt_size>().value()); }
        if constexpr (requires { header.template get<protocol::delivery_flag>(); }) { values["packet.packetheader.deliveryflag"] = canonical::number(header.template get<protocol::delivery_flag>().value()); }
        if constexpr (requires { header.template get<protocol::number_msgs>(); }) { values["packet.packetheader.numbermsgs"] = canonical::number(header.template get<protocol::number_msgs>().value()); }
        if constexpr (requires { header.template get<protocol::seq_num>(); }) { values["packet.packetheader.seqnum"] = canonical::number(header.template get<protocol::seq_num>().value()); }
        if constexpr (requires { header.template get<protocol::send_time>().template get<protocol::seconds>(); }) { values["packet.packetheader.sendtime.seconds"] = canonical::number(header.template get<protocol::send_time>().template get<protocol::seconds>().value()); }
        if constexpr (requires { header.template get<protocol::send_time>().template get<protocol::nanoseconds>(); }) { values["packet.packetheader.sendtime.nanoseconds"] = canonical::number(header.template get<protocol::send_time>().template get<protocol::nanoseconds>().value()); }
    }

    void operator()(const protocol::message_header& header) {
        entry = "packet.messages.message[" + std::to_string(index++) + "]";
        if constexpr (requires { header.template get<protocol::message_size>(); }) { values[entry + ".messageheader.messagesize"] = canonical::number(header.template get<protocol::message_size>().value()); }
        if constexpr (requires { header.template get<protocol::message_type>(); }) { values[entry + ".messageheader.messagetype"] = canonical::number(header.template get<protocol::message_type>().value()); }
    }

    void operator()(const protocol::sequence_number_reset_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.sequencenumberresetmessage";
        if constexpr (requires { message.template get<protocol::source_time>(); }) { values[entry + ".payload.sequencenumberresetmessage.sourcetime"] = canonical::number(message.template get<protocol::source_time>().value()); }
        if constexpr (requires { message.template get<protocol::source_time_ns>(); }) { values[entry + ".payload.sequencenumberresetmessage.sourcetimens"] = canonical::number(message.template get<protocol::source_time_ns>().value()); }
        if constexpr (requires { message.template get<protocol::product_id>(); }) { values[entry + ".payload.sequencenumberresetmessage.productid"] = canonical::number(message.template get<protocol::product_id>().value()); }
        if constexpr (requires { message.template get<protocol::channel_id>(); }) { values[entry + ".payload.sequencenumberresetmessage.channelid"] = canonical::number(message.template get<protocol::channel_id>().value()); }
    }

    void operator()(const protocol::source_time_reference_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.sourcetimereferencemessage";
        if constexpr (requires { message.template get<protocol::id>(); }) { values[entry + ".payload.sourcetimereferencemessage.id"] = canonical::number(message.template get<protocol::id>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_seq_num>(); }) { values[entry + ".payload.sourcetimereferencemessage.symbolseqnum"] = canonical::number(message.template get<protocol::symbol_seq_num>().value()); }
        if constexpr (requires { message.template get<protocol::source_time>(); }) { values[entry + ".payload.sourcetimereferencemessage.sourcetime"] = canonical::number(message.template get<protocol::source_time>().value()); }
    }

    void operator()(const protocol::symbol_index_mapping_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.symbolindexmappingmessage";
        if constexpr (requires { message.template get<protocol::symbol_index>(); }) { values[entry + ".payload.symbolindexmappingmessage.symbolindex"] = canonical::number(message.template get<protocol::symbol_index>().value()); }
        if constexpr (requires { message.template get<protocol::symbol>(); }) { values[entry + ".payload.symbolindexmappingmessage.symbol"] = canonical::text(std::string(message.template get<protocol::symbol>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::market_id>(); }) { values[entry + ".payload.symbolindexmappingmessage.marketid"] = canonical::number(message.template get<protocol::market_id>().value()); }
        if constexpr (requires { message.template get<protocol::system_id>(); }) { values[entry + ".payload.symbolindexmappingmessage.systemid"] = canonical::number(message.template get<protocol::system_id>().value()); }
        if constexpr (requires { message.template get<protocol::exchange_code>(); }) { values[entry + ".payload.symbolindexmappingmessage.exchangecode"] = canonical::text(canonical::character(message.template get<protocol::exchange_code>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::price_scale_code>(); }) { values[entry + ".payload.symbolindexmappingmessage.pricescalecode"] = canonical::number(message.template get<protocol::price_scale_code>().value()); }
        if constexpr (requires { message.template get<protocol::security_type>(); }) { values[entry + ".payload.symbolindexmappingmessage.securitytype"] = canonical::text(canonical::character(message.template get<protocol::security_type>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::lot_size>(); }) { values[entry + ".payload.symbolindexmappingmessage.lotsize"] = canonical::number(message.template get<protocol::lot_size>().value()); }
        if constexpr (requires { message.template get<protocol::prev_close_price>(); }) { values[entry + ".payload.symbolindexmappingmessage.prevcloseprice"] = canonical::number(message.template get<protocol::prev_close_price>().value()); }
        if constexpr (requires { message.template get<protocol::prev_close_volume>(); }) { values[entry + ".payload.symbolindexmappingmessage.prevclosevolume"] = canonical::number(message.template get<protocol::prev_close_volume>().value()); }
        if constexpr (requires { message.template get<protocol::price_resolution>(); }) { values[entry + ".payload.symbolindexmappingmessage.priceresolution"] = canonical::number(message.template get<protocol::price_resolution>().value()); }
        if constexpr (requires { message.template get<protocol::round_lot>(); }) { values[entry + ".payload.symbolindexmappingmessage.roundlot"] = canonical::text(canonical::character(message.template get<protocol::round_lot>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::mpv>(); }) { values[entry + ".payload.symbolindexmappingmessage.mpv"] = canonical::number(message.template get<protocol::mpv>().value()); }
        if constexpr (requires { message.template get<protocol::unit_of_trade>(); }) { values[entry + ".payload.symbolindexmappingmessage.unitoftrade"] = canonical::number(message.template get<protocol::unit_of_trade>().value()); }
    }

    void operator()(const protocol::symbol_clear_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.symbolclearmessage";
        if constexpr (requires { message.template get<protocol::source_time>(); }) { values[entry + ".payload.symbolclearmessage.sourcetime"] = canonical::number(message.template get<protocol::source_time>().value()); }
        if constexpr (requires { message.template get<protocol::source_time_ns>(); }) { values[entry + ".payload.symbolclearmessage.sourcetimens"] = canonical::number(message.template get<protocol::source_time_ns>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_index>(); }) { values[entry + ".payload.symbolclearmessage.symbolindex"] = canonical::number(message.template get<protocol::symbol_index>().value()); }
        if constexpr (requires { message.template get<protocol::next_source_seq_num>(); }) { values[entry + ".payload.symbolclearmessage.nextsourceseqnum"] = canonical::number(message.template get<protocol::next_source_seq_num>().value()); }
    }

    void operator()(const protocol::security_status_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.securitystatusmessage";
        if constexpr (requires { message.template get<protocol::source_time>(); }) { values[entry + ".payload.securitystatusmessage.sourcetime"] = canonical::number(message.template get<protocol::source_time>().value()); }
        if constexpr (requires { message.template get<protocol::source_time_ns>(); }) { values[entry + ".payload.securitystatusmessage.sourcetimens"] = canonical::number(message.template get<protocol::source_time_ns>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_index>(); }) { values[entry + ".payload.securitystatusmessage.symbolindex"] = canonical::number(message.template get<protocol::symbol_index>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_seq_num>(); }) { values[entry + ".payload.securitystatusmessage.symbolseqnum"] = canonical::number(message.template get<protocol::symbol_seq_num>().value()); }
        if constexpr (requires { message.template get<protocol::security_status>(); }) { values[entry + ".payload.securitystatusmessage.securitystatus"] = canonical::text(canonical::character(message.template get<protocol::security_status>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::halt_condition>(); }) { values[entry + ".payload.securitystatusmessage.haltcondition"] = canonical::text(canonical::character(message.template get<protocol::halt_condition>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::price_1>(); }) { values[entry + ".payload.securitystatusmessage.price1"] = canonical::number(message.template get<protocol::price_1>().value()); }
        if constexpr (requires { message.template get<protocol::price_2>(); }) { values[entry + ".payload.securitystatusmessage.price2"] = canonical::number(message.template get<protocol::price_2>().value()); }
        if constexpr (requires { message.template get<protocol::ssr_triggering_exchange_id>(); }) { values[entry + ".payload.securitystatusmessage.ssrtriggeringexchangeid"] = canonical::text(canonical::character(message.template get<protocol::ssr_triggering_exchange_id>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::ssr_triggering_volume>(); }) { values[entry + ".payload.securitystatusmessage.ssrtriggeringvolume"] = canonical::number(message.template get<protocol::ssr_triggering_volume>().value()); }
        if constexpr (requires { message.template get<protocol::time>(); }) { values[entry + ".payload.securitystatusmessage.time"] = (static_cast<std::uint32_t>(message.template get<protocol::time>().value()) != 0x0U ? canonical::number(message.template get<protocol::time>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::ssr_state>(); }) { values[entry + ".payload.securitystatusmessage.ssrstate"] = canonical::text(canonical::character(message.template get<protocol::ssr_state>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::market_state>(); }) { values[entry + ".payload.securitystatusmessage.marketstate"] = canonical::text(canonical::character(message.template get<protocol::market_state>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::session_state>(); }) { values[entry + ".payload.securitystatusmessage.sessionstate"] = canonical::opened(canonical::character(message.template get<protocol::session_state>().value()), '\0', true, canonical::text(canonical::character(message.template get<protocol::session_state>().value()), '\0', false)); }
    }

    void operator()(const protocol::message_unavailable_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.messageunavailablemessage";
        if constexpr (requires { message.template get<protocol::begin_seq_num>(); }) { values[entry + ".payload.messageunavailablemessage.beginseqnum"] = canonical::number(message.template get<protocol::begin_seq_num>().value()); }
        if constexpr (requires { message.template get<protocol::end_seq_num>(); }) { values[entry + ".payload.messageunavailablemessage.endseqnum"] = canonical::number(message.template get<protocol::end_seq_num>().value()); }
        if constexpr (requires { message.template get<protocol::product_id>(); }) { values[entry + ".payload.messageunavailablemessage.productid"] = canonical::number(message.template get<protocol::product_id>().value()); }
        if constexpr (requires { message.template get<protocol::channel_id>(); }) { values[entry + ".payload.messageunavailablemessage.channelid"] = canonical::number(message.template get<protocol::channel_id>().value()); }
    }

    void operator()(const protocol::add_order_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.addordermessage";
        if constexpr (requires { message.template get<protocol::source_time_ns>(); }) { values[entry + ".payload.addordermessage.sourcetimens"] = canonical::number(message.template get<protocol::source_time_ns>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_index>(); }) { values[entry + ".payload.addordermessage.symbolindex"] = canonical::number(message.template get<protocol::symbol_index>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_seq_num>(); }) { values[entry + ".payload.addordermessage.symbolseqnum"] = canonical::number(message.template get<protocol::symbol_seq_num>().value()); }
        if constexpr (requires { message.template get<protocol::order_id>(); }) { values[entry + ".payload.addordermessage.orderid"] = canonical::number(message.template get<protocol::order_id>().value()); }
        if constexpr (requires { message.template get<protocol::price>(); }) { values[entry + ".payload.addordermessage.price"] = canonical::number(message.template get<protocol::price>().value()); }
        if constexpr (requires { message.template get<protocol::volume>(); }) { values[entry + ".payload.addordermessage.volume"] = canonical::number(message.template get<protocol::volume>().value()); }
        if constexpr (requires { message.template get<protocol::side>(); }) { values[entry + ".payload.addordermessage.side"] = canonical::text(canonical::character(message.template get<protocol::side>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::firm_id>(); }) { values[entry + ".payload.addordermessage.firmid"] = canonical::opened(std::string(message.template get<protocol::firm_id>().value()), ' ', true, canonical::text(std::string(message.template get<protocol::firm_id>().value()), ' ', false)); }
    }

    void operator()(const protocol::modify_order_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.modifyordermessage";
        if constexpr (requires { message.template get<protocol::source_time_ns>(); }) { values[entry + ".payload.modifyordermessage.sourcetimens"] = canonical::number(message.template get<protocol::source_time_ns>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_index>(); }) { values[entry + ".payload.modifyordermessage.symbolindex"] = canonical::number(message.template get<protocol::symbol_index>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_seq_num>(); }) { values[entry + ".payload.modifyordermessage.symbolseqnum"] = canonical::number(message.template get<protocol::symbol_seq_num>().value()); }
        if constexpr (requires { message.template get<protocol::order_id>(); }) { values[entry + ".payload.modifyordermessage.orderid"] = canonical::number(message.template get<protocol::order_id>().value()); }
        if constexpr (requires { message.template get<protocol::price>(); }) { values[entry + ".payload.modifyordermessage.price"] = canonical::number(message.template get<protocol::price>().value()); }
        if constexpr (requires { message.template get<protocol::volume>(); }) { values[entry + ".payload.modifyordermessage.volume"] = canonical::number(message.template get<protocol::volume>().value()); }
        if constexpr (requires { message.template get<protocol::position_change>(); }) { values[entry + ".payload.modifyordermessage.positionchange"] = canonical::number(message.template get<protocol::position_change>().value()); }
        if constexpr (requires { message.template get<protocol::side>(); }) { values[entry + ".payload.modifyordermessage.side"] = canonical::text(canonical::character(message.template get<protocol::side>().value()), '\0', false); }
    }

    void operator()(const protocol::delete_order_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.deleteordermessage";
        if constexpr (requires { message.template get<protocol::source_time_ns>(); }) { values[entry + ".payload.deleteordermessage.sourcetimens"] = canonical::number(message.template get<protocol::source_time_ns>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_index>(); }) { values[entry + ".payload.deleteordermessage.symbolindex"] = canonical::number(message.template get<protocol::symbol_index>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_seq_num>(); }) { values[entry + ".payload.deleteordermessage.symbolseqnum"] = canonical::number(message.template get<protocol::symbol_seq_num>().value()); }
        if constexpr (requires { message.template get<protocol::order_id>(); }) { values[entry + ".payload.deleteordermessage.orderid"] = canonical::number(message.template get<protocol::order_id>().value()); }
    }

    void operator()(const protocol::order_execution_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.orderexecutionmessage";
        if constexpr (requires { message.template get<protocol::source_time_ns>(); }) { values[entry + ".payload.orderexecutionmessage.sourcetimens"] = canonical::number(message.template get<protocol::source_time_ns>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_index>(); }) { values[entry + ".payload.orderexecutionmessage.symbolindex"] = canonical::number(message.template get<protocol::symbol_index>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_seq_num>(); }) { values[entry + ".payload.orderexecutionmessage.symbolseqnum"] = canonical::number(message.template get<protocol::symbol_seq_num>().value()); }
        if constexpr (requires { message.template get<protocol::order_id>(); }) { values[entry + ".payload.orderexecutionmessage.orderid"] = canonical::number(message.template get<protocol::order_id>().value()); }
        if constexpr (requires { message.template get<protocol::trade_id>(); }) { values[entry + ".payload.orderexecutionmessage.tradeid"] = canonical::number(message.template get<protocol::trade_id>().value()); }
        if constexpr (requires { message.template get<protocol::price>(); }) { values[entry + ".payload.orderexecutionmessage.price"] = canonical::number(message.template get<protocol::price>().value()); }
        if constexpr (requires { message.template get<protocol::volume>(); }) { values[entry + ".payload.orderexecutionmessage.volume"] = canonical::number(message.template get<protocol::volume>().value()); }
        if constexpr (requires { message.template get<protocol::printable_flag>(); }) { values[entry + ".payload.orderexecutionmessage.printableflag"] = canonical::number(message.template get<protocol::printable_flag>().value()); }
        if constexpr (requires { message.template get<protocol::trade_cond_1>(); }) { values[entry + ".payload.orderexecutionmessage.tradecond1"] = canonical::text(canonical::character(message.template get<protocol::trade_cond_1>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::trade_cond_2>(); }) { values[entry + ".payload.orderexecutionmessage.tradecond2"] = canonical::text(canonical::character(message.template get<protocol::trade_cond_2>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::trade_cond_3>(); }) { values[entry + ".payload.orderexecutionmessage.tradecond3"] = canonical::text(canonical::character(message.template get<protocol::trade_cond_3>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::trade_cond_4>(); }) { values[entry + ".payload.orderexecutionmessage.tradecond4"] = canonical::text(canonical::character(message.template get<protocol::trade_cond_4>().value()), '\0', false); }
    }

    void operator()(const protocol::replace_order_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.replaceordermessage";
        if constexpr (requires { message.template get<protocol::source_time_ns>(); }) { values[entry + ".payload.replaceordermessage.sourcetimens"] = canonical::number(message.template get<protocol::source_time_ns>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_index>(); }) { values[entry + ".payload.replaceordermessage.symbolindex"] = canonical::number(message.template get<protocol::symbol_index>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_seq_num>(); }) { values[entry + ".payload.replaceordermessage.symbolseqnum"] = canonical::number(message.template get<protocol::symbol_seq_num>().value()); }
        if constexpr (requires { message.template get<protocol::order_id>(); }) { values[entry + ".payload.replaceordermessage.orderid"] = canonical::number(message.template get<protocol::order_id>().value()); }
        if constexpr (requires { message.template get<protocol::new_order_id>(); }) { values[entry + ".payload.replaceordermessage.neworderid"] = canonical::number(message.template get<protocol::new_order_id>().value()); }
        if constexpr (requires { message.template get<protocol::price>(); }) { values[entry + ".payload.replaceordermessage.price"] = canonical::number(message.template get<protocol::price>().value()); }
        if constexpr (requires { message.template get<protocol::volume>(); }) { values[entry + ".payload.replaceordermessage.volume"] = canonical::number(message.template get<protocol::volume>().value()); }
        if constexpr (requires { message.template get<protocol::side>(); }) { values[entry + ".payload.replaceordermessage.side"] = canonical::text(canonical::character(message.template get<protocol::side>().value()), '\0', false); }
    }

    void operator()(const protocol::imbalance_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.imbalancemessage";
        if constexpr (requires { message.template get<protocol::source_time>(); }) { values[entry + ".payload.imbalancemessage.sourcetime"] = canonical::number(message.template get<protocol::source_time>().value()); }
        if constexpr (requires { message.template get<protocol::source_time_ns>(); }) { values[entry + ".payload.imbalancemessage.sourcetimens"] = canonical::number(message.template get<protocol::source_time_ns>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_index>(); }) { values[entry + ".payload.imbalancemessage.symbolindex"] = canonical::number(message.template get<protocol::symbol_index>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_seq_num>(); }) { values[entry + ".payload.imbalancemessage.symbolseqnum"] = canonical::number(message.template get<protocol::symbol_seq_num>().value()); }
        if constexpr (requires { message.template get<protocol::reference_price>(); }) { values[entry + ".payload.imbalancemessage.referenceprice"] = canonical::number(message.template get<protocol::reference_price>().value()); }
        if constexpr (requires { message.template get<protocol::paired_qty>(); }) { values[entry + ".payload.imbalancemessage.pairedqty"] = canonical::number(message.template get<protocol::paired_qty>().value()); }
        if constexpr (requires { message.template get<protocol::total_imbalance_qty>(); }) { values[entry + ".payload.imbalancemessage.totalimbalanceqty"] = canonical::number(message.template get<protocol::total_imbalance_qty>().value()); }
        if constexpr (requires { message.template get<protocol::market_imbalance_qty>(); }) { values[entry + ".payload.imbalancemessage.marketimbalanceqty"] = canonical::number(message.template get<protocol::market_imbalance_qty>().value()); }
        if constexpr (requires { message.template get<protocol::auction_time>(); }) { values[entry + ".payload.imbalancemessage.auctiontime"] = canonical::number(message.template get<protocol::auction_time>().value()); }
        if constexpr (requires { message.template get<protocol::auction_type>(); }) { values[entry + ".payload.imbalancemessage.auctiontype"] = canonical::text(canonical::character(message.template get<protocol::auction_type>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::imbalance_side>(); }) { values[entry + ".payload.imbalancemessage.imbalanceside"] = canonical::text(canonical::character(message.template get<protocol::imbalance_side>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::continuous_book_clearing_price>(); }) { values[entry + ".payload.imbalancemessage.continuousbookclearingprice"] = canonical::number(message.template get<protocol::continuous_book_clearing_price>().value()); }
        if constexpr (requires { message.template get<protocol::auction_interest_clearing_price>(); }) { values[entry + ".payload.imbalancemessage.auctioninterestclearingprice"] = canonical::number(message.template get<protocol::auction_interest_clearing_price>().value()); }
        if constexpr (requires { message.template get<protocol::ssr_filing_price>(); }) { values[entry + ".payload.imbalancemessage.ssrfilingprice"] = canonical::number(message.template get<protocol::ssr_filing_price>().value()); }
        if constexpr (requires { message.template get<protocol::indicative_match_price>(); }) { values[entry + ".payload.imbalancemessage.indicativematchprice"] = canonical::number(message.template get<protocol::indicative_match_price>().value()); }
        if constexpr (requires { message.template get<protocol::upper_collar>(); }) { values[entry + ".payload.imbalancemessage.uppercollar"] = canonical::number(message.template get<protocol::upper_collar>().value()); }
        if constexpr (requires { message.template get<protocol::lower_collar>(); }) { values[entry + ".payload.imbalancemessage.lowercollar"] = canonical::number(message.template get<protocol::lower_collar>().value()); }
        if constexpr (requires { message.template get<protocol::auction_status>(); }) { values[entry + ".payload.imbalancemessage.auctionstatus"] = canonical::number(message.template get<protocol::auction_status>().value()); }
        if constexpr (requires { message.template get<protocol::freeze_status>(); }) { values[entry + ".payload.imbalancemessage.freezestatus"] = canonical::number(message.template get<protocol::freeze_status>().value()); }
        if constexpr (requires { message.template get<protocol::num_extensions>(); }) { values[entry + ".payload.imbalancemessage.numextensions"] = canonical::number(message.template get<protocol::num_extensions>().value()); }
        if constexpr (requires { message.template get<protocol::unpaired_qty>(); }) { values[entry + ".payload.imbalancemessage.unpairedqty"] = canonical::number(message.template get<protocol::unpaired_qty>().value()); }
        if constexpr (requires { message.template get<protocol::unpaired_side>(); }) { values[entry + ".payload.imbalancemessage.unpairedside"] = canonical::text(canonical::character(message.template get<protocol::unpaired_side>().value()), '\0', false); }
    }

    void operator()(const protocol::add_order_refresh_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.addorderrefreshmessage";
        if constexpr (requires { message.template get<protocol::source_time>(); }) { values[entry + ".payload.addorderrefreshmessage.sourcetime"] = canonical::number(message.template get<protocol::source_time>().value()); }
        if constexpr (requires { message.template get<protocol::source_time_ns>(); }) { values[entry + ".payload.addorderrefreshmessage.sourcetimens"] = canonical::number(message.template get<protocol::source_time_ns>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_index>(); }) { values[entry + ".payload.addorderrefreshmessage.symbolindex"] = canonical::number(message.template get<protocol::symbol_index>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_seq_num>(); }) { values[entry + ".payload.addorderrefreshmessage.symbolseqnum"] = canonical::number(message.template get<protocol::symbol_seq_num>().value()); }
        if constexpr (requires { message.template get<protocol::order_id>(); }) { values[entry + ".payload.addorderrefreshmessage.orderid"] = canonical::number(message.template get<protocol::order_id>().value()); }
        if constexpr (requires { message.template get<protocol::price>(); }) { values[entry + ".payload.addorderrefreshmessage.price"] = canonical::number(message.template get<protocol::price>().value()); }
        if constexpr (requires { message.template get<protocol::volume>(); }) { values[entry + ".payload.addorderrefreshmessage.volume"] = canonical::number(message.template get<protocol::volume>().value()); }
        if constexpr (requires { message.template get<protocol::side>(); }) { values[entry + ".payload.addorderrefreshmessage.side"] = canonical::text(canonical::character(message.template get<protocol::side>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::firm_id>(); }) { values[entry + ".payload.addorderrefreshmessage.firmid"] = canonical::opened(std::string(message.template get<protocol::firm_id>().value()), ' ', true, canonical::text(std::string(message.template get<protocol::firm_id>().value()), ' ', false)); }
    }

    void operator()(const protocol::non_displayed_trade_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.nondisplayedtrademessage";
        if constexpr (requires { message.template get<protocol::source_time_ns>(); }) { values[entry + ".payload.nondisplayedtrademessage.sourcetimens"] = canonical::number(message.template get<protocol::source_time_ns>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_index>(); }) { values[entry + ".payload.nondisplayedtrademessage.symbolindex"] = canonical::number(message.template get<protocol::symbol_index>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_seq_num>(); }) { values[entry + ".payload.nondisplayedtrademessage.symbolseqnum"] = canonical::number(message.template get<protocol::symbol_seq_num>().value()); }
        if constexpr (requires { message.template get<protocol::trade_id>(); }) { values[entry + ".payload.nondisplayedtrademessage.tradeid"] = canonical::number(message.template get<protocol::trade_id>().value()); }
        if constexpr (requires { message.template get<protocol::price>(); }) { values[entry + ".payload.nondisplayedtrademessage.price"] = canonical::number(message.template get<protocol::price>().value()); }
        if constexpr (requires { message.template get<protocol::volume>(); }) { values[entry + ".payload.nondisplayedtrademessage.volume"] = canonical::number(message.template get<protocol::volume>().value()); }
        if constexpr (requires { message.template get<protocol::printable_flag>(); }) { values[entry + ".payload.nondisplayedtrademessage.printableflag"] = canonical::number(message.template get<protocol::printable_flag>().value()); }
        if constexpr (requires { message.template get<protocol::trade_cond_1>(); }) { values[entry + ".payload.nondisplayedtrademessage.tradecond1"] = canonical::text(canonical::character(message.template get<protocol::trade_cond_1>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::trade_cond_2>(); }) { values[entry + ".payload.nondisplayedtrademessage.tradecond2"] = canonical::text(canonical::character(message.template get<protocol::trade_cond_2>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::trade_cond_3>(); }) { values[entry + ".payload.nondisplayedtrademessage.tradecond3"] = canonical::text(canonical::character(message.template get<protocol::trade_cond_3>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::trade_cond_4>(); }) { values[entry + ".payload.nondisplayedtrademessage.tradecond4"] = canonical::text(canonical::character(message.template get<protocol::trade_cond_4>().value()), '\0', false); }
    }

    void operator()(const protocol::cross_trade_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.crosstrademessage";
        if constexpr (requires { message.template get<protocol::source_time_ns>(); }) { values[entry + ".payload.crosstrademessage.sourcetimens"] = canonical::number(message.template get<protocol::source_time_ns>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_index>(); }) { values[entry + ".payload.crosstrademessage.symbolindex"] = canonical::number(message.template get<protocol::symbol_index>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_seq_num>(); }) { values[entry + ".payload.crosstrademessage.symbolseqnum"] = canonical::number(message.template get<protocol::symbol_seq_num>().value()); }
        if constexpr (requires { message.template get<protocol::cross_id>(); }) { values[entry + ".payload.crosstrademessage.crossid"] = canonical::number(message.template get<protocol::cross_id>().value()); }
        if constexpr (requires { message.template get<protocol::price>(); }) { values[entry + ".payload.crosstrademessage.price"] = canonical::number(message.template get<protocol::price>().value()); }
        if constexpr (requires { message.template get<protocol::volume>(); }) { values[entry + ".payload.crosstrademessage.volume"] = canonical::number(message.template get<protocol::volume>().value()); }
        if constexpr (requires { message.template get<protocol::cross_type>(); }) { values[entry + ".payload.crosstrademessage.crosstype"] = canonical::text(canonical::character(message.template get<protocol::cross_type>().value()), '\0', false); }
    }

    void operator()(const protocol::trade_cancel_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.tradecancelmessage";
        if constexpr (requires { message.template get<protocol::source_time_ns>(); }) { values[entry + ".payload.tradecancelmessage.sourcetimens"] = canonical::number(message.template get<protocol::source_time_ns>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_index>(); }) { values[entry + ".payload.tradecancelmessage.symbolindex"] = canonical::number(message.template get<protocol::symbol_index>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_seq_num>(); }) { values[entry + ".payload.tradecancelmessage.symbolseqnum"] = canonical::number(message.template get<protocol::symbol_seq_num>().value()); }
        if constexpr (requires { message.template get<protocol::trade_id>(); }) { values[entry + ".payload.tradecancelmessage.tradeid"] = canonical::number(message.template get<protocol::trade_id>().value()); }
    }

    void operator()(const protocol::cross_correction_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.crosscorrectionmessage";
        if constexpr (requires { message.template get<protocol::source_time_ns>(); }) { values[entry + ".payload.crosscorrectionmessage.sourcetimens"] = canonical::number(message.template get<protocol::source_time_ns>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_index>(); }) { values[entry + ".payload.crosscorrectionmessage.symbolindex"] = canonical::number(message.template get<protocol::symbol_index>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_seq_num>(); }) { values[entry + ".payload.crosscorrectionmessage.symbolseqnum"] = canonical::number(message.template get<protocol::symbol_seq_num>().value()); }
        if constexpr (requires { message.template get<protocol::cross_id>(); }) { values[entry + ".payload.crosscorrectionmessage.crossid"] = canonical::number(message.template get<protocol::cross_id>().value()); }
        if constexpr (requires { message.template get<protocol::volume>(); }) { values[entry + ".payload.crosscorrectionmessage.volume"] = canonical::number(message.template get<protocol::volume>().value()); }
    }

    void operator()(const protocol::retail_price_improvement_message& message) {
        values[entry + ".payload"] = "packet.messages.message.payload.retailpriceimprovementmessage";
        if constexpr (requires { message.template get<protocol::source_time_ns>(); }) { values[entry + ".payload.retailpriceimprovementmessage.sourcetimens"] = canonical::number(message.template get<protocol::source_time_ns>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_index>(); }) { values[entry + ".payload.retailpriceimprovementmessage.symbolindex"] = canonical::number(message.template get<protocol::symbol_index>().value()); }
        if constexpr (requires { message.template get<protocol::symbol_seq_num>(); }) { values[entry + ".payload.retailpriceimprovementmessage.symbolseqnum"] = canonical::number(message.template get<protocol::symbol_seq_num>().value()); }
        if constexpr (requires { message.template get<protocol::rpi_indicator>(); }) { values[entry + ".payload.retailpriceimprovementmessage.rpiindicator"] = canonical::text(canonical::character(message.template get<protocol::rpi_indicator>().value()), '\0', false); }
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
    std::printf("== Nyse.NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g (tmp values)\n");
    int failures = 0;
    failures += check("AddOrderMessage", "Nyse/NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g/AddOrderMessage.pcap", "nyse/nyseequities/integratedfeedretransmission/pillar/v2.5.g/AddOrderMessage.values");
    failures += check("CrossTradeMessage", "Nyse/NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g/CrossTradeMessage.pcap", "nyse/nyseequities/integratedfeedretransmission/pillar/v2.5.g/CrossTradeMessage.values");
    failures += check("DeleteOrderMessage", "Nyse/NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g/DeleteOrderMessage.pcap", "nyse/nyseequities/integratedfeedretransmission/pillar/v2.5.g/DeleteOrderMessage.values");
    failures += check("ImbalanceMessage", "Nyse/NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g/ImbalanceMessage.pcap", "nyse/nyseequities/integratedfeedretransmission/pillar/v2.5.g/ImbalanceMessage.values");
    failures += check("MessageUnavailableMessage", "Nyse/NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g/MessageUnavailableMessage.pcap", "nyse/nyseequities/integratedfeedretransmission/pillar/v2.5.g/MessageUnavailableMessage.values");
    failures += check("ModifyOrderMessage", "Nyse/NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g/ModifyOrderMessage.pcap", "nyse/nyseequities/integratedfeedretransmission/pillar/v2.5.g/ModifyOrderMessage.values");
    failures += check("NonDisplayedTradeMessage", "Nyse/NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g/NonDisplayedTradeMessage.pcap", "nyse/nyseequities/integratedfeedretransmission/pillar/v2.5.g/NonDisplayedTradeMessage.values");
    failures += check("OrderExecutionMessage", "Nyse/NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g/OrderExecutionMessage.pcap", "nyse/nyseequities/integratedfeedretransmission/pillar/v2.5.g/OrderExecutionMessage.values");
    failures += check("ReplaceOrderMessage", "Nyse/NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g/ReplaceOrderMessage.pcap", "nyse/nyseequities/integratedfeedretransmission/pillar/v2.5.g/ReplaceOrderMessage.values");
    failures += check("RetailPriceImprovementMessage", "Nyse/NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g/RetailPriceImprovementMessage.pcap", "nyse/nyseequities/integratedfeedretransmission/pillar/v2.5.g/RetailPriceImprovementMessage.values");
    failures += check("SecurityStatusMessage", "Nyse/NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g/SecurityStatusMessage.pcap", "nyse/nyseequities/integratedfeedretransmission/pillar/v2.5.g/SecurityStatusMessage.values");
    failures += check("SequenceNumberResetMessage", "Nyse/NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g/SequenceNumberResetMessage.pcap", "nyse/nyseequities/integratedfeedretransmission/pillar/v2.5.g/SequenceNumberResetMessage.values");
    failures += check("SourceTimeReferenceMessage", "Nyse/NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g/SourceTimeReferenceMessage.pcap", "nyse/nyseequities/integratedfeedretransmission/pillar/v2.5.g/SourceTimeReferenceMessage.values");
    failures += check("SymbolClearMessage", "Nyse/NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g/SymbolClearMessage.pcap", "nyse/nyseequities/integratedfeedretransmission/pillar/v2.5.g/SymbolClearMessage.values");
    failures += check("SymbolIndexMappingMessage", "Nyse/NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g/SymbolIndexMappingMessage.pcap", "nyse/nyseequities/integratedfeedretransmission/pillar/v2.5.g/SymbolIndexMappingMessage.values");
    return failures == 0 ? 0 : 1;
}
