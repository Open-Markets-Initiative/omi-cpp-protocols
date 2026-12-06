// Nyse.AmexOptions.DeepFeed.Xdp.v1.3.a: definitions.hpp
#pragma once

#include "structs/PacketHeader.hpp"
#include "structs/SendTime.hpp"
#include "structs/MessageHeader.hpp"

#include "application/messages/OutrightMarketDepthBuyMessage.hpp"
#include "application/messages/OutrightMarketDepthSellMessage.hpp"
#include "application/messages/UnderlyingStatusMessage.hpp"
#include "application/messages/OutrightSeriesStatusMessage.hpp"
#include "application/messages/RefreshOutrightMarketDepthBuyMessage.hpp"
#include "application/messages/RefreshOutrightMarketDepthSellMessage.hpp"
#include "application/messages/UnderlyingIndexMappingMessage.hpp"
#include "application/messages/SeriesIndexMappingMessage.hpp"
#include "application/messages/StreamIdMessage.hpp"
#include "application/messages/SequenceNumberResetMessage.hpp"

#include "iterators/MessageIterator.hpp"
