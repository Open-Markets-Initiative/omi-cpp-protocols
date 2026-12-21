// Cme.Globex.Mdp3.Sbe.v1.13: structs/RelatedSymbolGroups.cpp
#include "RelatedSymbolGroups.hpp"

#include "../common/Print.hpp"
#include "../common/Wire.hpp"

namespace cme::globex::mdp3::sbe::v1_13 {

RelatedSymbolGroups::RelatedSymbolGroups(const GroupSize& group_size, const std::vector<RelatedSymbolGroup>& related_symbol_group)
  : group_size_(group_size), related_symbol_group_(related_symbol_group) {}

const GroupSize& RelatedSymbolGroups::group_size() const { return group_size_; }
GroupSize& RelatedSymbolGroups::group_size() { return group_size_; }
void RelatedSymbolGroups::set_group_size(const GroupSize& value) { group_size_ = value; }

const std::vector<RelatedSymbolGroup>& RelatedSymbolGroups::related_symbol_group() const { return related_symbol_group_; }
std::vector<RelatedSymbolGroup>& RelatedSymbolGroups::related_symbol_group() { return related_symbol_group_; }
void RelatedSymbolGroups::set_related_symbol_group(const std::vector<RelatedSymbolGroup>& value) { related_symbol_group_ = value; }

std::size_t RelatedSymbolGroups::decode(const std::byte* data, std::size_t length) {
    std::size_t offset = 0;

    offset += group_size_.decode(data + offset, length - offset);

    {
        const std::size_t count = wire::count(group_size_.num_in_group());
        const std::size_t block = wire::count(group_size_.block_length());
        related_symbol_group_.clear();
        related_symbol_group_.reserve(count);
        for (std::size_t index = 0; index < count; ++index) {
            RelatedSymbolGroup entry;
            const std::size_t consumed = entry.decode(data + offset, length - offset);
            wire::require("RelatedSymbolGroups", offset + (block > consumed ? block : consumed), length);
            offset += block > consumed ? block : consumed;
            related_symbol_group_.push_back(std::move(entry));
        }
    }

    return offset;
}

std::size_t RelatedSymbolGroups::encode(std::byte* data, std::size_t capacity) const {
    std::size_t offset = 0;
    wire::require_capacity("RelatedSymbolGroups", encoded_size(), capacity);

    // Counts and lengths are written from what is encoded, not from what was stored
    auto group_size = group_size_;
    group_size.set_num_in_group(static_cast<std::uint8_t>(related_symbol_group_.size()));
    group_size.set_block_length(static_cast<std::uint16_t>(RelatedSymbolGroup::wire_size));

    offset += group_size.encode(data + offset, capacity - offset);

    for (const auto& entry : related_symbol_group_) {
        offset += entry.encode(data + offset, capacity - offset);
    }

    return offset;
}

std::size_t RelatedSymbolGroups::encoded_size() const {
    return group_size_.encoded_size() + wire::encoded_size_of(related_symbol_group_);
}

void RelatedSymbolGroups::print(std::ostream& out) const {
    out << "RelatedSymbolGroups{";
    out << "group_size=";
    group_size_.print(out);
    out << ", related_symbol_group=";
    print::sequence(out, related_symbol_group_);
    out << '}';
}

bool RelatedSymbolGroups::operator==(const RelatedSymbolGroups& other) const {
    return group_size_ == other.group_size_
        && related_symbol_group_ == other.related_symbol_group_;
}

bool RelatedSymbolGroups::operator!=(const RelatedSymbolGroups& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& out, const RelatedSymbolGroups& value) {
    value.print(out);
    return out;
}

} // namespace cme::globex::mdp3::sbe::v1_13
