// Iex.IexEquities.DeepPlus.Snap.v1.06: types/OrderId.hpp
#pragma once

#include <cstddef>
#include <cstdint>

namespace iex::iexequities::deepplus::snap::v1_06 {

// Order ID of new order
struct OrderId {

    static constexpr const char* name = "Order Id";
    static constexpr std::size_t size =  8;
    using type = std::int64_t;

    // default constructor
    constexpr OrderId()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit OrderId(const std::int64_t value)
     : value{ value } {}

    // get value of OrderId field
    [[nodiscard]] std::int64_t get() const {
        return value;
    }

  protected:
    std::int64_t value;
};
}
