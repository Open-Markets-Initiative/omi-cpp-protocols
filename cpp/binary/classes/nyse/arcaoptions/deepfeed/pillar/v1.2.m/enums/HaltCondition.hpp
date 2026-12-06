// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: enums/HaltCondition.hpp
#pragma once

#include <cstdint>
#include <ostream>
#include <string_view>

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {

// Halt condition.
enum class HaltCondition : char {
    SecurityNotDelayedhalted = '~',                                 // Security Not Delayedhalted
    NewsReleased = 'D',                                             // News Released
    OrderImbalance = 'I',                                           // Order Imbalance
    NewsPending = 'P',                                              // News Pending
    LuldPause = 'M',                                                // Luld Pause
    EquipmentChangeover = 'X',                                      // Equipment Changeover
    SipOutageMaterialSipLatencyOrExtraordinaryMarketActivity = 'A', // Sip Outage Material Sip Latency Or Extraordinary Market Activity
    RegulatoryConcern = 'C',                                        // Regulatory Concern
    MergerEffective = 'E',                                          // Merger Effective
    EtfIivEtfComponentsPricesNotAvailable = 'F',                    // ETF IIV / ETF Components Prices Not Available
    CorporateAction = 'N',                                          // Corporate Action
    NewSecurityOffering = 'O',                                      // New Security Offering
    PrimaryListingExchangeDiscretionaryHalt = 'V',                  // Primary Listing Exchange Discretionary Halt
    SuspendOperationalHalt = '6',                                   // Suspend Operational Halt
    MarketWideCircuitBreakerHaltLevel1 = '1',                       // Market Wide Circuit Breaker Halt Level 1
    MarketWideCircuitBreakerHaltLevel2 = '2',                       // Market Wide Circuit Breaker Halt Level 2
    MarketWideCircuitBreakerHaltLevel3 = '3',                       // Market Wide Circuit Breaker Halt Level 3
};

// The documented name of a code, or empty for one the specification does not list
std::string_view to_string(HaltCondition value);

// The documented name, or the raw code when there is none
std::ostream& operator<<(std::ostream& out, HaltCondition value);

} // namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m
