#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace mesh {
static const std::size_t kMaxPayload = 96;
static const std::uint8_t kVersion = 1;

struct Frame {
    std::uint16_t sender, sequence;
    std::uint8_t type, length;
    std::array<std::uint8_t, kMaxPayload> payload;
    Frame() : sender(0), sequence(0), type(0), length(0), payload() {}
};

inline std::uint16_t crc16(const std::uint8_t* data, std::size_t size) {
    if (!data && size != 0) return 0;
    std::uint16_t crc = 0xFFFF;
    for (std::size_t i = 0; i < size; ++i) {
        crc ^= static_cast<std::uint16_t>(data[i]) << 8;
        for (int bit = 0; bit < 8; ++bit) {
            crc = (crc & 0x8000u)
                ? static_cast<std::uint16_t>((crc << 1) ^ 0x1021u)
                : static_cast<std::uint16_t>(crc << 1);
        }
    }
    return crc;
}

inline bool encode(const Frame& frame, std::uint8_t* output,
                   std::size_t capacity, std::size_t& written) {
    written = 0;
    if (!output || frame.sender == 0 || frame.length > kMaxPayload ||
        capacity < 10u + frame.length) return false;

    output[0] = 0x4D;
    output[1] = kVersion;
    output[2] = static_cast<std::uint8_t>(frame.sender >> 8);
    output[3] = static_cast<std::uint8_t>(frame.sender);
    output[4] = static_cast<std::uint8_t>(frame.sequence >> 8);
    output[5] = static_cast<std::uint8_t>(frame.sequence);
    output[6] = frame.type;
    output[7] = frame.length;
    for (std::size_t i = 0; i < frame.length; ++i) output[8 + i] = frame.payload[i];

    const std::uint16_t checksum = crc16(output, 8u + frame.length);
    output[8u + frame.length] = static_cast<std::uint8_t>(checksum >> 8);
    output[9u + frame.length] = static_cast<std::uint8_t>(checksum);
    written = 10u + frame.length;
    return true;
}

inline bool decode(const std::uint8_t* input, std::size_t size, Frame& output) {
    if (!input || size < 10 || input[0] != 0x4D || input[1] != kVersion ||
        input[7] > kMaxPayload || size != 10u + input[7]) return false;

    const std::uint16_t expected = crc16(input, size - 2);
    const std::uint16_t actual = static_cast<std::uint16_t>(
        (static_cast<std::uint16_t>(input[size - 2]) << 8) | input[size - 1]);
    if (expected != actual) return false;

    Frame candidate;
    candidate.sender = static_cast<std::uint16_t>(
        (static_cast<std::uint16_t>(input[2]) << 8) | input[3]);
    candidate.sequence = static_cast<std::uint16_t>(
        (static_cast<std::uint16_t>(input[4]) << 8) | input[5]);
    candidate.type = input[6];
    candidate.length = input[7];
    if (candidate.sender == 0) return false;
    for (std::size_t i = 0; i < candidate.length; ++i) candidate.payload[i] = input[8 + i];
    output = candidate;
    return true;
}

enum class SequenceResult { New, Duplicate, TooOld, Ambiguous, Invalid };

// Per-peer 32-packet modular window. A half-range delta is ambiguous by definition.
class SequenceWindow {
public:
    SequenceWindow() : initialized_(false), newest_(0), bitmap_(0) {}

    SequenceResult observe(std::uint16_t sequence) {
        if (!initialized_) {
            initialized_ = true;
            newest_ = sequence;
            bitmap_ = 1u;
            return SequenceResult::New;
        }
        const std::uint16_t forward = static_cast<std::uint16_t>(sequence - newest_);
        if (forward == 0x8000u) return SequenceResult::Ambiguous;
        if (forward != 0 && forward < 0x8000u) {
            bitmap_ = forward >= 32u ? 1u : static_cast<std::uint32_t>((bitmap_ << forward) | 1u);
            newest_ = sequence;
            return SequenceResult::New;
        }
        const std::uint16_t age = static_cast<std::uint16_t>(newest_ - sequence);
        if (age >= 32u) return SequenceResult::TooOld;
        const std::uint32_t mask = static_cast<std::uint32_t>(1u << age);
        if ((bitmap_ & mask) != 0) return SequenceResult::Duplicate;
        bitmap_ |= mask;
        return SequenceResult::New;
    }

    void reset() { initialized_ = false; newest_ = 0; bitmap_ = 0; }

private:
    bool initialized_;
    std::uint16_t newest_;
    std::uint32_t bitmap_;
};
}
