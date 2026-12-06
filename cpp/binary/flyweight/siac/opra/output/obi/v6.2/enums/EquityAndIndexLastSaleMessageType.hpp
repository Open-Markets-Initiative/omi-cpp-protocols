// Siac.Opra.Output.Obi.v6.2: enums/EquityAndIndexLastSaleMessageType.hpp
#pragma once

#include <cstdint>
#include <ostream>
#include <string_view>

namespace siac::opra::output::obi::v6_2 {

// Message type
enum class EquityAndIndexLastSaleMessageType : char {
    Canc = 'A', // Canc
    Oseq = 'B', // Oseq
    Cncl = 'C', // Cncl
    Late = 'D', // Late
    Cnco = 'E', // Cnco
    Open = 'F', // Open
    Cnol = 'G', // Cnol
    Opnl = 'H', // Opnl
    Auto = 'I', // Auto
    Reop = 'J', // Reop
    Isoi = 'S', // Isoi
    Slan = 'a', // Slan
    Slai = 'b', // Slai
    Slcn = 'c', // Slcn
    Scli = 'd', // Scli
    Slft = 'e', // Slft
    Mlet = 'f', // Mlet
    Mlat = 'g', // Mlat
    Mlct = 'h', // Mlct
    Mlft = 'i', // Mlft
    Mesl = 'j', // Mesl
    Tlat = 'k', // Tlat
    Masl = 'l', // Masl
    Mfsl = 'm', // Mfsl
    Tlet = 'n', // Tlet
    Tlct = 'o', // Tlct
    Tlft = 'p', // Tlft
    Tesl = 'q', // Tesl
    Tasl = 'r', // Tasl
    Tfsl = 's', // Tfsl
    Cbmo = 't', // Cbmo
    Mctp = 'u', // Mctp
    Exht = 'v', // Exht
};

// The documented name of a code, or empty for one the specification does not list
std::string_view to_string(EquityAndIndexLastSaleMessageType value);

// The documented name, or the raw code when there is none
std::ostream& operator<<(std::ostream& out, EquityAndIndexLastSaleMessageType value);

} // namespace siac::opra::output::obi::v6_2
