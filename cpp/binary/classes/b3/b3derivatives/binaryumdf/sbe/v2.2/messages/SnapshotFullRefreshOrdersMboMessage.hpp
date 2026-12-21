// B3.B3Derivatives.BinaryUmdf.Sbe.v2.2: messages/SnapshotFullRefreshOrdersMboMessage.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <ostream>
#include <string_view>

#include "../messages/Message.hpp"
#include "../structs/MdEntriesGroups.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v2_2 {

class Visitor;

// SnapshotFullRefresh_Orders_MBO_71Message
class SnapshotFullRefreshOrdersMboMessage : public Message {
  public:
    // The code that selects this message
    static constexpr MessageCode message_type = TemplateId::SnapshotFullRefreshOrdersMboMessage;

    SnapshotFullRefreshOrdersMboMessage() = default;
    SnapshotFullRefreshOrdersMboMessage(std::uint64_t security_id, const MdEntriesGroups& md_entries_groups);

    // Security Id: securityID
    std::uint64_t security_id() const;
    void set_security_id(std::uint64_t value);

    // Md Entries Groups: noMDEntries Block
    const MdEntriesGroups& md_entries_groups() const;
    MdEntriesGroups& md_entries_groups();
    void set_md_entries_groups(const MdEntriesGroups& value);

    // Message
    MessageCode type() const override;
    std::string_view name() const override;
    std::size_t decode(const std::byte* data, std::size_t length) override;
    std::size_t encode(std::byte* data, std::size_t capacity) const override;
    std::size_t encoded_size() const override;
    void accept(Visitor& visitor) const override;
    std::unique_ptr<Message> clone() const override;
    void print(std::ostream& out) const override;
    bool equals(const Message& other) const override;

    bool operator==(const SnapshotFullRefreshOrdersMboMessage& other) const;
    bool operator!=(const SnapshotFullRefreshOrdersMboMessage& other) const;

  private:
    std::uint64_t security_id_{};
    MdEntriesGroups md_entries_groups_{};
};

} // namespace b3::b3derivatives::binaryumdf::sbe::v2_2
