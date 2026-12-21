// B3.B3Derivatives.BinaryUmdf.Sbe.v2.3: messages/SnapshotFullRefreshOrdersMboMessage.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <ostream>
#include <span>

#include "../common/Wire.hpp"
#include "../common/Print.hpp"
#include "../common/View.hpp"
#include "../structs/MdEntriesGroups.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v2_3 {

// SnapshotFullRefresh_Orders_MBO_71Message
class SnapshotFullRefreshOrdersMboMessage {
  public:
    static constexpr const char* name = "SnapshotFullRefreshOrdersMboMessage";

    // the bytes it reads, which it does not own: they must outlive it
    explicit SnapshotFullRefreshOrdersMboMessage(std::span<const std::byte> bytes) noexcept : bytes_{ bytes } {}

    std::span<const std::byte> bytes() const noexcept { return bytes_; }

    // the bytes every SnapshotFullRefreshOrdersMboMessage has, which a reader checks before it views them
    static constexpr std::size_t minimum_size = 8;
    std::size_t encoded_size() const { return md_entries_groups_end(); }

    std::uint64_t security_id() const { return wire::read_u64_le(at(0)); }

    MdEntriesGroups md_entries_groups() const { return MdEntriesGroups{ bytes_.subspan(8) }; }

    void print(std::ostream& out) const {
        out << "SnapshotFullRefreshOrdersMboMessage{";
        out << "security_id=";
        out << security_id();
        out << ", md_entries_groups=";
        md_entries_groups().print(out);
        out << '}';
    }

  private:
    const std::byte* at(std::size_t offset) const noexcept { return bytes_.data() + offset; }
    std::size_t md_entries_groups_end() const { return 8 + md_entries_groups().encoded_size(); }

    std::span<const std::byte> bytes_;
};

inline std::ostream& operator<<(std::ostream& out, const SnapshotFullRefreshOrdersMboMessage& value) {
    value.print(out);
    return out;
}

} // namespace b3::b3derivatives::binaryumdf::sbe::v2_3
