// B3.B3Derivatives.BinaryUmdf.Sbe.v2.1: application/messages/OrderMboMessage.hpp
#pragma once

#include "../../types/SecurityId.hpp"
#include "../../bitfields/MatchEventIndicator.hpp"
#include "../../types/MdUpdateAction.hpp"
#include "../../types/MdEntryType.hpp"
#include "../../types/Offset11Padding1.hpp"
#include "../../types/MdCorporateOffsetPriceOptional.hpp"
#include "../../types/MdEntrySize.hpp"
#include "../../types/MdEntryPositionNo.hpp"
#include "../../types/EnteringFirm.hpp"
#include "../../types/MdInsertTimestamp.hpp"
#include "../../types/SecondaryOrderId.hpp"
#include "../../types/RptSeq.hpp"
#include "../../types/TransactTime.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v2_1 {

#pragma pack(push, 1)

// Order_MBO_50Message
struct OrderMboMessage {

    SecurityId security_id;
    MatchEventIndicator match_event_indicator;
    MdUpdateAction md_update_action;
    MdEntryType md_entry_type;
    Offset11Padding1 offset_11_padding_1;
    MdCorporateOffsetPriceOptional md_corporate_offset_price_optional;
    MdEntrySize md_entry_size;
    MdEntryPositionNo md_entry_position_no;
    EnteringFirm entering_firm;
    MdInsertTimestamp md_insert_timestamp;
    SecondaryOrderId secondary_order_id;
    RptSeq rpt_seq;
    TransactTime transact_time;

    // parse method
    static OrderMboMessage* parse(std::byte* buffer) {
        return reinterpret_cast<OrderMboMessage*>(buffer);
    }

    // parse method const
    static const OrderMboMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const OrderMboMessage*>(buffer);
    }
};

#pragma pack(pop)
}
