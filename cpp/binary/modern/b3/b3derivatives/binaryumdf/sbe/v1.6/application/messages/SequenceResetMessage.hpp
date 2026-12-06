// B3.B3Derivatives.BinaryUmdf.Sbe.v1.6: application/messages/SequenceResetMessage.hpp
#pragma once


namespace b3::b3derivatives::binaryumdf::sbe::v1_6 {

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
