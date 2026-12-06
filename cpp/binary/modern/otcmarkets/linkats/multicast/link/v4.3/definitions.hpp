// OtcMarkets.LinkAts.Multicast.Link.v4.3: definitions.hpp
#pragma once

#include "structs/PacketHeader.hpp"
#include "structs/MessageHeader.hpp"
#include "structs/SecurityDetail.hpp"
#include "structs/Issuer.hpp"

#include "application/messages/StartOfSpinMessage.hpp"
#include "application/messages/EndOfSpinMessage.hpp"
#include "application/messages/MarketOpenMessage.hpp"
#include "application/messages/MarketCloseMessage.hpp"
#include "application/messages/SecurityMessage.hpp"
#include "application/messages/QuoteMessage.hpp"
#include "application/messages/QuoteUpdateMessage.hpp"
#include "application/messages/InsideMessage.hpp"
#include "application/messages/InsideUpdateMessage.hpp"
#include "application/messages/ReferencePriceMessage.hpp"
#include "application/messages/ReferencePriceUpdateMessage.hpp"
#include "application/messages/ExtendedSecurityMessage.hpp"
#include "application/messages/ExtendedSecurityNoCusipMessage.hpp"
#include "application/messages/TradeMessage.hpp"

#include "session/messages/HeartbeatPacket.hpp"

#include "iterators/MessageIterator.hpp"
