// B3.B3Derivatives.BinaryUmdf.Sbe.v1.8 canonical values, through the Tmp header: every value the Tmp reading hands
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
#include "cpp/binary/tmp/b3/b3derivatives/binaryumdf/sbe/v1.8/b3_b3derivatives_binaryumdf_sbe_v1_8.hpp"

// B3 B3Derivatives BinaryUmdf Sbe 1.8: the reading of its packets, through its Template Meta Programming header
namespace b3::b3derivatives::binaryumdf::sbe::v1_8 {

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

// Md Entries Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_md_entries_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_encoding_ = tmp::read<group_size_encoding>(data + offset, bound - offset, handler); offset += group_size_encoding::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_encoding_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_encoding_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<md_entries_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Snapshot Full Refresh Orders Mbo Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_snapshot_full_refresh_orders_mbo_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& snapshot_full_refresh_orders_mbo_message_section_1_ = tmp::read<snapshot_full_refresh_orders_mbo_message_section_1>(data + offset, bound - offset, handler); offset += snapshot_full_refresh_orders_mbo_message_section_1::size;
    offset += parse_md_entries_groups(data + offset, bound - offset, handler);
    return offset;
}

// Url Link: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_url_link([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& url_link_section_1_ = tmp::read<url_link_section_1>(data + offset, bound - offset, handler); offset += url_link_section_1::size;
    if (static_cast<bool>(tmp::rule(url_link_section_1_.template get<url_link_length>()) > 0)) {
        {
            const std::size_t size = static_cast<std::size_t>(tmp::rule(url_link_section_1_.template get<url_link_length>()));
            tmp::require(offset + size, bound);
            tmp::call(handler, url_link_data{ data + offset, size });
            offset += size;
        }
    }
    return offset;
}

// Text: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_text([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& text_section_1_ = tmp::read<text_section_1>(data + offset, bound - offset, handler); offset += text_section_1::size;
    if (static_cast<bool>(tmp::rule(text_section_1_.template get<text_length>()) > 0)) {
        {
            const std::size_t size = static_cast<std::size_t>(tmp::rule(text_section_1_.template get<text_length>()));
            tmp::require(offset + size, bound);
            tmp::call(handler, text_data{ data + offset, size });
            offset += size;
        }
    }
    return offset;
}

// Headline: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_headline([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& headline_section_1_ = tmp::read<headline_section_1>(data + offset, bound - offset, handler); offset += headline_section_1::size;
    if (static_cast<bool>(tmp::rule(headline_section_1_.template get<headline_length>()) > 0)) {
        {
            const std::size_t size = static_cast<std::size_t>(tmp::rule(headline_section_1_.template get<headline_length>()));
            tmp::require(offset + size, bound);
            tmp::call(handler, headline_data{ data + offset, size });
            offset += size;
        }
    }
    return offset;
}

// News Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_news_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& news_message_section_1_ = tmp::read<news_message_section_1>(data + offset, bound - offset, handler); offset += news_message_section_1::size;
    tmp::call(handler, news_message_section_1_.template get<match_event_indicator>());
    offset += parse_headline(data + offset, bound - offset, handler);
    offset += parse_text(data + offset, bound - offset, handler);
    offset += parse_url_link(data + offset, bound - offset, handler);
    return offset;
}

// Security Desc: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_security_desc([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& security_desc_section_1_ = tmp::read<security_desc_section_1>(data + offset, bound - offset, handler); offset += security_desc_section_1::size;
    if (static_cast<bool>(tmp::rule(security_desc_section_1_.template get<security_desc_length>()) > 0)) {
        {
            const std::size_t size = static_cast<std::size_t>(tmp::rule(security_desc_section_1_.template get<security_desc_length>()));
            tmp::require(offset + size, bound);
            tmp::call(handler, security_desc_data{ data + offset, size });
            offset += size;
        }
    }
    return offset;
}

// Instr Attribs Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_instr_attribs_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_encoding_ = tmp::read<group_size_encoding>(data + offset, bound - offset, handler); offset += group_size_encoding::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_encoding_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_encoding_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<instr_attribs_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Legs Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_legs_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_encoding_ = tmp::read<group_size_encoding>(data + offset, bound - offset, handler); offset += group_size_encoding::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_encoding_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_encoding_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<legs_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Underlyings Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_underlyings_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_encoding_ = tmp::read<group_size_encoding>(data + offset, bound - offset, handler); offset += group_size_encoding::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_encoding_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_encoding_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<underlyings_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Security Definition Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_security_definition_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& security_definition_message_section_1_ = tmp::read<security_definition_message_section_1>(data + offset, bound - offset, handler); offset += security_definition_message_section_1::size;
    tmp::call(handler, security_definition_message_section_1_.template get<maturity_month_year>());
    tmp::call(handler, security_definition_message_section_1_.template get<contract_settl_month>());
    offset += parse_underlyings_groups(data + offset, bound - offset, handler);
    offset += parse_legs_groups(data + offset, bound - offset, handler);
    offset += parse_instr_attribs_groups(data + offset, bound - offset, handler);
    offset += parse_security_desc(data + offset, bound - offset, handler);
    return offset;
}

// Deprecated Underlyings Groups: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_deprecated_underlyings_groups([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& group_size_encoding_ = tmp::read<group_size_encoding>(data + offset, bound - offset, handler); offset += group_size_encoding::size;
    {
        std::size_t count = static_cast<std::size_t>(tmp::rule(group_size_encoding_.template get<num_in_group>()));
        while (count-- > 0) {
            {
                const std::size_t block = static_cast<std::size_t>(tmp::rule(group_size_encoding_.template get<block_length>()));
                const std::size_t start = offset;
                offset += tmp::take<deprecated_underlyings_group>(data + offset, bound - offset, handler);
                if (offset - start < block) { offset = start + block; }
                tmp::require(offset, bound);
            }
        }
    }
    return offset;
}

// Deprecated Security Definition Message: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_deprecated_security_definition_message([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& deprecated_security_definition_message_section_1_ = tmp::read<deprecated_security_definition_message_section_1>(data + offset, bound - offset, handler); offset += deprecated_security_definition_message_section_1::size;
    tmp::call(handler, deprecated_security_definition_message_section_1_.template get<maturity_month_year>());
    tmp::call(handler, deprecated_security_definition_message_section_1_.template get<contract_settl_month>());
    offset += parse_deprecated_underlyings_groups(data + offset, bound - offset, handler);
    offset += parse_legs_groups(data + offset, bound - offset, handler);
    offset += parse_instr_attribs_groups(data + offset, bound - offset, handler);
    offset += parse_security_desc(data + offset, bound - offset, handler);
    return offset;
}

// Payload: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_payload([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler, const template_id& template_id_, const block_length& block_length_) {
    if (static_cast<bool>(tmp::rule(template_id_) == 1)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        tmp::call(handler, sequence_reset_message{});
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 2)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<sequence_message>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 9)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<empty_book_message>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 11)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<channel_reset_message>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 3)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<security_status_message>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 10)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<security_group_phase_message>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 4)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_deprecated_security_definition_message(data + offset, bound - offset, handler);
            tmp::call(handler, deprecated_security_definition_message{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 12)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_security_definition_message(data + offset, bound - offset, handler);
            tmp::call(handler, security_definition_message{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 5)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_news_message(data + offset, bound - offset, handler);
            tmp::call(handler, news_message{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 15)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<opening_price_message>(data + offset, bound - offset, handler);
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
            offset += tmp::take<theoretical_opening_price_message>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 17)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<closing_price_message>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 19)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<auction_imbalance_message>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 20)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<deprecated_price_band_message>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 21)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<quantity_band_message>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 22)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<price_band_message>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 24)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<high_price_message>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 25)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<low_price_message>(data + offset, bound - offset, handler);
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
            offset += tmp::take<last_trade_price_message>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 28)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += tmp::take<settlement_price_message>(data + offset, bound - offset, handler);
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
            offset += tmp::take<open_interest_message>(data + offset, bound - offset, handler);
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
            offset += tmp::take<snapshot_full_refresh_header_message>(data + offset, bound - offset, handler);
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
            offset += tmp::take<order_mbo_message>(data + offset, bound - offset, handler);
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
            offset += tmp::take<delete_order_mbo_message>(data + offset, bound - offset, handler);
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
            offset += tmp::take<mass_delete_orders_mbo_message>(data + offset, bound - offset, handler);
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
            offset += tmp::take<trade_message>(data + offset, bound - offset, handler);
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
            offset += tmp::take<forward_trade_message>(data + offset, bound - offset, handler);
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
            offset += tmp::take<execution_summary_message>(data + offset, bound - offset, handler);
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
            offset += tmp::take<execution_statistics_message>(data + offset, bound - offset, handler);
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
            offset += tmp::take<trade_bust_message>(data + offset, bound - offset, handler);
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
        return offset;
    }
    if (static_cast<bool>(tmp::rule(template_id_) == 71)) {
        std::size_t offset = 0;
        [[maybe_unused]] const std::size_t bound = length;
        {
            const std::size_t block = static_cast<std::size_t>(tmp::rule(block_length_));
            const std::size_t start = offset;
            offset += parse_snapshot_full_refresh_orders_mbo_message(data + offset, bound - offset, handler);
            tmp::call(handler, snapshot_full_refresh_orders_mbo_message{});
            if (offset - start < block) { offset = start + block; }
            tmp::require(offset, bound);
        }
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
    tmp::call(handler, message_section_1_.template get<framing_header>());
    tmp::call(handler, message_section_1_.template get<message_header>());
    bound = static_cast<std::size_t>(tmp::rule(message_section_1_.template get<framing_header>().template get<message_length>()));
    tmp::require(bound, length);
    {
        const std::size_t size = static_cast<std::size_t>(static_cast<std::int64_t>(tmp::count(tmp::rule(message_section_1_.template get<framing_header>().template get<message_length>()))) - 12);
        tmp::require(offset + size, bound);
        parse_payload(data + offset, size, handler, message_section_1_.template get<message_header>().template get<template_id>(), message_section_1_.template get<message_header>().template get<block_length>());
        offset += size;
    }
    return bound;
}

// Packet: read from the bytes at data, handing the handler each type laid over them; what it returns is the bytes it took
template <typename Handler>
std::size_t parse_packet([[maybe_unused]] const std::byte* data, [[maybe_unused]] std::size_t length, [[maybe_unused]] Handler& handler) {
    std::size_t offset = 0;
    const std::size_t bound = length;
    [[maybe_unused]] const auto& packet_header_ = tmp::read<packet_header>(data + offset, bound - offset, handler); offset += packet_header::size;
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


} // namespace b3::b3derivatives::binaryumdf::sbe::v1_8

namespace protocol = ::b3::b3derivatives::binaryumdf::sbe::v1_8;

namespace {

// The handler the reading hands each type laid over a datagram's bytes to
struct Reader {
    canonical::Listing values;
    std::size_t index = 0;
    std::string entry;
    std::size_t deprecated_underlyings_group_index = 0;
    std::size_t underlyings_group_index = 0;
    std::size_t md_entries_group_index = 0;

    // a type this test prints no values of
    template <typename T>
    void operator()(const T&) {}

    void operator()(const protocol::packet_header& header) {
        if constexpr (requires { header.template get<protocol::channel_id>(); }) { values["packet.packetheader.channelid"] = canonical::number(header.template get<protocol::channel_id>().value()); }
        if constexpr (requires { header.template get<protocol::sequence_version>(); }) { values["packet.packetheader.sequenceversion"] = canonical::number(header.template get<protocol::sequence_version>().value()); }
        if constexpr (requires { header.template get<protocol::sequence_number>(); }) { values["packet.packetheader.sequencenumber"] = canonical::number(header.template get<protocol::sequence_number>().value()); }
        if constexpr (requires { header.template get<protocol::sending_time>(); }) { values["packet.packetheader.sendingtime"] = canonical::number(header.template get<protocol::sending_time>().value()); }
    }

    void operator()(const protocol::framing_header& header) {
        entry = "packet.message[" + std::to_string(index++) + "]";
        deprecated_underlyings_group_index = 0;
        underlyings_group_index = 0;
        md_entries_group_index = 0;
        if constexpr (requires { header.template get<protocol::message_length>(); }) { values[entry + ".framingheader.messagelength"] = canonical::number(header.template get<protocol::message_length>().value()); }
        if constexpr (requires { header.template get<protocol::encoding_type>(); }) { values[entry + ".framingheader.encodingtype"] = canonical::number(header.template get<protocol::encoding_type>().value()); }
    }

    void operator()(const protocol::sequence_message& message) {
        values[entry + ".payload"] = "packet.message.payload.sequencemessage";
        if constexpr (requires { message.template get<protocol::next_seq_no>(); }) { values[entry + ".payload.sequencemessage.nextseqno"] = canonical::number(message.template get<protocol::next_seq_no>().value()); }
    }

    void operator()(const protocol::empty_book_message& message) {
        values[entry + ".payload"] = "packet.message.payload.emptybookmessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.emptybookmessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.emptybookmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.emptybookmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.emptybookmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.emptybookmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.emptybookmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.emptybookmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.emptybookmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.emptybookmessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::channel_reset_message& message) {
        values[entry + ".payload"] = "packet.message.payload.channelresetmessage";
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.channelresetmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.channelresetmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.channelresetmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.channelresetmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.channelresetmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.channelresetmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.channelresetmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.channelresetmessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::security_status_message& message) {
        values[entry + ".payload"] = "packet.message.payload.securitystatusmessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.securitystatusmessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.securitystatusmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.securitystatusmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.securitystatusmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.securitystatusmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.securitystatusmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.securitystatusmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.securitystatusmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::trading_session_id>(); }) { values[entry + ".payload.securitystatusmessage.tradingsessionid"] = canonical::number(message.template get<protocol::trading_session_id>().value()); }
        if constexpr (requires { message.template get<protocol::security_trading_status>(); }) { values[entry + ".payload.securitystatusmessage.securitytradingstatus"] = canonical::number(message.template get<protocol::security_trading_status>().value()); }
        if constexpr (requires { message.template get<protocol::security_trading_event>(); }) { values[entry + ".payload.securitystatusmessage.securitytradingevent"] = (static_cast<std::uint8_t>(message.template get<protocol::security_trading_event>().value()) != 0x0FFU ? canonical::number(message.template get<protocol::security_trading_event>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::trade_date>(); }) { values[entry + ".payload.securitystatusmessage.tradedate"] = canonical::number(message.template get<protocol::trade_date>().value()); }
        if constexpr (requires { message.template get<protocol::trad_ses_open_time>(); }) { values[entry + ".payload.securitystatusmessage.tradsesopentime"] = (static_cast<std::uint64_t>(message.template get<protocol::trad_ses_open_time>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::trad_ses_open_time>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::transact_time>(); }) { values[entry + ".payload.securitystatusmessage.transacttime"] = (static_cast<std::uint64_t>(message.template get<protocol::transact_time>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::transact_time>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.securitystatusmessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::security_group_phase_message& message) {
        values[entry + ".payload"] = "packet.message.payload.securitygroupphasemessage";
        if constexpr (requires { message.template get<protocol::security_group>(); }) { values[entry + ".payload.securitygroupphasemessage.securitygroup"] = canonical::text(std::string(message.template get<protocol::security_group>().value()), '\0', false); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.securitygroupphasemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.securitygroupphasemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.securitygroupphasemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.securitygroupphasemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.securitygroupphasemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.securitygroupphasemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.securitygroupphasemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::trading_session_id>(); }) { values[entry + ".payload.securitygroupphasemessage.tradingsessionid"] = canonical::number(message.template get<protocol::trading_session_id>().value()); }
        if constexpr (requires { message.template get<protocol::trading_session_sub_id>(); }) { values[entry + ".payload.securitygroupphasemessage.tradingsessionsubid"] = canonical::number(message.template get<protocol::trading_session_sub_id>().value()); }
        if constexpr (requires { message.template get<protocol::security_trading_event>(); }) { values[entry + ".payload.securitygroupphasemessage.securitytradingevent"] = (static_cast<std::uint8_t>(message.template get<protocol::security_trading_event>().value()) != 0x0FFU ? canonical::number(message.template get<protocol::security_trading_event>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::trade_date>(); }) { values[entry + ".payload.securitygroupphasemessage.tradedate"] = canonical::number(message.template get<protocol::trade_date>().value()); }
        if constexpr (requires { message.template get<protocol::trad_ses_open_time>(); }) { values[entry + ".payload.securitygroupphasemessage.tradsesopentime"] = (static_cast<std::uint64_t>(message.template get<protocol::trad_ses_open_time>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::trad_ses_open_time>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::transact_time>(); }) { values[entry + ".payload.securitygroupphasemessage.transacttime"] = (static_cast<std::uint64_t>(message.template get<protocol::transact_time>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::transact_time>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::deprecated_security_definition_message&) {
        values[entry + ".payload"] = "packet.message.payload.deprecatedsecuritydefinitionmessage";
    }

    void operator()(const protocol::security_definition_message&) {
        values[entry + ".payload"] = "packet.message.payload.securitydefinitionmessage";
    }

    void operator()(const protocol::news_message&) {
        values[entry + ".payload"] = "packet.message.payload.newsmessage";
    }

    void operator()(const protocol::opening_price_message& message) {
        values[entry + ".payload"] = "packet.message.payload.openingpricemessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.openingpricemessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.openingpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.openingpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.openingpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.openingpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.openingpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.openingpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.openingpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::md_update_action>(); }) { values[entry + ".payload.openingpricemessage.mdupdateaction"] = canonical::number(message.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { message.template get<protocol::open_close_settl_flag>(); }) { values[entry + ".payload.openingpricemessage.openclosesettlflag"] = canonical::number(message.template get<protocol::open_close_settl_flag>().value()); }
        if constexpr (requires { message.template get<protocol::md_future_price>(); }) { values[entry + ".payload.openingpricemessage.mdfutureprice"] = canonical::scaled(message.template get<protocol::md_future_price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::net_chg_prev_day>(); }) { values[entry + ".payload.openingpricemessage.netchgprevday"] = (static_cast<std::uint64_t>(message.template get<protocol::net_chg_prev_day>().value()) != 0x08000000000000000ULL ? canonical::scaled(message.template get<protocol::net_chg_prev_day>().value(), -8) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::trade_date>(); }) { values[entry + ".payload.openingpricemessage.tradedate"] = canonical::number(message.template get<protocol::trade_date>().value()); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.openingpricemessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.openingpricemessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::theoretical_opening_price_message& message) {
        values[entry + ".payload"] = "packet.message.payload.theoreticalopeningpricemessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.theoreticalopeningpricemessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.theoreticalopeningpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::md_update_action>(); }) { values[entry + ".payload.theoreticalopeningpricemessage.mdupdateaction"] = canonical::number(message.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { message.template get<protocol::trade_date>(); }) { values[entry + ".payload.theoreticalopeningpricemessage.tradedate"] = canonical::number(message.template get<protocol::trade_date>().value()); }
        if constexpr (requires { message.template get<protocol::md_corporate_offset_price_optional>(); }) { values[entry + ".payload.theoreticalopeningpricemessage.mdcorporateoffsetpriceoptional"] = (static_cast<std::uint64_t>(message.template get<protocol::md_corporate_offset_price_optional>().value()) != 0x08000000000000000ULL ? canonical::scaled(message.template get<protocol::md_corporate_offset_price_optional>().value(), -4) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::md_entry_size_optional>(); }) { values[entry + ".payload.theoreticalopeningpricemessage.mdentrysizeoptional"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_size_optional>().value()) != 0x08000000000000000ULL ? canonical::number(message.template get<protocol::md_entry_size_optional>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.theoreticalopeningpricemessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.theoreticalopeningpricemessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::closing_price_message& message) {
        values[entry + ".payload"] = "packet.message.payload.closingpricemessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.closingpricemessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.closingpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.closingpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.closingpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.closingpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.closingpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.closingpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.closingpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::open_close_settl_flag>(); }) { values[entry + ".payload.closingpricemessage.openclosesettlflag"] = canonical::number(message.template get<protocol::open_close_settl_flag>().value()); }
        if constexpr (requires { message.template get<protocol::md_corporate_price>(); }) { values[entry + ".payload.closingpricemessage.mdcorporateprice"] = canonical::scaled(message.template get<protocol::md_corporate_price>().value(), -8); }
        if constexpr (requires { message.template get<protocol::last_trade_date>(); }) { values[entry + ".payload.closingpricemessage.lasttradedate"] = (static_cast<std::uint16_t>(message.template get<protocol::last_trade_date>().value()) != 0x0U ? canonical::number(message.template get<protocol::last_trade_date>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::trade_date>(); }) { values[entry + ".payload.closingpricemessage.tradedate"] = canonical::number(message.template get<protocol::trade_date>().value()); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.closingpricemessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.closingpricemessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::auction_imbalance_message& message) {
        values[entry + ".payload"] = "packet.message.payload.auctionimbalancemessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.auctionimbalancemessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.auctionimbalancemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.auctionimbalancemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.auctionimbalancemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.auctionimbalancemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.auctionimbalancemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.auctionimbalancemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.auctionimbalancemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::md_update_action>(); }) { values[entry + ".payload.auctionimbalancemessage.mdupdateaction"] = canonical::number(message.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { message.template get<protocol::imbalance_condition>(); }) { values[entry + ".payload.auctionimbalancemessage.imbalancecondition.imbalancemorebuyers"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::imbalance_condition>().template get<protocol::imbalance_more_buyers>())); }
        if constexpr (requires { message.template get<protocol::imbalance_condition>(); }) { values[entry + ".payload.auctionimbalancemessage.imbalancecondition.imbalancemoresellers"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::imbalance_condition>().template get<protocol::imbalance_more_sellers>())); }
        if constexpr (requires { message.template get<protocol::md_entry_size_optional>(); }) { values[entry + ".payload.auctionimbalancemessage.mdentrysizeoptional"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_size_optional>().value()) != 0x08000000000000000ULL ? canonical::number(message.template get<protocol::md_entry_size_optional>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.auctionimbalancemessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.auctionimbalancemessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::deprecated_price_band_message& message) {
        values[entry + ".payload"] = "packet.message.payload.deprecatedpricebandmessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.deprecatedpricebandmessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.deprecatedpricebandmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::price_band_type>(); }) { values[entry + ".payload.deprecatedpricebandmessage.pricebandtype"] = (static_cast<std::uint8_t>(message.template get<protocol::price_band_type>().value()) != 0x0FFU ? canonical::number(message.template get<protocol::price_band_type>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::price_limit_type>(); }) { values[entry + ".payload.deprecatedpricebandmessage.pricelimittype"] = (static_cast<std::uint8_t>(message.template get<protocol::price_limit_type>().value()) != 0x0FFU ? canonical::number(message.template get<protocol::price_limit_type>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::price_band_midpoint_price_type>(); }) { values[entry + ".payload.deprecatedpricebandmessage.pricebandmidpointpricetype"] = (static_cast<std::uint8_t>(message.template get<protocol::price_band_midpoint_price_type>().value()) != 0x0FFU ? canonical::number(message.template get<protocol::price_band_midpoint_price_type>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::low_limit_price>(); }) { values[entry + ".payload.deprecatedpricebandmessage.lowlimitprice"] = (static_cast<std::uint64_t>(message.template get<protocol::low_limit_price>().value()) != 0x08000000000000000ULL ? canonical::scaled(message.template get<protocol::low_limit_price>().value(), -4) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::high_limit_price>(); }) { values[entry + ".payload.deprecatedpricebandmessage.highlimitprice"] = (static_cast<std::uint64_t>(message.template get<protocol::high_limit_price>().value()) != 0x08000000000000000ULL ? canonical::scaled(message.template get<protocol::high_limit_price>().value(), -4) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::trading_reference_price_legacy>(); }) { values[entry + ".payload.deprecatedpricebandmessage.tradingreferencepricelegacy"] = (static_cast<std::uint64_t>(message.template get<protocol::trading_reference_price_legacy>().value()) != 0x08000000000000000ULL ? canonical::scaled(message.template get<protocol::trading_reference_price_legacy>().value(), -4) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.deprecatedpricebandmessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.deprecatedpricebandmessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::quantity_band_message& message) {
        values[entry + ".payload"] = "packet.message.payload.quantitybandmessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.quantitybandmessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.quantitybandmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.quantitybandmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.quantitybandmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.quantitybandmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.quantitybandmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.quantitybandmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.quantitybandmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::avg_daily_traded_qty>(); }) { values[entry + ".payload.quantitybandmessage.avgdailytradedqty"] = (static_cast<std::uint64_t>(message.template get<protocol::avg_daily_traded_qty>().value()) != 0x08000000000000000ULL ? canonical::number(message.template get<protocol::avg_daily_traded_qty>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::max_trade_vol>(); }) { values[entry + ".payload.quantitybandmessage.maxtradevol"] = (static_cast<std::uint64_t>(message.template get<protocol::max_trade_vol>().value()) != 0x08000000000000000ULL ? canonical::number(message.template get<protocol::max_trade_vol>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.quantitybandmessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.quantitybandmessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::price_band_message& message) {
        values[entry + ".payload"] = "packet.message.payload.pricebandmessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.pricebandmessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.pricebandmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.pricebandmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.pricebandmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.pricebandmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.pricebandmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.pricebandmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.pricebandmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::price_band_type>(); }) { values[entry + ".payload.pricebandmessage.pricebandtype"] = (static_cast<std::uint8_t>(message.template get<protocol::price_band_type>().value()) != 0x0FFU ? canonical::number(message.template get<protocol::price_band_type>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::price_limit_type>(); }) { values[entry + ".payload.pricebandmessage.pricelimittype"] = (static_cast<std::uint8_t>(message.template get<protocol::price_limit_type>().value()) != 0x0FFU ? canonical::number(message.template get<protocol::price_limit_type>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::price_band_midpoint_price_type>(); }) { values[entry + ".payload.pricebandmessage.pricebandmidpointpricetype"] = (static_cast<std::uint8_t>(message.template get<protocol::price_band_midpoint_price_type>().value()) != 0x0FFU ? canonical::number(message.template get<protocol::price_band_midpoint_price_type>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::low_limit_price>(); }) { values[entry + ".payload.pricebandmessage.lowlimitprice"] = (static_cast<std::uint64_t>(message.template get<protocol::low_limit_price>().value()) != 0x08000000000000000ULL ? canonical::scaled(message.template get<protocol::low_limit_price>().value(), -4) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::high_limit_price>(); }) { values[entry + ".payload.pricebandmessage.highlimitprice"] = (static_cast<std::uint64_t>(message.template get<protocol::high_limit_price>().value()) != 0x08000000000000000ULL ? canonical::scaled(message.template get<protocol::high_limit_price>().value(), -4) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::trading_reference_price_optional>(); }) { values[entry + ".payload.pricebandmessage.tradingreferencepriceoptional"] = (static_cast<std::uint64_t>(message.template get<protocol::trading_reference_price_optional>().value()) != 0x08000000000000000ULL ? canonical::scaled(message.template get<protocol::trading_reference_price_optional>().value(), -8) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.pricebandmessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.pricebandmessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::high_price_message& message) {
        values[entry + ".payload"] = "packet.message.payload.highpricemessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.highpricemessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.highpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.highpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.highpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.highpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.highpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.highpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.highpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::md_update_action>(); }) { values[entry + ".payload.highpricemessage.mdupdateaction"] = canonical::number(message.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { message.template get<protocol::trade_date>(); }) { values[entry + ".payload.highpricemessage.tradedate"] = canonical::number(message.template get<protocol::trade_date>().value()); }
        if constexpr (requires { message.template get<protocol::md_future_price>(); }) { values[entry + ".payload.highpricemessage.mdfutureprice"] = canonical::scaled(message.template get<protocol::md_future_price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.highpricemessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.highpricemessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::low_price_message& message) {
        values[entry + ".payload"] = "packet.message.payload.lowpricemessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.lowpricemessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.lowpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.lowpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.lowpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.lowpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.lowpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.lowpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.lowpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::md_update_action>(); }) { values[entry + ".payload.lowpricemessage.mdupdateaction"] = canonical::number(message.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { message.template get<protocol::trade_date>(); }) { values[entry + ".payload.lowpricemessage.tradedate"] = canonical::number(message.template get<protocol::trade_date>().value()); }
        if constexpr (requires { message.template get<protocol::md_future_price>(); }) { values[entry + ".payload.lowpricemessage.mdfutureprice"] = canonical::scaled(message.template get<protocol::md_future_price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.lowpricemessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.lowpricemessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::last_trade_price_message& message) {
        values[entry + ".payload"] = "packet.message.payload.lasttradepricemessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.lasttradepricemessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.lasttradepricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.lasttradepricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.lasttradepricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.lasttradepricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.lasttradepricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.lasttradepricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.lasttradepricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::trading_session_id>(); }) { values[entry + ".payload.lasttradepricemessage.tradingsessionid"] = canonical::number(message.template get<protocol::trading_session_id>().value()); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.lasttradepricemessage.tradecondition.openingprice"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::opening_price>())); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.lasttradepricemessage.tradecondition.crossed"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::crossed>())); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.lasttradepricemessage.tradecondition.lasttradeatthesameprice"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::last_trade_at_the_same_price>())); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.lasttradepricemessage.tradecondition.outofsequence"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::out_of_sequence>())); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.lasttradepricemessage.tradecondition.tradeonbehalf"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::trade_on_behalf>())); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.lasttradepricemessage.tradecondition.regulartrade"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::regular_trade>())); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.lasttradepricemessage.tradecondition.blocktrade"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::block_trade>())); }
        if constexpr (requires { message.template get<protocol::md_future_price>(); }) { values[entry + ".payload.lasttradepricemessage.mdfutureprice"] = canonical::scaled(message.template get<protocol::md_future_price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::md_entry_size>(); }) { values[entry + ".payload.lasttradepricemessage.mdentrysize"] = canonical::number(message.template get<protocol::md_entry_size>().value()); }
        if constexpr (requires { message.template get<protocol::trade_id>(); }) { values[entry + ".payload.lasttradepricemessage.tradeid"] = canonical::number(message.template get<protocol::trade_id>().value()); }
        if constexpr (requires { message.template get<protocol::md_entry_buyer>(); }) { values[entry + ".payload.lasttradepricemessage.mdentrybuyer"] = (static_cast<std::uint32_t>(message.template get<protocol::md_entry_buyer>().value()) != 0x0U ? canonical::number(message.template get<protocol::md_entry_buyer>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::md_entry_seller>(); }) { values[entry + ".payload.lasttradepricemessage.mdentryseller"] = (static_cast<std::uint32_t>(message.template get<protocol::md_entry_seller>().value()) != 0x0U ? canonical::number(message.template get<protocol::md_entry_seller>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::trade_date>(); }) { values[entry + ".payload.lasttradepricemessage.tradedate"] = canonical::number(message.template get<protocol::trade_date>().value()); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.lasttradepricemessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.lasttradepricemessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::seller_days>(); }) { values[entry + ".payload.lasttradepricemessage.sellerdays"] = (static_cast<std::uint16_t>(message.template get<protocol::seller_days>().value()) != 0x0U ? canonical::number(message.template get<protocol::seller_days>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::md_entry_interest_rate>(); }) { values[entry + ".payload.lasttradepricemessage.mdentryinterestrate"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_interest_rate>().value()) != 0x0ULL ? canonical::scaled(message.template get<protocol::md_entry_interest_rate>().value(), -4) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::trd_sub_type>(); }) { values[entry + ".payload.lasttradepricemessage.trdsubtype"] = (static_cast<std::uint8_t>(message.template get<protocol::trd_sub_type>().value()) != 0x0U ? canonical::number(message.template get<protocol::trd_sub_type>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::settlement_price_message& message) {
        values[entry + ".payload"] = "packet.message.payload.settlementpricemessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.settlementpricemessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.settlementpricemessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.settlementpricemessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.settlementpricemessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.settlementpricemessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.settlementpricemessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.settlementpricemessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.settlementpricemessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::trade_date>(); }) { values[entry + ".payload.settlementpricemessage.tradedate"] = canonical::number(message.template get<protocol::trade_date>().value()); }
        if constexpr (requires { message.template get<protocol::md_future_price>(); }) { values[entry + ".payload.settlementpricemessage.mdfutureprice"] = canonical::scaled(message.template get<protocol::md_future_price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.settlementpricemessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::open_close_settl_flag>(); }) { values[entry + ".payload.settlementpricemessage.openclosesettlflag"] = canonical::number(message.template get<protocol::open_close_settl_flag>().value()); }
        if constexpr (requires { message.template get<protocol::price_type>(); }) { values[entry + ".payload.settlementpricemessage.pricetype"] = canonical::number(message.template get<protocol::price_type>().value()); }
        if constexpr (requires { message.template get<protocol::settl_price_type>(); }) { values[entry + ".payload.settlementpricemessage.settlpricetype"] = canonical::number(message.template get<protocol::settl_price_type>().value()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.settlementpricemessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::open_interest_message& message) {
        values[entry + ".payload"] = "packet.message.payload.openinterestmessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.openinterestmessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.openinterestmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.openinterestmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.openinterestmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.openinterestmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.openinterestmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.openinterestmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.openinterestmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::trade_date>(); }) { values[entry + ".payload.openinterestmessage.tradedate"] = canonical::number(message.template get<protocol::trade_date>().value()); }
        if constexpr (requires { message.template get<protocol::md_entry_size>(); }) { values[entry + ".payload.openinterestmessage.mdentrysize"] = canonical::number(message.template get<protocol::md_entry_size>().value()); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.openinterestmessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.openinterestmessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::snapshot_full_refresh_header_message& message) {
        values[entry + ".payload"] = "packet.message.payload.snapshotfullrefreshheadermessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.snapshotfullrefreshheadermessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::last_msg_seq_num_processed>(); }) { values[entry + ".payload.snapshotfullrefreshheadermessage.lastmsgseqnumprocessed"] = canonical::number(message.template get<protocol::last_msg_seq_num_processed>().value()); }
        if constexpr (requires { message.template get<protocol::tot_num_reports>(); }) { values[entry + ".payload.snapshotfullrefreshheadermessage.totnumreports"] = canonical::number(message.template get<protocol::tot_num_reports>().value()); }
        if constexpr (requires { message.template get<protocol::tot_num_bids>(); }) { values[entry + ".payload.snapshotfullrefreshheadermessage.totnumbids"] = canonical::number(message.template get<protocol::tot_num_bids>().value()); }
        if constexpr (requires { message.template get<protocol::tot_num_offers>(); }) { values[entry + ".payload.snapshotfullrefreshheadermessage.totnumoffers"] = canonical::number(message.template get<protocol::tot_num_offers>().value()); }
        if constexpr (requires { message.template get<protocol::tot_num_stats>(); }) { values[entry + ".payload.snapshotfullrefreshheadermessage.totnumstats"] = canonical::number(message.template get<protocol::tot_num_stats>().value()); }
        if constexpr (requires { message.template get<protocol::last_rpt_seq>(); }) { values[entry + ".payload.snapshotfullrefreshheadermessage.lastrptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::last_rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::last_rpt_seq>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::order_mbo_message& message) {
        values[entry + ".payload"] = "packet.message.payload.ordermbomessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.ordermbomessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.ordermbomessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.ordermbomessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.ordermbomessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.ordermbomessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.ordermbomessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.ordermbomessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.ordermbomessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::md_update_action>(); }) { values[entry + ".payload.ordermbomessage.mdupdateaction"] = canonical::number(message.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { message.template get<protocol::md_entry_type>(); }) { values[entry + ".payload.ordermbomessage.mdentrytype"] = canonical::text(canonical::character(message.template get<protocol::md_entry_type>().value())); }
        if constexpr (requires { message.template get<protocol::md_corporate_offset_price_optional>(); }) { values[entry + ".payload.ordermbomessage.mdcorporateoffsetpriceoptional"] = (static_cast<std::uint64_t>(message.template get<protocol::md_corporate_offset_price_optional>().value()) != 0x08000000000000000ULL ? canonical::scaled(message.template get<protocol::md_corporate_offset_price_optional>().value(), -4) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::md_entry_size>(); }) { values[entry + ".payload.ordermbomessage.mdentrysize"] = canonical::number(message.template get<protocol::md_entry_size>().value()); }
        if constexpr (requires { message.template get<protocol::md_entry_position_no>(); }) { values[entry + ".payload.ordermbomessage.mdentrypositionno"] = canonical::number(message.template get<protocol::md_entry_position_no>().value()); }
        if constexpr (requires { message.template get<protocol::entering_firm>(); }) { values[entry + ".payload.ordermbomessage.enteringfirm"] = (static_cast<std::uint32_t>(message.template get<protocol::entering_firm>().value()) != 0x0U ? canonical::number(message.template get<protocol::entering_firm>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::md_insert_timestamp>(); }) { values[entry + ".payload.ordermbomessage.mdinserttimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_insert_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_insert_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::secondary_order_id>(); }) { values[entry + ".payload.ordermbomessage.secondaryorderid"] = canonical::number(message.template get<protocol::secondary_order_id>().value()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.ordermbomessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.ordermbomessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::delete_order_mbo_message& message) {
        values[entry + ".payload"] = "packet.message.payload.deleteordermbomessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.deleteordermbomessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.deleteordermbomessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.deleteordermbomessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.deleteordermbomessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.deleteordermbomessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.deleteordermbomessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.deleteordermbomessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.deleteordermbomessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::md_entry_type>(); }) { values[entry + ".payload.deleteordermbomessage.mdentrytype"] = canonical::text(canonical::character(message.template get<protocol::md_entry_type>().value())); }
        if constexpr (requires { message.template get<protocol::md_entry_position_no>(); }) { values[entry + ".payload.deleteordermbomessage.mdentrypositionno"] = canonical::number(message.template get<protocol::md_entry_position_no>().value()); }
        if constexpr (requires { message.template get<protocol::md_entry_size_optional>(); }) { values[entry + ".payload.deleteordermbomessage.mdentrysizeoptional"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_size_optional>().value()) != 0x08000000000000000ULL ? canonical::number(message.template get<protocol::md_entry_size_optional>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::secondary_order_id>(); }) { values[entry + ".payload.deleteordermbomessage.secondaryorderid"] = canonical::number(message.template get<protocol::secondary_order_id>().value()); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.deleteordermbomessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.deleteordermbomessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::mass_delete_orders_mbo_message& message) {
        values[entry + ".payload"] = "packet.message.payload.massdeleteordersmbomessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.massdeleteordersmbomessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.massdeleteordersmbomessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::md_update_action>(); }) { values[entry + ".payload.massdeleteordersmbomessage.mdupdateaction"] = canonical::number(message.template get<protocol::md_update_action>().value()); }
        if constexpr (requires { message.template get<protocol::md_entry_type>(); }) { values[entry + ".payload.massdeleteordersmbomessage.mdentrytype"] = canonical::text(canonical::character(message.template get<protocol::md_entry_type>().value())); }
        if constexpr (requires { message.template get<protocol::md_entry_position_no>(); }) { values[entry + ".payload.massdeleteordersmbomessage.mdentrypositionno"] = canonical::number(message.template get<protocol::md_entry_position_no>().value()); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.massdeleteordersmbomessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.massdeleteordersmbomessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::trade_message& message) {
        values[entry + ".payload"] = "packet.message.payload.trademessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.trademessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.trademessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.trademessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.trademessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.trademessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.trademessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.trademessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.trademessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::trading_session_id>(); }) { values[entry + ".payload.trademessage.tradingsessionid"] = canonical::number(message.template get<protocol::trading_session_id>().value()); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.trademessage.tradecondition.openingprice"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::opening_price>())); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.trademessage.tradecondition.crossed"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::crossed>())); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.trademessage.tradecondition.lasttradeatthesameprice"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::last_trade_at_the_same_price>())); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.trademessage.tradecondition.outofsequence"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::out_of_sequence>())); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.trademessage.tradecondition.tradeonbehalf"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::trade_on_behalf>())); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.trademessage.tradecondition.regulartrade"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::regular_trade>())); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.trademessage.tradecondition.blocktrade"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::block_trade>())); }
        if constexpr (requires { message.template get<protocol::md_future_price>(); }) { values[entry + ".payload.trademessage.mdfutureprice"] = canonical::scaled(message.template get<protocol::md_future_price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::md_entry_size>(); }) { values[entry + ".payload.trademessage.mdentrysize"] = canonical::number(message.template get<protocol::md_entry_size>().value()); }
        if constexpr (requires { message.template get<protocol::trade_id>(); }) { values[entry + ".payload.trademessage.tradeid"] = canonical::number(message.template get<protocol::trade_id>().value()); }
        if constexpr (requires { message.template get<protocol::md_entry_buyer>(); }) { values[entry + ".payload.trademessage.mdentrybuyer"] = (static_cast<std::uint32_t>(message.template get<protocol::md_entry_buyer>().value()) != 0x0U ? canonical::number(message.template get<protocol::md_entry_buyer>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::md_entry_seller>(); }) { values[entry + ".payload.trademessage.mdentryseller"] = (static_cast<std::uint32_t>(message.template get<protocol::md_entry_seller>().value()) != 0x0U ? canonical::number(message.template get<protocol::md_entry_seller>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::trade_date>(); }) { values[entry + ".payload.trademessage.tradedate"] = canonical::number(message.template get<protocol::trade_date>().value()); }
        if constexpr (requires { message.template get<protocol::trd_sub_type>(); }) { values[entry + ".payload.trademessage.trdsubtype"] = (static_cast<std::uint8_t>(message.template get<protocol::trd_sub_type>().value()) != 0x0U ? canonical::number(message.template get<protocol::trd_sub_type>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.trademessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.trademessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::forward_trade_message& message) {
        values[entry + ".payload"] = "packet.message.payload.forwardtrademessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.forwardtrademessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.forwardtrademessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.forwardtrademessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.forwardtrademessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.forwardtrademessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.forwardtrademessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.forwardtrademessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.forwardtrademessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::trading_session_id>(); }) { values[entry + ".payload.forwardtrademessage.tradingsessionid"] = canonical::number(message.template get<protocol::trading_session_id>().value()); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.forwardtrademessage.tradecondition.openingprice"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::opening_price>())); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.forwardtrademessage.tradecondition.crossed"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::crossed>())); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.forwardtrademessage.tradecondition.lasttradeatthesameprice"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::last_trade_at_the_same_price>())); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.forwardtrademessage.tradecondition.outofsequence"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::out_of_sequence>())); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.forwardtrademessage.tradecondition.tradeonbehalf"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::trade_on_behalf>())); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.forwardtrademessage.tradecondition.regulartrade"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::regular_trade>())); }
        if constexpr (requires { message.template get<protocol::trade_condition>(); }) { values[entry + ".payload.forwardtrademessage.tradecondition.blocktrade"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::trade_condition>().template get<protocol::block_trade>())); }
        if constexpr (requires { message.template get<protocol::md_future_price>(); }) { values[entry + ".payload.forwardtrademessage.mdfutureprice"] = canonical::scaled(message.template get<protocol::md_future_price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::md_entry_size>(); }) { values[entry + ".payload.forwardtrademessage.mdentrysize"] = canonical::number(message.template get<protocol::md_entry_size>().value()); }
        if constexpr (requires { message.template get<protocol::trade_id>(); }) { values[entry + ".payload.forwardtrademessage.tradeid"] = canonical::number(message.template get<protocol::trade_id>().value()); }
        if constexpr (requires { message.template get<protocol::md_entry_buyer>(); }) { values[entry + ".payload.forwardtrademessage.mdentrybuyer"] = (static_cast<std::uint32_t>(message.template get<protocol::md_entry_buyer>().value()) != 0x0U ? canonical::number(message.template get<protocol::md_entry_buyer>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::md_entry_seller>(); }) { values[entry + ".payload.forwardtrademessage.mdentryseller"] = (static_cast<std::uint32_t>(message.template get<protocol::md_entry_seller>().value()) != 0x0U ? canonical::number(message.template get<protocol::md_entry_seller>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::trade_date>(); }) { values[entry + ".payload.forwardtrademessage.tradedate"] = canonical::number(message.template get<protocol::trade_date>().value()); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.forwardtrademessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.forwardtrademessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::seller_days>(); }) { values[entry + ".payload.forwardtrademessage.sellerdays"] = (static_cast<std::uint16_t>(message.template get<protocol::seller_days>().value()) != 0x0U ? canonical::number(message.template get<protocol::seller_days>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::md_entry_interest_rate>(); }) { values[entry + ".payload.forwardtrademessage.mdentryinterestrate"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_interest_rate>().value()) != 0x0ULL ? canonical::scaled(message.template get<protocol::md_entry_interest_rate>().value(), -4) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::trd_sub_type>(); }) { values[entry + ".payload.forwardtrademessage.trdsubtype"] = (static_cast<std::uint8_t>(message.template get<protocol::trd_sub_type>().value()) != 0x0U ? canonical::number(message.template get<protocol::trd_sub_type>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::execution_summary_message& message) {
        values[entry + ".payload"] = "packet.message.payload.executionsummarymessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.executionsummarymessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::aggressor_side>(); }) { values[entry + ".payload.executionsummarymessage.aggressorside"] = canonical::number(message.template get<protocol::aggressor_side>().value()); }
        if constexpr (requires { message.template get<protocol::last_px>(); }) { values[entry + ".payload.executionsummarymessage.lastpx"] = canonical::scaled(message.template get<protocol::last_px>().value(), -4); }
        if constexpr (requires { message.template get<protocol::fill_qty>(); }) { values[entry + ".payload.executionsummarymessage.fillqty"] = canonical::number(message.template get<protocol::fill_qty>().value()); }
        if constexpr (requires { message.template get<protocol::traded_hidden_qty>(); }) { values[entry + ".payload.executionsummarymessage.tradedhiddenqty"] = (static_cast<std::uint64_t>(message.template get<protocol::traded_hidden_qty>().value()) != 0x08000000000000000ULL ? canonical::number(message.template get<protocol::traded_hidden_qty>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::cxl_qty>(); }) { values[entry + ".payload.executionsummarymessage.cxlqty"] = (static_cast<std::uint64_t>(message.template get<protocol::cxl_qty>().value()) != 0x08000000000000000ULL ? canonical::number(message.template get<protocol::cxl_qty>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::aggressor_time>(); }) { values[entry + ".payload.executionsummarymessage.aggressortime"] = (static_cast<std::uint64_t>(message.template get<protocol::aggressor_time>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::aggressor_time>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.executionsummarymessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.executionsummarymessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::execution_statistics_message& message) {
        values[entry + ".payload"] = "packet.message.payload.executionstatisticsmessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.executionstatisticsmessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.executionstatisticsmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.executionstatisticsmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.executionstatisticsmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.executionstatisticsmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.executionstatisticsmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.executionstatisticsmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.executionstatisticsmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::trading_session_id>(); }) { values[entry + ".payload.executionstatisticsmessage.tradingsessionid"] = canonical::number(message.template get<protocol::trading_session_id>().value()); }
        if constexpr (requires { message.template get<protocol::trade_date>(); }) { values[entry + ".payload.executionstatisticsmessage.tradedate"] = canonical::number(message.template get<protocol::trade_date>().value()); }
        if constexpr (requires { message.template get<protocol::trade_volume>(); }) { values[entry + ".payload.executionstatisticsmessage.tradevolume"] = canonical::number(message.template get<protocol::trade_volume>().value()); }
        if constexpr (requires { message.template get<protocol::vwap_px>(); }) { values[entry + ".payload.executionstatisticsmessage.vwappx"] = (static_cast<std::uint64_t>(message.template get<protocol::vwap_px>().value()) != 0x08000000000000000ULL ? canonical::scaled(message.template get<protocol::vwap_px>().value(), -4) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::net_chg_prev_day>(); }) { values[entry + ".payload.executionstatisticsmessage.netchgprevday"] = (static_cast<std::uint64_t>(message.template get<protocol::net_chg_prev_day>().value()) != 0x08000000000000000ULL ? canonical::scaled(message.template get<protocol::net_chg_prev_day>().value(), -8) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::number_of_trades>(); }) { values[entry + ".payload.executionstatisticsmessage.numberoftrades"] = canonical::number(message.template get<protocol::number_of_trades>().value()); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.executionstatisticsmessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.executionstatisticsmessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::trade_bust_message& message) {
        values[entry + ".payload"] = "packet.message.payload.tradebustmessage";
        if constexpr (requires { message.template get<protocol::security_id>(); }) { values[entry + ".payload.tradebustmessage.securityid"] = canonical::number(message.template get<protocol::security_id>().value()); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.tradebustmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.tradebustmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.tradebustmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.tradebustmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.tradebustmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.tradebustmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { message.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.tradebustmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(message.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { message.template get<protocol::trading_session_id>(); }) { values[entry + ".payload.tradebustmessage.tradingsessionid"] = canonical::number(message.template get<protocol::trading_session_id>().value()); }
        if constexpr (requires { message.template get<protocol::md_future_price>(); }) { values[entry + ".payload.tradebustmessage.mdfutureprice"] = canonical::scaled(message.template get<protocol::md_future_price>().value(), -4); }
        if constexpr (requires { message.template get<protocol::md_entry_size>(); }) { values[entry + ".payload.tradebustmessage.mdentrysize"] = canonical::number(message.template get<protocol::md_entry_size>().value()); }
        if constexpr (requires { message.template get<protocol::trade_id>(); }) { values[entry + ".payload.tradebustmessage.tradeid"] = canonical::number(message.template get<protocol::trade_id>().value()); }
        if constexpr (requires { message.template get<protocol::trade_date>(); }) { values[entry + ".payload.tradebustmessage.tradedate"] = canonical::number(message.template get<protocol::trade_date>().value()); }
        if constexpr (requires { message.template get<protocol::md_entry_timestamp>(); }) { values[entry + ".payload.tradebustmessage.mdentrytimestamp"] = (static_cast<std::uint64_t>(message.template get<protocol::md_entry_timestamp>().value()) != 0x0ULL ? canonical::number(message.template get<protocol::md_entry_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { message.template get<protocol::rpt_seq>(); }) { values[entry + ".payload.tradebustmessage.rptseq"] = (static_cast<std::uint32_t>(message.template get<protocol::rpt_seq>().value()) != 0x0U ? canonical::number(message.template get<protocol::rpt_seq>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::snapshot_full_refresh_orders_mbo_message&) {
        values[entry + ".payload"] = "packet.message.payload.snapshotfullrefreshordersmbomessage";
    }

    void operator()(const protocol::deprecated_security_definition_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::security_id>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityid"] = canonical::number(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::security_exchange>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityexchange"] = canonical::text(std::string(section.template get<protocol::security_exchange>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::security_id_source>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityidsource"] = canonical::text(canonical::character(section.template get<protocol::security_id_source>().value())); }
        if constexpr (requires { section.template get<protocol::security_group>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitygroup"] = canonical::text(std::string(section.template get<protocol::security_group>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::symbol>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.symbol"] = canonical::text(std::string(section.template get<protocol::symbol>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::security_update_action>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityupdateaction"] = canonical::text(canonical::character(section.template get<protocol::security_update_action>().value())); }
        if constexpr (requires { section.template get<protocol::security_type>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitytype"] = canonical::number(section.template get<protocol::security_type>().value()); }
        if constexpr (requires { section.template get<protocol::security_sub_type>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitysubtype"] = canonical::number(section.template get<protocol::security_sub_type>().value()); }
        if constexpr (requires { section.template get<protocol::tot_no_related_sym>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.totnorelatedsym"] = canonical::number(section.template get<protocol::tot_no_related_sym>().value()); }
        if constexpr (requires { section.template get<protocol::min_price_increment_legacy>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.minpriceincrementlegacy"] = (static_cast<std::uint64_t>(section.template get<protocol::min_price_increment_legacy>().value()) != 0x08000000000000000ULL ? canonical::scaled(section.template get<protocol::min_price_increment_legacy>().value(), -4) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::strike_price>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.strikeprice"] = (static_cast<std::uint64_t>(section.template get<protocol::strike_price>().value()) != 0x08000000000000000ULL ? canonical::scaled(section.template get<protocol::strike_price>().value(), -4) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::contract_multiplier>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractmultiplier"] = (static_cast<std::uint64_t>(section.template get<protocol::contract_multiplier>().value()) != 0x08000000000000000ULL ? canonical::scaled(section.template get<protocol::contract_multiplier>().value(), -8) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::price_divisor>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.pricedivisor"] = (static_cast<std::uint64_t>(section.template get<protocol::price_divisor>().value()) != 0x08000000000000000ULL ? canonical::scaled(section.template get<protocol::price_divisor>().value(), -8) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::security_validity_timestamp>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.securityvaliditytimestamp"] = (static_cast<std::uint64_t>(section.template get<protocol::security_validity_timestamp>().value()) != 0x08000000000000000ULL ? canonical::number(section.template get<protocol::security_validity_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::no_shares_issued>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.nosharesissued"] = (static_cast<std::uint64_t>(section.template get<protocol::no_shares_issued>().value()) != 0x0ULL ? canonical::number(section.template get<protocol::no_shares_issued>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::clearing_house_id>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.clearinghouseid"] = (static_cast<std::uint64_t>(section.template get<protocol::clearing_house_id>().value()) != 0x0ULL ? canonical::number(section.template get<protocol::clearing_house_id>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::min_order_qty>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.minorderqty"] = (static_cast<std::uint64_t>(section.template get<protocol::min_order_qty>().value()) != 0x08000000000000000ULL ? canonical::number(section.template get<protocol::min_order_qty>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::max_order_qty>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.maxorderqty"] = (static_cast<std::uint64_t>(section.template get<protocol::max_order_qty>().value()) != 0x08000000000000000ULL ? canonical::number(section.template get<protocol::max_order_qty>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::min_lot_size>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.minlotsize"] = (static_cast<std::uint64_t>(section.template get<protocol::min_lot_size>().value()) != 0x08000000000000000ULL ? canonical::number(section.template get<protocol::min_lot_size>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::min_trade_vol>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.mintradevol"] = (static_cast<std::uint64_t>(section.template get<protocol::min_trade_vol>().value()) != 0x08000000000000000ULL ? canonical::number(section.template get<protocol::min_trade_vol>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::corporate_action_event_id>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.corporateactioneventid"] = (static_cast<std::uint32_t>(section.template get<protocol::corporate_action_event_id>().value()) != 0x0U ? canonical::number(section.template get<protocol::corporate_action_event_id>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::issue_date>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.issuedate"] = canonical::number(section.template get<protocol::issue_date>().value()); }
        if constexpr (requires { section.template get<protocol::maturity_date>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitydate"] = (static_cast<std::uint32_t>(section.template get<protocol::maturity_date>().value()) != 0x0U ? canonical::number(section.template get<protocol::maturity_date>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::country_of_issue>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.countryofissue"] = canonical::opened(std::string(section.template get<protocol::country_of_issue>().value()), '\0', true, canonical::text(std::string(section.template get<protocol::country_of_issue>().value()), '\0', false)); }
        if constexpr (requires { section.template get<protocol::start_date>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.startdate"] = (static_cast<std::uint32_t>(section.template get<protocol::start_date>().value()) != 0x0U ? canonical::number(section.template get<protocol::start_date>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::end_date>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.enddate"] = (static_cast<std::uint32_t>(section.template get<protocol::end_date>().value()) != 0x0U ? canonical::number(section.template get<protocol::end_date>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::settl_type>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.settltype"] = (static_cast<std::uint16_t>(section.template get<protocol::settl_type>().value()) != 0x0FFFFU ? canonical::number(section.template get<protocol::settl_type>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::settl_date>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.settldate"] = (static_cast<std::uint32_t>(section.template get<protocol::settl_date>().value()) != 0x0U ? canonical::number(section.template get<protocol::settl_date>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::dated_date>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.dateddate"] = (static_cast<std::uint32_t>(section.template get<protocol::dated_date>().value()) != 0x0U ? canonical::number(section.template get<protocol::dated_date>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::isin_number>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.isinnumber"] = canonical::opened(std::string(section.template get<protocol::isin_number>().value()), '\0', true, canonical::text(std::string(section.template get<protocol::isin_number>().value()), '\0', false)); }
        if constexpr (requires { section.template get<protocol::asset>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.asset"] = canonical::text(std::string(section.template get<protocol::asset>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::cfi_code>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.cficode"] = canonical::text(std::string(section.template get<protocol::cfi_code>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::year>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitymonthyear.year"] = (static_cast<std::uint16_t>(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) != 0x0U ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::month>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitymonthyear.month"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) != 0x0U ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::day>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitymonthyear.day"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) != 0x0U ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::week>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.maturitymonthyear.week"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) != 0x0U ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::contract_settl_month>().template get<protocol::year>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractsettlmonth.year"] = (static_cast<std::uint16_t>(section.template get<protocol::contract_settl_month>().template get<protocol::year>().value()) != 0x0U ? canonical::number(section.template get<protocol::contract_settl_month>().template get<protocol::year>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::contract_settl_month>().template get<protocol::month>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractsettlmonth.month"] = (static_cast<std::uint8_t>(section.template get<protocol::contract_settl_month>().template get<protocol::month>().value()) != 0x0U ? canonical::number(section.template get<protocol::contract_settl_month>().template get<protocol::month>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::contract_settl_month>().template get<protocol::day>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractsettlmonth.day"] = (static_cast<std::uint8_t>(section.template get<protocol::contract_settl_month>().template get<protocol::day>().value()) != 0x0U ? canonical::number(section.template get<protocol::contract_settl_month>().template get<protocol::day>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::contract_settl_month>().template get<protocol::week>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.contractsettlmonth.week"] = (static_cast<std::uint8_t>(section.template get<protocol::contract_settl_month>().template get<protocol::week>().value()) != 0x0U ? canonical::number(section.template get<protocol::contract_settl_month>().template get<protocol::week>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::currency>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.currency"] = canonical::text(std::string(section.template get<protocol::currency>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::strike_currency>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.strikecurrency"] = canonical::opened(std::string(section.template get<protocol::strike_currency>().value()), '\0', true, canonical::text(std::string(section.template get<protocol::strike_currency>().value()), '\0', false)); }
        if constexpr (requires { section.template get<protocol::settl_currency>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.settlcurrency"] = canonical::opened(std::string(section.template get<protocol::settl_currency>().value()), '\0', true, canonical::text(std::string(section.template get<protocol::settl_currency>().value()), '\0', false)); }
        if constexpr (requires { section.template get<protocol::security_strategy_type>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitystrategytype"] = canonical::opened(std::string(section.template get<protocol::security_strategy_type>().value()), '\0', true, canonical::text(std::string(section.template get<protocol::security_strategy_type>().value()), '\0', false)); }
        if constexpr (requires { section.template get<protocol::lot_type>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.lottype"] = (static_cast<std::uint8_t>(section.template get<protocol::lot_type>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::lot_type>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::tick_size_denominator>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.ticksizedenominator"] = (static_cast<std::uint8_t>(section.template get<protocol::tick_size_denominator>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::tick_size_denominator>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::product>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.product"] = canonical::number(section.template get<protocol::product>().value()); }
        if constexpr (requires { section.template get<protocol::exercise_style>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.exercisestyle"] = (static_cast<std::uint8_t>(section.template get<protocol::exercise_style>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::exercise_style>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::put_or_call>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.putorcall"] = (static_cast<std::uint8_t>(section.template get<protocol::put_or_call>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::put_or_call>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::price_type_optional>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.pricetypeoptional"] = (static_cast<std::uint8_t>(section.template get<protocol::price_type_optional>().value()) != 0x0U ? canonical::number(section.template get<protocol::price_type_optional>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::market_segment_id>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.marketsegmentid"] = (static_cast<std::uint8_t>(section.template get<protocol::market_segment_id>().value()) != 0x0U ? canonical::number(section.template get<protocol::market_segment_id>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::governance_indicator>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.governanceindicator"] = (static_cast<std::uint8_t>(section.template get<protocol::governance_indicator>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::governance_indicator>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::security_match_type>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.securitymatchtype"] = (static_cast<std::uint8_t>(section.template get<protocol::security_match_type>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::security_match_type>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::last_fragment>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.lastfragment"] = (static_cast<std::uint8_t>(section.template get<protocol::last_fragment>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::last_fragment>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::multi_leg_model>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.multilegmodel"] = (static_cast<std::uint8_t>(section.template get<protocol::multi_leg_model>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::multi_leg_model>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::multi_leg_price_method>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.multilegpricemethod"] = (static_cast<std::uint8_t>(section.template get<protocol::multi_leg_price_method>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::multi_leg_price_method>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::min_cross_qty>(); }) { values[entry + ".payload.deprecatedsecuritydefinitionmessage.mincrossqty"] = (static_cast<std::uint64_t>(section.template get<protocol::min_cross_qty>().value()) != 0x08000000000000000ULL ? canonical::number(section.template get<protocol::min_cross_qty>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::deprecated_underlyings_group& read) {
        const std::string deprecated_underlyings_group_at = std::string{entry + ".payload.deprecatedsecuritydefinitionmessage.deprecatedunderlyingsgroups.deprecatedunderlyingsgroup"} + "[" + std::to_string(deprecated_underlyings_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::underlying_security_id>(); }) { values[deprecated_underlyings_group_at + ".underlyingsecurityid"] = canonical::number(read.template get<protocol::underlying_security_id>().value()); }
        if constexpr (requires { read.template get<protocol::index_pct>(); }) { values[deprecated_underlyings_group_at + ".indexpct"] = (static_cast<std::uint64_t>(read.template get<protocol::index_pct>().value()) != 0x0ULL ? canonical::scaled(read.template get<protocol::index_pct>().value(), -9) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::index_theoretical_qty>(); }) { values[deprecated_underlyings_group_at + ".indextheoreticalqty"] = (static_cast<std::uint64_t>(read.template get<protocol::index_theoretical_qty>().value()) != 0x08000000000000000ULL ? canonical::scaled(read.template get<protocol::index_theoretical_qty>().value(), -8) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::underlying_symbol>(); }) { values[deprecated_underlyings_group_at + ".underlyingsymbol"] = canonical::text(std::string(read.template get<protocol::underlying_symbol>().value()), '\0', false); }
    }

    void operator()(const protocol::security_definition_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::security_id>(); }) { values[entry + ".payload.securitydefinitionmessage.securityid"] = canonical::number(section.template get<protocol::security_id>().value()); }
        if constexpr (requires { section.template get<protocol::security_exchange>(); }) { values[entry + ".payload.securitydefinitionmessage.securityexchange"] = canonical::text(std::string(section.template get<protocol::security_exchange>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::security_id_source>(); }) { values[entry + ".payload.securitydefinitionmessage.securityidsource"] = canonical::text(canonical::character(section.template get<protocol::security_id_source>().value())); }
        if constexpr (requires { section.template get<protocol::security_group>(); }) { values[entry + ".payload.securitydefinitionmessage.securitygroup"] = canonical::text(std::string(section.template get<protocol::security_group>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::symbol>(); }) { values[entry + ".payload.securitydefinitionmessage.symbol"] = canonical::text(std::string(section.template get<protocol::symbol>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::security_update_action>(); }) { values[entry + ".payload.securitydefinitionmessage.securityupdateaction"] = canonical::text(canonical::character(section.template get<protocol::security_update_action>().value())); }
        if constexpr (requires { section.template get<protocol::security_type>(); }) { values[entry + ".payload.securitydefinitionmessage.securitytype"] = canonical::number(section.template get<protocol::security_type>().value()); }
        if constexpr (requires { section.template get<protocol::security_sub_type>(); }) { values[entry + ".payload.securitydefinitionmessage.securitysubtype"] = canonical::number(section.template get<protocol::security_sub_type>().value()); }
        if constexpr (requires { section.template get<protocol::tot_no_related_sym>(); }) { values[entry + ".payload.securitydefinitionmessage.totnorelatedsym"] = canonical::number(section.template get<protocol::tot_no_related_sym>().value()); }
        if constexpr (requires { section.template get<protocol::min_price_increment_optional>(); }) { values[entry + ".payload.securitydefinitionmessage.minpriceincrementoptional"] = (static_cast<std::uint64_t>(section.template get<protocol::min_price_increment_optional>().value()) != 0x08000000000000000ULL ? canonical::scaled(section.template get<protocol::min_price_increment_optional>().value(), -8) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::strike_price>(); }) { values[entry + ".payload.securitydefinitionmessage.strikeprice"] = (static_cast<std::uint64_t>(section.template get<protocol::strike_price>().value()) != 0x08000000000000000ULL ? canonical::scaled(section.template get<protocol::strike_price>().value(), -4) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::contract_multiplier>(); }) { values[entry + ".payload.securitydefinitionmessage.contractmultiplier"] = (static_cast<std::uint64_t>(section.template get<protocol::contract_multiplier>().value()) != 0x08000000000000000ULL ? canonical::scaled(section.template get<protocol::contract_multiplier>().value(), -8) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::price_divisor>(); }) { values[entry + ".payload.securitydefinitionmessage.pricedivisor"] = (static_cast<std::uint64_t>(section.template get<protocol::price_divisor>().value()) != 0x08000000000000000ULL ? canonical::scaled(section.template get<protocol::price_divisor>().value(), -8) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::security_validity_timestamp>(); }) { values[entry + ".payload.securitydefinitionmessage.securityvaliditytimestamp"] = (static_cast<std::uint64_t>(section.template get<protocol::security_validity_timestamp>().value()) != 0x08000000000000000ULL ? canonical::number(section.template get<protocol::security_validity_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::no_shares_issued>(); }) { values[entry + ".payload.securitydefinitionmessage.nosharesissued"] = (static_cast<std::uint64_t>(section.template get<protocol::no_shares_issued>().value()) != 0x0ULL ? canonical::number(section.template get<protocol::no_shares_issued>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::clearing_house_id>(); }) { values[entry + ".payload.securitydefinitionmessage.clearinghouseid"] = (static_cast<std::uint64_t>(section.template get<protocol::clearing_house_id>().value()) != 0x0ULL ? canonical::number(section.template get<protocol::clearing_house_id>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::min_order_qty>(); }) { values[entry + ".payload.securitydefinitionmessage.minorderqty"] = (static_cast<std::uint64_t>(section.template get<protocol::min_order_qty>().value()) != 0x08000000000000000ULL ? canonical::number(section.template get<protocol::min_order_qty>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::max_order_qty>(); }) { values[entry + ".payload.securitydefinitionmessage.maxorderqty"] = (static_cast<std::uint64_t>(section.template get<protocol::max_order_qty>().value()) != 0x08000000000000000ULL ? canonical::number(section.template get<protocol::max_order_qty>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::min_lot_size>(); }) { values[entry + ".payload.securitydefinitionmessage.minlotsize"] = (static_cast<std::uint64_t>(section.template get<protocol::min_lot_size>().value()) != 0x08000000000000000ULL ? canonical::number(section.template get<protocol::min_lot_size>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::min_trade_vol>(); }) { values[entry + ".payload.securitydefinitionmessage.mintradevol"] = (static_cast<std::uint64_t>(section.template get<protocol::min_trade_vol>().value()) != 0x08000000000000000ULL ? canonical::number(section.template get<protocol::min_trade_vol>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::corporate_action_event_id>(); }) { values[entry + ".payload.securitydefinitionmessage.corporateactioneventid"] = (static_cast<std::uint32_t>(section.template get<protocol::corporate_action_event_id>().value()) != 0x0U ? canonical::number(section.template get<protocol::corporate_action_event_id>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::issue_date>(); }) { values[entry + ".payload.securitydefinitionmessage.issuedate"] = canonical::number(section.template get<protocol::issue_date>().value()); }
        if constexpr (requires { section.template get<protocol::maturity_date>(); }) { values[entry + ".payload.securitydefinitionmessage.maturitydate"] = (static_cast<std::uint32_t>(section.template get<protocol::maturity_date>().value()) != 0x0U ? canonical::number(section.template get<protocol::maturity_date>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::country_of_issue>(); }) { values[entry + ".payload.securitydefinitionmessage.countryofissue"] = canonical::opened(std::string(section.template get<protocol::country_of_issue>().value()), '\0', true, canonical::text(std::string(section.template get<protocol::country_of_issue>().value()), '\0', false)); }
        if constexpr (requires { section.template get<protocol::start_date>(); }) { values[entry + ".payload.securitydefinitionmessage.startdate"] = (static_cast<std::uint32_t>(section.template get<protocol::start_date>().value()) != 0x0U ? canonical::number(section.template get<protocol::start_date>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::end_date>(); }) { values[entry + ".payload.securitydefinitionmessage.enddate"] = (static_cast<std::uint32_t>(section.template get<protocol::end_date>().value()) != 0x0U ? canonical::number(section.template get<protocol::end_date>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::settl_type>(); }) { values[entry + ".payload.securitydefinitionmessage.settltype"] = (static_cast<std::uint16_t>(section.template get<protocol::settl_type>().value()) != 0x0FFFFU ? canonical::number(section.template get<protocol::settl_type>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::settl_date>(); }) { values[entry + ".payload.securitydefinitionmessage.settldate"] = (static_cast<std::uint32_t>(section.template get<protocol::settl_date>().value()) != 0x0U ? canonical::number(section.template get<protocol::settl_date>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::dated_date>(); }) { values[entry + ".payload.securitydefinitionmessage.dateddate"] = (static_cast<std::uint32_t>(section.template get<protocol::dated_date>().value()) != 0x0U ? canonical::number(section.template get<protocol::dated_date>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::isin_number>(); }) { values[entry + ".payload.securitydefinitionmessage.isinnumber"] = canonical::opened(std::string(section.template get<protocol::isin_number>().value()), '\0', true, canonical::text(std::string(section.template get<protocol::isin_number>().value()), '\0', false)); }
        if constexpr (requires { section.template get<protocol::asset>(); }) { values[entry + ".payload.securitydefinitionmessage.asset"] = canonical::text(std::string(section.template get<protocol::asset>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::cfi_code>(); }) { values[entry + ".payload.securitydefinitionmessage.cficode"] = canonical::text(std::string(section.template get<protocol::cfi_code>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::year>(); }) { values[entry + ".payload.securitydefinitionmessage.maturitymonthyear.year"] = (static_cast<std::uint16_t>(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) != 0x0U ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::year>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::month>(); }) { values[entry + ".payload.securitydefinitionmessage.maturitymonthyear.month"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) != 0x0U ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::month>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::day>(); }) { values[entry + ".payload.securitydefinitionmessage.maturitymonthyear.day"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) != 0x0U ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::day>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::maturity_month_year>().template get<protocol::week>(); }) { values[entry + ".payload.securitydefinitionmessage.maturitymonthyear.week"] = (static_cast<std::uint8_t>(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) != 0x0U ? canonical::number(section.template get<protocol::maturity_month_year>().template get<protocol::week>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::contract_settl_month>().template get<protocol::year>(); }) { values[entry + ".payload.securitydefinitionmessage.contractsettlmonth.year"] = (static_cast<std::uint16_t>(section.template get<protocol::contract_settl_month>().template get<protocol::year>().value()) != 0x0U ? canonical::number(section.template get<protocol::contract_settl_month>().template get<protocol::year>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::contract_settl_month>().template get<protocol::month>(); }) { values[entry + ".payload.securitydefinitionmessage.contractsettlmonth.month"] = (static_cast<std::uint8_t>(section.template get<protocol::contract_settl_month>().template get<protocol::month>().value()) != 0x0U ? canonical::number(section.template get<protocol::contract_settl_month>().template get<protocol::month>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::contract_settl_month>().template get<protocol::day>(); }) { values[entry + ".payload.securitydefinitionmessage.contractsettlmonth.day"] = (static_cast<std::uint8_t>(section.template get<protocol::contract_settl_month>().template get<protocol::day>().value()) != 0x0U ? canonical::number(section.template get<protocol::contract_settl_month>().template get<protocol::day>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::contract_settl_month>().template get<protocol::week>(); }) { values[entry + ".payload.securitydefinitionmessage.contractsettlmonth.week"] = (static_cast<std::uint8_t>(section.template get<protocol::contract_settl_month>().template get<protocol::week>().value()) != 0x0U ? canonical::number(section.template get<protocol::contract_settl_month>().template get<protocol::week>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::currency>(); }) { values[entry + ".payload.securitydefinitionmessage.currency"] = canonical::text(std::string(section.template get<protocol::currency>().value()), '\0', false); }
        if constexpr (requires { section.template get<protocol::strike_currency>(); }) { values[entry + ".payload.securitydefinitionmessage.strikecurrency"] = canonical::opened(std::string(section.template get<protocol::strike_currency>().value()), '\0', true, canonical::text(std::string(section.template get<protocol::strike_currency>().value()), '\0', false)); }
        if constexpr (requires { section.template get<protocol::settl_currency>(); }) { values[entry + ".payload.securitydefinitionmessage.settlcurrency"] = canonical::opened(std::string(section.template get<protocol::settl_currency>().value()), '\0', true, canonical::text(std::string(section.template get<protocol::settl_currency>().value()), '\0', false)); }
        if constexpr (requires { section.template get<protocol::security_strategy_type>(); }) { values[entry + ".payload.securitydefinitionmessage.securitystrategytype"] = canonical::opened(std::string(section.template get<protocol::security_strategy_type>().value()), '\0', true, canonical::text(std::string(section.template get<protocol::security_strategy_type>().value()), '\0', false)); }
        if constexpr (requires { section.template get<protocol::lot_type>(); }) { values[entry + ".payload.securitydefinitionmessage.lottype"] = (static_cast<std::uint8_t>(section.template get<protocol::lot_type>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::lot_type>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::tick_size_denominator>(); }) { values[entry + ".payload.securitydefinitionmessage.ticksizedenominator"] = (static_cast<std::uint8_t>(section.template get<protocol::tick_size_denominator>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::tick_size_denominator>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::product>(); }) { values[entry + ".payload.securitydefinitionmessage.product"] = canonical::number(section.template get<protocol::product>().value()); }
        if constexpr (requires { section.template get<protocol::exercise_style>(); }) { values[entry + ".payload.securitydefinitionmessage.exercisestyle"] = (static_cast<std::uint8_t>(section.template get<protocol::exercise_style>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::exercise_style>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::put_or_call>(); }) { values[entry + ".payload.securitydefinitionmessage.putorcall"] = (static_cast<std::uint8_t>(section.template get<protocol::put_or_call>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::put_or_call>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::price_type_optional>(); }) { values[entry + ".payload.securitydefinitionmessage.pricetypeoptional"] = (static_cast<std::uint8_t>(section.template get<protocol::price_type_optional>().value()) != 0x0U ? canonical::number(section.template get<protocol::price_type_optional>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::market_segment_id>(); }) { values[entry + ".payload.securitydefinitionmessage.marketsegmentid"] = (static_cast<std::uint8_t>(section.template get<protocol::market_segment_id>().value()) != 0x0U ? canonical::number(section.template get<protocol::market_segment_id>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::governance_indicator>(); }) { values[entry + ".payload.securitydefinitionmessage.governanceindicator"] = (static_cast<std::uint8_t>(section.template get<protocol::governance_indicator>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::governance_indicator>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::security_match_type>(); }) { values[entry + ".payload.securitydefinitionmessage.securitymatchtype"] = (static_cast<std::uint8_t>(section.template get<protocol::security_match_type>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::security_match_type>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::last_fragment>(); }) { values[entry + ".payload.securitydefinitionmessage.lastfragment"] = (static_cast<std::uint8_t>(section.template get<protocol::last_fragment>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::last_fragment>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::multi_leg_model>(); }) { values[entry + ".payload.securitydefinitionmessage.multilegmodel"] = (static_cast<std::uint8_t>(section.template get<protocol::multi_leg_model>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::multi_leg_model>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::multi_leg_price_method>(); }) { values[entry + ".payload.securitydefinitionmessage.multilegpricemethod"] = (static_cast<std::uint8_t>(section.template get<protocol::multi_leg_price_method>().value()) != 0x0FFU ? canonical::number(section.template get<protocol::multi_leg_price_method>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::min_cross_qty>(); }) { values[entry + ".payload.securitydefinitionmessage.mincrossqty"] = (static_cast<std::uint64_t>(section.template get<protocol::min_cross_qty>().value()) != 0x08000000000000000ULL ? canonical::number(section.template get<protocol::min_cross_qty>().value()) : canonical::absent()); }
    }

    void operator()(const protocol::underlyings_group& read) {
        const std::string underlyings_group_at = std::string{entry + ".payload.securitydefinitionmessage.underlyingsgroups.underlyingsgroup"} + "[" + std::to_string(underlyings_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::underlying_security_id>(); }) { values[underlyings_group_at + ".underlyingsecurityid"] = canonical::number(read.template get<protocol::underlying_security_id>().value()); }
        if constexpr (requires { read.template get<protocol::underlying_symbol>(); }) { values[underlyings_group_at + ".underlyingsymbol"] = canonical::text(std::string(read.template get<protocol::underlying_symbol>().value()), '\0', false); }
    }

    void operator()(const protocol::news_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::security_id_optional>(); }) { values[entry + ".payload.newsmessage.securityidoptional"] = (static_cast<std::uint64_t>(section.template get<protocol::security_id_optional>().value()) != 0x0ULL ? canonical::number(section.template get<protocol::security_id_optional>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.newsmessage.matcheventindicator.lasttrademsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_trade_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.newsmessage.matcheventindicator.lastvolumemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_volume_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.newsmessage.matcheventindicator.lastquotemsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_quote_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.newsmessage.matcheventindicator.laststatsmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_stats_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.newsmessage.matcheventindicator.lastimpliedmsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::last_implied_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.newsmessage.matcheventindicator.recoverymsg"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::recovery_msg>())); }
        if constexpr (requires { section.template get<protocol::match_event_indicator>(); }) { values[entry + ".payload.newsmessage.matcheventindicator.endofevent"] = canonical::number(static_cast<std::uint64_t>(section.template get<protocol::match_event_indicator>().template get<protocol::end_of_event>())); }
        if constexpr (requires { section.template get<protocol::news_source>(); }) { values[entry + ".payload.newsmessage.newssource"] = canonical::number(section.template get<protocol::news_source>().value()); }
        if constexpr (requires { section.template get<protocol::language_code>(); }) { values[entry + ".payload.newsmessage.languagecode"] = canonical::opened(std::string(section.template get<protocol::language_code>().value()), '\0', true, canonical::text(std::string(section.template get<protocol::language_code>().value()), '\0', false)); }
        if constexpr (requires { section.template get<protocol::part_count>(); }) { values[entry + ".payload.newsmessage.partcount"] = canonical::number(section.template get<protocol::part_count>().value()); }
        if constexpr (requires { section.template get<protocol::part_number>(); }) { values[entry + ".payload.newsmessage.partnumber"] = canonical::number(section.template get<protocol::part_number>().value()); }
        if constexpr (requires { section.template get<protocol::news_id>(); }) { values[entry + ".payload.newsmessage.newsid"] = (static_cast<std::uint64_t>(section.template get<protocol::news_id>().value()) != 0x0ULL ? canonical::number(section.template get<protocol::news_id>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::orig_time>(); }) { values[entry + ".payload.newsmessage.origtime"] = (static_cast<std::uint64_t>(section.template get<protocol::orig_time>().value()) != 0x0ULL ? canonical::number(section.template get<protocol::orig_time>().value()) : canonical::absent()); }
        if constexpr (requires { section.template get<protocol::total_text_length>(); }) { values[entry + ".payload.newsmessage.totaltextlength"] = canonical::number(section.template get<protocol::total_text_length>().value()); }
    }

    void operator()(const protocol::headline_section_1& section) {
        if constexpr (requires { section.template get<protocol::headline_length>(); }) { values[entry + ".payload.newsmessage.headline.headlinelength"] = canonical::number(section.template get<protocol::headline_length>().value()); }
    }

    void operator()(const protocol::text_section_1& section) {
        if constexpr (requires { section.template get<protocol::text_length>(); }) { values[entry + ".payload.newsmessage.text.textlength"] = canonical::number(section.template get<protocol::text_length>().value()); }
    }

    void operator()(const protocol::url_link_section_1& section) {
        if constexpr (requires { section.template get<protocol::url_link_length>(); }) { values[entry + ".payload.newsmessage.urllink.urllinklength"] = canonical::number(section.template get<protocol::url_link_length>().value()); }
    }

    void operator()(const protocol::snapshot_full_refresh_orders_mbo_message_section_1& section) {
        if constexpr (requires { section.template get<protocol::security_id>(); }) { values[entry + ".payload.snapshotfullrefreshordersmbomessage.securityid"] = canonical::number(section.template get<protocol::security_id>().value()); }
    }

    void operator()(const protocol::md_entries_group& read) {
        const std::string md_entries_group_at = std::string{entry + ".payload.snapshotfullrefreshordersmbomessage.mdentriesgroups.mdentriesgroup"} + "[" + std::to_string(md_entries_group_index++) + "]";
        if constexpr (requires { read.template get<protocol::md_corporate_offset_price_optional>(); }) { values[md_entries_group_at + ".mdcorporateoffsetpriceoptional"] = (static_cast<std::uint64_t>(read.template get<protocol::md_corporate_offset_price_optional>().value()) != 0x08000000000000000ULL ? canonical::scaled(read.template get<protocol::md_corporate_offset_price_optional>().value(), -4) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_entry_size>(); }) { values[md_entries_group_at + ".mdentrysize"] = canonical::number(read.template get<protocol::md_entry_size>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_position_no>(); }) { values[md_entries_group_at + ".mdentrypositionno"] = canonical::number(read.template get<protocol::md_entry_position_no>().value()); }
        if constexpr (requires { read.template get<protocol::entering_firm>(); }) { values[md_entries_group_at + ".enteringfirm"] = (static_cast<std::uint32_t>(read.template get<protocol::entering_firm>().value()) != 0x0U ? canonical::number(read.template get<protocol::entering_firm>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::md_insert_timestamp>(); }) { values[md_entries_group_at + ".mdinserttimestamp"] = (static_cast<std::uint64_t>(read.template get<protocol::md_insert_timestamp>().value()) != 0x0ULL ? canonical::number(read.template get<protocol::md_insert_timestamp>().value()) : canonical::absent()); }
        if constexpr (requires { read.template get<protocol::secondary_order_id>(); }) { values[md_entries_group_at + ".secondaryorderid"] = canonical::number(read.template get<protocol::secondary_order_id>().value()); }
        if constexpr (requires { read.template get<protocol::md_entry_type>(); }) { values[md_entries_group_at + ".mdentrytype"] = canonical::text(canonical::character(read.template get<protocol::md_entry_type>().value())); }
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
    std::printf("== B3.B3Derivatives.BinaryUmdf.Sbe.v1.8 (tmp values)\n");
    int failures = 0;
    failures += check("SecurityDefinitionMessage", "B3/B3Derivatives.BinaryUmdf.Sbe.v1.8/SecurityDefinitionMessage.pcap", "b3/b3derivatives/binaryumdf/sbe/v1.8/SecurityDefinitionMessage.values");
    failures += check("SequenceMessage", "B3/B3Derivatives.BinaryUmdf.Sbe.v1.8/SequenceMessage.pcap", "b3/b3derivatives/binaryumdf/sbe/v1.8/SequenceMessage.values");
    return failures == 0 ? 0 : 1;
}
