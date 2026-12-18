// Memx.MemxEquities.MemoirDepthFeed.Sbe.v1.3: messages/session.hpp
#pragma once

#include <cstddef>
#include <cstdint>

#include "../structs/CommonHeader.hpp"
#include "../types/MessageCount.hpp"
#include "../types/MessageLength.hpp"
#include "dispatch.hpp"

// Forward declaration — full definition provided by callers via packet/Frame.hpp
namespace packet { struct Frame; }

namespace memx::memxequities::memoirdepthfeed::sbe::v1_3 {

// Sequence filter result: which of a transport segment's messages the handler takes.
// process takes all, skip none (a duplicate), skip_first(n) all but the first n, which the
// other side of an A/B pair already delivered (the sides may batch messages differently).
struct seq_action {
    std::uint8_t kind;
    std::uint16_t already_delivered;
    static const seq_action process;
    static const seq_action skip;
    static constexpr seq_action skip_first(std::uint16_t n) { return seq_action{0, n}; }
    constexpr bool operator==(const seq_action&) const = default;
};
inline constexpr seq_action seq_action::process{0, 0};
inline constexpr seq_action seq_action::skip{1, 0};

// A transport header to the handler: with the packet's capture time when the handler takes it (a handler
// reading the trading day from the clock needs when the packet arrived), else the header and frame alone.
template<typename Handler, typename Header>
seq_action call_transport_header(Handler& handler, const Header& header, const packet::Frame& frame, std::uint64_t packet_receive_time) {
    if constexpr (requires { handler.on_transport_header(header, frame, packet_receive_time); }) return handler.on_transport_header(header, frame, packet_receive_time);
    else return handler.on_transport_header(header, frame);
}

// Process messages in a gated count-based transport segment
// Gate: message_type == message_type::enum_type::sequenced_message selects the counted messages (any other value skips the segment)
// Count: message_count controls inner message loop
// Handler must implement:
// seq_action on_transport_header(const common_header&, const packet::Frame&[, std::uint64_t packet_receive_time])  — called once per segment, returns process or skip
// on_message(const <message_type>&, std::uint64_t packet_receive_time, const common_header&)  — called per message (via dispatch)

template<typename Handler>
void process_segment(Handler& handler, const std::byte* data, std::size_t length, std::uint64_t packet_receive_time, const packet::Frame& frame) {
    const std::byte* cursor = data;
    const std::byte* end = data + length;

    if (cursor + sizeof(common_header) > end) return;
    const auto* hdr = common_header::parse(cursor);

    const auto action = call_transport_header(handler, *hdr, frame, packet_receive_time);
    if (action == seq_action::skip) return;

    // Gate: only the counted messages (message_type == message_type::enum_type::sequenced_message)
    if (hdr->message_type.get().value() != message_type::enum_type::sequenced_message) return;

    cursor += sizeof(common_header);

    // Read message count (type used directly — framing struct not generated)
    if (cursor + sizeof(message_count) > end) return;
    auto count = reinterpret_cast<const message_count*>(cursor)->get().value();
    cursor += sizeof(message_count);

    // Iterate messages
    for (decltype(count) i = 0; i < count && cursor + sizeof(message_length) <= end; ++i) {
        auto msg_len = reinterpret_cast<const message_length*>(cursor)->get().value();
        // msg_len excludes the length field; total block = value + 2
        auto block_size = static_cast<std::size_t>(msg_len) + 2;

        if (cursor + block_size > end) break;

        // Dispatch the whole message, its length field included: dispatch reads past the length itself
        if (i >= action.already_delivered) dispatch(handler, cursor, block_size, packet_receive_time, *hdr);
        cursor += block_size;
    }
}

}
