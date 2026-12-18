// Miax.PearlEquities.DepthOfMarket.Mach.v1.3.d: messages/session.hpp
#pragma once

#include <cstddef>
#include <cstdint>

#include "../structs/MachPacketHeader.hpp"
#include "dispatch.hpp"

// Forward declaration — full definition provided by callers via packet/Frame.hpp
namespace packet { struct Frame; }

namespace miax::pearlequities::depthofmarket::mach::v1_3_d {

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

// Process concatenated sub-packets in a UDP payload (size-based iteration)
// Handler must implement:
// seq_action on_transport_header(const mach_packet_header&, const packet::Frame&[, std::uint64_t packet_receive_time])  — called per sub-packet
// on_message(const <message_type>&, std::uint64_t packet_receive_time, const mach_packet_header&)  — called per application message (via dispatch)

template<typename Handler>
void process_segment(Handler& handler, const std::byte* data, std::size_t length, std::uint64_t packet_receive_time, const packet::Frame& frame) {
    const std::byte* cursor = data;
    const std::byte* end = data + length;

    while (cursor + sizeof(mach_packet_header) <= end) {
        const auto* hdr = mach_packet_header::parse(cursor);
        auto mach_packet_length = hdr->mach_packet_length.get().value();

        if (mach_packet_length < sizeof(mach_packet_header) || cursor + mach_packet_length > end) break;

        if (call_transport_header(handler, *hdr, frame, packet_receive_time) == seq_action::process) {
            const std::byte* msg_start = cursor;
            auto msg_size = static_cast<std::size_t>(mach_packet_length);
            dispatch(handler, msg_start, msg_size, packet_receive_time, *hdr);
        }

        cursor += mach_packet_length;
    }
}

}
