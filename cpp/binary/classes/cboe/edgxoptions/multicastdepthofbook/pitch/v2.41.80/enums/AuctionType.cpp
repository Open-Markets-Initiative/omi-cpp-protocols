// Cboe.EdgxOptions.MulticastDepthOfBook.Pitch.v2.41.80: enums/AuctionType.cpp
#include "AuctionType.hpp"

namespace cboe::edgxoptions::multicastdepthofbook::pitch::v2_41_80 {

std::string_view to_string(AuctionType value) {
    switch (value) {
        case AuctionType::GthOpening: return "Gth Opening";
        case AuctionType::RthOpening: return "Rth Opening";
        case AuctionType::HaltReOpening: return "Halt Re Opening";
        case AuctionType::VolatilityOpening: return "Volatility Opening";
        default: return {};
    }
}

std::ostream& operator<<(std::ostream& out, AuctionType value) {
    const auto name = to_string(value);
    if (!name.empty()) { return out << name; }
    return out << '\'' << static_cast<char>(value) << '\'';
}

} // namespace cboe::edgxoptions::multicastdepthofbook::pitch::v2_41_80
