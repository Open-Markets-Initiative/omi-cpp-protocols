// Cboe.EdgxOptions.MulticastDepthOfBook.Pitch.v2.41.80: enums/AuctionNotificationMessageAuctionType.cpp
#include "AuctionNotificationMessageAuctionType.hpp"

namespace cboe::edgxoptions::multicastdepthofbook::pitch::v2_41_80 {

std::string_view to_string(AuctionNotificationMessageAuctionType value) {
    switch (value) {
        case AuctionNotificationMessageAuctionType::BatsAuctionMechanismBam: return "Bats Auction Mechanism Bam";
        case AuctionNotificationMessageAuctionType::SolicitationAuctionMechanism: return "Solicitation Auction Mechanism";
        case AuctionNotificationMessageAuctionType::StepUpMechanismSum: return "Step Up Mechanism Sum";
        case AuctionNotificationMessageAuctionType::SumAllOrNone: return "Sum All Or None";
        default: return {};
    }
}

std::ostream& operator<<(std::ostream& out, AuctionNotificationMessageAuctionType value) {
    const auto name = to_string(value);
    if (!name.empty()) { return out << name; }
    return out << '\'' << static_cast<char>(value) << '\'';
}

} // namespace cboe::edgxoptions::multicastdepthofbook::pitch::v2_41_80
