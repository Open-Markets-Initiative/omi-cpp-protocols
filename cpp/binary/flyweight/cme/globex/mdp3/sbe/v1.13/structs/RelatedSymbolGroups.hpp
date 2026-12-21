// Cme.Globex.Mdp3.Sbe.v1.13: structs/RelatedSymbolGroups.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <ostream>
#include <span>

#include "../common/Wire.hpp"
#include "../common/Print.hpp"
#include "../common/View.hpp"
#include "../structs/GroupSize.hpp"
#include "../groups/RelatedSymbolGroup.hpp"

namespace cme::globex::mdp3::sbe::v1_13 {

// NoRelatedSym Block
class RelatedSymbolGroups {
  public:
    static constexpr const char* name = "RelatedSymbolGroups";

    // the bytes it reads, which it does not own: they must outlive it
    explicit RelatedSymbolGroups(std::span<const std::byte> bytes) noexcept : bytes_{ bytes } {}

    std::span<const std::byte> bytes() const noexcept { return bytes_; }

    // the bytes every RelatedSymbolGroups has, which a reader checks before it views them
    static constexpr std::size_t minimum_size = 3;
    std::size_t encoded_size() const { return related_symbol_group_end(); }

    GroupSize group_size() const { return GroupSize{ bytes_.subspan(0) }; }

    view::entries<RelatedSymbolGroup> related_symbol_group() const { return view::entries<RelatedSymbolGroup>{ bytes_.subspan(3), wire::count(group_size().num_in_group()), wire::count(group_size().block_length()) }; }

    void print(std::ostream& out) const {
        out << "RelatedSymbolGroups{";
        out << "group_size=";
        group_size().print(out);
        out << ", related_symbol_group=";
        print::sequence(out, related_symbol_group());
        out << '}';
    }

  private:
    const std::byte* at(std::size_t offset) const noexcept { return bytes_.data() + offset; }
    std::size_t related_symbol_group_end() const { return 3 + related_symbol_group().encoded_size(); }

    std::span<const std::byte> bytes_;
};

inline std::ostream& operator<<(std::ostream& out, const RelatedSymbolGroups& value) {
    value.print(out);
    return out;
}

} // namespace cme::globex::mdp3::sbe::v1_13
