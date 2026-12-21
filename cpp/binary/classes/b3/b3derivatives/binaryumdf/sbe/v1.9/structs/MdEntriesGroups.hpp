// B3.B3Derivatives.BinaryUmdf.Sbe.v1.9: structs/MdEntriesGroups.hpp
#pragma once

#include <cstddef>
#include <ostream>
#include <vector>

#include "../groups/MdEntriesGroup.hpp"
#include "../structs/GroupSizeEncoding.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_9 {

// noMDEntries Block
class MdEntriesGroups {
  public:

    MdEntriesGroups() = default;
    MdEntriesGroups(const GroupSizeEncoding& group_size_encoding, const std::vector<MdEntriesGroup>& md_entries_group);

    // Group Size Encoding: GroupSizeEncoding
    const GroupSizeEncoding& group_size_encoding() const;
    GroupSizeEncoding& group_size_encoding();
    void set_group_size_encoding(const GroupSizeEncoding& value);

    // Md Entries Group: noMDEntries
    const std::vector<MdEntriesGroup>& md_entries_group() const;
    std::vector<MdEntriesGroup>& md_entries_group();
    void set_md_entries_group(const std::vector<MdEntriesGroup>& value);

    // Read this from the bytes at data, and return how many were consumed; throws DecodeError when too few
    std::size_t decode(const std::byte* data, std::size_t length);
    // Write this to the bytes at data, and return how many were written; throws EncodeError when too few
    std::size_t encode(std::byte* data, std::size_t capacity) const;
    // How many bytes encode would write
    std::size_t encoded_size() const;
    void print(std::ostream& out) const;

    bool operator==(const MdEntriesGroups& other) const;
    bool operator!=(const MdEntriesGroups& other) const;

  private:
    GroupSizeEncoding group_size_encoding_{};
    std::vector<MdEntriesGroup> md_entries_group_{};
};

std::ostream& operator<<(std::ostream& out, const MdEntriesGroups& value);

} // namespace b3::b3derivatives::binaryumdf::sbe::v1_9
