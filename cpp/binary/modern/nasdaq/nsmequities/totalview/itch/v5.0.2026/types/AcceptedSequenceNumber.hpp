// Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026: types/AcceptedSequenceNumber.hpp
#pragma once

#include <array>
#include <cstddef>
#include <string>

namespace nasdaq::nsmequities::totalview::itch::v5_0_2026 {


// The sequence number in ASCII of the next Sequenced Message to be sent. Left padded with spaces.
struct AcceptedSequenceNumber {

    static constexpr auto name = "Accepted Sequence Number";
    static constexpr std::size_t size = 20;

    // underlying type
    using type = std::array<char, size>;

    // default constructor
    constexpr AcceptedSequenceNumber()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit AcceptedSequenceNumber(const type &value)
     : value{ value } {}

    // get value of AcceptedSequenceNumber field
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
