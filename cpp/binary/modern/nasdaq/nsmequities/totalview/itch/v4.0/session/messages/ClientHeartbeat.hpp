// Nasdaq.NsmEquities.TotalView.Itch.v4.0: session/messages/ClientHeartbeat.hpp
#pragma once

namespace nasdaq::nsmequities::totalview::itch::v4_0 {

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
