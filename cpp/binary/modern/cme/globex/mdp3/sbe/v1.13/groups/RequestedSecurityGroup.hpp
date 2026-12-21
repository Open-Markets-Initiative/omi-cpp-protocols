// Cme.Globex.Mdp3.Sbe.v1.13: groups/RequestedSecurityGroup.hpp
#pragma once

#include "../types/SecurityGroup.hpp"

namespace cme::mdp3::v13 {

#pragma pack(push, 1)

struct RequestedSecurityGroup {

    SecurityGroup security_group;

    // parse method
    static RequestedSecurityGroup* parse(std::byte* buffer) {
        return reinterpret_cast<RequestedSecurityGroup*>(buffer);
    }

    // parse method const
    static const RequestedSecurityGroup* parse(const std::byte* buffer) {
        return reinterpret_cast<const RequestedSecurityGroup*>(buffer);
    }
};

#pragma pack(pop)
}
