// Cme.Globex.Mdp3.Sbe.v1.13: structs/RelatedSymbolGroups.hpp
#pragma once

#include <cstddef>
#include "../structs/GroupSize.hpp"

namespace cme::mdp3::v13 {

namespace sbe_mdp3 = ::cme::mdp3::v13;

#pragma pack(push, 1)

struct related_symbol_groups {

    sbe_mdp3::group_size group_size;

    // parse method
    static related_symbol_groups* parse(std::byte* buffer) {
        return reinterpret_cast<related_symbol_groups*>(buffer);
    }

    // parse method const
    static const related_symbol_groups* parse(const std::byte* buffer) {
        return reinterpret_cast<const related_symbol_groups*>(buffer);
    }
};

#pragma pack(pop)
}
