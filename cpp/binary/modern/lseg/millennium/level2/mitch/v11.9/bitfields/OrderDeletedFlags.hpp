// Lseg.Millennium.Level2.Mitch.v11.9: bitfields/OrderDeletedFlags.hpp
#pragma once

#include <cstddef>
#include <cstdint>

namespace lseg::millennium::level2::mitch::v11_9 {

// Order Deleted Flags
struct OrderDeletedFlags {

    // underlying type
    using type = std::uint8_t;

    static constexpr const char* name = "Order Deleted Flags";
    static constexpr std::size_t size = 1;

    struct mask {
        static const type FirmQuote = 0x20;
    };

    // default constructor
    constexpr OrderDeletedFlags()
     : value{ 0 } {}

    // Firm Quote
    [[nodiscard]] constexpr bool FirmQuote() const {
        return value & mask::FirmQuote;
    }

    // all bits
    [[nodiscard]] constexpr type get() const {
        return value;
    }

  protected:
    type value;
};
}
