// B3.B3Derivatives.BinaryUmdf.Sbe.v1.8: structs/MdEntriesGroups.cpp
#include "MdEntriesGroups.hpp"

#include "../common/Print.hpp"
#include "../common/Wire.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_8 {

MdEntriesGroups::MdEntriesGroups(const GroupSizeEncoding& group_size_encoding, const std::vector<MdEntriesGroup>& md_entries_group)
  : group_size_encoding_(group_size_encoding), md_entries_group_(md_entries_group) {}

const GroupSizeEncoding& MdEntriesGroups::group_size_encoding() const { return group_size_encoding_; }
GroupSizeEncoding& MdEntriesGroups::group_size_encoding() { return group_size_encoding_; }
void MdEntriesGroups::set_group_size_encoding(const GroupSizeEncoding& value) { group_size_encoding_ = value; }

const std::vector<MdEntriesGroup>& MdEntriesGroups::md_entries_group() const { return md_entries_group_; }
std::vector<MdEntriesGroup>& MdEntriesGroups::md_entries_group() { return md_entries_group_; }
void MdEntriesGroups::set_md_entries_group(const std::vector<MdEntriesGroup>& value) { md_entries_group_ = value; }

std::size_t MdEntriesGroups::decode(const std::byte* data, std::size_t length) {
    std::size_t offset = 0;

    offset += group_size_encoding_.decode(data + offset, length - offset);

    {
        const std::size_t count = wire::count(group_size_encoding_.num_in_group());
        const std::size_t block = wire::count(group_size_encoding_.block_length());
        md_entries_group_.clear();
        md_entries_group_.reserve(count);
        for (std::size_t index = 0; index < count; ++index) {
            MdEntriesGroup entry;
            const std::size_t consumed = entry.decode(data + offset, length - offset);
            wire::require("MdEntriesGroups", offset + (block > consumed ? block : consumed), length);
            offset += block > consumed ? block : consumed;
            md_entries_group_.push_back(std::move(entry));
        }
    }

    return offset;
}

std::size_t MdEntriesGroups::encode(std::byte* data, std::size_t capacity) const {
    std::size_t offset = 0;
    wire::require_capacity("MdEntriesGroups", encoded_size(), capacity);

    // Counts and lengths are written from what is encoded, not from what was stored
    auto group_size_encoding = group_size_encoding_;
    group_size_encoding.set_num_in_group(static_cast<std::uint8_t>(md_entries_group_.size()));
    group_size_encoding.set_block_length(static_cast<std::uint16_t>(MdEntriesGroup::wire_size));

    offset += group_size_encoding.encode(data + offset, capacity - offset);

    for (const auto& entry : md_entries_group_) {
        offset += entry.encode(data + offset, capacity - offset);
    }

    return offset;
}

std::size_t MdEntriesGroups::encoded_size() const {
    return group_size_encoding_.encoded_size() + wire::encoded_size_of(md_entries_group_);
}

void MdEntriesGroups::print(std::ostream& out) const {
    out << "MdEntriesGroups{";
    out << "group_size_encoding=";
    group_size_encoding_.print(out);
    out << ", md_entries_group=";
    print::sequence(out, md_entries_group_);
    out << '}';
}

bool MdEntriesGroups::operator==(const MdEntriesGroups& other) const {
    return group_size_encoding_ == other.group_size_encoding_
        && md_entries_group_ == other.md_entries_group_;
}

bool MdEntriesGroups::operator!=(const MdEntriesGroups& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& out, const MdEntriesGroups& value) {
    value.print(out);
    return out;
}

} // namespace b3::b3derivatives::binaryumdf::sbe::v1_8
