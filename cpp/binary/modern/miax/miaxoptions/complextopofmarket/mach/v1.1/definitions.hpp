// Miax.MiaxOptions.ComplexTopOfMarket.Mach.v1.1: definitions.hpp
#pragma once

#include "structs/MachPacketHeader.hpp"
#include "structs/ApplicationMessage.hpp"
#include "structs/CompactBid.hpp"
#include "structs/CompactOffer.hpp"
#include "structs/WideBid.hpp"
#include "structs/WideOffer.hpp"

#include "application/messages/SystemTimeMessage.hpp"
#include "application/messages/SeriesUpdate.hpp"
#include "application/messages/ComplexStrategyDefinitionMessage.hpp"
#include "application/messages/SystemStateMessage.hpp"
#include "application/messages/CompactComplexTopOfMarketBidMessage.hpp"
#include "application/messages/CompactComplexTopOfMarketOfferMessage.hpp"
#include "application/messages/WideComplexTopOfMarketBidMessage.hpp"
#include "application/messages/WideComplexTopOfMarketOfferMessage.hpp"
#include "application/messages/CompactComplexDoubleSidedTopOfMarketMessage.hpp"
#include "application/messages/WideComplexDoubleSidedTopOfMarketMessage.hpp"
#include "application/messages/StrategyTradeMessage.hpp"
#include "application/messages/UnderlyingTradingStatusMessage.hpp"

#include "session/messages/Heartbeat.hpp"
#include "session/messages/StartOfSession.hpp"
#include "session/messages/EndOfSession.hpp"

#include "iterators/LegDefinitionIterator.hpp"
#include "iterators/MachMessageIterator.hpp"
