// Nasdaq.NomOptions.Itto.Itch.v4.0.2025: session/messages/LogoutRequestPacket.hpp
#pragma once

namespace nasdaq::nomoptions::itto::itch::v4_0_2025 {

// Logout Request Packet
struct LogoutRequestPacket {

    static constexpr auto name = "Logout Request Packet";

    // selected when ClientPacketType == 'O'
    static constexpr auto field = "ClientPacketType";
    static constexpr char value = 'O';

    // action properties
    static constexpr auto session = "Logout";
    static constexpr auto origin = "Client";
};

}
