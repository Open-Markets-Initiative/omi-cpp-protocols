// Jpx.TseEquities.MarketByOrder.Flex.v1.1: definitions.hpp
#pragma once

#include "structs/PacketHeader.hpp"
#include "structs/MessageHeader.hpp"
#include "structs/TcpPacketHeader.hpp"

#include "application/messages/SecondsTimestampMessage.hpp"
#include "application/messages/TradingStatusMessage.hpp"
#include "application/messages/ExecutionSummaryMessage.hpp"
#include "application/messages/AddOrderMessage.hpp"
#include "application/messages/OrderExecutedMessage.hpp"
#include "application/messages/OrderExecutedWithPriceMessage.hpp"
#include "application/messages/OrderDeleteMessage.hpp"
#include "application/messages/ResetMessage.hpp"
#include "application/messages/CommunicationControlMessage.hpp"
#include "application/messages/LoginRequestRetransmissionMessage.hpp"
#include "application/messages/LoginRequestSnapshotMessage.hpp"
#include "application/messages/LoginResultAcceptedMessage.hpp"
#include "application/messages/LoginResultRejectedMessage.hpp"
#include "application/messages/MessageResponseMessage.hpp"
#include "application/messages/EndOfMessageMessage.hpp"

#include "iterators/MessageIterator.hpp"
#include "iterators/TcpPacketIterator.hpp"
