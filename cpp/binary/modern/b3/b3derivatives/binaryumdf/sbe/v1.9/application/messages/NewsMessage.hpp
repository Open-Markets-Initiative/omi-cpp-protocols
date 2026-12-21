// B3.B3Derivatives.BinaryUmdf.Sbe.v1.9: application/messages/NewsMessage.hpp
#pragma once

#include "../../types/SecurityIdOptional.hpp"
#include "../../bitfields/MatchEventIndicator.hpp"
#include "../../types/NewsSource.hpp"
#include "../../types/LanguageCode.hpp"
#include "../../types/PartCount.hpp"
#include "../../types/PartNumber.hpp"
#include "../../types/NewsId.hpp"
#include "../../types/OrigTime.hpp"
#include "../../types/TotalTextLength.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v1_9 {

#pragma pack(push, 1)

// News_5Message
struct NewsMessage {

    SecurityIdOptional security_id_optional;
    MatchEventIndicator match_event_indicator;
    NewsSource news_source;
    LanguageCode language_code;
    PartCount part_count;
    PartNumber part_number;
    NewsId news_id;
    OrigTime orig_time;
    TotalTextLength total_text_length;

    // parse method
    static NewsMessage* parse(std::byte* buffer) {
        return reinterpret_cast<NewsMessage*>(buffer);
    }

    // parse method const
    static const NewsMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const NewsMessage*>(buffer);
    }
};

#pragma pack(pop)
}
