// Iex.IexEquities.DeepPlus.IexTp.v1.05: packets/Heartbeat.hpp
#pragma once

#include <cstdint>

namespace iex::iexequities::deepplus::iextp::v1_05 {

// Heartbeat
struct heartbeat {

    static constexpr auto name = "Heartbeat";

    // selected when message_count == 0
    static constexpr auto field = "message_count";
    static constexpr std::uint16_t value = 0;

    // action properties
    static constexpr auto session = "Heartbeat";
    static constexpr auto origin = "Exchange";
};

}
