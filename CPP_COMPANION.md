# C++ companion: bounded mesh frame codec

The portable C++11 codec uses a 10-byte overhead, version 1, sender ID, 16-bit sequence, type, payload length, up to 96 payload bytes and CRC-16/CCITT-FALSE (polynomial 0x1021, initial value 0xFFFF). The decoder rejects null/truncated/oversized/extra data, unsupported versions, zero sender IDs and invalid CRCs without modifying the output frame on failure.

`SequenceWindow` tracks a 32-packet modular sequence window for one peer. It detects duplicates and packets older than the window, including across 16-bit rollover. Instantiate one window per peer and reset it when peer identity changes. It is volatile duplicate suppression, not authentication or persistent anti-replay protection.

Build and test with CMake/CTest. CRC detects accidental corruption only. Use authenticated encryption and trusted peer identity for hostile radio environments. The serial example does not use ESP-NOW, LoRa or Wi-Fi. No RF or physical board verification is claimed.
