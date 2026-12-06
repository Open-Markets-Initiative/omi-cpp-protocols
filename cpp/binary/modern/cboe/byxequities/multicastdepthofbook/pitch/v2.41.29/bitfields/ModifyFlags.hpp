// Cboe.ByxEquities.MulticastDepthOfBook.Pitch.v2.41.29: bitfields/ModifyFlags.hpp
#pragma once

#include <cstddef>
#include <cstdint>

namespace cboe::byxequities::multicastdepthofbook::pitch::v2_41_29 {

// Order Modify Flags
struct ModifyFlags {

    // underlying type
    using type = std::uint8_t;

    static constexpr const char* name = "Modify Flags";
    static constexpr std::size_t size = 1;

    struct mask {
        static const type Display = 0x01;
        static const type Priority = 0x02;
    };

    // default constructor
    constexpr ModifyFlags()
     : value{ 0 } {}

    // Order is displayed in the Cboe SIP quote
    [[nodiscard]] constexpr bool Display() const {
        return value & mask::Display;
    }

    // Maintain Priority
    [[nodiscard]] constexpr bool Priority() const {
        return value & mask::Priority;
    }

    // all bits
    [[nodiscard]] constexpr type get() const {
        return value;
    }

  protected:
    type value;
};
}
