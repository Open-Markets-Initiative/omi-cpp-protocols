// Siac.Opra.Output.Obi.v6.2: enums/EquityAndIndexLastSaleMessageType.cpp
#include "EquityAndIndexLastSaleMessageType.hpp"

namespace siac::opra::output::obi::v6_2 {

std::string_view to_string(EquityAndIndexLastSaleMessageType value) {
    switch (value) {
        case EquityAndIndexLastSaleMessageType::Canc: return "Canc";
        case EquityAndIndexLastSaleMessageType::Oseq: return "Oseq";
        case EquityAndIndexLastSaleMessageType::Cncl: return "Cncl";
        case EquityAndIndexLastSaleMessageType::Late: return "Late";
        case EquityAndIndexLastSaleMessageType::Cnco: return "Cnco";
        case EquityAndIndexLastSaleMessageType::Open: return "Open";
        case EquityAndIndexLastSaleMessageType::Cnol: return "Cnol";
        case EquityAndIndexLastSaleMessageType::Opnl: return "Opnl";
        case EquityAndIndexLastSaleMessageType::Auto: return "Auto";
        case EquityAndIndexLastSaleMessageType::Reop: return "Reop";
        case EquityAndIndexLastSaleMessageType::Isoi: return "Isoi";
        case EquityAndIndexLastSaleMessageType::Slan: return "Slan";
        case EquityAndIndexLastSaleMessageType::Slai: return "Slai";
        case EquityAndIndexLastSaleMessageType::Slcn: return "Slcn";
        case EquityAndIndexLastSaleMessageType::Scli: return "Scli";
        case EquityAndIndexLastSaleMessageType::Slft: return "Slft";
        case EquityAndIndexLastSaleMessageType::Mlet: return "Mlet";
        case EquityAndIndexLastSaleMessageType::Mlat: return "Mlat";
        case EquityAndIndexLastSaleMessageType::Mlct: return "Mlct";
        case EquityAndIndexLastSaleMessageType::Mlft: return "Mlft";
        case EquityAndIndexLastSaleMessageType::Mesl: return "Mesl";
        case EquityAndIndexLastSaleMessageType::Tlat: return "Tlat";
        case EquityAndIndexLastSaleMessageType::Masl: return "Masl";
        case EquityAndIndexLastSaleMessageType::Mfsl: return "Mfsl";
        case EquityAndIndexLastSaleMessageType::Tlet: return "Tlet";
        case EquityAndIndexLastSaleMessageType::Tlct: return "Tlct";
        case EquityAndIndexLastSaleMessageType::Tlft: return "Tlft";
        case EquityAndIndexLastSaleMessageType::Tesl: return "Tesl";
        case EquityAndIndexLastSaleMessageType::Tasl: return "Tasl";
        case EquityAndIndexLastSaleMessageType::Tfsl: return "Tfsl";
        case EquityAndIndexLastSaleMessageType::Cbmo: return "Cbmo";
        case EquityAndIndexLastSaleMessageType::Mctp: return "Mctp";
        case EquityAndIndexLastSaleMessageType::Exht: return "Exht";
        default: return {};
    }
}

std::ostream& operator<<(std::ostream& out, EquityAndIndexLastSaleMessageType value) {
    const auto name = to_string(value);
    if (!name.empty()) { return out << name; }
    return out << '\'' << static_cast<char>(value) << '\'';
}

} // namespace siac::opra::output::obi::v6_2
