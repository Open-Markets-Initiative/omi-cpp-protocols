// Eurex.T7.Eobi.Fbe.v13.0: types/MultiLegReportingType.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

namespace eurex::t7::eobi::fbe::v13_0 {


// 
struct MultiLegReportingType {

    static constexpr auto name = "Multi Leg Reporting Type";
    static constexpr std::size_t size = 1;
    using type = std::uint8_t;
static const type no_value = 0xFF;
static const type maximum_value = 3;
static const type minimum_value = 1;

    // default constructor: the null the model states, so an unset field reads as no value
    constexpr MultiLegReportingType()
     : value{ no_value } {}

    // standard constructor
    constexpr explicit MultiLegReportingType(const std::uint8_t &value)
     : value{ value } {}

    // get value of MultiLegReportingType field
    [[nodiscard]] std::uint8_t get() const {
        return value;
    }

    // value, or empty where it equals the null sentinel
    [[nodiscard]] std::optional<std::uint8_t> try_get() const {
        const auto current = get();
        return current == no_value ? std::nullopt : std::optional<std::uint8_t>{ current };
    }

  protected:
    std::uint8_t value;
};
}
