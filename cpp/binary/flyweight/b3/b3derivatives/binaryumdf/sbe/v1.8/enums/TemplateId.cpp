// B3.B3Derivatives.BinaryUmdf.Sbe.v1.8: enums/TemplateId.cpp
#include "TemplateId.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_8 {

std::string_view to_string(TemplateId value) {
    switch (value) {
        case TemplateId::SequenceResetMessage: return "Sequence Reset Message";
        case TemplateId::SequenceMessage: return "Sequence Message";
        case TemplateId::EmptyBookMessage: return "Empty Book Message";
        case TemplateId::ChannelResetMessage: return "Channel Reset Message";
        case TemplateId::SecurityStatusMessage: return "Security Status Message";
        case TemplateId::SecurityGroupPhaseMessage: return "Security Group Phase Message";
        case TemplateId::DeprecatedSecurityDefinitionMessage: return "Deprecated Security Definition Message";
        case TemplateId::SecurityDefinitionMessage: return "Security Definition Message";
        case TemplateId::NewsMessage: return "News Message";
        case TemplateId::OpeningPriceMessage: return "Opening Price Message";
        case TemplateId::TheoreticalOpeningPriceMessage: return "Theoretical Opening Price Message";
        case TemplateId::ClosingPriceMessage: return "Closing Price Message";
        case TemplateId::AuctionImbalanceMessage: return "Auction Imbalance Message";
        case TemplateId::DeprecatedPriceBandMessage: return "Deprecated Price Band Message";
        case TemplateId::QuantityBandMessage: return "Quantity Band Message";
        case TemplateId::PriceBandMessage: return "Price Band Message";
        case TemplateId::HighPriceMessage: return "High Price Message";
        case TemplateId::LowPriceMessage: return "Low Price Message";
        case TemplateId::LastTradePriceMessage: return "Last Trade Price Message";
        case TemplateId::SettlementPriceMessage: return "Settlement Price Message";
        case TemplateId::OpenInterestMessage: return "Open Interest Message";
        case TemplateId::SnapshotFullRefreshHeaderMessage: return "Snapshot Full Refresh Header Message";
        case TemplateId::OrderMboMessage: return "Order Mbo Message";
        case TemplateId::DeleteOrderMboMessage: return "Delete Order Mbo Message";
        case TemplateId::MassDeleteOrdersMboMessage: return "Mass Delete Orders Mbo Message";
        case TemplateId::TradeMessage: return "Trade Message";
        case TemplateId::ForwardTradeMessage: return "Forward Trade Message";
        case TemplateId::ExecutionSummaryMessage: return "Execution Summary Message";
        case TemplateId::ExecutionStatisticsMessage: return "Execution Statistics Message";
        case TemplateId::TradeBustMessage: return "Trade Bust Message";
        case TemplateId::SnapshotFullRefreshOrdersMboMessage: return "Snapshot Full Refresh Orders Mbo Message";
        default: return {};
    }
}

std::ostream& operator<<(std::ostream& out, TemplateId value) {
    const auto name = to_string(value);
    if (!name.empty()) { return out << name; }
    return out << static_cast<long long>(value);
}

} // namespace b3::b3derivatives::binaryumdf::sbe::v1_8
