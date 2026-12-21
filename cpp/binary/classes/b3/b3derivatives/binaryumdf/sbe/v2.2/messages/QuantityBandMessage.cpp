// B3.B3Derivatives.BinaryUmdf.Sbe.v2.2: messages/QuantityBandMessage.cpp
#include "QuantityBandMessage.hpp"

#include "../common/Print.hpp"
#include "../common/Wire.hpp"
#include "../Visitor.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v2_2 {

QuantityBandMessage::QuantityBandMessage(std::uint64_t security_id, const MatchEventIndicator& match_event_indicator, const std::array<std::byte, 3>& offset_9_padding_3, std::optional<std::int64_t> avg_daily_traded_qty, std::optional<std::int64_t> max_trade_vol, std::optional<std::chrono::nanoseconds> md_entry_timestamp, std::optional<std::uint32_t> rpt_seq)
  : security_id_(security_id), match_event_indicator_(match_event_indicator), offset_9_padding_3_(offset_9_padding_3), avg_daily_traded_qty_(avg_daily_traded_qty), max_trade_vol_(max_trade_vol), md_entry_timestamp_(md_entry_timestamp), rpt_seq_(rpt_seq) {}

std::uint64_t QuantityBandMessage::security_id() const { return security_id_; }
void QuantityBandMessage::set_security_id(std::uint64_t value) { security_id_ = value; }

const MatchEventIndicator& QuantityBandMessage::match_event_indicator() const { return match_event_indicator_; }
MatchEventIndicator& QuantityBandMessage::match_event_indicator() { return match_event_indicator_; }
void QuantityBandMessage::set_match_event_indicator(const MatchEventIndicator& value) { match_event_indicator_ = value; }

const std::array<std::byte, 3>& QuantityBandMessage::offset_9_padding_3() const { return offset_9_padding_3_; }
std::array<std::byte, 3>& QuantityBandMessage::offset_9_padding_3() { return offset_9_padding_3_; }
void QuantityBandMessage::set_offset_9_padding_3(const std::array<std::byte, 3>& value) { offset_9_padding_3_ = value; }

std::optional<std::int64_t> QuantityBandMessage::avg_daily_traded_qty() const { return avg_daily_traded_qty_; }
void QuantityBandMessage::set_avg_daily_traded_qty(std::optional<std::int64_t> value) { avg_daily_traded_qty_ = value; }

std::optional<std::int64_t> QuantityBandMessage::max_trade_vol() const { return max_trade_vol_; }
void QuantityBandMessage::set_max_trade_vol(std::optional<std::int64_t> value) { max_trade_vol_ = value; }

std::optional<std::chrono::nanoseconds> QuantityBandMessage::md_entry_timestamp() const { return md_entry_timestamp_; }
void QuantityBandMessage::set_md_entry_timestamp(std::optional<std::chrono::nanoseconds> value) { md_entry_timestamp_ = value; }

std::optional<std::uint32_t> QuantityBandMessage::rpt_seq() const { return rpt_seq_; }
void QuantityBandMessage::set_rpt_seq(std::optional<std::uint32_t> value) { rpt_seq_ = value; }

MessageCode QuantityBandMessage::type() const { return message_type; }

std::string_view QuantityBandMessage::name() const { return "Quantity Band Message"; }

std::size_t QuantityBandMessage::decode(const std::byte* data, std::size_t length) {
    std::size_t offset = 0;
    wire::require("QuantityBandMessage", wire_size, length);

    security_id_ = wire::read_u64_le(data + offset);
    offset += 8;

    offset += match_event_indicator_.decode(data + offset, length - offset);

    wire::read_bytes(data + offset, offset_9_padding_3_.data(), 3);
    offset += 3;

    avg_daily_traded_qty_ = wire::nullable(wire::read_i64_le(data + offset), static_cast<std::int64_t>(-9223372036854775807LL - 1));
    offset += 8;

    max_trade_vol_ = wire::nullable(wire::read_i64_le(data + offset), static_cast<std::int64_t>(-9223372036854775807LL - 1));
    offset += 8;

    md_entry_timestamp_ = wire::nullable_duration<std::chrono::nanoseconds>(wire::read_u64_le(data + offset), static_cast<std::uint64_t>(0ULL));
    offset += 8;

    rpt_seq_ = wire::nullable(wire::read_u32_le(data + offset), static_cast<std::uint32_t>(0ULL));
    offset += 4;

    return offset;
}

std::size_t QuantityBandMessage::encode(std::byte* data, std::size_t capacity) const {
    std::size_t offset = 0;
    wire::require_capacity("QuantityBandMessage", wire_size, capacity);

    wire::write_u64_le(data + offset, static_cast<std::uint64_t>(security_id_));
    offset += 8;

    offset += match_event_indicator_.encode(data + offset, capacity - offset);

    wire::write_bytes(data + offset, offset_9_padding_3_.data(), 3);
    offset += 3;

    wire::write_i64_le(data + offset, avg_daily_traded_qty_.value_or(static_cast<std::int64_t>(-9223372036854775807LL - 1)));
    offset += 8;

    wire::write_i64_le(data + offset, max_trade_vol_.value_or(static_cast<std::int64_t>(-9223372036854775807LL - 1)));
    offset += 8;

    wire::write_u64_le(data + offset, md_entry_timestamp_ ? static_cast<std::uint64_t>(md_entry_timestamp_->count()) : static_cast<std::uint64_t>(0ULL));
    offset += 8;

    wire::write_u32_le(data + offset, rpt_seq_.value_or(static_cast<std::uint32_t>(0ULL)));
    offset += 4;

    return offset;
}

std::size_t QuantityBandMessage::encoded_size() const {
    return wire_size;
}

void QuantityBandMessage::accept(Visitor& visitor) const {
    visitor.visit(*this);
}

std::unique_ptr<Message> QuantityBandMessage::clone() const {
    return std::make_unique<QuantityBandMessage>(*this);
}

void QuantityBandMessage::print(std::ostream& out) const {
    out << "QuantityBandMessage{";
    out << "security_id=";
    out << security_id_;
    out << ", match_event_indicator=";
    match_event_indicator_.print(out);
    out << ", offset_9_padding_3=";
    print::hex(out, offset_9_padding_3_.data(), offset_9_padding_3_.size());
    out << ", avg_daily_traded_qty=";
    print::optional(out, avg_daily_traded_qty_);
    out << ", max_trade_vol=";
    print::optional(out, max_trade_vol_);
    out << ", md_entry_timestamp=";
    print::optional_duration(out, md_entry_timestamp_);
    out << ", rpt_seq=";
    print::optional(out, rpt_seq_);
    out << '}';
}

bool QuantityBandMessage::equals(const Message& other) const {
    const auto* that = dynamic_cast<const QuantityBandMessage*>(&other);
    return that != nullptr && *this == *that;
}

bool QuantityBandMessage::operator==(const QuantityBandMessage& other) const {
    return security_id_ == other.security_id_
        && match_event_indicator_ == other.match_event_indicator_
        && offset_9_padding_3_ == other.offset_9_padding_3_
        && avg_daily_traded_qty_ == other.avg_daily_traded_qty_
        && max_trade_vol_ == other.max_trade_vol_
        && md_entry_timestamp_ == other.md_entry_timestamp_
        && rpt_seq_ == other.rpt_seq_;
}

bool QuantityBandMessage::operator!=(const QuantityBandMessage& other) const {
    return !(*this == other);
}

} // namespace b3::b3derivatives::binaryumdf::sbe::v2_2
