// Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026: types/RequestedSession.hpp
#pragma once

#include <array>
#include <cstddef>
#include <string>

namespace nasdaq::nsmequities::totalview::itch::v5_0_2026 {


// Specifies the session the client would like to log into, or all blanks to log into the currently active session.
struct RequestedSession {

    static constexpr auto name = "Requested Session";
    static constexpr std::size_t size = 10;

    // underlying type
    using type = std::array<char, size>;

    // default constructor
    constexpr RequestedSession()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit RequestedSession(const type &value)
     : value{ value } {}

    // get value of RequestedSession field
    [[nodiscard]] std::string get() const {
        return std::string{value.data() + start(), length()};
    }

    // first character of the text, past the spaces ahead of it
    [[nodiscard]] std::size_t start() const {
        std::size_t index = 0;
        while (index < size && value[index] == ' ') { ++index; }

        return index;
    }

    // runtime length of field: the text behind its leading spaces
    [[nodiscard]] std::size_t length() const {
        return size - start();
    }

  protected:
    type value;
};
}
