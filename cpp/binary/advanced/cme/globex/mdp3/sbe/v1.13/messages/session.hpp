// Cme.Globex.Mdp3.Sbe.v1.13: messages/session.hpp
#pragma once

#include <cstddef>
#include <cstdint>

#include "../structs/BinaryPacketHeader.hpp"
#include "../structs/SimpleBinaryHeader.hpp"
#include "../types/MessageSize.hpp"
#include "dispatch.hpp"

// Forward declaration — full definition provided by callers via packet/Frame.hpp
namespace packet { struct Frame; }

namespace cme::mdp3::v13 {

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

// Process message-delimited transport segment
// Messages are self-describing (each carries its own size) — iterate until end of payload
// Handler must implement:
// seq_action on_transport_header(const binary_packet_header&, const packet::Frame&[, std::uint64_t packet_receive_time])  — called once per segment, returns process or skip
// on_message(const <message_type>&, std::uint64_t packet_receive_time, const binary_packet_header&)  — called per message (via dispatch)

template<typename Handler>
void process_segment(Handler& handler, const std::byte* data, std::size_t length, std::uint64_t packet_receive_time, const packet::Frame& frame) {
    if (length < sizeof(binary_packet_header)) return;

    const auto* transport = binary_packet_header::parse(data);
    const auto action = call_transport_header(handler, *transport, frame, packet_receive_time);
    if (action == seq_action::skip) return;

    const std::byte* cursor = data + sizeof(binary_packet_header);
    const std::byte* end = data + length;

    std::size_t index = 0;

    while (cursor + sizeof(message_size) + sizeof(simple_binary_header) <= end) {
        // message_size precedes the SBE header as transport framing
        auto block_size = static_cast<std::size_t>(reinterpret_cast<const message_size*>(cursor)->get().value());

        if (block_size == 0 || cursor + block_size > end) break;

        if (index++ >= action.already_delivered) dispatch(handler, cursor, block_size, packet_receive_time, *transport);
        cursor += block_size;
    }
}

}
