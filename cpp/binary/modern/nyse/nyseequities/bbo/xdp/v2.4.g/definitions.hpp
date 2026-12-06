// Nyse.NyseEquities.Bbo.Xdp.v2.4.g: definitions.hpp
#pragma once

#include "structs/PacketHeader.hpp"
#include "structs/SendTime.hpp"
#include "structs/MessageHeader.hpp"
#include "structs/FullRefreshHeader.hpp"

#include "application/messages/SequenceNumberResetMessage.hpp"
#include "application/messages/SourceTimeReferenceMessage.hpp"
#include "application/messages/SymbolIndexMappingMessage.hpp"
#include "application/messages/RetransmissionRequestMessage.hpp"
#include "application/messages/RequestResponseMessage.hpp"
#include "application/messages/HeartbeatResponseMessage.hpp"
#include "application/messages/SymbolIndexMappingRequestMessage.hpp"
#include "application/messages/RefreshRequestMessage.hpp"
#include "application/messages/MessageUnavailableMessage.hpp"
#include "application/messages/SymbolClearMessage.hpp"
#include "application/messages/TradingSessionChangeMessage.hpp"
#include "application/messages/SecurityStatusMessage.hpp"
#include "application/messages/RefreshHeaderMessage.hpp"
#include "application/messages/QuoteMessage.hpp"

#include "iterators/MessageIterator.hpp"
