// Miax.MiaxOptions.TopOfMarket.Mach.v2.5: application/messages/SimpleSeriesUpdateMessage.hpp
#pragma once

#include "../../types/Nanoseconds.hpp"
#include "../../types/ProductId.hpp"
#include "../../types/UnderlyingSymbol.hpp"
#include "../../types/SecuritySymbol.hpp"
#include "../../types/ExpirationDate.hpp"
#include "../../types/StrikePrice.hpp"
#include "../../types/CallOrPut.hpp"
#include "../../types/OpeningTime.hpp"
#include "../../types/ClosingTime.hpp"
#include "../../types/RestrictedOption.hpp"
#include "../../types/LongTermOption.hpp"
#include "../../types/ActiveOnMiax.hpp"
#include "../../types/MiaxBboPostingIncrementIndicator.hpp"
#include "../../types/LiquidityAcceptanceIncrementIndicator.hpp"
#include "../../types/OpeningUnderlyingMarketCode.hpp"
#include "../../types/PriorityQuoteWidth.hpp"
#include "../../types/Reserved8.hpp"
#include "../../structs/ApplicationMessage.hpp"

namespace miax::miaxoptions::topofmarket::mach::v2_5 {

#pragma pack(push, 1)

// This is the message format that will be used to disseminate all Option series traded on MIAX for the current session. The product ID sent in this message is what will be disseminated in Top of Market BBO and Last Sale messages.
struct SimpleSeriesUpdateMessage {

    Nanoseconds nanoseconds;
    ProductId product_id;
    UnderlyingSymbol underlying_symbol;
    SecuritySymbol security_symbol;
    ExpirationDate expiration_date;
    StrikePrice strike_price;
    CallOrPut call_or_put;
    OpeningTime opening_time;
    ClosingTime closing_time;
    RestrictedOption restricted_option;
    LongTermOption long_term_option;
    ActiveOnMiax active_on_miax;
    MiaxBboPostingIncrementIndicator miax_bbo_posting_increment_indicator;
    LiquidityAcceptanceIncrementIndicator liquidity_acceptance_increment_indicator;
    OpeningUnderlyingMarketCode opening_underlying_market_code;
    PriorityQuoteWidth priority_quote_width;
    Reserved8 reserved_8;

    // the type code that selects this message in the dispatch switch
    static constexpr char message_type = 'P';

    // parse method
    static SimpleSeriesUpdateMessage* parse(std::byte* buffer) {
        return reinterpret_cast<SimpleSeriesUpdateMessage*>(buffer);
    }

    // parse method const
    static const SimpleSeriesUpdateMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const SimpleSeriesUpdateMessage*>(buffer);
    }

    // parse the overlaid body from its selecting header
    static const SimpleSeriesUpdateMessage* parse(const ApplicationMessage* header) {
        return reinterpret_cast<const SimpleSeriesUpdateMessage*>(reinterpret_cast<const std::byte*>(header) + sizeof(ApplicationMessage));
    }
};

#pragma pack(pop)
}
