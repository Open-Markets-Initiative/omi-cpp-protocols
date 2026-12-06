// Nasdaq.NomOptions.Itto.Itch.v4.0.2025: session/messages/EndOfSessionPacket.hpp
#pragma once

namespace nasdaq::nomoptions::itto::itch::v4_0_2025 {

// End Of Session Packet
struct EndOfSessionPacket {

    static constexpr auto name = "End Of Session Packet";

    // selected when ServerPacketType == 'Z'
    static constexpr auto field = "ServerPacketType";
    static constexpr char value = 'Z';

    // action properties
    static constexpr auto session = "End";
    static constexpr auto origin = "Exchange";
};

}
