// Nasdaq.NordicEquities.TotalView.Itch.v3.04.X: definitions.hpp
#pragma once

#include "structs/PacketHeader.hpp"
#include "structs/MessageHeader.hpp"

#include "application/messages/SystemEventMessage.hpp"
#include "application/messages/OrderBookTradingActionMessage.hpp"
#include "application/messages/OrderBookDirectoryMessage.hpp"
#include "application/messages/AddOrderMessage.hpp"
#include "application/messages/AddOrderMpidAttributionMessage.hpp"
#include "application/messages/OrderExecutedMessage.hpp"
#include "application/messages/OrderExecutedWithPriceMessage.hpp"
#include "application/messages/OrderCancelMessage.hpp"
#include "application/messages/OrderDeleteMessage.hpp"
#include "application/messages/OrderBookFlushMessage.hpp"
#include "application/messages/OrderReplaceMessage.hpp"
#include "application/messages/TradeMessage.hpp"
#include "application/messages/CrossTradeMessage.hpp"
#include "application/messages/BrokenTradeMessage.hpp"
#include "application/messages/NoiiMessage.hpp"
#include "application/messages/MoiiMessage.hpp"
#include "application/messages/ExecutionSummaryMessage.hpp"

#include "session/messages/Heartbeat.hpp"
#include "session/messages/EndOfSession.hpp"

#include "iterators/MessageIterator.hpp"
