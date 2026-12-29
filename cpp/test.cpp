#include <cstdlib>
#include <iostream>
#include "mesh_frame.hpp"

static void check(bool condition, const char* message) {
    if (!condition) { std::cerr << "FAIL: " << message << "\n"; std::exit(1); }
}

int main() {
    using namespace mesh;
    const std::uint8_t vector[] = {'1','2','3','4','5','6','7','8','9'};
    check(crc16(vector, sizeof(vector)) == 0x29B1u, "CRC-16/CCITT-FALSE reference vector");
    check(crc16(nullptr, 1) == 0, "null CRC input rejected");
    Frame frame;
    frame.sender = 42; frame.sequence = 65535; frame.type = 3; frame.length = 3;
    frame.payload[0] = 1; frame.payload[1] = 2; frame.payload[2] = 255;
    std::uint8_t bytes[128] = {};
    std::size_t written = 99;
    check(encode(frame, bytes, sizeof(bytes), written) && written == 13, "encode valid frame");
    Frame decoded;
    check(decode(bytes, written, decoded), "decode valid frame");
    check(decoded.sender == 42 && decoded.sequence == 65535 &&
          decoded.length == 3 && decoded.payload[2] == 255, "round trip fields");
    Frame unchanged; unchanged.sender = 99;
    check(!decode(bytes, written - 1, unchanged) && unchanged.sender == 99, "truncation leaves output unchanged");
    check(!decode(bytes, written + 1, unchanged), "trailing bytes rejected");
    bytes[9] ^= 1;
    check(!decode(bytes, written, unchanged), "corrupt CRC rejected");
    check(!encode(frame, bytes, 12, written) && written == 0, "short output buffer rejected");
    frame.sender = 0;
    check(!encode(frame, bytes, sizeof(bytes), written), "zero sender rejected");
    frame.sender = 42; frame.length = 97;
    check(!encode(frame, bytes, sizeof(bytes), written), "oversized payload rejected");
    check(!decode(nullptr, 0, unchanged), "null frame rejected");

    SequenceWindow window;
    check(window.observe(65534) == SequenceResult::New, "first sequence");
    check(window.observe(65535) == SequenceResult::New, "next sequence");
    check(window.observe(0) == SequenceResult::New, "sequence rollover");
    check(window.observe(65535) == SequenceResult::Duplicate, "out-of-order duplicate");
    check(window.observe(65533) == SequenceResult::New, "late packet within window");
    check(window.observe(65533) == SequenceResult::Duplicate, "late duplicate");
    check(window.observe(100) == SequenceResult::New, "forward jump");
    check(window.observe(0) == SequenceResult::TooOld, "stale packet outside window");
    window.reset();
    check(window.observe(4) == SequenceResult::New, "window reset");

    SequenceWindow ambiguous;
    check(ambiguous.observe(7) == SequenceResult::New, "ambiguous test baseline");
    check(ambiguous.observe(static_cast<std::uint16_t>(7u + 0x8000u)) ==
          SequenceResult::Ambiguous, "half-range sequence delta is ambiguous");
    check(ambiguous.observe(8) == SequenceResult::New, "ambiguous packet does not mutate window");
    std::cout << "mesh tests passed\n";
}
