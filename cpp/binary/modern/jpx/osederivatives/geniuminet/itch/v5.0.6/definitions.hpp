// Jpx.OseDerivatives.GeniumInet.Itch.v5.0.6: definitions.hpp
#pragma once

#include "structs/PacketHeader.hpp"
#include "structs/MessageHeader.hpp"

#include "application/messages/SecondsMessage.hpp"
#include "application/messages/OrderBookDirectory.hpp"
#include "application/messages/CombinationOrderbookLeg.hpp"
#include "application/messages/TickSizeTableEntry.hpp"
#include "application/messages/SystemEventMessage.hpp"
#include "application/messages/OrderBookStateMessage.hpp"
#include "application/messages/AddOrderNoMpid.hpp"
#include "application/messages/AddOrderWithMpid.hpp"
#include "application/messages/OrderExecutedMessage.hpp"
#include "application/messages/OrderExecutedWithPriceMessage.hpp"
#include "application/messages/OrderReplaceMessage.hpp"
#include "application/messages/OrderDeleteMessage.hpp"
#include "application/messages/TradeMessage.hpp"
#include "application/messages/EquilibriumPriceUpdate.hpp"

#include "session/messages/Heartbeat.hpp"
#include "session/messages/EndOfSession.hpp"

#include "iterators/MessageIterator.hpp"
