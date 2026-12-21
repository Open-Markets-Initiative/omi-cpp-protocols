// B3.B3Derivatives.BinaryUmdf.Sbe.v1.8: Factory.cpp
#include "Factory.hpp"

#include "definitions.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_8 {

std::unique_ptr<Message> Factory::create(MessageCode code) {
    switch (code) {
        case SequenceMessage::message_type: return std::make_unique<SequenceMessage>();
        case EmptyBookMessage::message_type: return std::make_unique<EmptyBookMessage>();
        case ChannelResetMessage::message_type: return std::make_unique<ChannelResetMessage>();
        case SecurityStatusMessage::message_type: return std::make_unique<SecurityStatusMessage>();
        case SecurityGroupPhaseMessage::message_type: return std::make_unique<SecurityGroupPhaseMessage>();
        case DeprecatedSecurityDefinitionMessage::message_type: return std::make_unique<DeprecatedSecurityDefinitionMessage>();
        case SecurityDefinitionMessage::message_type: return std::make_unique<SecurityDefinitionMessage>();
        case NewsMessage::message_type: return std::make_unique<NewsMessage>();
        case OpeningPriceMessage::message_type: return std::make_unique<OpeningPriceMessage>();
        case TheoreticalOpeningPriceMessage::message_type: return std::make_unique<TheoreticalOpeningPriceMessage>();
        case ClosingPriceMessage::message_type: return std::make_unique<ClosingPriceMessage>();
        case AuctionImbalanceMessage::message_type: return std::make_unique<AuctionImbalanceMessage>();
        case DeprecatedPriceBandMessage::message_type: return std::make_unique<DeprecatedPriceBandMessage>();
        case QuantityBandMessage::message_type: return std::make_unique<QuantityBandMessage>();
        case PriceBandMessage::message_type: return std::make_unique<PriceBandMessage>();
        case HighPriceMessage::message_type: return std::make_unique<HighPriceMessage>();
        case LowPriceMessage::message_type: return std::make_unique<LowPriceMessage>();
        case LastTradePriceMessage::message_type: return std::make_unique<LastTradePriceMessage>();
        case SettlementPriceMessage::message_type: return std::make_unique<SettlementPriceMessage>();
        case OpenInterestMessage::message_type: return std::make_unique<OpenInterestMessage>();
        case SnapshotFullRefreshHeaderMessage::message_type: return std::make_unique<SnapshotFullRefreshHeaderMessage>();
        case OrderMboMessage::message_type: return std::make_unique<OrderMboMessage>();
        case DeleteOrderMboMessage::message_type: return std::make_unique<DeleteOrderMboMessage>();
        case MassDeleteOrdersMboMessage::message_type: return std::make_unique<MassDeleteOrdersMboMessage>();
        case TradeMessage::message_type: return std::make_unique<TradeMessage>();
        case ForwardTradeMessage::message_type: return std::make_unique<ForwardTradeMessage>();
        case ExecutionSummaryMessage::message_type: return std::make_unique<ExecutionSummaryMessage>();
        case ExecutionStatisticsMessage::message_type: return std::make_unique<ExecutionStatisticsMessage>();
        case TradeBustMessage::message_type: return std::make_unique<TradeBustMessage>();
        case SnapshotFullRefreshOrdersMboMessage::message_type: return std::make_unique<SnapshotFullRefreshOrdersMboMessage>();
        default: return std::make_unique<UnknownMessage>(code);
    }
}

} // namespace b3::b3derivatives::binaryumdf::sbe::v1_8
