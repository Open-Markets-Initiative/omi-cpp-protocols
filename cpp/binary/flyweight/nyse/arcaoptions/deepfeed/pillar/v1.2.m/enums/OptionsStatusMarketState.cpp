// Nyse.ArcaOptions.DeepFeed.Pillar.v1.2.m: enums/OptionsStatusMarketState.cpp
#include "OptionsStatusMarketState.hpp"

namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m {

std::string_view to_string(OptionsStatusMarketState value) {
    switch (value) {
        case OptionsStatusMarketState::PreOpening: return "Pre Opening";
        case OptionsStatusMarketState::CoreSession: return "Core Session";
        case OptionsStatusMarketState::Closed: return "Closed";
        case OptionsStatusMarketState::EarlySessionEthEligibleOnly: return "Early Session Eth Eligible Only";
        case OptionsStatusMarketState::LateSessionEthEligibleOnly: return "Late Session Eth Eligible Only";
        default: return {};
    }
}

std::ostream& operator<<(std::ostream& out, OptionsStatusMarketState value) {
    const auto name = to_string(value);
    if (!name.empty()) { return out << name; }
    return out << '\'' << static_cast<char>(value) << '\'';
}

} // namespace nyse::arcaoptions::deepfeed::pillar::v1_2_m
