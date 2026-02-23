# Beer Flow Monitor

6-tap draft beer flow monitoring system. Arduino Mega 2560 + hall-effect flow sensors + Nextion display.

## Connected Hardware

- **Arduino Mega 2560 Rev3** -- `/dev/cu.usbmodem2114101`, FQBN `arduino:avr:mega`
- **Nextion NX8048P050-011C-Y** -- 5" 800x480 capacitive touch TFT, 5V, serial TTL interface. Currently connected.
- 16x2 I2C LCD at `0x27` (early testing, secondary)

## Toolchain

- `arduino-cli` 1.4.1 (Homebrew) -- compile/upload from CLI
- Arduino AVR core 1.8.7
- Python 3.13 + `pyserial` 3.5 -- serial comms from host
- Arduino IDE 2.x at `/Applications/Arduino IDE.app`

## Project Layout

- `docs/` -- all system documentation (see `docs/README.md` for index)
- `~/Documents/Arduino/` -- Arduino sketches directory
