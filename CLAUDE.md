# Beer Flow Monitor

6-tap draft beer flow monitoring system. Arduino Mega 2560 + hall-effect flow sensors + Nextion display.

## Connected Hardware

- **Arduino Mega 2560 Rev3** -- `/dev/cu.usbmodem2114101`, FQBN `arduino:avr:mega`
- **Nextion NX8048P050-011C-Y** -- 5" 800x480 capacitive touch TFT (Intelligent series), connected on Serial1 (pins 18/19) at 9600 baud. Requires HMI project with fonts uploaded before `xstr` works. See `docs/nextion-display.md`.
- 16x2 I2C LCD at `0x27` (early testing, secondary)

## Toolchain

- `arduino-cli` 1.4.1 (Homebrew) -- compile/upload from CLI
- Arduino AVR core 1.8.7
- Python 3.13 + `pyserial` 3.5 -- serial comms from host
- Arduino IDE 2.x at `/Applications/Arduino IDE.app`

## Project Layout

- `docs/` -- all system documentation (see `docs/README.md` for index)
- `sketches/` -- Arduino sketches for this project
- `~/Documents/Arduino/` -- Arduino global sketches directory

## Hardware Documentation

- `docs/nextion-display.md` -- Nextion display specs, wiring, serial protocol, command reference, HMI workflow, common pitfalls
- `docs/flow-monitor.md` -- Arduino Mega 2560 setup, pin assignments, dev environment, existing test sketches
- `docs/hardware-and-fittings.md` -- Physical draft system hardware (couplers, clamps, barbs)
- `docs/beer-lines-and-tubing.md` -- Tubing specs, line lengths, restriction sections, gas config
- `docs/system-overview.md` -- High-level system architecture
