// Lseg.Millennium.Level2.Mitch.v11.9: bitfields/AddOrderFlags.hpp
#pragma once

#include <cstddef>
#include <cstdint>

namespace lseg::millennium::level2::mitch::v11_9 {

// Add Order Flags
struct AddOrderFlags {

    // underlying type
    using type = std::uint8_t;

    static constexpr const char* name = "Add Order Flags";
    static constexpr std::size_t size = 1;

    struct mask {
        static const type MarketOrder = 0x10;
        static const type PrivateRfq = 0x40;
    };

    // default constructor
    constexpr AddOrderFlags()
     : value{ 0 } {}

    // Market Order
    [[nodiscard]] constexpr bool MarketOrder() const {
        return value & mask::MarketOrder;
    }

    // Private RFQ
    [[nodiscard]] constexpr bool PrivateRfq() const {
        return value & mask::PrivateRfq;
    }

    // all bits
    [[nodiscard]] constexpr type get() const {
        return value;
    }

  protected:
    type value;
};
}
