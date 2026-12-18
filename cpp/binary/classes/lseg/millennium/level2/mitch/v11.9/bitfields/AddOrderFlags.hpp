// Lseg.Millennium.Level2.Mitch.v11.9: bitfields/AddOrderFlags.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <ostream>

namespace lseg::millennium::level2::mitch::v11_9 {

// Add Order Flags
class AddOrderFlags {
  public:
    // Bytes of this bitfield on the wire
    static constexpr std::size_t wire_size = 1;

    AddOrderFlags() = default;
    explicit AddOrderFlags(std::uint8_t raw);

    // Market Order: Market Order
    bool market_order() const;
    void set_market_order(bool value);

    // Private Rfq: Private RFQ
    bool private_rfq() const;
    void set_private_rfq(bool value);

    // The whole bitfield as its wire integer
    std::uint8_t raw() const;
    void set_raw(std::uint8_t value);

    // Read this from the bytes at data, and return how many were consumed; throws DecodeError when too few
    std::size_t decode(const std::byte* data, std::size_t length);
    // Write this to the bytes at data, and return how many were written; throws EncodeError when too few
    std::size_t encode(std::byte* data, std::size_t capacity) const;
    // How many bytes encode would write
    std::size_t encoded_size() const;
    void print(std::ostream& out) const;

    bool operator==(const AddOrderFlags& other) const;
    bool operator!=(const AddOrderFlags& other) const;

  private:
    std::uint8_t raw_{};
};

std::ostream& operator<<(std::ostream& out, const AddOrderFlags& value);

} // namespace lseg::millennium::level2::mitch::v11_9
