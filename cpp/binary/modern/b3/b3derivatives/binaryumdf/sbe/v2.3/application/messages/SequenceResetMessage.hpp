// B3.B3Derivatives.BinaryUmdf.Sbe.v2.3: application/messages/SequenceResetMessage.hpp
#pragma once


namespace b3::b3derivatives::binaryumdf::sbe::v2_3 {

#pragma pack(push, 1)

// SequenceReset_1Message
struct SequenceResetMessage {


    // parse method
    static SequenceResetMessage* parse(std::byte* buffer) {
        return reinterpret_cast<SequenceResetMessage*>(buffer);
    }

    // parse method const
    static const SequenceResetMessage* parse(const std::byte* buffer) {
        return reinterpret_cast<const SequenceResetMessage*>(buffer);
    }
};

#pragma pack(pop)
}
