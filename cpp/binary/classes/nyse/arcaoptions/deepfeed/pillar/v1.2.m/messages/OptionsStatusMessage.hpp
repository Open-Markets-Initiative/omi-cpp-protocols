// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: messages/OptionsStatusMessage.hpp
#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <ostream>
#include <string_view>

#include "../enums/OptionsStatusHaltCondition.hpp"
#include "../enums/OptionsStatusMarketState.hpp"
#include "../enums/SeriesStatus.hpp"
#include "../messages/Message.hpp"

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {

class Visitor;

// Informs clients of changes in the status of a specific option outright series and complex
// series, such as Trading Halts.
class OptionsStatusMessage : public Message {
  public:
    // The code that selects this message
    static constexpr MessageCode message_type = MessageType::OptionsStatusMessage;
    // Bytes of this message on the wire
    static constexpr std::size_t wire_size = 19;

    OptionsStatusMessage() = default;
    OptionsStatusMessage(std::chrono::seconds source_time, std::chrono::nanoseconds source_time_ns, std::uint32_t series_index, std::uint32_t series_seq_num, SeriesStatus series_status, OptionsStatusMarketState options_status_market_state, OptionsStatusHaltCondition options_status_halt_condition);

    // Source Time: The time when this msg was generated in the order book, in seconds since
    // Jan 1, 1970 00:00:00 UTC.
    std::chrono::seconds source_time() const;
    void set_source_time(std::chrono::seconds value);

    // Source Time Ns: The nanosecond offset (UTC Time) from the Time Reference message.
    std::chrono::nanoseconds source_time_ns() const;
    void set_source_time_ns(std::chrono::nanoseconds value);

    // Series Index: The unique ID of this series within this market.
    std::uint32_t series_index() const;
    void set_series_index(std::uint32_t value);

    // Series Seq Num: The sequence number of this message in the set of all messages for this
    // series
    std::uint32_t series_seq_num() const;
    void set_series_seq_num(std::uint32_t value);

    // Series Status: The new status that this series is transitioning to.
    SeriesStatus series_status() const;
    void set_series_status(SeriesStatus value);

    // Options Status Market State: The current Market State.
    OptionsStatusMarketState options_status_market_state() const;
    void set_options_status_market_state(OptionsStatusMarketState value);

    // Options Status Halt Condition: Halt condition for option series.
    OptionsStatusHaltCondition options_status_halt_condition() const;
    void set_options_status_halt_condition(OptionsStatusHaltCondition value);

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

    bool operator==(const OptionsStatusMessage& other) const;
    bool operator!=(const OptionsStatusMessage& other) const;

  private:
    std::chrono::seconds source_time_{};
    std::chrono::nanoseconds source_time_ns_{};
    std::uint32_t series_index_{};
    std::uint32_t series_seq_num_{};
    SeriesStatus series_status_{};
    OptionsStatusMarketState options_status_market_state_{};
    OptionsStatusHaltCondition options_status_halt_condition_{};
};

} // namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m
