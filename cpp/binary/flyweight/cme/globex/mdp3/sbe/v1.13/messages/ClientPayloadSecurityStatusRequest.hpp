// Cme.Globex.Mdp3.Sbe.v1.13: messages/ClientPayloadSecurityStatusRequest.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <ostream>
#include <span>

#include "../common/Wire.hpp"
#include "../common/Print.hpp"
#include "../common/View.hpp"
#include "../enums/SubscriptionReqType.hpp"
#include "../structs/RequestedSecurityGroups.hpp"
#include "../structs/RelatedSymbolGroups.hpp"

namespace cme::globex::mdp3::sbe::v1_13 {

// SecurityStatusRequest
class ClientPayloadSecurityStatusRequest {
  public:
    static constexpr const char* name = "ClientPayloadSecurityStatusRequest";

    // the bytes it reads, which it does not own: they must outlive it
    explicit ClientPayloadSecurityStatusRequest(std::span<const std::byte> bytes) noexcept : bytes_{ bytes } {}

    std::span<const std::byte> bytes() const noexcept { return bytes_; }

    // the bytes every ClientPayloadSecurityStatusRequest has, which a reader checks before it views them
    static constexpr std::size_t minimum_size = 5;
    std::size_t encoded_size() const { return related_symbol_groups_end(); }

    std::uint32_t md_req_id() const { return wire::read_u32_le(at(0)); }

    SubscriptionReqType subscription_req_type() const { return static_cast<SubscriptionReqType>(wire::read_u8(at(4))); }

    RequestedSecurityGroups requested_security_groups() const { return RequestedSecurityGroups{ bytes_.subspan(5) }; }

    RelatedSymbolGroups related_symbol_groups() const {
        wire::require("ClientPayloadSecurityStatusRequest", requested_security_groups_end() + RelatedSymbolGroups::minimum_size, bytes_.size());
        return RelatedSymbolGroups{ bytes_.subspan(requested_security_groups_end()) };
    }

    void print(std::ostream& out) const {
        out << "ClientPayloadSecurityStatusRequest{";
        out << "md_req_id=";
        out << md_req_id();
        out << ", subscription_req_type=";
        out << subscription_req_type();
        out << ", requested_security_groups=";
        requested_security_groups().print(out);
        out << ", related_symbol_groups=";
        related_symbol_groups().print(out);
        out << '}';
    }

  private:
    const std::byte* at(std::size_t offset) const noexcept { return bytes_.data() + offset; }
    std::size_t requested_security_groups_end() const { return 5 + requested_security_groups().encoded_size(); }
    std::size_t related_symbol_groups_end() const { return requested_security_groups_end() + related_symbol_groups().encoded_size(); }

    std::span<const std::byte> bytes_;
};

inline std::ostream& operator<<(std::ostream& out, const ClientPayloadSecurityStatusRequest& value) {
    value.print(out);
    return out;
}

} // namespace cme::globex::mdp3::sbe::v1_13
