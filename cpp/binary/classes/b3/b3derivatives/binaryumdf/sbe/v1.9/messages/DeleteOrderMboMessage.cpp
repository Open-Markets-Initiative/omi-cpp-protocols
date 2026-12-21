// B3.B3Derivatives.BinaryUmdf.Sbe.v1.9: messages/DeleteOrderMboMessage.cpp
#include "DeleteOrderMboMessage.hpp"

#include "../common/Print.hpp"
#include "../common/Wire.hpp"
#include "../Visitor.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_9 {

DeleteOrderMboMessage::DeleteOrderMboMessage(std::uint64_t security_id, const MatchEventIndicator& match_event_indicator, const std::array<std::byte, 1>& offset_9_padding_1, MdEntryType md_entry_type, const std::array<std::byte, 1>& offset_11_padding_1, std::uint32_t md_entry_position_no, std::optional<std::int64_t> md_entry_size_optional, std::uint64_t secondary_order_id, std::optional<std::chrono::nanoseconds> md_entry_timestamp, std::optional<std::uint32_t> rpt_seq)
  : security_id_(security_id), match_event_indicator_(match_event_indicator), offset_9_padding_1_(offset_9_padding_1), md_entry_type_(md_entry_type), offset_11_padding_1_(offset_11_padding_1), md_entry_position_no_(md_entry_position_no), md_entry_size_optional_(md_entry_size_optional), secondary_order_id_(secondary_order_id), md_entry_timestamp_(md_entry_timestamp), rpt_seq_(rpt_seq) {}

std::uint64_t DeleteOrderMboMessage::security_id() const { return security_id_; }
void DeleteOrderMboMessage::set_security_id(std::uint64_t value) { security_id_ = value; }

const MatchEventIndicator& DeleteOrderMboMessage::match_event_indicator() const { return match_event_indicator_; }
MatchEventIndicator& DeleteOrderMboMessage::match_event_indicator() { return match_event_indicator_; }
void DeleteOrderMboMessage::set_match_event_indicator(const MatchEventIndicator& value) { match_event_indicator_ = value; }

const std::array<std::byte, 1>& DeleteOrderMboMessage::offset_9_padding_1() const { return offset_9_padding_1_; }
std::array<std::byte, 1>& DeleteOrderMboMessage::offset_9_padding_1() { return offset_9_padding_1_; }
void DeleteOrderMboMessage::set_offset_9_padding_1(const std::array<std::byte, 1>& value) { offset_9_padding_1_ = value; }

MdEntryType DeleteOrderMboMessage::md_entry_type() const { return md_entry_type_; }
void DeleteOrderMboMessage::set_md_entry_type(MdEntryType value) { md_entry_type_ = value; }

const std::array<std::byte, 1>& DeleteOrderMboMessage::offset_11_padding_1() const { return offset_11_padding_1_; }
std::array<std::byte, 1>& DeleteOrderMboMessage::offset_11_padding_1() { return offset_11_padding_1_; }
void DeleteOrderMboMessage::set_offset_11_padding_1(const std::array<std::byte, 1>& value) { offset_11_padding_1_ = value; }

std::uint32_t DeleteOrderMboMessage::md_entry_position_no() const { return md_entry_position_no_; }
void DeleteOrderMboMessage::set_md_entry_position_no(std::uint32_t value) { md_entry_position_no_ = value; }

std::optional<std::int64_t> DeleteOrderMboMessage::md_entry_size_optional() const { return md_entry_size_optional_; }
void DeleteOrderMboMessage::set_md_entry_size_optional(std::optional<std::int64_t> value) { md_entry_size_optional_ = value; }

std::uint64_t DeleteOrderMboMessage::secondary_order_id() const { return secondary_order_id_; }
void DeleteOrderMboMessage::set_secondary_order_id(std::uint64_t value) { secondary_order_id_ = value; }

std::optional<std::chrono::nanoseconds> DeleteOrderMboMessage::md_entry_timestamp() const { return md_entry_timestamp_; }
void DeleteOrderMboMessage::set_md_entry_timestamp(std::optional<std::chrono::nanoseconds> value) { md_entry_timestamp_ = value; }

std::optional<std::uint32_t> DeleteOrderMboMessage::rpt_seq() const { return rpt_seq_; }
void DeleteOrderMboMessage::set_rpt_seq(std::optional<std::uint32_t> value) { rpt_seq_ = value; }

MessageCode DeleteOrderMboMessage::type() const { return message_type; }

std::string_view DeleteOrderMboMessage::name() const { return "Delete Order Mbo Message"; }

std::size_t DeleteOrderMboMessage::decode(const std::byte* data, std::size_t length) {
    std::size_t offset = 0;
    wire::require("DeleteOrderMboMessage", wire_size, length);

    security_id_ = wire::read_u64_le(data + offset);
    offset += 8;

    offset += match_event_indicator_.decode(data + offset, length - offset);

    wire::read_bytes(data + offset, offset_9_padding_1_.data(), 1);
    offset += 1;

    md_entry_type_ = static_cast<MdEntryType>(wire::read_char(data + offset));
    offset += 1;

    wire::read_bytes(data + offset, offset_11_padding_1_.data(), 1);
    offset += 1;

    md_entry_position_no_ = wire::read_u32_le(data + offset);
    offset += 4;

    md_entry_size_optional_ = wire::nullable(wire::read_i64_le(data + offset), static_cast<std::int64_t>(-9223372036854775807LL - 1));
    offset += 8;

    secondary_order_id_ = wire::read_u64_le(data + offset);
    offset += 8;

    md_entry_timestamp_ = wire::nullable_duration<std::chrono::nanoseconds>(wire::read_u64_le(data + offset), static_cast<std::uint64_t>(0ULL));
    offset += 8;

    rpt_seq_ = wire::nullable(wire::read_u32_le(data + offset), static_cast<std::uint32_t>(0ULL));
    offset += 4;

    return offset;
}

std::size_t DeleteOrderMboMessage::encode(std::byte* data, std::size_t capacity) const {
    std::size_t offset = 0;
    wire::require_capacity("DeleteOrderMboMessage", wire_size, capacity);

    wire::write_u64_le(data + offset, static_cast<std::uint64_t>(security_id_));
    offset += 8;

    offset += match_event_indicator_.encode(data + offset, capacity - offset);

    wire::write_bytes(data + offset, offset_9_padding_1_.data(), 1);
    offset += 1;

    wire::write_char(data + offset, static_cast<char>(md_entry_type_));
    offset += 1;

    wire::write_bytes(data + offset, offset_11_padding_1_.data(), 1);
    offset += 1;

    wire::write_u32_le(data + offset, static_cast<std::uint32_t>(md_entry_position_no_));
    offset += 4;

    wire::write_i64_le(data + offset, md_entry_size_optional_.value_or(static_cast<std::int64_t>(-9223372036854775807LL - 1)));
    offset += 8;

    wire::write_u64_le(data + offset, static_cast<std::uint64_t>(secondary_order_id_));
    offset += 8;

    wire::write_u64_le(data + offset, md_entry_timestamp_ ? static_cast<std::uint64_t>(md_entry_timestamp_->count()) : static_cast<std::uint64_t>(0ULL));
    offset += 8;

    wire::write_u32_le(data + offset, rpt_seq_.value_or(static_cast<std::uint32_t>(0ULL)));
    offset += 4;

    return offset;
}

std::size_t DeleteOrderMboMessage::encoded_size() const {
    return wire_size;
}

void DeleteOrderMboMessage::accept(Visitor& visitor) const {
    visitor.visit(*this);
}

std::unique_ptr<Message> DeleteOrderMboMessage::clone() const {
    return std::make_unique<DeleteOrderMboMessage>(*this);
}

void DeleteOrderMboMessage::print(std::ostream& out) const {
    out << "DeleteOrderMboMessage{";
    out << "security_id=";
    out << security_id_;
    out << ", match_event_indicator=";
    match_event_indicator_.print(out);
    out << ", offset_9_padding_1=";
    print::hex(out, offset_9_padding_1_.data(), offset_9_padding_1_.size());
    out << ", md_entry_type=";
    out << md_entry_type_;
    out << ", offset_11_padding_1=";
    print::hex(out, offset_11_padding_1_.data(), offset_11_padding_1_.size());
    out << ", md_entry_position_no=";
    out << md_entry_position_no_;
    out << ", md_entry_size_optional=";
    print::optional(out, md_entry_size_optional_);
    out << ", secondary_order_id=";
    out << secondary_order_id_;
    out << ", md_entry_timestamp=";
    print::optional_duration(out, md_entry_timestamp_);
    out << ", rpt_seq=";
    print::optional(out, rpt_seq_);
    out << '}';
}

bool DeleteOrderMboMessage::equals(const Message& other) const {
    const auto* that = dynamic_cast<const DeleteOrderMboMessage*>(&other);
    return that != nullptr && *this == *that;
}

bool DeleteOrderMboMessage::operator==(const DeleteOrderMboMessage& other) const {
    return security_id_ == other.security_id_
        && match_event_indicator_ == other.match_event_indicator_
        && offset_9_padding_1_ == other.offset_9_padding_1_
        && md_entry_type_ == other.md_entry_type_
        && offset_11_padding_1_ == other.offset_11_padding_1_
        && md_entry_position_no_ == other.md_entry_position_no_
        && md_entry_size_optional_ == other.md_entry_size_optional_
        && secondary_order_id_ == other.secondary_order_id_
        && md_entry_timestamp_ == other.md_entry_timestamp_
        && rpt_seq_ == other.rpt_seq_;
}

bool DeleteOrderMboMessage::operator!=(const DeleteOrderMboMessage& other) const {
    return !(*this == other);
}

} // namespace b3::b3derivatives::binaryumdf::sbe::v1_9
