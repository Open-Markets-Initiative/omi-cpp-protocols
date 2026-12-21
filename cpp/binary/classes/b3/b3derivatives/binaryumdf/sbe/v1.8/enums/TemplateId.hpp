// B3.B3Derivatives.BinaryUmdf.Sbe.v1.8: enums/TemplateId.hpp
#pragma once

#include <cstdint>
#include <ostream>
#include <string_view>

namespace b3::b3derivatives::binaryumdf::sbe::v1_8 {

// Template ID used to encode the message
enum class TemplateId : std::uint16_t {
    SequenceResetMessage = 1,                 // Sequence Reset Message
    SequenceMessage = 2,                      // Sequence Message
    EmptyBookMessage = 9,                     // Empty Book Message
    ChannelResetMessage = 11,                 // Channel Reset Message
    SecurityStatusMessage = 3,                // Security Status Message
    SecurityGroupPhaseMessage = 10,           // Security Group Phase Message
    DeprecatedSecurityDefinitionMessage = 4,  // Deprecated Security Definition Message
    SecurityDefinitionMessage = 12,           // Security Definition Message
    NewsMessage = 5,                          // News Message
    OpeningPriceMessage = 15,                 // Opening Price Message
    TheoreticalOpeningPriceMessage = 16,      // Theoretical Opening Price Message
    ClosingPriceMessage = 17,                 // Closing Price Message
    AuctionImbalanceMessage = 19,             // Auction Imbalance Message
    DeprecatedPriceBandMessage = 20,          // Deprecated Price Band Message
    QuantityBandMessage = 21,                 // Quantity Band Message
    PriceBandMessage = 22,                    // Price Band Message
    HighPriceMessage = 24,                    // High Price Message
    LowPriceMessage = 25,                     // Low Price Message
    LastTradePriceMessage = 27,               // Last Trade Price Message
    SettlementPriceMessage = 28,              // Settlement Price Message
    OpenInterestMessage = 29,                 // Open Interest Message
    SnapshotFullRefreshHeaderMessage = 30,    // Snapshot Full Refresh Header Message
    OrderMboMessage = 50,                     // Order Mbo Message
    DeleteOrderMboMessage = 51,               // Delete Order Mbo Message
    MassDeleteOrdersMboMessage = 52,          // Mass Delete Orders Mbo Message
    TradeMessage = 53,                        // Trade Message
    ForwardTradeMessage = 54,                 // Forward Trade Message
    ExecutionSummaryMessage = 55,             // Execution Summary Message
    ExecutionStatisticsMessage = 56,          // Execution Statistics Message
    TradeBustMessage = 57,                    // Trade Bust Message
    SnapshotFullRefreshOrdersMboMessage = 71, // Snapshot Full Refresh Orders Mbo Message
};

// The documented name of a code, or empty for one the specification does not list
std::string_view to_string(TemplateId value);

// The documented name, or the raw code when there is none
std::ostream& operator<<(std::ostream& out, TemplateId value);

} // namespace b3::b3derivatives::binaryumdf::sbe::v1_8
