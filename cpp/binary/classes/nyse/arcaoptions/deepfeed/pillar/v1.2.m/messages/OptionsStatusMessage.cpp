// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: messages/OptionsStatusMessage.cpp
#include "OptionsStatusMessage.hpp"

#include "../common/Print.hpp"
#include "../common/Wire.hpp"
#include "../Visitor.hpp"

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {

OptionsStatusMessage::OptionsStatusMessage(std::chrono::seconds source_time, std::chrono::nanoseconds source_time_ns, std::uint32_t series_index, std::uint32_t series_seq_num, SeriesStatus series_status, OptionsStatusMarketState options_status_market_state, OptionsStatusHaltCondition options_status_halt_condition)
  : source_time_(source_time), source_time_ns_(source_time_ns), series_index_(series_index), series_seq_num_(series_seq_num), series_status_(series_status), options_status_market_state_(options_status_market_state), options_status_halt_condition_(options_status_halt_condition) {}

std::chrono::seconds OptionsStatusMessage::source_time() const { return source_time_; }
void OptionsStatusMessage::set_source_time(std::chrono::seconds value) { source_time_ = value; }

std::chrono::nanoseconds OptionsStatusMessage::source_time_ns() const { return source_time_ns_; }
void OptionsStatusMessage::set_source_time_ns(std::chrono::nanoseconds value) { source_time_ns_ = value; }

std::uint32_t OptionsStatusMessage::series_index() const { return series_index_; }
void OptionsStatusMessage::set_series_index(std::uint32_t value) { series_index_ = value; }

std::uint32_t OptionsStatusMessage::series_seq_num() const { return series_seq_num_; }
void OptionsStatusMessage::set_series_seq_num(std::uint32_t value) { series_seq_num_ = value; }

SeriesStatus OptionsStatusMessage::series_status() const { return series_status_; }
void OptionsStatusMessage::set_series_status(SeriesStatus value) { series_status_ = value; }

OptionsStatusMarketState OptionsStatusMessage::options_status_market_state() const { return options_status_market_state_; }
void OptionsStatusMessage::set_options_status_market_state(OptionsStatusMarketState value) { options_status_market_state_ = value; }

OptionsStatusHaltCondition OptionsStatusMessage::options_status_halt_condition() const { return options_status_halt_condition_; }
void OptionsStatusMessage::set_options_status_halt_condition(OptionsStatusHaltCondition value) { options_status_halt_condition_ = value; }

MessageCode OptionsStatusMessage::type() const { return message_type; }

std::string_view OptionsStatusMessage::name() const { return "Options Status Message"; }

std::size_t OptionsStatusMessage::decode(const std::byte* data, std::size_t length) {
    std::size_t offset = 0;
    wire::require("OptionsStatusMessage", wire_size, length);

    source_time_ = std::chrono::seconds(static_cast<std::int64_t>(wire::read_u32_le(data + offset)));
    offset += 4;

    source_time_ns_ = std::chrono::nanoseconds(static_cast<std::int64_t>(wire::read_u32_le(data + offset)));
    offset += 4;

    series_index_ = wire::read_u32_le(data + offset);
    offset += 4;

    series_seq_num_ = wire::read_u32_le(data + offset);
    offset += 4;

    series_status_ = static_cast<SeriesStatus>(wire::read_char(data + offset));
    offset += 1;

    options_status_market_state_ = static_cast<OptionsStatusMarketState>(wire::read_char(data + offset));
    offset += 1;

    options_status_halt_condition_ = static_cast<OptionsStatusHaltCondition>(wire::read_char(data + offset));
    offset += 1;

    return offset;
}

std::size_t OptionsStatusMessage::encode(std::byte* data, std::size_t capacity) const {
    std::size_t offset = 0;
    wire::require_capacity("OptionsStatusMessage", wire_size, capacity);

    wire::write_u32_le(data + offset, static_cast<std::uint32_t>(source_time_.count()));
    offset += 4;

    wire::write_u32_le(data + offset, static_cast<std::uint32_t>(source_time_ns_.count()));
    offset += 4;

    wire::write_u32_le(data + offset, static_cast<std::uint32_t>(series_index_));
    offset += 4;

    wire::write_u32_le(data + offset, static_cast<std::uint32_t>(series_seq_num_));
    offset += 4;

    wire::write_char(data + offset, static_cast<char>(series_status_));
    offset += 1;

    wire::write_char(data + offset, static_cast<char>(options_status_market_state_));
    offset += 1;

    wire::write_char(data + offset, static_cast<char>(options_status_halt_condition_));
    offset += 1;

    return offset;
}

std::size_t OptionsStatusMessage::encoded_size() const {
    return wire_size;
}

void OptionsStatusMessage::accept(Visitor& visitor) const {
    visitor.visit(*this);
}

std::unique_ptr<Message> OptionsStatusMessage::clone() const {
    return std::make_unique<OptionsStatusMessage>(*this);
}

void OptionsStatusMessage::print(std::ostream& out) const {
    out << "OptionsStatusMessage{";
    out << "source_time=";
    out << source_time_.count();
    out << ", source_time_ns=";
    out << source_time_ns_.count();
    out << ", series_index=";
    out << series_index_;
    out << ", series_seq_num=";
    out << series_seq_num_;
    out << ", series_status=";
    out << series_status_;
    out << ", options_status_market_state=";
    out << options_status_market_state_;
    out << ", options_status_halt_condition=";
    out << options_status_halt_condition_;
    out << '}';
}

bool OptionsStatusMessage::equals(const Message& other) const {
    const auto* that = dynamic_cast<const OptionsStatusMessage*>(&other);
    return that != nullptr && *this == *that;
}

bool OptionsStatusMessage::operator==(const OptionsStatusMessage& other) const {
    return source_time_ == other.source_time_
        && source_time_ns_ == other.source_time_ns_
        && series_index_ == other.series_index_
        && series_seq_num_ == other.series_seq_num_
        && series_status_ == other.series_status_
        && options_status_market_state_ == other.options_status_market_state_
        && options_status_halt_condition_ == other.options_status_halt_condition_;
}

bool OptionsStatusMessage::operator!=(const OptionsStatusMessage& other) const {
    return !(*this == other);
}

} // namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m
