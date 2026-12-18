// Databento.MarketData.Normalized.Dbn.v3: types/Magic.hpp
#pragma once

#include <array>
#include <cstddef>
#include <string>

namespace databento::marketdata::normalized::dbn::v3 {


// The DBN magic string
struct Magic {

    static constexpr auto name = "Magic";
    static constexpr std::size_t size = 3;

    // underlying type
    using type = std::array<char, size>;
static constexpr type static_value = { { 'D', 'B', 'N' } };

    // default constructor
    constexpr Magic()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit Magic(const type &value)
     : value{ value } {}

    // get value of Magic field
    [[nodiscard]] std::string get() const {
        return std::string{value.data(), length()};
    }

    // runtime length of field: its characters up to the fill after the last of them, so a space
    // or a null inside the text is kept
    [[nodiscard]] std::size_t length() const {
        std::size_t index = size;
        for (; index > 0; --index) {
            if (value[index - 1] != '\0') { break; }
        }

        return index;
    }

  protected:
    type value;
};
}
