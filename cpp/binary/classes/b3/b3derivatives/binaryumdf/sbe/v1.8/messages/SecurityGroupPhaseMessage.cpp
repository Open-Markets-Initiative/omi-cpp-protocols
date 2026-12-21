// B3.B3Derivatives.BinaryUmdf.Sbe.v1.8: messages/SecurityGroupPhaseMessage.cpp
#include "SecurityGroupPhaseMessage.hpp"

#include "../common/Print.hpp"
#include "../common/Wire.hpp"
#include "../Visitor.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_8 {

SecurityGroupPhaseMessage::SecurityGroupPhaseMessage(const std::string& security_group, const std::array<std::byte, 5>& offset_3_padding_5, const MatchEventIndicator& match_event_indicator, TradingSessionId trading_session_id, TradingSessionSubId trading_session_sub_id, std::optional<SecurityTradingEvent> security_trading_event, std::uint16_t trade_date, const std::array<std::byte, 2>& offset_14_padding_2, std::optional<std::chrono::nanoseconds> trad_ses_open_time, std::optional<std::chrono::nanoseconds> transact_time)
  : security_group_(security_group), offset_3_padding_5_(offset_3_padding_5), match_event_indicator_(match_event_indicator), trading_session_id_(trading_session_id), trading_session_sub_id_(trading_session_sub_id), security_trading_event_(security_trading_event), trade_date_(trade_date), offset_14_padding_2_(offset_14_padding_2), trad_ses_open_time_(trad_ses_open_time), transact_time_(transact_time) {}

const std::string& SecurityGroupPhaseMessage::security_group() const { return security_group_; }
std::string& SecurityGroupPhaseMessage::security_group() { return security_group_; }
void SecurityGroupPhaseMessage::set_security_group(const std::string& value) { security_group_ = value; }

const std::array<std::byte, 5>& SecurityGroupPhaseMessage::offset_3_padding_5() const { return offset_3_padding_5_; }
std::array<std::byte, 5>& SecurityGroupPhaseMessage::offset_3_padding_5() { return offset_3_padding_5_; }
void SecurityGroupPhaseMessage::set_offset_3_padding_5(const std::array<std::byte, 5>& value) { offset_3_padding_5_ = value; }

const MatchEventIndicator& SecurityGroupPhaseMessage::match_event_indicator() const { return match_event_indicator_; }
MatchEventIndicator& SecurityGroupPhaseMessage::match_event_indicator() { return match_event_indicator_; }
void SecurityGroupPhaseMessage::set_match_event_indicator(const MatchEventIndicator& value) { match_event_indicator_ = value; }

TradingSessionId SecurityGroupPhaseMessage::trading_session_id() const { return trading_session_id_; }
void SecurityGroupPhaseMessage::set_trading_session_id(TradingSessionId value) { trading_session_id_ = value; }

TradingSessionSubId SecurityGroupPhaseMessage::trading_session_sub_id() const { return trading_session_sub_id_; }
void SecurityGroupPhaseMessage::set_trading_session_sub_id(TradingSessionSubId value) { trading_session_sub_id_ = value; }

std::optional<SecurityTradingEvent> SecurityGroupPhaseMessage::security_trading_event() const { return security_trading_event_; }
void SecurityGroupPhaseMessage::set_security_trading_event(std::optional<SecurityTradingEvent> value) { security_trading_event_ = value; }

std::uint16_t SecurityGroupPhaseMessage::trade_date() const { return trade_date_; }
void SecurityGroupPhaseMessage::set_trade_date(std::uint16_t value) { trade_date_ = value; }

const std::array<std::byte, 2>& SecurityGroupPhaseMessage::offset_14_padding_2() const { return offset_14_padding_2_; }
std::array<std::byte, 2>& SecurityGroupPhaseMessage::offset_14_padding_2() { return offset_14_padding_2_; }
void SecurityGroupPhaseMessage::set_offset_14_padding_2(const std::array<std::byte, 2>& value) { offset_14_padding_2_ = value; }

std::optional<std::chrono::nanoseconds> SecurityGroupPhaseMessage::trad_ses_open_time() const { return trad_ses_open_time_; }
void SecurityGroupPhaseMessage::set_trad_ses_open_time(std::optional<std::chrono::nanoseconds> value) { trad_ses_open_time_ = value; }

std::optional<std::chrono::nanoseconds> SecurityGroupPhaseMessage::transact_time() const { return transact_time_; }
void SecurityGroupPhaseMessage::set_transact_time(std::optional<std::chrono::nanoseconds> value) { transact_time_ = value; }

MessageCode SecurityGroupPhaseMessage::type() const { return message_type; }

std::string_view SecurityGroupPhaseMessage::name() const { return "Security Group Phase Message"; }

std::size_t SecurityGroupPhaseMessage::decode(const std::byte* data, std::size_t length) {
    std::size_t offset = 0;
    wire::require("SecurityGroupPhaseMessage", wire_size, length);

    security_group_ = wire::read_text(data + offset, 3, '\0');
    offset += 3;

    wire::read_bytes(data + offset, offset_3_padding_5_.data(), 5);
    offset += 5;

    offset += match_event_indicator_.decode(data + offset, length - offset);

    trading_session_id_ = static_cast<TradingSessionId>(wire::read_u8(data + offset));
    offset += 1;

    trading_session_sub_id_ = static_cast<TradingSessionSubId>(wire::read_u8(data + offset));
    offset += 1;

    security_trading_event_ = wire::nullable_enum<SecurityTradingEvent>(wire::read_u8(data + offset), static_cast<std::uint8_t>(255ULL));
    offset += 1;

    trade_date_ = wire::read_u16_le(data + offset);
    offset += 2;

    wire::read_bytes(data + offset, offset_14_padding_2_.data(), 2);
    offset += 2;

    trad_ses_open_time_ = wire::nullable_duration<std::chrono::nanoseconds>(wire::read_u64_le(data + offset), static_cast<std::uint64_t>(0ULL));
    offset += 8;

    transact_time_ = wire::nullable_duration<std::chrono::nanoseconds>(wire::read_u64_le(data + offset), static_cast<std::uint64_t>(0ULL));
    offset += 8;

    return offset;
}

std::size_t SecurityGroupPhaseMessage::encode(std::byte* data, std::size_t capacity) const {
    std::size_t offset = 0;
    wire::require_capacity("SecurityGroupPhaseMessage", wire_size, capacity);

    wire::write_text(data + offset, 3, '\0', security_group_);
    offset += 3;

    wire::write_bytes(data + offset, offset_3_padding_5_.data(), 5);
    offset += 5;

    offset += match_event_indicator_.encode(data + offset, capacity - offset);

    wire::write_u8(data + offset, static_cast<std::uint8_t>(trading_session_id_));
    offset += 1;

    wire::write_u8(data + offset, static_cast<std::uint8_t>(trading_session_sub_id_));
    offset += 1;

    wire::write_u8(data + offset, security_trading_event_ ? static_cast<std::uint8_t>(*security_trading_event_) : static_cast<std::uint8_t>(255ULL));
    offset += 1;

    wire::write_u16_le(data + offset, static_cast<std::uint16_t>(trade_date_));
    offset += 2;

    wire::write_bytes(data + offset, offset_14_padding_2_.data(), 2);
    offset += 2;

    wire::write_u64_le(data + offset, trad_ses_open_time_ ? static_cast<std::uint64_t>(trad_ses_open_time_->count()) : static_cast<std::uint64_t>(0ULL));
    offset += 8;

    wire::write_u64_le(data + offset, transact_time_ ? static_cast<std::uint64_t>(transact_time_->count()) : static_cast<std::uint64_t>(0ULL));
    offset += 8;

    return offset;
}

std::size_t SecurityGroupPhaseMessage::encoded_size() const {
    return wire_size;
}

void SecurityGroupPhaseMessage::accept(Visitor& visitor) const {
    visitor.visit(*this);
}

std::unique_ptr<Message> SecurityGroupPhaseMessage::clone() const {
    return std::make_unique<SecurityGroupPhaseMessage>(*this);
}

void SecurityGroupPhaseMessage::print(std::ostream& out) const {
    out << "SecurityGroupPhaseMessage{";
    out << "security_group=";
    print::text(out, security_group_);
    out << ", offset_3_padding_5=";
    print::hex(out, offset_3_padding_5_.data(), offset_3_padding_5_.size());
    out << ", match_event_indicator=";
    match_event_indicator_.print(out);
    out << ", trading_session_id=";
    out << trading_session_id_;
    out << ", trading_session_sub_id=";
    out << trading_session_sub_id_;
    out << ", security_trading_event=";
    print::optional(out, security_trading_event_);
    out << ", trade_date=";
    out << trade_date_;
    out << ", offset_14_padding_2=";
    print::hex(out, offset_14_padding_2_.data(), offset_14_padding_2_.size());
    out << ", trad_ses_open_time=";
    print::optional_duration(out, trad_ses_open_time_);
    out << ", transact_time=";
    print::optional_duration(out, transact_time_);
    out << '}';
}

bool SecurityGroupPhaseMessage::equals(const Message& other) const {
    const auto* that = dynamic_cast<const SecurityGroupPhaseMessage*>(&other);
    return that != nullptr && *this == *that;
}

bool SecurityGroupPhaseMessage::operator==(const SecurityGroupPhaseMessage& other) const {
    return security_group_ == other.security_group_
        && offset_3_padding_5_ == other.offset_3_padding_5_
        && match_event_indicator_ == other.match_event_indicator_
        && trading_session_id_ == other.trading_session_id_
        && trading_session_sub_id_ == other.trading_session_sub_id_
        && security_trading_event_ == other.security_trading_event_
        && trade_date_ == other.trade_date_
        && offset_14_padding_2_ == other.offset_14_padding_2_
        && trad_ses_open_time_ == other.trad_ses_open_time_
        && transact_time_ == other.transact_time_;
}

bool SecurityGroupPhaseMessage::operator!=(const SecurityGroupPhaseMessage& other) const {
    return !(*this == other);
}

} // namespace b3::b3derivatives::binaryumdf::sbe::v1_8
