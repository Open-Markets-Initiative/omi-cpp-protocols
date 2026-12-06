// Nasdaq.NsmEquities.TotalView.Itch.v5.0.2017: session/messages/LogoutRequest.hpp
#pragma once

namespace nasdaq::nsmequities::totalview::itch::v5_0_2017 {

// Logout Request
struct LogoutRequest {

    static constexpr auto name = "Logout Request";

    // selected when ClientPacketType == 'O'
    static constexpr auto field = "ClientPacketType";
    static constexpr char value = 'O';

    // action properties
    static constexpr auto session = "Logout";
    static constexpr auto origin = "Client";
};

}
