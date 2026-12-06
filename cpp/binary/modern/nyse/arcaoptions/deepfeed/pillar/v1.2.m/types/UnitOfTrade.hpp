// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: types/UnitOfTrade.hpp
#pragma once

#include <cstddef>
#include <cstdint>

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {

// The Unit of Trade in shares for this security on the Pillar equity markets. Valid values are 1, 10, 50 and 100. Only populated for the Top and Deep feeds, not for the Complex feed.
struct UnitOfTrade {

    static constexpr const char* name = "Unit Of Trade";
    static constexpr std::size_t size =  2;
    using type = std::uint16_t;

    // default constructor
    constexpr UnitOfTrade()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit UnitOfTrade(const std::uint16_t value)
     : value{ value } {}

    // get value of UnitOfTrade field
    [[nodiscard]] std::uint16_t get() const {
        return value;
    }

  protected:
    std::uint16_t value;
};
}
