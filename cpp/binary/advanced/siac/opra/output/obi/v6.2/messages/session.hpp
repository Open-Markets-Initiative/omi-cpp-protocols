// Siac.Opra.Output.Obi.v6.2: messages/session.hpp
#pragma once

#include <cstddef>
#include <cstdint>

#include "../structs/BlockHeader.hpp"
#include "dispatch.hpp"

// Forward declaration — full definition provided by callers via packet/Frame.hpp
namespace packet { struct Frame; }

namespace siac::opra::output::obi::v6_2 {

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

// Process all messages in a transport segment (branch-dispatched sizing)
// Handler must implement:
// seq_action on_transport_header(const block_header&, const packet::Frame&[, std::uint64_t packet_receive_time])  — called once per segment
// on_message(const <message_type>&, std::uint64_t packet_receive_time, const block_header&)  — called per message (via dispatch)
// dispatch() returns the number of bytes consumed per message

// Steps over a message without handling it (dispatch still sizes it): the messages delivered already
struct passing_handler {
    template<typename... Args>
    void on_message(const Args&...) {}
};

template<typename Handler>
void process_segment(Handler& handler, const std::byte* data, std::size_t length, std::uint64_t packet_receive_time, const packet::Frame& frame) {
    if (length < sizeof(block_header)) return;

    const auto* transport = block_header::parse(data);
    const auto action = call_transport_header(handler, *transport, frame, packet_receive_time);
    if (action == seq_action::skip) return;
    passing_handler passing;

    auto count = transport->messages_in_block.get().value();

    const std::byte* cursor = data + sizeof(block_header);
    const std::byte* end = data + length;

    for (decltype(count) i = 0; i < count && cursor < end; ++i) {
        auto consumed = i >= action.already_delivered
            ? dispatch(handler, cursor, static_cast<std::size_t>(end - cursor), packet_receive_time, *transport)
            : dispatch(passing, cursor, static_cast<std::size_t>(end - cursor), packet_receive_time, *transport);
        if (consumed == 0) break;
        cursor += consumed;
    }
}

}
