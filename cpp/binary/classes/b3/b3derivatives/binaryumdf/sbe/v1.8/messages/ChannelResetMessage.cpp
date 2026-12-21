// B3.B3Derivatives.BinaryUmdf.Sbe.v1.8: messages/ChannelResetMessage.cpp
#include "ChannelResetMessage.hpp"

#include "../common/Print.hpp"
#include "../common/Wire.hpp"
#include "../Visitor.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_8 {

ChannelResetMessage::ChannelResetMessage(const MatchEventIndicator& match_event_indicator, const std::array<std::byte, 3>& offset_1_padding_3, std::optional<std::chrono::nanoseconds> md_entry_timestamp)
  : match_event_indicator_(match_event_indicator), offset_1_padding_3_(offset_1_padding_3), md_entry_timestamp_(md_entry_timestamp) {}

const MatchEventIndicator& ChannelResetMessage::match_event_indicator() const { return match_event_indicator_; }
MatchEventIndicator& ChannelResetMessage::match_event_indicator() { return match_event_indicator_; }
void ChannelResetMessage::set_match_event_indicator(const MatchEventIndicator& value) { match_event_indicator_ = value; }

const std::array<std::byte, 3>& ChannelResetMessage::offset_1_padding_3() const { return offset_1_padding_3_; }
std::array<std::byte, 3>& ChannelResetMessage::offset_1_padding_3() { return offset_1_padding_3_; }
void ChannelResetMessage::set_offset_1_padding_3(const std::array<std::byte, 3>& value) { offset_1_padding_3_ = value; }

std::optional<std::chrono::nanoseconds> ChannelResetMessage::md_entry_timestamp() const { return md_entry_timestamp_; }
void ChannelResetMessage::set_md_entry_timestamp(std::optional<std::chrono::nanoseconds> value) { md_entry_timestamp_ = value; }

MessageCode ChannelResetMessage::type() const { return message_type; }

std::string_view ChannelResetMessage::name() const { return "Channel Reset Message"; }

std::size_t ChannelResetMessage::decode(const std::byte* data, std::size_t length) {
    std::size_t offset = 0;
    wire::require("ChannelResetMessage", wire_size, length);

    offset += match_event_indicator_.decode(data + offset, length - offset);

    wire::read_bytes(data + offset, offset_1_padding_3_.data(), 3);
    offset += 3;

    md_entry_timestamp_ = wire::nullable_duration<std::chrono::nanoseconds>(wire::read_u64_le(data + offset), static_cast<std::uint64_t>(0ULL));
    offset += 8;

    return offset;
}

std::size_t ChannelResetMessage::encode(std::byte* data, std::size_t capacity) const {
    std::size_t offset = 0;
    wire::require_capacity("ChannelResetMessage", wire_size, capacity);

    offset += match_event_indicator_.encode(data + offset, capacity - offset);

    wire::write_bytes(data + offset, offset_1_padding_3_.data(), 3);
    offset += 3;

    wire::write_u64_le(data + offset, md_entry_timestamp_ ? static_cast<std::uint64_t>(md_entry_timestamp_->count()) : static_cast<std::uint64_t>(0ULL));
    offset += 8;

    return offset;
}

std::size_t ChannelResetMessage::encoded_size() const {
    return wire_size;
}

void ChannelResetMessage::accept(Visitor& visitor) const {
    visitor.visit(*this);
}

std::unique_ptr<Message> ChannelResetMessage::clone() const {
    return std::make_unique<ChannelResetMessage>(*this);
}

void ChannelResetMessage::print(std::ostream& out) const {
    out << "ChannelResetMessage{";
    out << "match_event_indicator=";
    match_event_indicator_.print(out);
    out << ", offset_1_padding_3=";
    print::hex(out, offset_1_padding_3_.data(), offset_1_padding_3_.size());
    out << ", md_entry_timestamp=";
    print::optional_duration(out, md_entry_timestamp_);
    out << '}';
}

bool ChannelResetMessage::equals(const Message& other) const {
    const auto* that = dynamic_cast<const ChannelResetMessage*>(&other);
    return that != nullptr && *this == *that;
}

bool ChannelResetMessage::operator==(const ChannelResetMessage& other) const {
    return match_event_indicator_ == other.match_event_indicator_
        && offset_1_padding_3_ == other.offset_1_padding_3_
        && md_entry_timestamp_ == other.md_entry_timestamp_;
}

bool ChannelResetMessage::operator!=(const ChannelResetMessage& other) const {
    return !(*this == other);
}

} // namespace b3::b3derivatives::binaryumdf::sbe::v1_8
