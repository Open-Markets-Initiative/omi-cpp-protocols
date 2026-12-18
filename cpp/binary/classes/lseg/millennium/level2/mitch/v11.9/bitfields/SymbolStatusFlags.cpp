// Lseg.Millennium.Level2.Mitch.v11.9: bitfields/SymbolStatusFlags.cpp
#include "SymbolStatusFlags.hpp"

#include "../common/Print.hpp"
#include "../common/Wire.hpp"

namespace lseg::millennium::level2::mitch::v11_9 {

SymbolStatusFlags::SymbolStatusFlags(std::uint8_t raw) : raw_(raw) {}

bool SymbolStatusFlags::firm_quote() const { return (raw_ & static_cast<std::uint8_t>(0x20)) != 0; }
void SymbolStatusFlags::set_firm_quote(bool value) { raw_ = static_cast<std::uint8_t>(value ? (raw_ | static_cast<std::uint8_t>(0x20)) : (raw_ & ~static_cast<std::uint8_t>(0x20))); }

std::uint8_t SymbolStatusFlags::raw() const { return raw_; }
void SymbolStatusFlags::set_raw(std::uint8_t value) { raw_ = value; }

std::size_t SymbolStatusFlags::decode(const std::byte* data, std::size_t length) {
    wire::require("SymbolStatusFlags", wire_size, length);
    raw_ = wire::read_u8(data);
    return wire_size;
}

std::size_t SymbolStatusFlags::encode(std::byte* data, std::size_t capacity) const {
    wire::require_capacity("SymbolStatusFlags", wire_size, capacity);
    wire::write_u8(data, raw_);
    return wire_size;
}

std::size_t SymbolStatusFlags::encoded_size() const {
    return wire_size;
}

void SymbolStatusFlags::print(std::ostream& out) const {
    out << "SymbolStatusFlags{";
    out << "firm_quote=";
    out << (firm_quote() ? "true" : "false");
    out << '}';
}

bool SymbolStatusFlags::operator==(const SymbolStatusFlags& other) const {
    return raw_ == other.raw_;
}

bool SymbolStatusFlags::operator!=(const SymbolStatusFlags& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& out, const SymbolStatusFlags& value) {
    value.print(out);
    return out;
}

} // namespace lseg::millennium::level2::mitch::v11_9
