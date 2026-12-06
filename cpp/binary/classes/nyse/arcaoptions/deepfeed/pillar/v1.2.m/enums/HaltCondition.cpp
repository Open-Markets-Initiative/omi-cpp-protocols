// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: enums/HaltCondition.cpp
#include "HaltCondition.hpp"

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {

std::string_view to_string(HaltCondition value) {
    switch (value) {
        case HaltCondition::SecurityNotDelayedhalted: return "Security Not Delayedhalted";
        case HaltCondition::NewsReleased: return "News Released";
        case HaltCondition::OrderImbalance: return "Order Imbalance";
        case HaltCondition::NewsPending: return "News Pending";
        case HaltCondition::LuldPause: return "Luld Pause";
        case HaltCondition::EquipmentChangeover: return "Equipment Changeover";
        case HaltCondition::SipOutageMaterialSipLatencyOrExtraordinaryMarketActivity: return "Sip Outage Material Sip Latency Or Extraordinary Market Activity";
        case HaltCondition::RegulatoryConcern: return "Regulatory Concern";
        case HaltCondition::MergerEffective: return "Merger Effective";
        case HaltCondition::EtfIivEtfComponentsPricesNotAvailable: return "ETF IIV / ETF Components Prices Not Available";
        case HaltCondition::CorporateAction: return "Corporate Action";
        case HaltCondition::NewSecurityOffering: return "New Security Offering";
        case HaltCondition::PrimaryListingExchangeDiscretionaryHalt: return "Primary Listing Exchange Discretionary Halt";
        case HaltCondition::SuspendOperationalHalt: return "Suspend Operational Halt";
        case HaltCondition::MarketWideCircuitBreakerHaltLevel1: return "Market Wide Circuit Breaker Halt Level 1";
        case HaltCondition::MarketWideCircuitBreakerHaltLevel2: return "Market Wide Circuit Breaker Halt Level 2";
        case HaltCondition::MarketWideCircuitBreakerHaltLevel3: return "Market Wide Circuit Breaker Halt Level 3";
        default: return {};
    }
}

std::ostream& operator<<(std::ostream& out, HaltCondition value) {
    const auto name = to_string(value);
    if (!name.empty()) { return out << name; }
    return out << '\'' << static_cast<char>(value) << '\'';
}

} // namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m
