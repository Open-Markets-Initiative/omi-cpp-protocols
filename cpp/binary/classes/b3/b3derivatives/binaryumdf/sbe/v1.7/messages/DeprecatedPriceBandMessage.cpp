// B3.B3Derivatives.BinaryUmdf.Sbe.v1.7: messages/DeprecatedPriceBandMessage.cpp
#include "DeprecatedPriceBandMessage.hpp"

#include "../common/Print.hpp"
#include "../common/Wire.hpp"
#include "../Visitor.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_7 {

DeprecatedPriceBandMessage::DeprecatedPriceBandMessage(std::uint64_t security_id, const MatchEventIndicator& match_event_indicator, std::optional<PriceBandType> price_band_type, std::optional<PriceLimitType> price_limit_type, std::optional<PriceBandMidpointPriceType> price_band_midpoint_price_type, std::optional<Decimal> low_limit_price, std::optional<Decimal> high_limit_price, std::optional<Decimal> trading_reference_price_legacy, std::optional<std::chrono::nanoseconds> md_entry_timestamp, std::optional<std::uint32_t> rpt_seq)
  : security_id_(security_id), match_event_indicator_(match_event_indicator), price_band_type_(price_band_type), price_limit_type_(price_limit_type), price_band_midpoint_price_type_(price_band_midpoint_price_type), low_limit_price_(low_limit_price), high_limit_price_(high_limit_price), trading_reference_price_legacy_(trading_reference_price_legacy), md_entry_timestamp_(md_entry_timestamp), rpt_seq_(rpt_seq) {}

std::uint64_t DeprecatedPriceBandMessage::security_id() const { return security_id_; }
void DeprecatedPriceBandMessage::set_security_id(std::uint64_t value) { security_id_ = value; }

const MatchEventIndicator& DeprecatedPriceBandMessage::match_event_indicator() const { return match_event_indicator_; }
MatchEventIndicator& DeprecatedPriceBandMessage::match_event_indicator() { return match_event_indicator_; }
void DeprecatedPriceBandMessage::set_match_event_indicator(const MatchEventIndicator& value) { match_event_indicator_ = value; }

std::optional<PriceBandType> DeprecatedPriceBandMessage::price_band_type() const { return price_band_type_; }
void DeprecatedPriceBandMessage::set_price_band_type(std::optional<PriceBandType> value) { price_band_type_ = value; }

std::optional<PriceLimitType> DeprecatedPriceBandMessage::price_limit_type() const { return price_limit_type_; }
void DeprecatedPriceBandMessage::set_price_limit_type(std::optional<PriceLimitType> value) { price_limit_type_ = value; }

std::optional<PriceBandMidpointPriceType> DeprecatedPriceBandMessage::price_band_midpoint_price_type() const { return price_band_midpoint_price_type_; }
void DeprecatedPriceBandMessage::set_price_band_midpoint_price_type(std::optional<PriceBandMidpointPriceType> value) { price_band_midpoint_price_type_ = value; }

std::optional<Decimal> DeprecatedPriceBandMessage::low_limit_price() const { return low_limit_price_; }
void DeprecatedPriceBandMessage::set_low_limit_price(std::optional<Decimal> value) { low_limit_price_ = value; }

std::optional<Decimal> DeprecatedPriceBandMessage::high_limit_price() const { return high_limit_price_; }
void DeprecatedPriceBandMessage::set_high_limit_price(std::optional<Decimal> value) { high_limit_price_ = value; }

std::optional<Decimal> DeprecatedPriceBandMessage::trading_reference_price_legacy() const { return trading_reference_price_legacy_; }
void DeprecatedPriceBandMessage::set_trading_reference_price_legacy(std::optional<Decimal> value) { trading_reference_price_legacy_ = value; }

std::optional<std::chrono::nanoseconds> DeprecatedPriceBandMessage::md_entry_timestamp() const { return md_entry_timestamp_; }
void DeprecatedPriceBandMessage::set_md_entry_timestamp(std::optional<std::chrono::nanoseconds> value) { md_entry_timestamp_ = value; }

std::optional<std::uint32_t> DeprecatedPriceBandMessage::rpt_seq() const { return rpt_seq_; }
void DeprecatedPriceBandMessage::set_rpt_seq(std::optional<std::uint32_t> value) { rpt_seq_ = value; }

MessageCode DeprecatedPriceBandMessage::type() const { return message_type; }

std::string_view DeprecatedPriceBandMessage::name() const { return "Deprecated Price Band Message"; }

std::size_t DeprecatedPriceBandMessage::decode(const std::byte* data, std::size_t length) {
    std::size_t offset = 0;
    wire::require("DeprecatedPriceBandMessage", wire_size, length);

    security_id_ = wire::read_u64_le(data + offset);
    offset += 8;

    offset += match_event_indicator_.decode(data + offset, length - offset);

    price_band_type_ = wire::nullable_enum<PriceBandType>(wire::read_u8(data + offset), static_cast<std::uint8_t>(255ULL));
    offset += 1;

    price_limit_type_ = wire::nullable_enum<PriceLimitType>(wire::read_u8(data + offset), static_cast<std::uint8_t>(255ULL));
    offset += 1;

    price_band_midpoint_price_type_ = wire::nullable_enum<PriceBandMidpointPriceType>(wire::read_u8(data + offset), static_cast<std::uint8_t>(255ULL));
    offset += 1;

    low_limit_price_ = wire::nullable_decimal(wire::read_i64_le(data + offset), static_cast<std::int64_t>(-9223372036854775807LL - 1), -4);
    offset += 8;

    high_limit_price_ = wire::nullable_decimal(wire::read_i64_le(data + offset), static_cast<std::int64_t>(-9223372036854775807LL - 1), -4);
    offset += 8;

    trading_reference_price_legacy_ = wire::nullable_decimal(wire::read_i64_le(data + offset), static_cast<std::int64_t>(-9223372036854775807LL - 1), -4);
    offset += 8;

    md_entry_timestamp_ = wire::nullable_duration<std::chrono::nanoseconds>(wire::read_u64_le(data + offset), static_cast<std::uint64_t>(0ULL));
    offset += 8;

    rpt_seq_ = wire::nullable(wire::read_u32_le(data + offset), static_cast<std::uint32_t>(0ULL));
    offset += 4;

    return offset;
}

std::size_t DeprecatedPriceBandMessage::encode(std::byte* data, std::size_t capacity) const {
    std::size_t offset = 0;
    wire::require_capacity("DeprecatedPriceBandMessage", wire_size, capacity);

    wire::write_u64_le(data + offset, static_cast<std::uint64_t>(security_id_));
    offset += 8;

    offset += match_event_indicator_.encode(data + offset, capacity - offset);

    wire::write_u8(data + offset, price_band_type_ ? static_cast<std::uint8_t>(*price_band_type_) : static_cast<std::uint8_t>(255ULL));
    offset += 1;

    wire::write_u8(data + offset, price_limit_type_ ? static_cast<std::uint8_t>(*price_limit_type_) : static_cast<std::uint8_t>(255ULL));
    offset += 1;

    wire::write_u8(data + offset, price_band_midpoint_price_type_ ? static_cast<std::uint8_t>(*price_band_midpoint_price_type_) : static_cast<std::uint8_t>(255ULL));
    offset += 1;

    wire::write_i64_le(data + offset, low_limit_price_ ? static_cast<std::int64_t>(low_limit_price_->mantissa()) : static_cast<std::int64_t>(-9223372036854775807LL - 1));
    offset += 8;

    wire::write_i64_le(data + offset, high_limit_price_ ? static_cast<std::int64_t>(high_limit_price_->mantissa()) : static_cast<std::int64_t>(-9223372036854775807LL - 1));
    offset += 8;

    wire::write_i64_le(data + offset, trading_reference_price_legacy_ ? static_cast<std::int64_t>(trading_reference_price_legacy_->mantissa()) : static_cast<std::int64_t>(-9223372036854775807LL - 1));
    offset += 8;

    wire::write_u64_le(data + offset, md_entry_timestamp_ ? static_cast<std::uint64_t>(md_entry_timestamp_->count()) : static_cast<std::uint64_t>(0ULL));
    offset += 8;

    wire::write_u32_le(data + offset, rpt_seq_.value_or(static_cast<std::uint32_t>(0ULL)));
    offset += 4;

    return offset;
}

std::size_t DeprecatedPriceBandMessage::encoded_size() const {
    return wire_size;
}

void DeprecatedPriceBandMessage::accept(Visitor& visitor) const {
    visitor.visit(*this);
}

std::unique_ptr<Message> DeprecatedPriceBandMessage::clone() const {
    return std::make_unique<DeprecatedPriceBandMessage>(*this);
}

void DeprecatedPriceBandMessage::print(std::ostream& out) const {
    out << "DeprecatedPriceBandMessage{";
    out << "security_id=";
    out << security_id_;
    out << ", match_event_indicator=";
    match_event_indicator_.print(out);
    out << ", price_band_type=";
    print::optional(out, price_band_type_);
    out << ", price_limit_type=";
    print::optional(out, price_limit_type_);
    out << ", price_band_midpoint_price_type=";
    print::optional(out, price_band_midpoint_price_type_);
    out << ", low_limit_price=";
    print::optional(out, low_limit_price_);
    out << ", high_limit_price=";
    print::optional(out, high_limit_price_);
    out << ", trading_reference_price_legacy=";
    print::optional(out, trading_reference_price_legacy_);
    out << ", md_entry_timestamp=";
    print::optional_duration(out, md_entry_timestamp_);
    out << ", rpt_seq=";
    print::optional(out, rpt_seq_);
    out << '}';
}

bool DeprecatedPriceBandMessage::equals(const Message& other) const {
    const auto* that = dynamic_cast<const DeprecatedPriceBandMessage*>(&other);
    return that != nullptr && *this == *that;
}

bool DeprecatedPriceBandMessage::operator==(const DeprecatedPriceBandMessage& other) const {
    return security_id_ == other.security_id_
        && match_event_indicator_ == other.match_event_indicator_
        && price_band_type_ == other.price_band_type_
        && price_limit_type_ == other.price_limit_type_
        && price_band_midpoint_price_type_ == other.price_band_midpoint_price_type_
        && low_limit_price_ == other.low_limit_price_
        && high_limit_price_ == other.high_limit_price_
        && trading_reference_price_legacy_ == other.trading_reference_price_legacy_
        && md_entry_timestamp_ == other.md_entry_timestamp_
        && rpt_seq_ == other.rpt_seq_;
}

bool DeprecatedPriceBandMessage::operator!=(const DeprecatedPriceBandMessage& other) const {
    return !(*this == other);
}

} // namespace b3::b3derivatives::binaryumdf::sbe::v1_7
