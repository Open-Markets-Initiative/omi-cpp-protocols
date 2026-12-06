// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: enums/OptionsStatusMarketState.hpp
#pragma once

#include <cstdint>
#include <ostream>
#include <string_view>

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {

// The current Market State.
enum class OptionsStatusMarketState : char {
    PreOpening = 'P',                  // Pre Opening
    CoreSession = 'O',                 // Core Session
    Closed = 'X',                      // Closed
    EarlySessionEthEligibleOnly = 'E', // Early Session Eth Eligible Only
    LateSessionEthEligibleOnly = 'L',  // Late Session Eth Eligible Only
};

// The documented name of a code, or empty for one the specification does not list
std::string_view to_string(OptionsStatusMarketState value);

// The documented name, or the raw code when there is none
std::ostream& operator<<(std::ostream& out, OptionsStatusMarketState value);

} // namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m
