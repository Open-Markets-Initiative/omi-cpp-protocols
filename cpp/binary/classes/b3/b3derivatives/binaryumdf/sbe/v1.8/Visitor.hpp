// B3.B3Derivatives.BinaryUmdf.Sbe.v1.8: Visitor.hpp
#pragma once

namespace b3::b3derivatives::binaryumdf::sbe::v1_8 {

class SequenceMessage;
class EmptyBookMessage;
class ChannelResetMessage;
class SecurityStatusMessage;
class SecurityGroupPhaseMessage;
class DeprecatedSecurityDefinitionMessage;
class SecurityDefinitionMessage;
class NewsMessage;
class OpeningPriceMessage;
class TheoreticalOpeningPriceMessage;
class ClosingPriceMessage;
class AuctionImbalanceMessage;
class DeprecatedPriceBandMessage;
class QuantityBandMessage;
class PriceBandMessage;
class HighPriceMessage;
class LowPriceMessage;
class LastTradePriceMessage;
class SettlementPriceMessage;
class OpenInterestMessage;
class SnapshotFullRefreshHeaderMessage;
class OrderMboMessage;
class DeleteOrderMboMessage;
class MassDeleteOrdersMboMessage;
class TradeMessage;
class ForwardTradeMessage;
class ExecutionSummaryMessage;
class ExecutionStatisticsMessage;
class TradeBustMessage;
class SnapshotFullRefreshOrdersMboMessage;
class UnknownMessage;

// What a packet's messages are dispatched to. Derive from it, override the visits you
// care about, and hand it to the packet's accept or a message's; the others do nothing.
class Visitor {
  public:
    virtual ~Visitor() = default;

    virtual void visit(const SequenceMessage&) {}
    virtual void visit(const EmptyBookMessage&) {}
    virtual void visit(const ChannelResetMessage&) {}
    virtual void visit(const SecurityStatusMessage&) {}
    virtual void visit(const SecurityGroupPhaseMessage&) {}
    virtual void visit(const DeprecatedSecurityDefinitionMessage&) {}
    virtual void visit(const SecurityDefinitionMessage&) {}
    virtual void visit(const NewsMessage&) {}
    virtual void visit(const OpeningPriceMessage&) {}
    virtual void visit(const TheoreticalOpeningPriceMessage&) {}
    virtual void visit(const ClosingPriceMessage&) {}
    virtual void visit(const AuctionImbalanceMessage&) {}
    virtual void visit(const DeprecatedPriceBandMessage&) {}
    virtual void visit(const QuantityBandMessage&) {}
    virtual void visit(const PriceBandMessage&) {}
    virtual void visit(const HighPriceMessage&) {}
    virtual void visit(const LowPriceMessage&) {}
    virtual void visit(const LastTradePriceMessage&) {}
    virtual void visit(const SettlementPriceMessage&) {}
    virtual void visit(const OpenInterestMessage&) {}
    virtual void visit(const SnapshotFullRefreshHeaderMessage&) {}
    virtual void visit(const OrderMboMessage&) {}
    virtual void visit(const DeleteOrderMboMessage&) {}
    virtual void visit(const MassDeleteOrdersMboMessage&) {}
    virtual void visit(const TradeMessage&) {}
    virtual void visit(const ForwardTradeMessage&) {}
    virtual void visit(const ExecutionSummaryMessage&) {}
    virtual void visit(const ExecutionStatisticsMessage&) {}
    virtual void visit(const TradeBustMessage&) {}
    virtual void visit(const SnapshotFullRefreshOrdersMboMessage&) {}
    virtual void visit(const UnknownMessage&) {}
};

} // namespace b3::b3derivatives::binaryumdf::sbe::v1_8
