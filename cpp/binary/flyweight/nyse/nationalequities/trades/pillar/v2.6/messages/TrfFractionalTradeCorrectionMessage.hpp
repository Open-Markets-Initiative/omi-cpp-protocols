// Nyse.NationalEquities.Trades.Pillar.v2.6: messages/TrfFractionalTradeCorrectionMessage.hpp
#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <ostream>
#include <span>

#include "../common/Wire.hpp"
#include "../common/Print.hpp"
#include "../common/View.hpp"
#include "../enums/TradeCond1.hpp"
#include "../enums/TradeCond2.hpp"
#include "../enums/TradeCond3.hpp"
#include "../enums/TradeCond4.hpp"

namespace nyse::nationalequities::trades::pillar::v2_6 {

// TRF Fractional Trade Correction Message. New message effective 1/12/26.
class TrfFractionalTradeCorrectionMessage {
  public:
    static constexpr const char* name = "TrfFractionalTradeCorrectionMessage";

    // the bytes it reads, which it does not own: they must outlive it
    explicit TrfFractionalTradeCorrectionMessage(std::span<const std::byte> bytes) noexcept : bytes_{ bytes } {}

    std::span<const std::byte> bytes() const noexcept { return bytes_; }

    // the bytes every TrfFractionalTradeCorrectionMessage has, which a reader checks before it views them
    static constexpr std::size_t minimum_size = 48;
    static constexpr std::size_t fixed_size = 48;
    std::size_t encoded_size() const { return 48; }

    std::chrono::seconds source_time() const { return std::chrono::seconds(static_cast<std::int64_t>(wire::read_u32_le(at(0)))); }

    std::chrono::nanoseconds source_time_ns() const { return std::chrono::nanoseconds(static_cast<std::int64_t>(wire::read_u32_le(at(4)))); }

    std::uint32_t symbol_index() const { return wire::read_u32_le(at(8)); }

    std::uint32_t symbol_seq_num() const { return wire::read_u32_le(at(12)); }

    std::uint32_t original_trade_id() const { return wire::read_u32_le(at(16)); }

    std::uint32_t trade_id() const { return wire::read_u32_le(at(20)); }

    std::int32_t price() const { return wire::read_i32_le(at(24)); }

    std::uint64_t fractional_volume() const { return wire::read_u64_le(at(28)); }

    TradeCond1 trade_cond_1() const { return static_cast<TradeCond1>(wire::read_char(at(36))); }

    TradeCond2 trade_cond_2() const { return static_cast<TradeCond2>(wire::read_char(at(37))); }

    TradeCond3 trade_cond_3() const { return static_cast<TradeCond3>(wire::read_char(at(38))); }

    TradeCond4 trade_cond_4() const { return static_cast<TradeCond4>(wire::read_char(at(39))); }

    std::chrono::seconds exec_day_time() const { return std::chrono::seconds(static_cast<std::int64_t>(wire::read_u32_le(at(40)))); }

    std::uint32_t exec_day_time_ns() const { return wire::read_u32_le(at(44)); }

    void print(std::ostream& out) const {
        out << "TrfFractionalTradeCorrectionMessage{";
        out << "source_time=";
        out << source_time().count();
        out << ", source_time_ns=";
        out << source_time_ns().count();
        out << ", symbol_index=";
        out << symbol_index();
        out << ", symbol_seq_num=";
        out << symbol_seq_num();
        out << ", original_trade_id=";
        out << original_trade_id();
        out << ", trade_id=";
        out << trade_id();
        out << ", price=";
        out << price();
        out << ", fractional_volume=";
        out << fractional_volume();
        out << ", trade_cond_1=";
        out << trade_cond_1();
        out << ", trade_cond_2=";
        out << trade_cond_2();
        out << ", trade_cond_3=";
        out << trade_cond_3();
        out << ", trade_cond_4=";
        out << trade_cond_4();
        out << ", exec_day_time=";
        out << exec_day_time().count();
        out << ", exec_day_time_ns=";
        out << exec_day_time_ns();
        out << '}';
    }

  private:
    const std::byte* at(std::size_t offset) const noexcept { return bytes_.data() + offset; }

    std::span<const std::byte> bytes_;
};

inline std::ostream& operator<<(std::ostream& out, const TrfFractionalTradeCorrectionMessage& value) {
    value.print(out);
    return out;
}

} // namespace nyse::nationalequities::trades::pillar::v2_6
