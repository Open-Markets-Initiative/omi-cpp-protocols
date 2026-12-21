// Cme.Globex.Mdp3.Sbe.v1.13: groups/RelatedSymbolGroup.hpp
#pragma once

#include "../types/SecurityId.hpp"

namespace cme::mdp3::v13 {

#pragma pack(push, 1)

struct RelatedSymbolGroup {

    SecurityId security_id;

    // parse method
    static RelatedSymbolGroup* parse(std::byte* buffer) {
        return reinterpret_cast<RelatedSymbolGroup*>(buffer);
    }

    // parse method const
    static const RelatedSymbolGroup* parse(const std::byte* buffer) {
        return reinterpret_cast<const RelatedSymbolGroup*>(buffer);
    }
};

#pragma pack(pop)
}
