// Cme.Globex.Mdp3.Sbe.v1.13: messages/SecurityListRequest.cpp
#include "SecurityListRequest.hpp"

#include "../common/Print.hpp"
#include "../common/Wire.hpp"
#include "../Visitor.hpp"

namespace cme::globex::mdp3::sbe::v1_13 {

SecurityListRequest::SecurityListRequest(std::uint32_t md_req_id, SubscriptionReqType subscription_req_type, const RequestedSecurityGroups& requested_security_groups, const RelatedSymbolGroups& related_symbol_groups)
  : md_req_id_(md_req_id), subscription_req_type_(subscription_req_type), requested_security_groups_(requested_security_groups), related_symbol_groups_(related_symbol_groups) {}

std::uint32_t SecurityListRequest::md_req_id() const { return md_req_id_; }
void SecurityListRequest::set_md_req_id(std::uint32_t value) { md_req_id_ = value; }

SubscriptionReqType SecurityListRequest::subscription_req_type() const { return subscription_req_type_; }
void SecurityListRequest::set_subscription_req_type(SubscriptionReqType value) { subscription_req_type_ = value; }

const RequestedSecurityGroups& SecurityListRequest::requested_security_groups() const { return requested_security_groups_; }
RequestedSecurityGroups& SecurityListRequest::requested_security_groups() { return requested_security_groups_; }
void SecurityListRequest::set_requested_security_groups(const RequestedSecurityGroups& value) { requested_security_groups_ = value; }

const RelatedSymbolGroups& SecurityListRequest::related_symbol_groups() const { return related_symbol_groups_; }
RelatedSymbolGroups& SecurityListRequest::related_symbol_groups() { return related_symbol_groups_; }
void SecurityListRequest::set_related_symbol_groups(const RelatedSymbolGroups& value) { related_symbol_groups_ = value; }

MdpsessionmgmtPayloadCode SecurityListRequest::type() const { return message_type; }

std::string_view SecurityListRequest::name() const { return "Security List Request"; }

std::size_t SecurityListRequest::decode(const std::byte* data, std::size_t length) {
    std::size_t offset = 0;

    wire::require("SecurityListRequest", offset + 4, length);
    md_req_id_ = wire::read_u32_le(data + offset);
    offset += 4;

    wire::require("SecurityListRequest", offset + 1, length);
    subscription_req_type_ = static_cast<SubscriptionReqType>(wire::read_u8(data + offset));
    offset += 1;

    offset += requested_security_groups_.decode(data + offset, length - offset);

    offset += related_symbol_groups_.decode(data + offset, length - offset);

    return offset;
}

std::size_t SecurityListRequest::encode(std::byte* data, std::size_t capacity) const {
    std::size_t offset = 0;
    wire::require_capacity("SecurityListRequest", encoded_size(), capacity);

    wire::write_u32_le(data + offset, static_cast<std::uint32_t>(md_req_id_));
    offset += 4;

    wire::write_u8(data + offset, static_cast<std::uint8_t>(subscription_req_type_));
    offset += 1;

    offset += requested_security_groups_.encode(data + offset, capacity - offset);

    offset += related_symbol_groups_.encode(data + offset, capacity - offset);

    return offset;
}

std::size_t SecurityListRequest::encoded_size() const {
    return 4 + 1 + requested_security_groups_.encoded_size() + related_symbol_groups_.encoded_size();
}

void SecurityListRequest::accept(MdpsessionmgmtPayloadVisitor& visitor) const {
    visitor.visit(*this);
}

std::unique_ptr<MdpsessionmgmtPayload> SecurityListRequest::clone() const {
    return std::make_unique<SecurityListRequest>(*this);
}

void SecurityListRequest::print(std::ostream& out) const {
    out << "SecurityListRequest{";
    out << "md_req_id=";
    out << md_req_id_;
    out << ", subscription_req_type=";
    out << subscription_req_type_;
    out << ", requested_security_groups=";
    requested_security_groups_.print(out);
    out << ", related_symbol_groups=";
    related_symbol_groups_.print(out);
    out << '}';
}

bool SecurityListRequest::equals(const MdpsessionmgmtPayload& other) const {
    const auto* that = dynamic_cast<const SecurityListRequest*>(&other);
    return that != nullptr && *this == *that;
}

bool SecurityListRequest::operator==(const SecurityListRequest& other) const {
    return md_req_id_ == other.md_req_id_
        && subscription_req_type_ == other.subscription_req_type_
        && requested_security_groups_ == other.requested_security_groups_
        && related_symbol_groups_ == other.related_symbol_groups_;
}

bool SecurityListRequest::operator!=(const SecurityListRequest& other) const {
    return !(*this == other);
}

} // namespace cme::globex::mdp3::sbe::v1_13
