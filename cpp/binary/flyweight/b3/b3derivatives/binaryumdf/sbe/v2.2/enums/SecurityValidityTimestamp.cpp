// B3.B3Derivatives.BinaryUmdf.Sbe.v2.2: enums/SecurityValidityTimestamp.cpp
#include "SecurityValidityTimestamp.hpp"

namespace b3::b3derivatives::binaryumdf::sbe::v2_2 {

std::string_view to_string(SecurityValidityTimestamp value) {
    switch (value) {
        case SecurityValidityTimestamp::NoEndDate: return "No End Date";
        default: return {};
    }
}

std::ostream& operator<<(std::ostream& out, SecurityValidityTimestamp value) {
    const auto name = to_string(value);
    if (!name.empty()) { return out << name; }
    return out << static_cast<long long>(value);
}

} // namespace b3::b3derivatives::binaryumdf::sbe::v2_2
