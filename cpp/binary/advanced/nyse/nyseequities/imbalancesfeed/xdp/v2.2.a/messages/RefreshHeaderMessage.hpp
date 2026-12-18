// Nyse.NyseEquities.ImbalancesFeed.Xdp.v2.2.a: messages/RefreshHeaderMessage.hpp
#pragma once

#include <cstddef>
#include "../structs/MessageHeader.hpp"
#include "../structs/SbeGroupSupport.hpp"
#include "../types/CurrentRefreshPkt.hpp"
#include "../types/TotalRefreshPkts.hpp"
#include "../structs/FullRefreshHeader.hpp"

namespace nyse::nyseequities::imbalancesfeed::xdp::v2_2_a {

namespace xdp_imbalancesfeed = ::nyse::nyseequities::imbalancesfeed::xdp::v2_2_a;


#pragma pack(push, 1)

// Refresh Header Message
struct refresh_header_message {

    struct fields_type {
        xdp_imbalancesfeed::current_refresh_pkt current_refresh_pkt;
        xdp_imbalancesfeed::total_refresh_pkts total_refresh_pkts;
    };

    xdp_imbalancesfeed::message_header header = {std::uint16_t(sizeof(xdp_imbalancesfeed::message_header) + sizeof(fields_type)), message_type::enum_type::refresh_header_message};

    static constexpr std::size_t max_message_size = 1280;
    static constexpr std::size_t tail_capacity = max_message_size - sizeof(xdp_imbalancesfeed::message_header) - sizeof(fields_type);

    fields_type fields;
    std::byte tail[tail_capacity];

    // tail buffer accessors
    const std::byte* tail_begin() const { return tail; }
    const std::byte* tail_end() const {
        auto sz = header.message_size.get().value();
        return sz == sizeof(xdp_imbalancesfeed::message_header) + sizeof(fields_type)
            ? tail + tail_capacity
            : tail + (sz - sizeof(xdp_imbalancesfeed::message_header) - sizeof(fields_type));
    }

    // sequential access to variable-length regions
    // optional fixed-size appendage accessors: each where its indicator's extent starts
    const xdp_imbalancesfeed::full_refresh_header* full_refresh_header() const {
        return reinterpret_cast<const xdp_imbalancesfeed::full_refresh_header*>(tail_begin());
    }


    // parse method
    static refresh_header_message* parse(std::byte* buffer) {
        return reinterpret_cast<refresh_header_message*>(buffer);
    }

    // parse method const
    static const refresh_header_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const refresh_header_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(refresh_header_message::fields_type, current_refresh_pkt) == 0, "unexpected offset of refresh_header_message::fields_type::current_refresh_pkt");
static_assert(offsetof(refresh_header_message::fields_type, total_refresh_pkts) == 2, "unexpected offset of refresh_header_message::fields_type::total_refresh_pkts");
static_assert(sizeof(refresh_header_message::fields_type) == 4, "unexpected sizeof refresh_header_message::fields_type");

#pragma pack(pop)
}
