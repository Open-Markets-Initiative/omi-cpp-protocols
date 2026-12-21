// B3.B3Derivatives.BinaryUmdf.Sbe.v1.8: structs/MdEntriesGroups.hpp
#pragma once

#include <cstddef>
#include "../structs/GroupSizeEncoding.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_8 {

namespace sbe_binaryumdf = ::b3::b3derivatives::binaryumdf::sbe::v1_8;

#pragma pack(push, 1)

struct md_entries_groups {

    sbe_binaryumdf::group_size_encoding group_size_encoding;

    // parse method
    static md_entries_groups* parse(std::byte* buffer) {
        return reinterpret_cast<md_entries_groups*>(buffer);
    }

    // parse method const
    static const md_entries_groups* parse(const std::byte* buffer) {
        return reinterpret_cast<const md_entries_groups*>(buffer);
    }
};

#pragma pack(pop)
}
