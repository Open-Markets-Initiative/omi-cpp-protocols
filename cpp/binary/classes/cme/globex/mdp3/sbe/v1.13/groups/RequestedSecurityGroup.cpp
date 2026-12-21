// Cme.Globex.Mdp3.Sbe.v1.13: groups/RequestedSecurityGroup.cpp
#include "RequestedSecurityGroup.hpp"

#include "../common/Print.hpp"
#include "../common/Wire.hpp"

namespace cme::globex::mdp3::sbe::v1_13 {

RequestedSecurityGroup::RequestedSecurityGroup(const std::string& security_group)
  : security_group_(security_group) {}

const std::string& RequestedSecurityGroup::security_group() const { return security_group_; }
std::string& RequestedSecurityGroup::security_group() { return security_group_; }
void RequestedSecurityGroup::set_security_group(const std::string& value) { security_group_ = value; }

std::size_t RequestedSecurityGroup::decode(const std::byte* data, std::size_t length) {
    std::size_t offset = 0;
    wire::require("RequestedSecurityGroup", wire_size, length);

    security_group_ = wire::read_text(data + offset, 6, '\0');
    offset += 6;

    return offset;
}

std::size_t RequestedSecurityGroup::encode(std::byte* data, std::size_t capacity) const {
    std::size_t offset = 0;
    wire::require_capacity("RequestedSecurityGroup", wire_size, capacity);

    wire::write_text(data + offset, 6, '\0', security_group_);
    offset += 6;

    return offset;
}

std::size_t RequestedSecurityGroup::encoded_size() const {
    return wire_size;
}

void RequestedSecurityGroup::print(std::ostream& out) const {
    out << "RequestedSecurityGroup{";
    out << "security_group=";
    print::text(out, security_group_);
    out << '}';
}

bool RequestedSecurityGroup::operator==(const RequestedSecurityGroup& other) const {
    return security_group_ == other.security_group_;
}

bool RequestedSecurityGroup::operator!=(const RequestedSecurityGroup& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& out, const RequestedSecurityGroup& value) {
    value.print(out);
    return out;
}

} // namespace cme::globex::mdp3::sbe::v1_13
