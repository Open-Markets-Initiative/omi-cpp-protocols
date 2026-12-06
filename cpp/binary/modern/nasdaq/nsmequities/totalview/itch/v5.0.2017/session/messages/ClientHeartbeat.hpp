// Nasdaq.NsmEquities.TotalView.Itch.v5.0.2017: session/messages/ClientHeartbeat.hpp
#pragma once

namespace nasdaq::nsmequities::totalview::itch::v5_0_2017 {

// Client Heartbeat
struct ClientHeartbeat {

    static constexpr auto name = "Client Heartbeat";

    // selected when ClientPacketType == 'R'
    static constexpr auto field = "ClientPacketType";
    static constexpr char value = 'R';

    // action properties
    static constexpr auto session = "Heartbeat";
    static constexpr auto origin = "Client";
};

}
