// Cme.Globex.Mdp3.Sbe.v1.13: messages/ClientPayloadMarketDataRequest.cpp
#include "ClientPayloadMarketDataRequest.hpp"

#include "../common/Print.hpp"
#include "../common/Wire.hpp"
#include "../Visitor.hpp"

namespace cme::globex::mdp3::sbe::v1_13 {

ClientPayloadMarketDataRequest::ClientPayloadMarketDataRequest(std::uint32_t md_req_id, SubscriptionReqType subscription_req_type, const RequestedSecurityGroups& requested_security_groups, const RelatedSymbolGroups& related_symbol_groups)
  : md_req_id_(md_req_id), subscription_req_type_(subscription_req_type), requested_security_groups_(requested_security_groups), related_symbol_groups_(related_symbol_groups) {}

std::uint32_t ClientPayloadMarketDataRequest::md_req_id() const { return md_req_id_; }
void ClientPayloadMarketDataRequest::set_md_req_id(std::uint32_t value) { md_req_id_ = value; }

SubscriptionReqType ClientPayloadMarketDataRequest::subscription_req_type() const { return subscription_req_type_; }
void ClientPayloadMarketDataRequest::set_subscription_req_type(SubscriptionReqType value) { subscription_req_type_ = value; }

const RequestedSecurityGroups& ClientPayloadMarketDataRequest::requested_security_groups() const { return requested_security_groups_; }
RequestedSecurityGroups& ClientPayloadMarketDataRequest::requested_security_groups() { return requested_security_groups_; }
void ClientPayloadMarketDataRequest::set_requested_security_groups(const RequestedSecurityGroups& value) { requested_security_groups_ = value; }

const RelatedSymbolGroups& ClientPayloadMarketDataRequest::related_symbol_groups() const { return related_symbol_groups_; }
RelatedSymbolGroups& ClientPayloadMarketDataRequest::related_symbol_groups() { return related_symbol_groups_; }
void ClientPayloadMarketDataRequest::set_related_symbol_groups(const RelatedSymbolGroups& value) { related_symbol_groups_ = value; }

ClientTcpMessageCode ClientPayloadMarketDataRequest::type() const { return message_type; }

std::string_view ClientPayloadMarketDataRequest::name() const { return "Market Data Request"; }

std::size_t ClientPayloadMarketDataRequest::decode(const std::byte* data, std::size_t length) {
    std::size_t offset = 0;

    wire::require("ClientPayloadMarketDataRequest", offset + 4, length);
    md_req_id_ = wire::read_u32_le(data + offset);
    offset += 4;

    wire::require("ClientPayloadMarketDataRequest", offset + 1, length);
    subscription_req_type_ = static_cast<SubscriptionReqType>(wire::read_u8(data + offset));
    offset += 1;

    offset += requested_security_groups_.decode(data + offset, length - offset);

    offset += related_symbol_groups_.decode(data + offset, length - offset);

    return offset;
}

std::size_t ClientPayloadMarketDataRequest::encode(std::byte* data, std::size_t capacity) const {
    std::size_t offset = 0;
    wire::require_capacity("ClientPayloadMarketDataRequest", encoded_size(), capacity);

    wire::write_u32_le(data + offset, static_cast<std::uint32_t>(md_req_id_));
    offset += 4;

    wire::write_u8(data + offset, static_cast<std::uint8_t>(subscription_req_type_));
    offset += 1;

    offset += requested_security_groups_.encode(data + offset, capacity - offset);

    offset += related_symbol_groups_.encode(data + offset, capacity - offset);

    return offset;
}

std::size_t ClientPayloadMarketDataRequest::encoded_size() const {
    return 4 + 1 + requested_security_groups_.encoded_size() + related_symbol_groups_.encoded_size();
}

void ClientPayloadMarketDataRequest::accept(ClientTcpMessageVisitor& visitor) const {
    visitor.visit(*this);
}

std::unique_ptr<ClientTcpMessage> ClientPayloadMarketDataRequest::clone() const {
    return std::make_unique<ClientPayloadMarketDataRequest>(*this);
}

void ClientPayloadMarketDataRequest::print(std::ostream& out) const {
    out << "ClientPayloadMarketDataRequest{";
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

bool ClientPayloadMarketDataRequest::equals(const ClientTcpMessage& other) const {
    const auto* that = dynamic_cast<const ClientPayloadMarketDataRequest*>(&other);
    return that != nullptr && *this == *that;
}

bool ClientPayloadMarketDataRequest::operator==(const ClientPayloadMarketDataRequest& other) const {
    return md_req_id_ == other.md_req_id_
        && subscription_req_type_ == other.subscription_req_type_
        && requested_security_groups_ == other.requested_security_groups_
        && related_symbol_groups_ == other.related_symbol_groups_;
}

bool ClientPayloadMarketDataRequest::operator!=(const ClientPayloadMarketDataRequest& other) const {
    return !(*this == other);
}

} // namespace cme::globex::mdp3::sbe::v1_13
