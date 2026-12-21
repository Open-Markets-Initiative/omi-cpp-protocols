// B3.B3Derivatives.BinaryUmdf.Sbe.v2.1: messages/MassDeleteOrdersMboMessage.cpp
#include "MassDeleteOrdersMboMessage.hpp"

#include "../common/Print.hpp"
#include "../common/Wire.hpp"
#include "../Visitor.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v2_1 {

MassDeleteOrdersMboMessage::MassDeleteOrdersMboMessage(std::uint64_t security_id, const MatchEventIndicator& match_event_indicator, MdUpdateAction md_update_action, MdEntryType md_entry_type, const std::array<std::byte, 1>& offset_11_padding_1, std::optional<std::uint32_t> md_entry_position_no, std::optional<std::chrono::nanoseconds> transact_time, std::optional<std::uint32_t> rpt_seq)
  : security_id_(security_id), match_event_indicator_(match_event_indicator), md_update_action_(md_update_action), md_entry_type_(md_entry_type), offset_11_padding_1_(offset_11_padding_1), md_entry_position_no_(md_entry_position_no), transact_time_(transact_time), rpt_seq_(rpt_seq) {}

std::uint64_t MassDeleteOrdersMboMessage::security_id() const { return security_id_; }
void MassDeleteOrdersMboMessage::set_security_id(std::uint64_t value) { security_id_ = value; }

const MatchEventIndicator& MassDeleteOrdersMboMessage::match_event_indicator() const { return match_event_indicator_; }
MatchEventIndicator& MassDeleteOrdersMboMessage::match_event_indicator() { return match_event_indicator_; }
void MassDeleteOrdersMboMessage::set_match_event_indicator(const MatchEventIndicator& value) { match_event_indicator_ = value; }

MdUpdateAction MassDeleteOrdersMboMessage::md_update_action() const { return md_update_action_; }
void MassDeleteOrdersMboMessage::set_md_update_action(MdUpdateAction value) { md_update_action_ = value; }

MdEntryType MassDeleteOrdersMboMessage::md_entry_type() const { return md_entry_type_; }
void MassDeleteOrdersMboMessage::set_md_entry_type(MdEntryType value) { md_entry_type_ = value; }

const std::array<std::byte, 1>& MassDeleteOrdersMboMessage::offset_11_padding_1() const { return offset_11_padding_1_; }
std::array<std::byte, 1>& MassDeleteOrdersMboMessage::offset_11_padding_1() { return offset_11_padding_1_; }
void MassDeleteOrdersMboMessage::set_offset_11_padding_1(const std::array<std::byte, 1>& value) { offset_11_padding_1_ = value; }

std::optional<std::uint32_t> MassDeleteOrdersMboMessage::md_entry_position_no() const { return md_entry_position_no_; }
void MassDeleteOrdersMboMessage::set_md_entry_position_no(std::optional<std::uint32_t> value) { md_entry_position_no_ = value; }

std::optional<std::chrono::nanoseconds> MassDeleteOrdersMboMessage::transact_time() const { return transact_time_; }
void MassDeleteOrdersMboMessage::set_transact_time(std::optional<std::chrono::nanoseconds> value) { transact_time_ = value; }

std::optional<std::uint32_t> MassDeleteOrdersMboMessage::rpt_seq() const { return rpt_seq_; }
void MassDeleteOrdersMboMessage::set_rpt_seq(std::optional<std::uint32_t> value) { rpt_seq_ = value; }

MessageCode MassDeleteOrdersMboMessage::type() const { return message_type; }

std::string_view MassDeleteOrdersMboMessage::name() const { return "Mass Delete Orders Mbo Message"; }

std::size_t MassDeleteOrdersMboMessage::decode(const std::byte* data, std::size_t length) {
    std::size_t offset = 0;
    wire::require("MassDeleteOrdersMboMessage", wire_size, length);

    security_id_ = wire::read_u64_le(data + offset);
    offset += 8;

    offset += match_event_indicator_.decode(data + offset, length - offset);

    md_update_action_ = static_cast<MdUpdateAction>(wire::read_u8(data + offset));
    offset += 1;

    md_entry_type_ = static_cast<MdEntryType>(wire::read_char(data + offset));
    offset += 1;

    wire::read_bytes(data + offset, offset_11_padding_1_.data(), 1);
    offset += 1;

    md_entry_position_no_ = wire::nullable(wire::read_u32_le(data + offset), static_cast<std::uint32_t>(0ULL));
    offset += 4;

    transact_time_ = wire::nullable_duration<std::chrono::nanoseconds>(wire::read_u64_le(data + offset), static_cast<std::uint64_t>(0ULL));
    offset += 8;

    rpt_seq_ = wire::nullable(wire::read_u32_le(data + offset), static_cast<std::uint32_t>(0ULL));
    offset += 4;

    return offset;
}

std::size_t MassDeleteOrdersMboMessage::encode(std::byte* data, std::size_t capacity) const {
    std::size_t offset = 0;
    wire::require_capacity("MassDeleteOrdersMboMessage", wire_size, capacity);

    wire::write_u64_le(data + offset, static_cast<std::uint64_t>(security_id_));
    offset += 8;

    offset += match_event_indicator_.encode(data + offset, capacity - offset);

    wire::write_u8(data + offset, static_cast<std::uint8_t>(md_update_action_));
    offset += 1;

    wire::write_char(data + offset, static_cast<char>(md_entry_type_));
    offset += 1;

    wire::write_bytes(data + offset, offset_11_padding_1_.data(), 1);
    offset += 1;

    wire::write_u32_le(data + offset, md_entry_position_no_.value_or(static_cast<std::uint32_t>(0ULL)));
    offset += 4;

    wire::write_u64_le(data + offset, transact_time_ ? static_cast<std::uint64_t>(transact_time_->count()) : static_cast<std::uint64_t>(0ULL));
    offset += 8;

    wire::write_u32_le(data + offset, rpt_seq_.value_or(static_cast<std::uint32_t>(0ULL)));
    offset += 4;

    return offset;
}

std::size_t MassDeleteOrdersMboMessage::encoded_size() const {
    return wire_size;
}

void MassDeleteOrdersMboMessage::accept(Visitor& visitor) const {
    visitor.visit(*this);
}

std::unique_ptr<Message> MassDeleteOrdersMboMessage::clone() const {
    return std::make_unique<MassDeleteOrdersMboMessage>(*this);
}

void MassDeleteOrdersMboMessage::print(std::ostream& out) const {
    out << "MassDeleteOrdersMboMessage{";
    out << "security_id=";
    out << security_id_;
    out << ", match_event_indicator=";
    match_event_indicator_.print(out);
    out << ", md_update_action=";
    out << md_update_action_;
    out << ", md_entry_type=";
    out << md_entry_type_;
    out << ", offset_11_padding_1=";
    print::hex(out, offset_11_padding_1_.data(), offset_11_padding_1_.size());
    out << ", md_entry_position_no=";
    print::optional(out, md_entry_position_no_);
    out << ", transact_time=";
    print::optional_duration(out, transact_time_);
    out << ", rpt_seq=";
    print::optional(out, rpt_seq_);
    out << '}';
}

bool MassDeleteOrdersMboMessage::equals(const Message& other) const {
    const auto* that = dynamic_cast<const MassDeleteOrdersMboMessage*>(&other);
    return that != nullptr && *this == *that;
}

bool MassDeleteOrdersMboMessage::operator==(const MassDeleteOrdersMboMessage& other) const {
    return security_id_ == other.security_id_
        && match_event_indicator_ == other.match_event_indicator_
        && md_update_action_ == other.md_update_action_
        && md_entry_type_ == other.md_entry_type_
        && offset_11_padding_1_ == other.offset_11_padding_1_
        && md_entry_position_no_ == other.md_entry_position_no_
        && transact_time_ == other.transact_time_
        && rpt_seq_ == other.rpt_seq_;
}

bool MassDeleteOrdersMboMessage::operator!=(const MassDeleteOrdersMboMessage& other) const {
    return !(*this == other);
}

} // namespace b3::b3derivatives::binaryumdf::sbe::v2_1
