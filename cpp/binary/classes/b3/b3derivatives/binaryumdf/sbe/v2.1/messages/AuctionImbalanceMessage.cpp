// B3.B3Derivatives.BinaryUmdf.Sbe.v2.1: messages/AuctionImbalanceMessage.cpp
#include "AuctionImbalanceMessage.hpp"

#include "../common/Print.hpp"
#include "../common/Wire.hpp"
#include "../Visitor.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v2_1 {

AuctionImbalanceMessage::AuctionImbalanceMessage(std::uint64_t security_id, const MatchEventIndicator& match_event_indicator, MdUpdateAction md_update_action, const ImbalanceCondition& imbalance_condition, std::optional<std::int64_t> md_entry_size_optional, std::optional<std::chrono::nanoseconds> md_entry_timestamp, std::optional<std::uint32_t> rpt_seq)
  : security_id_(security_id), match_event_indicator_(match_event_indicator), md_update_action_(md_update_action), imbalance_condition_(imbalance_condition), md_entry_size_optional_(md_entry_size_optional), md_entry_timestamp_(md_entry_timestamp), rpt_seq_(rpt_seq) {}

std::uint64_t AuctionImbalanceMessage::security_id() const { return security_id_; }
void AuctionImbalanceMessage::set_security_id(std::uint64_t value) { security_id_ = value; }

const MatchEventIndicator& AuctionImbalanceMessage::match_event_indicator() const { return match_event_indicator_; }
MatchEventIndicator& AuctionImbalanceMessage::match_event_indicator() { return match_event_indicator_; }
void AuctionImbalanceMessage::set_match_event_indicator(const MatchEventIndicator& value) { match_event_indicator_ = value; }

MdUpdateAction AuctionImbalanceMessage::md_update_action() const { return md_update_action_; }
void AuctionImbalanceMessage::set_md_update_action(MdUpdateAction value) { md_update_action_ = value; }

const ImbalanceCondition& AuctionImbalanceMessage::imbalance_condition() const { return imbalance_condition_; }
ImbalanceCondition& AuctionImbalanceMessage::imbalance_condition() { return imbalance_condition_; }
void AuctionImbalanceMessage::set_imbalance_condition(const ImbalanceCondition& value) { imbalance_condition_ = value; }

std::optional<std::int64_t> AuctionImbalanceMessage::md_entry_size_optional() const { return md_entry_size_optional_; }
void AuctionImbalanceMessage::set_md_entry_size_optional(std::optional<std::int64_t> value) { md_entry_size_optional_ = value; }

std::optional<std::chrono::nanoseconds> AuctionImbalanceMessage::md_entry_timestamp() const { return md_entry_timestamp_; }
void AuctionImbalanceMessage::set_md_entry_timestamp(std::optional<std::chrono::nanoseconds> value) { md_entry_timestamp_ = value; }

std::optional<std::uint32_t> AuctionImbalanceMessage::rpt_seq() const { return rpt_seq_; }
void AuctionImbalanceMessage::set_rpt_seq(std::optional<std::uint32_t> value) { rpt_seq_ = value; }

MessageCode AuctionImbalanceMessage::type() const { return message_type; }

std::string_view AuctionImbalanceMessage::name() const { return "Auction Imbalance Message"; }

std::size_t AuctionImbalanceMessage::decode(const std::byte* data, std::size_t length) {
    std::size_t offset = 0;
    wire::require("AuctionImbalanceMessage", wire_size, length);

    security_id_ = wire::read_u64_le(data + offset);
    offset += 8;

    offset += match_event_indicator_.decode(data + offset, length - offset);

    md_update_action_ = static_cast<MdUpdateAction>(wire::read_u8(data + offset));
    offset += 1;

    offset += imbalance_condition_.decode(data + offset, length - offset);

    md_entry_size_optional_ = wire::nullable(wire::read_i64_le(data + offset), static_cast<std::int64_t>(-9223372036854775807LL - 1));
    offset += 8;

    md_entry_timestamp_ = wire::nullable_duration<std::chrono::nanoseconds>(wire::read_u64_le(data + offset), static_cast<std::uint64_t>(0ULL));
    offset += 8;

    rpt_seq_ = wire::nullable(wire::read_u32_le(data + offset), static_cast<std::uint32_t>(0ULL));
    offset += 4;

    return offset;
}

std::size_t AuctionImbalanceMessage::encode(std::byte* data, std::size_t capacity) const {
    std::size_t offset = 0;
    wire::require_capacity("AuctionImbalanceMessage", wire_size, capacity);

    wire::write_u64_le(data + offset, static_cast<std::uint64_t>(security_id_));
    offset += 8;

    offset += match_event_indicator_.encode(data + offset, capacity - offset);

    wire::write_u8(data + offset, static_cast<std::uint8_t>(md_update_action_));
    offset += 1;

    offset += imbalance_condition_.encode(data + offset, capacity - offset);

    wire::write_i64_le(data + offset, md_entry_size_optional_.value_or(static_cast<std::int64_t>(-9223372036854775807LL - 1)));
    offset += 8;

    wire::write_u64_le(data + offset, md_entry_timestamp_ ? static_cast<std::uint64_t>(md_entry_timestamp_->count()) : static_cast<std::uint64_t>(0ULL));
    offset += 8;

    wire::write_u32_le(data + offset, rpt_seq_.value_or(static_cast<std::uint32_t>(0ULL)));
    offset += 4;

    return offset;
}

std::size_t AuctionImbalanceMessage::encoded_size() const {
    return wire_size;
}

void AuctionImbalanceMessage::accept(Visitor& visitor) const {
    visitor.visit(*this);
}

std::unique_ptr<Message> AuctionImbalanceMessage::clone() const {
    return std::make_unique<AuctionImbalanceMessage>(*this);
}

void AuctionImbalanceMessage::print(std::ostream& out) const {
    out << "AuctionImbalanceMessage{";
    out << "security_id=";
    out << security_id_;
    out << ", match_event_indicator=";
    match_event_indicator_.print(out);
    out << ", md_update_action=";
    out << md_update_action_;
    out << ", imbalance_condition=";
    imbalance_condition_.print(out);
    out << ", md_entry_size_optional=";
    print::optional(out, md_entry_size_optional_);
    out << ", md_entry_timestamp=";
    print::optional_duration(out, md_entry_timestamp_);
    out << ", rpt_seq=";
    print::optional(out, rpt_seq_);
    out << '}';
}

bool AuctionImbalanceMessage::equals(const Message& other) const {
    const auto* that = dynamic_cast<const AuctionImbalanceMessage*>(&other);
    return that != nullptr && *this == *that;
}

bool AuctionImbalanceMessage::operator==(const AuctionImbalanceMessage& other) const {
    return security_id_ == other.security_id_
        && match_event_indicator_ == other.match_event_indicator_
        && md_update_action_ == other.md_update_action_
        && imbalance_condition_ == other.imbalance_condition_
        && md_entry_size_optional_ == other.md_entry_size_optional_
        && md_entry_timestamp_ == other.md_entry_timestamp_
        && rpt_seq_ == other.rpt_seq_;
}

bool AuctionImbalanceMessage::operator!=(const AuctionImbalanceMessage& other) const {
    return !(*this == other);
}

} // namespace b3::b3derivatives::binaryumdf::sbe::v2_1
