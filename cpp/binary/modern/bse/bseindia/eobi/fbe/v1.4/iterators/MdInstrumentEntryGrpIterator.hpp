// Bse.BseIndia.Eobi.Fbe.v1.4: iterators/MdInstrumentEntryGrpIterator.hpp
#pragma once

#include "../definitions.hpp"

namespace bse::bseindia::eobi::fbe::v1_4 {
// MdInstrumentEntryGrpIterator
struct MdInstrumentEntryGrpIterator {

    const std::byte* current = nullptr;
    // where the bytes walked end, or null where the caller states none
    const std::byte* end = nullptr;

    const InstrumentSummaryMessage* instrument_summary_message = nullptr;

    std::uint8_t no_md_entries = 0;
    std::uint8_t entry_index = 0;
    const std::byte* entry = nullptr;

    // initialize iterator over a packet's bytes
    void initialize(const std::byte* data, std::size_t length) {
        // a packet too short for the header holds no entries
        if (length < sizeof(InstrumentSummaryMessage)) {
            reset();
            return;
        }

        initialize(data);
        end = data + length;
    }

    // initialize iterator
    void initialize(const std::byte* data) {

        current = data;
        end = nullptr;

        instrument_summary_message = InstrumentSummaryMessage::parse(current);
        current += sizeof(InstrumentSummaryMessage);

        no_md_entries = instrument_summary_message->no_md_entries.get();
        entry_index = 0;
        entry = nullptr;
    }

    // next entry
    bool next() {

        if (entry_index >= no_md_entries) {
            return false;
        }

        // a count the bytes cannot hold (a corrupt packet) ends the walk where they end
        if (end != nullptr && current >= end) {
            return false;
        }

        entry = current;
        entry_index++;

        return true;
    }

    // advance past processed entry
    void advance(std::size_t bytes) {
        current += bytes;
    }

    // reset iterator
    void reset() {
        current = nullptr;
        end = nullptr;

        instrument_summary_message = nullptr;

        no_md_entries = 0;
        entry_index = 0;
        entry = nullptr;
    }
};
}
