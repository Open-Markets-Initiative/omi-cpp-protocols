// Nyse.NationalEquities.Bbo.Pillar.v2.5.d: session/messages/Heartbeat.hpp
#pragma once

#include <cstdint>

namespace nyse::nationalequities::bbo::pillar::v2_5_d {

// Heartbeat
struct Heartbeat {

    static constexpr auto name = "Heartbeat";

    // selected when DeliveryFlag == 1
    static constexpr auto field = "DeliveryFlag";
    static constexpr std::uint8_t value = 1;

    // action properties
    static constexpr auto session = "Heartbeat";
    static constexpr auto origin = "Exchange";
};

}
