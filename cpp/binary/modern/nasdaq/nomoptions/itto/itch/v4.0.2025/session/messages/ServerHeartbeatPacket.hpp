// Nasdaq.NomOptions.Itto.Itch.v4.0.2025: session/messages/ServerHeartbeatPacket.hpp
#pragma once

namespace nasdaq::nomoptions::itto::itch::v4_0_2025 {

// Server Heartbeat Packet
struct ServerHeartbeatPacket {

    static constexpr auto name = "Server Heartbeat Packet";

    // selected when ServerPacketType == 'H'
    static constexpr auto field = "ServerPacketType";
    static constexpr char value = 'H';

    // action properties
    static constexpr auto session = "Heartbeat";
    static constexpr auto origin = "Exchange";
};

}
