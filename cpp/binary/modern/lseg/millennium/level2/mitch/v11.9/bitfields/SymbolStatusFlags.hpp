// Lseg.Millennium.Level2.Mitch.v11.9: bitfields/SymbolStatusFlags.hpp
#pragma once

#include <cstddef>
#include <cstdint>

namespace lseg::millennium::level2::mitch::v11_9 {

// Symbol Status Flags
struct SymbolStatusFlags {

    // underlying type
    using type = std::uint8_t;

    static constexpr const char* name = "Symbol Status Flags";
    static constexpr std::size_t size = 1;

    struct mask {
        static const type FirmQuote = 0x20;
    };

    // default constructor
    constexpr SymbolStatusFlags()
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
