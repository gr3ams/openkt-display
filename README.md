# OpenKT Display · v0.1.1-dev

<p align="center"><img alt="Firmware v0.1.1-dev" src="https://img.shields.io/badge/firmware-v0.1.1--dev-c4ff63?style=flat-square&labelColor=1a2024"> <img alt="UART receive only" src="https://img.shields.io/badge/UART-RX%20only-ffd697?style=flat-square&labelColor=1a2024"></p>
<p align="center"><a href="README.ru.md">Русская версия</a></p>

Archived passive build for replaying the first capture. It does not transmit commands or replace the stock display.

[Changelog](CHANGELOG.md) · [Project changelog](../../CHANGELOG.md) · [Image](KT-Display-ESP32-v0.1.1-dev.bin) · [SHA256](SHA256SUMS) · [Panel](panel.html)

## Features

- UART2 receive on GPIO16 at 9600 8N1
- Counters for 0x00 and 0x41
- Ring buffer with the last 8,192 bytes
- Demo mode and telemetry-loss diagnostics
- CSV replay and browser panel tests

## Check

    c++ -std=c++11 -Wall -Wextra tests/replay.cpp -o /tmp/kt-replay
    /tmp/kt-replay < tests/KT-RX.csv | node tests/panel.cjs
    python3 tools/embed.py
    pio run -e kt

Use a classic ESP32-WROOM-32 DevKit V1 with 4 MB flash. Open panel.html for a local preview or use the access point from local src/config.h.

## Limits

TX, settings transmission, OTA and BLE are disabled. Keep separate captures for both directions. Verify KT levels and pinout before connecting GPIO. A controller that waits for an initial display frame may not answer.
