// B3.B3Derivatives.BinaryUmdf.Sbe.v1.8: PacketReader.hpp
#pragma once

#include <cstddef>
#include <span>

#include "common/Wire.hpp"
#include "structs/Packet.hpp"
#include "structs/Frame.hpp"
#include "enums/TemplateId.hpp"
#include "messages/SequenceMessage.hpp"
#include "messages/EmptyBookMessage.hpp"
#include "messages/ChannelResetMessage.hpp"
#include "messages/SecurityStatusMessage.hpp"
#include "messages/SecurityGroupPhaseMessage.hpp"
#include "messages/DeprecatedSecurityDefinitionMessage.hpp"
#include "messages/SecurityDefinitionMessage.hpp"
#include "messages/NewsMessage.hpp"
#include "messages/OpeningPriceMessage.hpp"
#include "messages/TheoreticalOpeningPriceMessage.hpp"
#include "messages/ClosingPriceMessage.hpp"
#include "messages/AuctionImbalanceMessage.hpp"
#include "messages/DeprecatedPriceBandMessage.hpp"
#include "messages/QuantityBandMessage.hpp"
#include "messages/PriceBandMessage.hpp"
#include "messages/HighPriceMessage.hpp"
#include "messages/LowPriceMessage.hpp"
#include "messages/LastTradePriceMessage.hpp"
#include "messages/SettlementPriceMessage.hpp"
#include "messages/OpenInterestMessage.hpp"
#include "messages/SnapshotFullRefreshHeaderMessage.hpp"
#include "messages/OrderMboMessage.hpp"
#include "messages/DeleteOrderMboMessage.hpp"
#include "messages/MassDeleteOrdersMboMessage.hpp"
#include "messages/TradeMessage.hpp"
#include "messages/ForwardTradeMessage.hpp"
#include "messages/ExecutionSummaryMessage.hpp"
#include "messages/ExecutionStatisticsMessage.hpp"
#include "messages/TradeBustMessage.hpp"
#include "messages/SnapshotFullRefreshOrdersMboMessage.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_8 {

// Reads a Packet in place: its headers, then each message its frames carry, handed to the
// handler as a view of its bytes. A handler declares an on() for each view it wants; a view it
// declares none for is passed over, and a code no message answers to goes to on_unknown(code,
// body) when it declares one.
struct PacketReader {
    // Read one packet; what it returns is how many of the bytes the packet took.
    template <typename Handler>
    static std::size_t read(std::span<const std::byte> bytes, Handler& handler) {
        wire::require(Packet::name, Packet::minimum_size, bytes.size());
        const Packet packet{ bytes };
        if constexpr (requires { handler.on(packet); }) { handler.on(packet); }

        std::size_t offset = packet.encoded_size();

        while (offset < bytes.size()) {
            const std::size_t start = offset;
            wire::require(Frame::name, offset + Frame::minimum_size, bytes.size());
            const Frame frame{ bytes.subspan(offset) };
            offset += frame.encoded_size();
            const std::size_t frame_size = wire::count(frame.framing_header().message_length());
            wire::require(Packet::name, start + frame_size, bytes.size());
            dispatch(frame, bytes.subspan(offset, start + frame_size - offset), handler);
            offset = start + frame_size;
        }

        return offset;
    }

  private:
    template <typename Handler>
    static std::size_t dispatch(const Frame& frame, std::span<const std::byte> body, Handler& handler) {
        switch (frame.message_header().template_id()) {
            case TemplateId::SequenceMessage: return handle<SequenceMessage>(body, handler);
            case TemplateId::EmptyBookMessage: return handle<EmptyBookMessage>(body, handler);
            case TemplateId::ChannelResetMessage: return handle<ChannelResetMessage>(body, handler);
            case TemplateId::SecurityStatusMessage: return handle<SecurityStatusMessage>(body, handler);
            case TemplateId::SecurityGroupPhaseMessage: return handle<SecurityGroupPhaseMessage>(body, handler);
            case TemplateId::DeprecatedSecurityDefinitionMessage: return handle<DeprecatedSecurityDefinitionMessage>(body, handler);
            case TemplateId::SecurityDefinitionMessage: return handle<SecurityDefinitionMessage>(body, handler);
            case TemplateId::NewsMessage: return handle<NewsMessage>(body, handler);
            case TemplateId::OpeningPriceMessage: return handle<OpeningPriceMessage>(body, handler);
            case TemplateId::TheoreticalOpeningPriceMessage: return handle<TheoreticalOpeningPriceMessage>(body, handler);
            case TemplateId::ClosingPriceMessage: return handle<ClosingPriceMessage>(body, handler);
            case TemplateId::AuctionImbalanceMessage: return handle<AuctionImbalanceMessage>(body, handler);
            case TemplateId::DeprecatedPriceBandMessage: return handle<DeprecatedPriceBandMessage>(body, handler);
            case TemplateId::QuantityBandMessage: return handle<QuantityBandMessage>(body, handler);
            case TemplateId::PriceBandMessage: return handle<PriceBandMessage>(body, handler);
            case TemplateId::HighPriceMessage: return handle<HighPriceMessage>(body, handler);
            case TemplateId::LowPriceMessage: return handle<LowPriceMessage>(body, handler);
            case TemplateId::LastTradePriceMessage: return handle<LastTradePriceMessage>(body, handler);
            case TemplateId::SettlementPriceMessage: return handle<SettlementPriceMessage>(body, handler);
            case TemplateId::OpenInterestMessage: return handle<OpenInterestMessage>(body, handler);
            case TemplateId::SnapshotFullRefreshHeaderMessage: return handle<SnapshotFullRefreshHeaderMessage>(body, handler);
            case TemplateId::OrderMboMessage: return handle<OrderMboMessage>(body, handler);
            case TemplateId::DeleteOrderMboMessage: return handle<DeleteOrderMboMessage>(body, handler);
            case TemplateId::MassDeleteOrdersMboMessage: return handle<MassDeleteOrdersMboMessage>(body, handler);
            case TemplateId::TradeMessage: return handle<TradeMessage>(body, handler);
            case TemplateId::ForwardTradeMessage: return handle<ForwardTradeMessage>(body, handler);
            case TemplateId::ExecutionSummaryMessage: return handle<ExecutionSummaryMessage>(body, handler);
            case TemplateId::ExecutionStatisticsMessage: return handle<ExecutionStatisticsMessage>(body, handler);
            case TemplateId::TradeBustMessage: return handle<TradeBustMessage>(body, handler);
            case TemplateId::SnapshotFullRefreshOrdersMboMessage: return handle<SnapshotFullRefreshOrdersMboMessage>(body, handler);
            default:
                if constexpr (requires { handler.on_unknown(frame.message_header().template_id(), body); }) { handler.on_unknown(frame.message_header().template_id(), body); }
                return body.size();
        }
    }

    template <typename Message, typename Handler, typename... Handed>
    static std::size_t handle(std::span<const std::byte> body, Handler& handler, Handed... handed) {
        wire::require(Message::name, Message::minimum_size, body.size());
        const Message message{ body, handed... };
        if constexpr (requires { handler.on(message); }) { handler.on(message); }
        return message.encoded_size();
    }
};

} // namespace b3::b3derivatives::binaryumdf::sbe::v1_8
