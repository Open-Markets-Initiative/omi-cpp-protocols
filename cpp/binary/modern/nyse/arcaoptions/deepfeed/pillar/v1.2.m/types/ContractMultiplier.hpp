// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: types/ContractMultiplier.hpp
#pragma once

#include <cstddef>
#include <cstdint>

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {

// Number of Underlying shares per option contract. NYSE Options Select - for intraday added series, this field will be zeroed out.
struct ContractMultiplier {

    static constexpr const char* name = "Contract Multiplier";
    static constexpr std::size_t size =  2;
    using type = std::uint16_t;

    // default constructor
    constexpr ContractMultiplier()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit ContractMultiplier(const std::uint16_t value)
     : value{ value } {}

    // get value of ContractMultiplier field
    [[nodiscard]] std::uint16_t get() const {
        return value;
    }

  protected:
    std::uint16_t value;
};
}
