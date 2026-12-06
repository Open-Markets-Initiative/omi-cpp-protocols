// Iex.IexEquities.DeepPlus.IexTp.v1.01: types/FirstMessageSequenceNumber.hpp
#pragma once

#include <cstddef>
#include <cstdint>

namespace iex::iexequities::deepplus::iextp::v1_01 {

// Sequence of the first message in the segment
struct FirstMessageSequenceNumber {

    static constexpr const char* name = "First Message Sequence Number";
    static constexpr std::size_t size =  8;
    using type = std::int64_t;

    // default constructor
    constexpr FirstMessageSequenceNumber()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit FirstMessageSequenceNumber(const std::int64_t value)
     : value{ value } {}

    // get value of FirstMessageSequenceNumber field
    [[nodiscard]] std::int64_t get() const {
        return value;
    }

  protected:
    std::int64_t value;
};
}
