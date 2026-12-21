// B3.B3Derivatives.BinaryUmdf.Sbe.v1.6: messages/SnapshotFullRefreshOrdersMboMessage.cpp
#include "SnapshotFullRefreshOrdersMboMessage.hpp"

#include "../common/Print.hpp"
#include "../common/Wire.hpp"
#include "../Visitor.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_6 {

SnapshotFullRefreshOrdersMboMessage::SnapshotFullRefreshOrdersMboMessage(std::uint64_t security_id, const MdEntriesGroups& md_entries_groups)
  : security_id_(security_id), md_entries_groups_(md_entries_groups) {}

std::uint64_t SnapshotFullRefreshOrdersMboMessage::security_id() const { return security_id_; }
void SnapshotFullRefreshOrdersMboMessage::set_security_id(std::uint64_t value) { security_id_ = value; }

const MdEntriesGroups& SnapshotFullRefreshOrdersMboMessage::md_entries_groups() const { return md_entries_groups_; }
MdEntriesGroups& SnapshotFullRefreshOrdersMboMessage::md_entries_groups() { return md_entries_groups_; }
void SnapshotFullRefreshOrdersMboMessage::set_md_entries_groups(const MdEntriesGroups& value) { md_entries_groups_ = value; }

MessageCode SnapshotFullRefreshOrdersMboMessage::type() const { return message_type; }

std::string_view SnapshotFullRefreshOrdersMboMessage::name() const { return "Snapshot Full Refresh Orders Mbo Message"; }

std::size_t SnapshotFullRefreshOrdersMboMessage::decode(const std::byte* data, std::size_t length) {
    std::size_t offset = 0;

    wire::require("SnapshotFullRefreshOrdersMboMessage", offset + 8, length);
    security_id_ = wire::read_u64_le(data + offset);
    offset += 8;

    offset += md_entries_groups_.decode(data + offset, length - offset);

    return offset;
}

std::size_t SnapshotFullRefreshOrdersMboMessage::encode(std::byte* data, std::size_t capacity) const {
    std::size_t offset = 0;
    wire::require_capacity("SnapshotFullRefreshOrdersMboMessage", encoded_size(), capacity);

    wire::write_u64_le(data + offset, static_cast<std::uint64_t>(security_id_));
    offset += 8;

    offset += md_entries_groups_.encode(data + offset, capacity - offset);

    return offset;
}

std::size_t SnapshotFullRefreshOrdersMboMessage::encoded_size() const {
    return 8 + md_entries_groups_.encoded_size();
}

void SnapshotFullRefreshOrdersMboMessage::accept(Visitor& visitor) const {
    visitor.visit(*this);
}

std::unique_ptr<Message> SnapshotFullRefreshOrdersMboMessage::clone() const {
    return std::make_unique<SnapshotFullRefreshOrdersMboMessage>(*this);
}

void SnapshotFullRefreshOrdersMboMessage::print(std::ostream& out) const {
    out << "SnapshotFullRefreshOrdersMboMessage{";
    out << "security_id=";
    out << security_id_;
    out << ", md_entries_groups=";
    md_entries_groups_.print(out);
    out << '}';
}

bool SnapshotFullRefreshOrdersMboMessage::equals(const Message& other) const {
    const auto* that = dynamic_cast<const SnapshotFullRefreshOrdersMboMessage*>(&other);
    return that != nullptr && *this == *that;
}

bool SnapshotFullRefreshOrdersMboMessage::operator==(const SnapshotFullRefreshOrdersMboMessage& other) const {
    return security_id_ == other.security_id_
        && md_entries_groups_ == other.md_entries_groups_;
}

bool SnapshotFullRefreshOrdersMboMessage::operator!=(const SnapshotFullRefreshOrdersMboMessage& other) const {
    return !(*this == other);
}

} // namespace b3::b3derivatives::binaryumdf::sbe::v1_6
