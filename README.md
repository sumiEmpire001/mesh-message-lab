# Mesh Message Lab

Portable C++11 framing and duplicate-suppression primitives for small Arduino/ESP32 mesh nodes.

## Features
- Fixed-size 96-byte payloads; no heap allocation in the codec.
- Versioned frame encoder/decoder with strict length checks.
- CRC-16/CCITT-FALSE error detection and output-preserving decode failures.
- 32-packet sequence window with 16-bit rollover handling, duplicate detection and stale-packet rejection.
- CMake/CTest host tests and GitHub Actions compiler checks.

## Host tests
```sh
cmake -S . -B build
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Arduino / ESP32 notes
The codec is hardware-independent and can be included from Arduino sketches. The current example is a serial loopback demonstration, not a radio driver. Check include paths and board core compatibility before building on an Uno or ESP32.

CRC is not authentication or encryption. The sequence window is per peer and RAM-only; it resets on reboot and is not a secure anti-replay mechanism. Production radio deployments need authenticated encryption, persistent replay state, routing, collision handling, link monitoring and regulatory review. No physical radio hardware has been tested.
