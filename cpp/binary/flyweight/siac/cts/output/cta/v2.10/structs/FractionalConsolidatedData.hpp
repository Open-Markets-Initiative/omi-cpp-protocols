// Siac.Cts.Output.Cta.v2.10: structs/FractionalConsolidatedData.hpp
#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <ostream>
#include <span>

#include "../common/Wire.hpp"
#include "../common/Print.hpp"
#include "../common/View.hpp"
#include "../enums/LastParticipantId.hpp"
#include "../common/Decimal.hpp"
#include "../enums/Tick.hpp"

namespace siac::cts::output::cta::v2_10 {

// Fractional Consolidated Data
class FractionalConsolidatedData {
  public:
    static constexpr const char* name = "FractionalConsolidatedData";

    // the bytes it reads, which it does not own: they must outlive it
    explicit FractionalConsolidatedData(std::span<const std::byte> bytes) noexcept : bytes_{ bytes } {}

    std::span<const std::byte> bytes() const noexcept { return bytes_; }

    // the bytes every FractionalConsolidatedData has, which a reader checks before it views them
    static constexpr std::size_t minimum_size = 38;
    static constexpr std::size_t fixed_size = 38;
    std::size_t encoded_size() const { return 38; }

    std::optional<std::chrono::seconds> previous_close_price_date() const { return wire::nullable_duration<std::chrono::seconds>(wire::read_u32_be(at(0)), static_cast<std::uint32_t>(0ULL)); }

    LastParticipantId last_participant_id() const { return static_cast<LastParticipantId>(wire::read_char(at(4))); }

    Decimal last_price() const { return Decimal(static_cast<std::int64_t>(wire::read_u64_be(at(5))), -6); }

    Decimal high_price() const { return Decimal(static_cast<std::int64_t>(wire::read_u64_be(at(13))), -6); }

    Decimal low_price() const { return Decimal(static_cast<std::int64_t>(wire::read_u64_be(at(21))), -6); }

    Decimal fractional_total_volume() const { return Decimal(static_cast<std::int64_t>(wire::read_u64_be(at(29))), -6); }

    Tick tick() const { return static_cast<Tick>(wire::read_char(at(37))); }

    void print(std::ostream& out) const {
        out << "FractionalConsolidatedData{";
        out << "previous_close_price_date=";
        print::optional_duration(out, previous_close_price_date());
        out << ", last_participant_id=";
        out << last_participant_id();
        out << ", last_price=";
        out << last_price();
        out << ", high_price=";
        out << high_price();
        out << ", low_price=";
        out << low_price();
        out << ", fractional_total_volume=";
        out << fractional_total_volume();
        out << ", tick=";
        out << tick();
        out << '}';
    }

  private:
    const std::byte* at(std::size_t offset) const noexcept { return bytes_.data() + offset; }

    std::span<const std::byte> bytes_;
};

inline std::ostream& operator<<(std::ostream& out, const FractionalConsolidatedData& value) {
    value.print(out);
    return out;
}

} // namespace siac::cts::output::cta::v2_10
