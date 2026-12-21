// Cme.Globex.Mdp3.Sbe.v1.13: structs/RequestedSecurityGroups.hpp
#pragma once

#include <cstddef>
#include "../structs/GroupSize.hpp"

namespace cme::mdp3::v13 {

namespace sbe_mdp3 = ::cme::mdp3::v13;

#pragma pack(push, 1)

struct requested_security_groups {

    sbe_mdp3::group_size group_size;

    // parse method
    static requested_security_groups* parse(std::byte* buffer) {
        return reinterpret_cast<requested_security_groups*>(buffer);
    }

    // parse method const
    static const requested_security_groups* parse(const std::byte* buffer) {
        return reinterpret_cast<const requested_security_groups*>(buffer);
    }
};

#pragma pack(pop)
}
