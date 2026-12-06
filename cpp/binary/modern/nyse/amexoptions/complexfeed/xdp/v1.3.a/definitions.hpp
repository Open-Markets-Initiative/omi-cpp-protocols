// Nyse.AmexOptions.ComplexFeed.Xdp.v1.3.a: definitions.hpp
#pragma once

#include "structs/PacketHeader.hpp"
#include "structs/SendTime.hpp"
#include "structs/MessageHeader.hpp"

#include "application/messages/ComplexQuoteMessage.hpp"
#include "application/messages/ComplexTradeMessage.hpp"
#include "application/messages/ComplexCrossingRfqMessage.hpp"
#include "application/messages/ComplexCubeRfqMessage.hpp"
#include "application/messages/ComplexStatusMessage.hpp"
#include "application/messages/RefreshComplexQuoteMessage.hpp"
#include "application/messages/RefreshComplexTradeMessage.hpp"
#include "application/messages/ComplexSymbolDefinitionMessage.hpp"
#include "application/messages/StreamIdMessage.hpp"
#include "application/messages/SequenceNumberResetMessage.hpp"

#include "iterators/LegDefinitionIterator.hpp"
#include "iterators/MessageIterator.hpp"
