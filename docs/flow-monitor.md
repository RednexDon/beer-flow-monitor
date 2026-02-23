# Flow Monitor (Arduino)

## Overview

Arduino-based flow monitoring system for tracking beer flow across
all 6 taps. This is the software/electronics component of the project.

## Status

**Early prototyping** -- board connected, I2C display tested, flow sensor firmware not yet started.

## Intended Functionality

- Monitor flow rate and volume on each of the 6 taps
- Track per-keg consumption
- Detect anomalies (leaks, stuck-open taps)
- Provide real-time and historical data

## Hardware

| Component | Details |
|-----------|---------|
| Microcontroller | **Arduino Mega 2560 Rev3** |
| USB VID:PID | `2341:0042` |
| Serial port (macOS) | `/dev/cu.usbmodem2114101` |
| Display | **Nextion NX8048P050-011C-Y** -- 5" 800x480 capacitive touch TFT, 5V, serial TTL. Connected on Serial1 (pins 18/19). See [nextion-display.md](nextion-display.md) |
| Display (old) | 16x2 I2C LCD (address `0x27`) -- used for early testing |
| Flow sensors | Hall-effect flow sensors, one per line (model TBD) |
| Sensor placement | Inline on each beer line |

The Mega 2560 has 6 external interrupt-capable pins (digital 2, 3, 18, 19, 20, 21),
which is exactly enough to handle one hall-effect flow sensor per tap using
hardware interrupts.

### Connecting to the Board

1. Plug the Arduino Mega 2560 into any USB port (it uses a USB-B connector).
2. On macOS, the board appears as `/dev/cu.usbmodem*` -- the current address is
   `/dev/cu.usbmodem2114101`, but this can change depending on which USB port/hub
   is used.
3. Open the Arduino IDE and select:
   - **Board:** Arduino Mega or Mega 2560
   - **Port:** `/dev/cu.usbmodem2114101` (or whichever `/dev/cu.usbmodem*` port appears)
4. Serial monitor baud rate: **9600** (used by existing test sketches).

## Dev Environment

- **Arduino IDE 2.x** (`/Applications/Arduino IDE.app`)
- Arduino AVR core version **1.8.7**
- **`arduino-cli`** 1.4.1 (via Homebrew) -- compile and upload from the command line
- Arduino AVR core updated to **1.8.7** (via arduino-cli)
- Sketches directory: `~/Documents/Arduino/`
- Arduino config/libraries: `~/Library/Arduino15/`

### Installed Libraries

Ethernet, Firmata, Keyboard, LiquidCrystal, Mouse, SD, Servo, Stepper, TFT
(built-in set), plus **LiquidCrystal_I2C** (for the I2C LCD).

## Software (Preliminary)

- Firmware on Arduino reads flow sensor pulses via hardware interrupts
- Calculates flow rate and cumulative volume
- Data reporting method TBD (serial, WiFi, display, both?)

## Design Considerations

- Sensors must be food-safe / beverage-rated
- Must not introduce restriction that affects pour quality
- Must tolerate cleaning chemicals (BLC) during line cleaning
- Calibration needed per sensor for accuracy
- Operating pressure up to ~35-40 PSI

## Existing Test Sketches

Two early test sketches live in `~/Documents/Arduino/`:

| Sketch | Date | Purpose |
|--------|------|---------|
| `sketch_mar20f` | Mar 20, 2025 | I2C bus scanner -- scans addresses 1-126, prints results over serial |
| `sketch_mar20a` | Mar 26, 2025 | I2C LCD "Hello, World!" -- confirms the 16x2 LCD works at address `0x27` |

## Open Questions

- ~~Data output method~~ -- using Nextion 5" touch display for local UI
- Flow sensor model and placement in the line
- Enclosure and mounting
- Power supply
