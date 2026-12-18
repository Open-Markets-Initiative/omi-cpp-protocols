// Jpx.OseDerivatives.GeniumInet.Itch.v5.0.6: messages/AddOrderWithMpid.hpp
#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <ostream>
#include <span>
#include <string_view>

#include "../common/Wire.hpp"
#include "../common/Print.hpp"
#include "../common/View.hpp"
#include "../enums/Side.hpp"
#include "../scalings/Price.hpp"
#include "../bitfields/OrderAttributes.hpp"
#include "../enums/LotType.hpp"

namespace jpx::osederivatives::geniuminet::itch::v5_0_6 {

// New order accepted (attributed).
class AddOrderWithMpid {
  public:
    static constexpr const char* name = "AddOrderWithMpid";

    // the bytes it reads, which it does not own: they must outlive it
    explicit AddOrderWithMpid(std::span<const std::byte> bytes) noexcept : bytes_{ bytes } {}

    std::span<const std::byte> bytes() const noexcept { return bytes_; }

    // the bytes every AddOrderWithMpid has, which a reader checks before it views them
    static constexpr std::size_t minimum_size = 43;
    static constexpr std::size_t fixed_size = 43;
    std::size_t encoded_size() const { return 43; }

    std::chrono::nanoseconds nanoseconds() const { return std::chrono::nanoseconds(static_cast<std::int64_t>(wire::read_u32_be(at(0)))); }

    std::uint64_t order_id() const { return wire::read_u64_be(at(4)); }

    std::uint32_t order_book_id() const { return wire::read_u32_be(at(12)); }

    Side side() const { return static_cast<Side>(wire::read_char(at(16))); }

    std::uint32_t order_book_position() const { return wire::read_u32_be(at(17)); }

    std::uint64_t quantity() const { return wire::read_u64_be(at(21)); }

    std::optional<Price> price() const {
        const auto raw = wire::read_i32_be(at(29));
        if (raw == static_cast<std::int32_t>(-2147483648LL)) { return std::nullopt; }
        return Price(static_cast<std::int64_t>(raw));
    }

    OrderAttributes order_attributes() const { return OrderAttributes{ bytes_.subspan(33) }; }

    LotType lot_type() const { return static_cast<LotType>(wire::read_u8(at(35))); }

    std::string_view participant_id() const { return view::text(at(36), 7, ' '); }

    void print(std::ostream& out) const {
        out << "AddOrderWithMpid{";
        out << "nanoseconds=";
        out << nanoseconds().count();
        out << ", order_id=";
        out << order_id();
        out << ", order_book_id=";
        out << order_book_id();
        out << ", side=";
        out << side();
        out << ", order_book_position=";
        out << order_book_position();
        out << ", quantity=";
        out << quantity();
        out << ", price=";
        print::optional(out, price());
        out << ", order_attributes=";
        order_attributes().print(out);
        out << ", lot_type=";
        out << lot_type();
        out << ", participant_id=";
        print::text(out, participant_id());
        out << '}';
    }

  private:
    const std::byte* at(std::size_t offset) const noexcept { return bytes_.data() + offset; }

    std::span<const std::byte> bytes_;
};

inline std::ostream& operator<<(std::ostream& out, const AddOrderWithMpid& value) {
    value.print(out);
    return out;
}

} // namespace jpx::osederivatives::geniuminet::itch::v5_0_6
