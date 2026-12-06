// Asx.AsxDerivatives.Ntp.Itch.v1.05: session/messages/Heartbeat.hpp
#pragma once

#include <cstdint>

namespace asx::asxderivatives::ntp::itch::v1_05 {

// Heartbeat
struct Heartbeat {

    static constexpr auto name = "Heartbeat";

    // selected when MessageCount == 0
    static constexpr auto field = "MessageCount";
    static constexpr std::uint16_t value = 0;

    // action properties
    static constexpr auto session = "Heartbeat";
    static constexpr auto origin = "Exchange";
};

}
