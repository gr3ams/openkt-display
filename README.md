<h1 align="center">OpenKT Display</h1>
<p align="center"><strong>A pocket dashboard for Kunteng e-bike controllers.</strong><br>
One ESP32 hosts the entire interface. Open it on your phone, even without internet.</p>

<p align="center">
  <img alt="Firmware v0.1.0" src="https://img.shields.io/badge/firmware-v0.1.0-c4ff63?style=flat-square&amp;labelColor=1a2024">
  <img alt="ESP32 WROOM-32" src="https://img.shields.io/badge/ESP32-WROOM--32-bddffa?style=flat-square&amp;labelColor=1a2024">
  <img alt="PlatformIO with Arduino" src="https://img.shields.io/badge/PlatformIO-Arduino-bddffa?style=flat-square&amp;labelColor=1a2024">
  <img alt="UART receive only" src="https://img.shields.io/badge/UART-RX%20only-ffd697?style=flat-square&amp;labelColor=1a2024">
</p>

<p align="center">
  <a href="README.ru.md">По-русски</a> ·
  <a href="#quick-start">Quick start</a> ·
  <a href="#inside-a-frame">Inside a frame</a> ·
  <a href="#development">Development</a> ·
  <a href="https://github.com/gr3ams/openkt">OpenKT</a>
</p>

<p align="center">
  <img src="docs/images/demo.png" width="40%" alt="Demo showing 16.0 km/h, a 450 ms period and a decoded packet">
  &nbsp;&nbsp;
  <img src="docs/images/waiting.png" width="40%" alt="UART view waiting for a controller with the live values hidden">
</p>
<p align="center"><sub>Demo and idle views from browser tests. The v0.1.0 interface is in Russian and uses the original KT Display name.</sub></p>

OpenKT Display started with a snow drift trike, a 1,500 W hub motor and two broken displays. The LCD8 went dark after a voltage spike. The LCD3 still lit up for about three seconds. Could we catch a frame in that window?

The first build puts a dashboard and a UART recorder on one board. You can try the interface over USB power, inspect individual bytes and save a short capture for later.

> [!IMPORTANT]
> **Bench prototype · receive only.** The firmware builds and the decoder and browser tests pass. Communication with the target **KT48ZWSRKT-SJT02L** is still unverified. OpenKT Display sends no display requests or motor commands. A controller that waits for a display request may stay silent.

**Where does the code run?** OpenKT Display runs on the ESP32 and leaves the original KT firmware in place. [OpenKT](https://github.com/gr3ams/openkt) is the companion repository for controller research and a possible future firmware project.

## Quick start

Use a classic **ESP32-WROOM-32 DevKit** with 4 MB flash, a USB data cable and [PlatformIO](https://platformio.org/). Leave the KT harness disconnected. Uploading replaces the application on the board.

```sh
git clone https://github.com/gr3ams/openkt-display.git
cd openkt-display
```

1. In the project root, create a local `src/config.h` with a unique Wi-Fi password. If the file exists, change its password before sharing a build. Keep the header, firmware images and flash backups out of Git.

   ```cpp
   #pragma once
   #define KT_PASSWORD "replace-with-your-own-password"
   ```

2. Build and upload from the project root.

   ```sh
   pio run -e kt
   pio run -e kt -t upload
   ```

3. Join **`KT-Display-XXXX`** on your phone using that password. Stay connected when the phone reports no internet. Open **[http://192.168.4.1](http://192.168.4.1)**.
4. Tap **Демо** (Demo). Watch the speed cycle from 0 to 24 km/h and back. Tap **Тест обрыва** (Simulate dropout). The readings should disappear in about a second. Tap **Возобновить** (Resume) to bring them back.

The USB console runs at **115200 baud**. Run `pio device monitor -b 115200` and press EN to see startup diagnostics.

## What the dashboard shows

| View | What to look for |
| --- | --- |
| **Демо** · Demo | Synthetic packets pass through a separate instance of the same decoder. They never enter the physical RX log. |
| **Приём UART** · UART | Latest accepted frame, last 24 raw bytes, byte count, accepted frames and failed XOR checks. |
| **Калибровка скорости** · Speed | Enter travel in millimetres per signal period. The browser remembers it per device. Real speed stays blank until calibrated. |
| **Диагностика** · Diagnostics | Free heap, interrupted packets and raw B1/B8 codes. Voltage and power conversions still need validation. |

### Local HTTP interface

| Request | Response |
| --- | --- |
| `GET /` | Dashboard served from flash |
| `GET /data?demo=0` | Physical RX state as JSON |
| `GET /data?demo=1` | Simulator state as JSON |
| `GET /rx.csv` | Up to 8,192 recent RX bytes in RAM, including rejected frames |

Download captures before resetting the ESP32. The CSV columns are `index,read_ms,hex`. Timestamps record when firmware read a batch of bytes. Several bytes can share a timestamp.

## Inside a frame

The receiver listens on **UART2 · GPIO16 · 9600 8N1**. GPIO17 stays in input mode. The decoder looks for 12 bytes beginning with `0x41` and checks the XOR both with and without the header.

```text
Byte   00 01 02 03 04 05 06 07 08 09 10 11
HEX    41 10 00 01 C2 00 EE 20 0C 11 00 00
```

This [synthetic test frame](tests/sample.csv) has a period of `0x01C2` = **450 ms**. With the demo calibration of 2,000 mm per period, the speed is **16.0 km/h**. On a chain-driven trike, the distance per period depends on the gearing.

The decoder requires two accepted frames with the same XOR convention less than a second apart. After one second without an accepted frame, live readings expire. A single valid frame can still appear in the log.

> [!WARNING]
> The target connector pinout and signal levels are unverified. Keep battery voltage, LOCK and 5 V signals away from ESP32 GPIO. Keep the controller harness disconnected while the board is connected to a computer. The UI timeout only clears readings. It cannot stop a motor.

## Development

Run the protocol tests and inspect the sample capture on a computer. No board is required.

```sh
c++ -std=c++11 -Wall -Wextra tests/protocol.cpp -o /tmp/kt-test
/tmp/kt-test
python3 tools/trace.py tests/sample.csv
```

| File | Purpose |
| --- | --- |
| [src/main.cpp](src/main.cpp) | Wi-Fi access point, HTTP routes, UART and capture buffer |
| [src/kt.h](src/kt.h) | Streaming decoder, resynchronisation and demo generator |
| [panel.html](panel.html) | Mobile interface. Run `python3 tools/embed.py` after edits to regenerate `src/ui.h`. |
| [tests/browser.py](tests/browser.py) | Playwright and Chromium checks using simulated HTTP responses |
| [tools/trace.py](tools/trace.py) | Offline inspection of one direction of a recorded stream |

### Next milestones

- [ ] Verify the ESP32 build on hardware and record the actual KT connector levels.
- [ ] Compare independent LCD3 and controller captures against the decoder.
- [ ] Validate period, brake and error fields against known events.
- [ ] Evaluate display emulation on an isolated bench before adding settings.

**Contributing a trace?** Include the controller model, display revision, direction, UART format and a short description of what happened during capture. Remove private identifiers and credentials.

### Protocol references

[OSKD](https://github.com/dkomeza/oskd) · [Open Source KT Display wiki](https://github.com/dkomeza/open-source-kt-display/wiki/Communication-protocol) · [Electrotransport discussion](https://electrotransport.ru/index.php?topic=58478.0)

OpenKT Display is an independent project. The decoder implements working hypotheses from community research and keeps the raw bytes available for comparison.
