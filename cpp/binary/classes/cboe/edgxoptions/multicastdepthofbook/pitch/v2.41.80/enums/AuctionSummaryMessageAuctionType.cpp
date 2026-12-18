// Cboe.EdgxOptions.MulticastDepthOfBook.Pitch.v2.41.80: enums/AuctionSummaryMessageAuctionType.cpp
#include "AuctionSummaryMessageAuctionType.hpp"

namespace cboe::edgxoptions::multicastdepthofbook::pitch::v2_41_80 {

std::string_view to_string(AuctionSummaryMessageAuctionType value) {
    switch (value) {
        case AuctionSummaryMessageAuctionType::OpeningAuction: return "Opening Auction";
        case AuctionSummaryMessageAuctionType::ClosingAuction: return "Closing Auction";
        case AuctionSummaryMessageAuctionType::GthOpening: return "Gth Opening";
        case AuctionSummaryMessageAuctionType::HaltAuction: return "Halt Auction";
        case AuctionSummaryMessageAuctionType::IpoAuction: return "Ipo Auction";
        case AuctionSummaryMessageAuctionType::CboeMarketClose: return "Cboe Market Close";
        case AuctionSummaryMessageAuctionType::VolitilityAuction: return "Volitility Auction";
        case AuctionSummaryMessageAuctionType::PeriodicAuction: return "Periodic Auction";
        default: return {};
    }
}

std::ostream& operator<<(std::ostream& out, AuctionSummaryMessageAuctionType value) {
    const auto name = to_string(value);
    if (!name.empty()) { return out << name; }
    return out << '\'' << static_cast<char>(value) << '\'';
}

} // namespace cboe::edgxoptions::multicastdepthofbook::pitch::v2_41_80
