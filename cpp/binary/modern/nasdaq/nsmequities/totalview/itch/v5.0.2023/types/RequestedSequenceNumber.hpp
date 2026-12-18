// Nasdaq.NsmEquities.TotalView.Itch.v5.0.2023: types/RequestedSequenceNumber.hpp
#pragma once

#include <array>
#include <cstddef>
#include <string>

namespace nasdaq::nsmequities::totalview::itch::v5_0_2023 {


// Specifies the next sequence number in ASCII the client wants to receive upon connection, or 0 to start receiving the most recently generated message.
struct RequestedSequenceNumber {

    static constexpr auto name = "Requested Sequence Number";
    static constexpr std::size_t size = 20;

    // underlying type
    using type = std::array<char, size>;

    // default constructor
    constexpr RequestedSequenceNumber()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit RequestedSequenceNumber(const type &value)
     : value{ value } {}

    // get value of RequestedSequenceNumber field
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
