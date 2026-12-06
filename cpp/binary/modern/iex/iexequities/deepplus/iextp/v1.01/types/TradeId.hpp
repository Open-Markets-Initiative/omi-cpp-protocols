// Iex.IexEquities.DeepPlus.IexTp.v1.01: types/TradeId.hpp
#pragma once

#include <cstddef>
#include <cstdint>

namespace iex::iexequities::deepplus::iextp::v1_01 {

// IEX Generated Identifier
struct TradeId {

    static constexpr const char* name = "Trade Id";
    static constexpr std::size_t size =  8;
    using type = std::int64_t;

    // default constructor
    constexpr TradeId()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit TradeId(const std::int64_t value)
     : value{ value } {}

    // get value of TradeId field
    [[nodiscard]] std::int64_t get() const {
        return value;
    }

  protected:
    std::int64_t value;
};
}
