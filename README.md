# OpenKT Display · v0.1.0

<p align="center"><img alt="Firmware v0.1.0" src="https://img.shields.io/badge/firmware-v0.1.0-c4ff63?style=flat-square&labelColor=1a2024"> <img alt="UART receive only" src="https://img.shields.io/badge/UART-RX%20only-ffd697?style=flat-square&labelColor=1a2024"></p>
<p align="center"><a href="README.ru.md">Русская версия</a></p>

Archived passive UART receiver kept for comparison. It never sends commands to the controller.

[Changelog](CHANGELOG.md) · [Project changelog](../../CHANGELOG.md) · [Image](KT-Display-ESP32-v0.1.0.bin) · [SHA256](SHA256SUMS) · [Panel](panel.html)

## Features

- ESP32-WROOM-32 DevKit V1 with 4 MB flash
- UART2 RX on GPIO16 at 9600 8N1
- Demo mode and local HTTP interface
- Last 8,192 raw RX bytes with CSV export
- Candidate 12-byte frame decoding starting with 0x41

TX, OTA, BLE, settings transmission and continuous polling are not part of this version.

## Check

Open panel.html for a local preview. After flashing, join the access point configured in local src/config.h and open http://192.168.4.1/.

    c++ -std=c++11 -Wall -Wextra tests/protocol.cpp -o /tmp/kt-test
    /tmp/kt-test
    python3 tools/trace.py tests/sample.csv

## Bench limits

A controller may stay silent until the display sends a request. An empty CSV does not prove that the KT controller is faulty. Never connect 5 V, LOCK or display power to ESP32 GPIO. Use a classic ESP32 without PSRAM.
