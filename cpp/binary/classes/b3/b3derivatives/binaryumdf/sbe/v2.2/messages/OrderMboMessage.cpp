// B3.B3Derivatives.BinaryUmdf.Sbe.v2.2: messages/OrderMboMessage.cpp
#include "OrderMboMessage.hpp"

#include "../common/Print.hpp"
#include "../common/Wire.hpp"
#include "../Visitor.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v2_2 {

OrderMboMessage::OrderMboMessage(std::uint64_t security_id, const MatchEventIndicator& match_event_indicator, MdUpdateAction md_update_action, MdEntryType md_entry_type, const std::array<std::byte, 1>& offset_11_padding_1, std::optional<Decimal> md_corporate_offset_price_optional, std::int64_t md_entry_size, const std::array<std::byte, 4>& offset_28_padding_4, std::optional<std::uint32_t> entering_firm, std::optional<std::chrono::nanoseconds> md_insert_timestamp, std::uint64_t secondary_order_id, std::optional<std::uint32_t> rpt_seq, std::optional<std::chrono::nanoseconds> transact_time, std::optional<std::int64_t> md_entry_prev_size)
  : security_id_(security_id), match_event_indicator_(match_event_indicator), md_update_action_(md_update_action), md_entry_type_(md_entry_type), offset_11_padding_1_(offset_11_padding_1), md_corporate_offset_price_optional_(md_corporate_offset_price_optional), md_entry_size_(md_entry_size), offset_28_padding_4_(offset_28_padding_4), entering_firm_(entering_firm), md_insert_timestamp_(md_insert_timestamp), secondary_order_id_(secondary_order_id), rpt_seq_(rpt_seq), transact_time_(transact_time), md_entry_prev_size_(md_entry_prev_size) {}

std::uint64_t OrderMboMessage::security_id() const { return security_id_; }
void OrderMboMessage::set_security_id(std::uint64_t value) { security_id_ = value; }

const MatchEventIndicator& OrderMboMessage::match_event_indicator() const { return match_event_indicator_; }
MatchEventIndicator& OrderMboMessage::match_event_indicator() { return match_event_indicator_; }
void OrderMboMessage::set_match_event_indicator(const MatchEventIndicator& value) { match_event_indicator_ = value; }

MdUpdateAction OrderMboMessage::md_update_action() const { return md_update_action_; }
void OrderMboMessage::set_md_update_action(MdUpdateAction value) { md_update_action_ = value; }

MdEntryType OrderMboMessage::md_entry_type() const { return md_entry_type_; }
void OrderMboMessage::set_md_entry_type(MdEntryType value) { md_entry_type_ = value; }

const std::array<std::byte, 1>& OrderMboMessage::offset_11_padding_1() const { return offset_11_padding_1_; }
std::array<std::byte, 1>& OrderMboMessage::offset_11_padding_1() { return offset_11_padding_1_; }
void OrderMboMessage::set_offset_11_padding_1(const std::array<std::byte, 1>& value) { offset_11_padding_1_ = value; }

std::optional<Decimal> OrderMboMessage::md_corporate_offset_price_optional() const { return md_corporate_offset_price_optional_; }
void OrderMboMessage::set_md_corporate_offset_price_optional(std::optional<Decimal> value) { md_corporate_offset_price_optional_ = value; }

std::int64_t OrderMboMessage::md_entry_size() const { return md_entry_size_; }
void OrderMboMessage::set_md_entry_size(std::int64_t value) { md_entry_size_ = value; }

const std::array<std::byte, 4>& OrderMboMessage::offset_28_padding_4() const { return offset_28_padding_4_; }
std::array<std::byte, 4>& OrderMboMessage::offset_28_padding_4() { return offset_28_padding_4_; }
void OrderMboMessage::set_offset_28_padding_4(const std::array<std::byte, 4>& value) { offset_28_padding_4_ = value; }

std::optional<std::uint32_t> OrderMboMessage::entering_firm() const { return entering_firm_; }
void OrderMboMessage::set_entering_firm(std::optional<std::uint32_t> value) { entering_firm_ = value; }

std::optional<std::chrono::nanoseconds> OrderMboMessage::md_insert_timestamp() const { return md_insert_timestamp_; }
void OrderMboMessage::set_md_insert_timestamp(std::optional<std::chrono::nanoseconds> value) { md_insert_timestamp_ = value; }

std::uint64_t OrderMboMessage::secondary_order_id() const { return secondary_order_id_; }
void OrderMboMessage::set_secondary_order_id(std::uint64_t value) { secondary_order_id_ = value; }

std::optional<std::uint32_t> OrderMboMessage::rpt_seq() const { return rpt_seq_; }
void OrderMboMessage::set_rpt_seq(std::optional<std::uint32_t> value) { rpt_seq_ = value; }

std::optional<std::chrono::nanoseconds> OrderMboMessage::transact_time() const { return transact_time_; }
void OrderMboMessage::set_transact_time(std::optional<std::chrono::nanoseconds> value) { transact_time_ = value; }

std::optional<std::int64_t> OrderMboMessage::md_entry_prev_size() const { return md_entry_prev_size_; }
void OrderMboMessage::set_md_entry_prev_size(std::optional<std::int64_t> value) { md_entry_prev_size_ = value; }

MessageCode OrderMboMessage::type() const { return message_type; }

std::string_view OrderMboMessage::name() const { return "Order Mbo Message"; }

std::size_t OrderMboMessage::decode(const std::byte* data, std::size_t length) {
    std::size_t offset = 0;
    wire::require("OrderMboMessage", wire_size, length);

    security_id_ = wire::read_u64_le(data + offset);
    offset += 8;

    offset += match_event_indicator_.decode(data + offset, length - offset);

    md_update_action_ = static_cast<MdUpdateAction>(wire::read_u8(data + offset));
    offset += 1;

    md_entry_type_ = static_cast<MdEntryType>(wire::read_char(data + offset));
    offset += 1;

    wire::read_bytes(data + offset, offset_11_padding_1_.data(), 1);
    offset += 1;

    md_corporate_offset_price_optional_ = wire::nullable_decimal(wire::read_i64_le(data + offset), static_cast<std::int64_t>(-9223372036854775807LL - 1), -4);
    offset += 8;

    md_entry_size_ = wire::read_i64_le(data + offset);
    offset += 8;

    wire::read_bytes(data + offset, offset_28_padding_4_.data(), 4);
    offset += 4;

    entering_firm_ = wire::nullable(wire::read_u32_le(data + offset), static_cast<std::uint32_t>(0ULL));
    offset += 4;

    md_insert_timestamp_ = wire::nullable_duration<std::chrono::nanoseconds>(wire::read_u64_le(data + offset), static_cast<std::uint64_t>(0ULL));
    offset += 8;

    secondary_order_id_ = wire::read_u64_le(data + offset);
    offset += 8;

    rpt_seq_ = wire::nullable(wire::read_u32_le(data + offset), static_cast<std::uint32_t>(0ULL));
    offset += 4;

    transact_time_ = wire::nullable_duration<std::chrono::nanoseconds>(wire::read_u64_le(data + offset), static_cast<std::uint64_t>(0ULL));
    offset += 8;

    md_entry_prev_size_ = wire::nullable(wire::read_i64_le(data + offset), static_cast<std::int64_t>(-9223372036854775807LL - 1));
    offset += 8;

    return offset;
}

std::size_t OrderMboMessage::encode(std::byte* data, std::size_t capacity) const {
    std::size_t offset = 0;
    wire::require_capacity("OrderMboMessage", wire_size, capacity);

    wire::write_u64_le(data + offset, static_cast<std::uint64_t>(security_id_));
    offset += 8;

    offset += match_event_indicator_.encode(data + offset, capacity - offset);

    wire::write_u8(data + offset, static_cast<std::uint8_t>(md_update_action_));
    offset += 1;

    wire::write_char(data + offset, static_cast<char>(md_entry_type_));
    offset += 1;

    wire::write_bytes(data + offset, offset_11_padding_1_.data(), 1);
    offset += 1;

    wire::write_i64_le(data + offset, md_corporate_offset_price_optional_ ? static_cast<std::int64_t>(md_corporate_offset_price_optional_->mantissa()) : static_cast<std::int64_t>(-9223372036854775807LL - 1));
    offset += 8;

    wire::write_i64_le(data + offset, static_cast<std::int64_t>(md_entry_size_));
    offset += 8;

    wire::write_bytes(data + offset, offset_28_padding_4_.data(), 4);
    offset += 4;

    wire::write_u32_le(data + offset, entering_firm_.value_or(static_cast<std::uint32_t>(0ULL)));
    offset += 4;

    wire::write_u64_le(data + offset, md_insert_timestamp_ ? static_cast<std::uint64_t>(md_insert_timestamp_->count()) : static_cast<std::uint64_t>(0ULL));
    offset += 8;

    wire::write_u64_le(data + offset, static_cast<std::uint64_t>(secondary_order_id_));
    offset += 8;

    wire::write_u32_le(data + offset, rpt_seq_.value_or(static_cast<std::uint32_t>(0ULL)));
    offset += 4;

    wire::write_u64_le(data + offset, transact_time_ ? static_cast<std::uint64_t>(transact_time_->count()) : static_cast<std::uint64_t>(0ULL));
    offset += 8;

    wire::write_i64_le(data + offset, md_entry_prev_size_.value_or(static_cast<std::int64_t>(-9223372036854775807LL - 1)));
    offset += 8;

    return offset;
}

std::size_t OrderMboMessage::encoded_size() const {
    return wire_size;
}

void OrderMboMessage::accept(Visitor& visitor) const {
    visitor.visit(*this);
}

std::unique_ptr<Message> OrderMboMessage::clone() const {
    return std::make_unique<OrderMboMessage>(*this);
}

void OrderMboMessage::print(std::ostream& out) const {
    out << "OrderMboMessage{";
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
    out << ", md_corporate_offset_price_optional=";
    print::optional(out, md_corporate_offset_price_optional_);
    out << ", md_entry_size=";
    out << md_entry_size_;
    out << ", offset_28_padding_4=";
    print::hex(out, offset_28_padding_4_.data(), offset_28_padding_4_.size());
    out << ", entering_firm=";
    print::optional(out, entering_firm_);
    out << ", md_insert_timestamp=";
    print::optional_duration(out, md_insert_timestamp_);
    out << ", secondary_order_id=";
    out << secondary_order_id_;
    out << ", rpt_seq=";
    print::optional(out, rpt_seq_);
    out << ", transact_time=";
    print::optional_duration(out, transact_time_);
    out << ", md_entry_prev_size=";
    print::optional(out, md_entry_prev_size_);
    out << '}';
}

bool OrderMboMessage::equals(const Message& other) const {
    const auto* that = dynamic_cast<const OrderMboMessage*>(&other);
    return that != nullptr && *this == *that;
}

bool OrderMboMessage::operator==(const OrderMboMessage& other) const {
    return security_id_ == other.security_id_
        && match_event_indicator_ == other.match_event_indicator_
        && md_update_action_ == other.md_update_action_
        && md_entry_type_ == other.md_entry_type_
        && offset_11_padding_1_ == other.offset_11_padding_1_
        && md_corporate_offset_price_optional_ == other.md_corporate_offset_price_optional_
        && md_entry_size_ == other.md_entry_size_
        && offset_28_padding_4_ == other.offset_28_padding_4_
        && entering_firm_ == other.entering_firm_
        && md_insert_timestamp_ == other.md_insert_timestamp_
        && secondary_order_id_ == other.secondary_order_id_
        && rpt_seq_ == other.rpt_seq_
        && transact_time_ == other.transact_time_
        && md_entry_prev_size_ == other.md_entry_prev_size_;
}

bool OrderMboMessage::operator!=(const OrderMboMessage& other) const {
    return !(*this == other);
}

} // namespace b3::b3derivatives::binaryumdf::sbe::v2_2
