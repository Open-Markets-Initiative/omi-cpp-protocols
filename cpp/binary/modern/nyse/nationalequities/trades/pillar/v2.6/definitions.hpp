// Nyse.NationalEquities.Trades.Pillar.v2.6: definitions.hpp
#pragma once

#include "structs/PacketHeader.hpp"
#include "structs/SendTime.hpp"
#include "structs/MessageHeader.hpp"
#include "structs/FullRefreshHeader.hpp"

#include "application/messages/SequenceNumberResetMessage.hpp"
#include "application/messages/SourceTimeReferenceMessage.hpp"
#include "application/messages/SymbolIndexMappingMessage.hpp"
#include "application/messages/SymbolClearMessage.hpp"
#include "application/messages/SecurityStatusMessage.hpp"
#include "application/messages/RetransmissionRequestMessage.hpp"
#include "application/messages/SymbolIndexMappingRequestMessage.hpp"
#include "application/messages/RefreshRequestMessage.hpp"
#include "application/messages/MessageUnavailableMessage.hpp"
#include "application/messages/RefreshHeaderMessage.hpp"
#include "application/messages/RequestResponseMessage.hpp"
#include "application/messages/HeartbeatResponseMessage.hpp"
#include "application/messages/TradeMessage.hpp"
#include "application/messages/TradeCancelMessage.hpp"
#include "application/messages/TradeCorrectionMessage.hpp"
#include "application/messages/StockSummaryMessage.hpp"
#include "application/messages/TrfFractionalTradeMessage.hpp"
#include "application/messages/TrfTradeCancelMessage.hpp"
#include "application/messages/TrfFractionalTradeCorrectionMessage.hpp"
#include "application/messages/TrfFractionalPriorDayTradeMessage.hpp"
#include "application/messages/TrfFractionalPriorDayTradeCancelMessage.hpp"

#include "session/messages/Heartbeat.hpp"

#include "iterators/MessageIterator.hpp"
