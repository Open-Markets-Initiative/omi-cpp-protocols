// Cboe.EdgxOptions.MulticastDepthOfBook.Pitch.v2.41.80: enums/AuctionNotificationMessageAuctionType.hpp
#pragma once

#include <cstdint>
#include <ostream>
#include <string_view>

namespace cboe::edgxoptions::multicastdepthofbook::pitch::v2_41_80 {

// B = Bats Auction Mechanism (BAM) (EDGX Only) or AIM (C1 Only), S = Solicitation Auction
// Mechanism (C1 Only), T = Step Up Mechanism (SUM), A = SUM All or None.
enum class AuctionNotificationMessageAuctionType : char {
    BatsAuctionMechanismBam = 'B',      // Bats Auction Mechanism Bam
    SolicitationAuctionMechanism = 'S', // Solicitation Auction Mechanism
    StepUpMechanismSum = 'T',           // Step Up Mechanism Sum
    SumAllOrNone = 'A',                 // Sum All Or None
};

// The documented name of a code, or empty for one the specification does not list
std::string_view to_string(AuctionNotificationMessageAuctionType value);

// The documented name, or the raw code when there is none
std::ostream& operator<<(std::ostream& out, AuctionNotificationMessageAuctionType value);

} // namespace cboe::edgxoptions::multicastdepthofbook::pitch::v2_41_80
