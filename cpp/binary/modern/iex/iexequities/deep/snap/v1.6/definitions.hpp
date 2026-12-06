// Iex.IexEquities.Deep.Snap.v1.6: definitions.hpp
#pragma once

#include "structs/MessageHeader.hpp"
#include "structs/IextpHeader.hpp"

#include "application/messages/SnapshotRequestMessage.hpp"
#include "application/messages/ErrorResponseMessage.hpp"
#include "application/messages/SnapshotStartMessage.hpp"
#include "application/messages/SnapshotDataMessage.hpp"
#include "application/messages/SystemEventMessage.hpp"
#include "application/messages/SecurityDirectoryMessage.hpp"
#include "application/messages/TradingStatusMessage.hpp"
#include "application/messages/RetailLiquidityIndicatorMessage.hpp"
#include "application/messages/OperationalHaltStatusMessage.hpp"
#include "application/messages/ShortSalePriceTestStatusMessage.hpp"
#include "application/messages/SecurityEventMessage.hpp"
#include "application/messages/PriceLevelBuyUpdateMessage.hpp"
#include "application/messages/PriceLevelSellUpdateMessage.hpp"
#include "application/messages/TradeReportMessage.hpp"
#include "application/messages/OfficialPriceMessage.hpp"
#include "application/messages/TradeBreakMessage.hpp"
#include "application/messages/AuctionInformationMessage.hpp"
#include "application/messages/SnapshotEndMessage.hpp"

#include "iterators/MessageIterator.hpp"
