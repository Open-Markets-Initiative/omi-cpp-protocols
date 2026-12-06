// B3.B3Derivatives.BinaryEntryPoint.Sbe.v8.1: application/messages/NewOrderCrossMessage.hpp
#pragma once

#include "../../structs/InboundBusinessHeader.hpp"
#include "../../types/Offset18Padding2.hpp"
#include "../../types/CrossId.hpp"
#include "../../types/SenderLocation.hpp"
#include "../../types/EnteringTrader.hpp"
#include "../../types/ExecutingTraderOptional.hpp"
#include "../../types/SecurityId.hpp"
#include "../../types/OrderQty.hpp"
#include "../../types/Price.hpp"
#include "../../types/CrossedIndicator.hpp"
#include "../../types/CrossType.hpp"
#include "../../types/CrossPrioritization.hpp"
#include "../../types/MaxSweepQty.hpp"

namespace b3::b3derivatives::binaryentrypoint::sbe::v8_1 {

#pragma pack(push, 1)

// NewOrderCrossMessage
struct NewOrderCrossMessage {

    InboundBusinessHeader inbound_business_header;
    Offset18Padding2 offset_18_padding_2;
    CrossId cross_id;
    SenderLocation sender_location;
    EnteringTrader entering_trader;
    ExecutingTraderOptional executing_trader_optional;
    SecurityId security_id;
    OrderQty order_qty;
    Price price;
    CrossedIndicator crossed_indicator;
    CrossType cross_type;
    CrossPrioritization cross_prioritization;
    MaxSweepQty max_sweep_qty;

    // parse method
    static NewOrderCrossMessage* parse(std::byte* buffer) {
        return reinterpret_cast<NewOrderCrossMessage*>(buffer);
    }

    // parse method const
    static const NewOrderCrossMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const NewOrderCrossMessage*>(buffer);
    }
};

#pragma pack(pop)
}
