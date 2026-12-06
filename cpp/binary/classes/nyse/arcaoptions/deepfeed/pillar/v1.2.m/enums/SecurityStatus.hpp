// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: enums/SecurityStatus.hpp
#pragma once

#include <cstdint>
#include <ostream>
#include <string_view>

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {

// The new status that this security is transitioning to.
enum class SecurityStatus : char {
    TradingHalt = '4',                       // Trading Halt
    Resume = '5',                            // Resume
    SuspendOperationalHalt = '6',            // Suspend Operational Halt
    CorePreOpeningEthEligibleOnly = '7',     // Core Pre Opening Eth Eligible Only
    ShortSaleRestrictionActivatedDay1 = 'A', // Short Sale Restriction Activated Day 1
    ShortSaleRestrictionContinuedDay2 = 'C', // Short Sale Restriction Continued Day 2
    ShortSaleRestrictionDeactivated = 'D',   // Short Sale Restriction Deactivated
    PreOpening = 'P',                        // Pre Opening
    BeginAcceptingOrders = 'B',              // Begin Accepting Orders
    EarlySession = 'E',                      // Early Session
    CoreSession = 'O',                       // Core Session
    LateSession = 'L',                       // Late Session
    Closed = 'X',                            // Closed
    HaltResumePriceIndication = 'I',         // Halt Resume Price Indication
    PreOpeningPriceIndication = 'G',         // Pre Opening Price Indication
};

// The documented name of a code, or empty for one the specification does not list
std::string_view to_string(SecurityStatus value);

// The documented name, or the raw code when there is none
std::ostream& operator<<(std::ostream& out, SecurityStatus value);

} // namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m
