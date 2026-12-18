# C++ companion: bounded mesh frame codec
Portable C++11 frame encoder/decoder for constrained Arduino/ESP32 nodes.
Wire format: magic, protocol version, sender ID, sequence, type, payload length,
payload (0–96 bytes), CRC-16/CCITT-FALSE-style polynomial 0x1021 with 0xFFFF
initial value. Decoder rejects truncation, extra bytes, unsupported versions,
oversized payloads and corrupt CRCs. Caller owns transport, retry, replay-window,
peer authentication and encryption. CRC is error detection, NOT authentication.
No radio hardware or RF behavior is tested. Use a secure authenticated transport
for hostile networks; sequence wrap/replay policy belongs to the application.
Build: cmake -S . -B build && cmake --build build && ctest --test-dir build.
