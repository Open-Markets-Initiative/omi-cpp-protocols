// Nasdaq.NordicEquities.TotalView.Itch.v3.04.X: session/messages/Heartbeat.hpp
#pragma once

#include <cstdint>

namespace nasdaq::nordicequities::totalview::itch::v3_04_x {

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
