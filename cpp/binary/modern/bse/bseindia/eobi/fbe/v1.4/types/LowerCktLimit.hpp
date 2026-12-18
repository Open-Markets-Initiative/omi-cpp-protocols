// Bse.BseIndia.Eobi.Fbe.v1.4: types/LowerCktLimit.hpp
#pragma once

#include <cstddef>
#include <cstdint>

namespace bse::bseindia::eobi::fbe::v1_4 {

// Lower Circuit Limit Price
struct LowerCktLimit {

    static constexpr const char* name = "Lower Ckt Limit";
    static constexpr std::size_t size =  8;
    static constexpr std::size_t precision = 8;
    static constexpr double denominator = 100000000;
    using type = std::int64_t;
static const type no_value = 0x8000000000000000;

    // default constructor: the null the model states, where it states one
    constexpr LowerCktLimit()
     : value{ no_value } {}

    // constructor for LowerCktLimit field
    constexpr explicit LowerCktLimit(const std::int64_t value)
     : value{ value } {}

    // get underlying integer of LowerCktLimit field
    [[nodiscard]] std::int64_t integer() const {
        return value;
    }

    // does LowerCktLimit hold a value, rather than the one reserved for none
    [[nodiscard]] bool has_value() const {
        return integer() != no_value;
    }

    // decimal value of LowerCktLimit field
    [[nodiscard]] double get() const {
        return integer() / denominator;
    }

  protected:
    std::int64_t value;
};
}
