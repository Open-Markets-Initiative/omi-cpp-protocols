// Nyse.NyseEquities.IntegratedFeedRetransmission.Pillar.v2.5.g: messages/session.hpp
#pragma once

#include <cstddef>
#include <cstdint>

#include "../structs/PacketHeader.hpp"
#include "../structs/MessageHeader.hpp"
#include "dispatch.hpp"

// Forward declaration — full definition provided by callers via packet/Frame.hpp
namespace packet { struct Frame; }

namespace nyse::nyseequities::integratedfeedretransmission::pillar::v2_5_g {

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

// Process all messages in a transport segment
// Handler must implement:
// seq_action on_transport_header(const packet_header&, const packet::Frame&[, std::uint64_t packet_receive_time])  — called once per segment, returns process or skip
// on_message(const <message_type>&, std::uint64_t packet_receive_time, const packet_header&)  — called per message (via dispatch)

// already_delivered: leading messages a caller (the gap handler) has already delivered;
// the handler's own on_transport_header may skip more (skip_first), never fewer.
template<typename Handler>
void process_segment_from(Handler& handler, const std::byte* data, std::size_t length, std::uint64_t packet_receive_time, const packet::Frame& frame, std::uint16_t already_delivered) {
    if (length < sizeof(packet_header)) return;

    const auto* transport = packet_header::parse(data);
    const auto action = call_transport_header(handler, *transport, frame, packet_receive_time);
    if (action == seq_action::skip) return;
    const auto first = action.already_delivered > already_delivered ? action.already_delivered : already_delivered;

    auto count = transport->number_msgs.get().value();

    const std::byte* cursor = data + sizeof(packet_header);
    const std::byte* end = data + length;

    for (std::uint16_t i = 0; i < count && cursor + sizeof(message_header) <= end; ++i) {
        const auto* msg_hdr = message_header::parse(cursor);
        // message_size is the total block size (inclusive of header)
        auto block_size = static_cast<std::size_t>(msg_hdr->message_size.get().value());

        if (cursor + block_size > end) break;

        if (i >= first) dispatch(handler, cursor, block_size, packet_receive_time, *transport);
        cursor += block_size;
    }
}

// Process all messages in a transport segment that the handler takes
template<typename Handler>
void process_segment(Handler& handler, const std::byte* data, std::size_t length, std::uint64_t packet_receive_time, const packet::Frame& frame) {
    process_segment_from(handler, data, length, packet_receive_time, frame, 0);
}

}
