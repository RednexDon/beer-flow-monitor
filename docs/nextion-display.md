# Nextion NX8048P050-011C-Y -- Display Reference

## Model Overview

**Nextion Intelligent Series ("P" series)** 5.0-inch HMI display with enclosure.

| Parameter              | Value                                   |
| ---------------------- | --------------------------------------- |
| Model                  | NX8048P050-011C-Y                       |
| Resolution             | 800 x 480                               |
| Color depth            | 65K (16-bit RGB565)                     |
| Touch                  | Capacitive                              |
| MCU                    | 200 MHz                                 |
| Flash                  | 120 MB                                  |
| SRAM                   | 512 KB                                  |
| EEPROM                 | 1024 bytes                              |
| Serial buffer          | 4096 bytes                              |
| Brightness             | 300 nits, adjustable 0-100%             |
| Operating voltage      | 4.65V - 6.5V (typical 5V)               |
| Operating current      | 220 mA at 5V, 100% brightness           |
| **Recommended supply** | **5V, 1.0A DC** (separate from Arduino) |

### Intelligent Series Extras (vs Basic/Enhanced)

- RTC (CR1220 battery)
- 8 GPIO pins (IO0-IO7), 3.3V logic; IO6-IO7 support PWM
- Audio output (1.25mm 2-pin connector, 16 ohm 0.5W speaker)
- microSD slot (FAT32, max 32 GB, Class 10)
- Video/animation playback, transparent PNG, draggable components

## Wiring to Arduino Mega 2560

**Use Serial2 (pins 16/17)** -- Serial1 (pins 18/19) conflicts with flow sensor
interrupt pins. Cross TX/RX.

| Nextion Pin | Color (typical) | Arduino Mega Pin                            |
| ----------- | --------------- | ------------------------------------------- |
| +5V         | Red             | **External 5V supply** (NOT Arduino 5V pin) |
| TX          | Blue            | Pin 17 (RX2)                                |
| RX          | Yellow          | Pin 16 (TX2)                                |
| GND         | Black           | GND (common ground with Arduino + supply)   |

**Voltage levels:** Nextion TX is 5.0V, RX accepts 2.0-5.0V. No level shifter
needed with the Mega.

### Power -- CRITICAL

Do NOT power the Nextion from the Arduino's 5V pin. The display draws 220 mA
which will overload the onboard regulator. Use a separate 5V/1A supply (USB
phone charger works). The included power supply test board has a micro-USB jack
for this. **Connect grounds together** (Arduino GND + supply GND + Nextion GND).

## Serial Protocol

Every command is ASCII text terminated with **three 0xFF bytes**.

```cpp
void sendCmd(const char *cmd) {
  Serial2.print(cmd);
  Serial2.write(0xFF);
  Serial2.write(0xFF);
  Serial2.write(0xFF);
}
```

Default baud: **9600**. Change with `baud=115200` (temporary) or `bauds=115200`
(persistent). Set in Program.s of the HMI project.

## Font Resources -- IMPORTANT

**The Nextion has NO built-in fonts.** The `xstr` command requires a font
resource ID that references a font uploaded as part of an HMI project. Without
an HMI project loaded, `xstr` returns error `0x05` (Invalid Font ID).

You MUST upload a minimal HMI project (via SD card or serial) that contains at
least one font before text commands will work. See "HMI Project Workflow" below.

## Commands That Work Without an HMI Project

These pure drawing commands need only coordinates and colors:

| Command | Syntax                   | Description                   |
| ------- | ------------------------ | ----------------------------- |
| `cls`   | `cls color`              | Clear screen, fill with color |
| `fill`  | `fill x,y,w,h,color`     | Fill rectangle                |
| `line`  | `line x1,y1,x2,y2,color` | Draw line                     |
| `draw`  | `draw x1,y1,x2,y2,color` | Hollow rectangle              |
| `cir`   | `cir x,y,r,color`        | Hollow circle                 |
| `cirs`  | `cirs x,y,r,color`       | Filled circle                 |
| `rest`  | `rest`                   | Reboot display                |

## Commands That Require an HMI Project

| Command       | Syntax                                             | Requires                   |
| ------------- | -------------------------------------------------- | -------------------------- |
| `xstr`        | `xstr x,y,w,h,fontID,pco,bco,xcen,ycen,sta,"text"` | Font resource              |
| `pic`         | `pic x,y,picID`                                    | Picture resource           |
| `picq`        | `picq x,y,w,h,picID`                               | Picture resource           |
| `play`        | `play ch,resID,loop`                               | Audio resource             |
| Component ops | `t0.txt="Hello"`                                   | Page/component definitions |

### xstr Parameter Reference

| Parameter | Description                                                     |
| --------- | --------------------------------------------------------------- |
| x, y      | Upper-left corner                                               |
| w, h      | Width, height of text area                                      |
| fontID    | Font resource ID (from HMI project, starting at 0)              |
| pco       | Text color (RGB565)                                             |
| bco       | Background color (or pic ID if sta=0/2)                         |
| xcen      | H-align: 0=left, 1=center, 2=right                              |
| ycen      | V-align: 0=top, 1=center, 3=bottom                              |
| sta       | Background: 0=crop image, 1=solid color, 2=image, 3=transparent |
| "text"    | String to display                                               |

## Color Constants (RGB565)

| Name   | Value | RGB           |
| ------ | ----- | ------------- |
| BLACK  | 0     | (0,0,0)       |
| WHITE  | 65535 | (255,255,255) |
| RED    | 63488 | (255,0,0)     |
| GREEN  | 2016  | (0,255,0)     |
| BLUE   | 31    | (0,0,255)     |
| YELLOW | 65504 | (255,255,0)   |
| GRAY   | 33840 | (128,128,128) |
| BROWN  | 48192 | (188,143,0)   |

RGB565 formula: `(R/8)*2048 + (G/4)*32 + (B/8)`

## System Variables

| Variable         | Range       | Description                                             |
| ---------------- | ----------- | ------------------------------------------------------- |
| `dp`             | 0-N         | Current page ID                                         |
| `dim` / `dims`   | 0-100       | Brightness (temporary / persistent)                     |
| `baud` / `bauds` | 2400-921600 | Baud rate (temporary / persistent)                      |
| `sleep`          | 0/1         | Sleep mode                                              |
| `bkcmd`          | 0-3         | Return data level: 0=none, 1=errors, 2=errors+ok, 3=all |
| `sys0-sys2`      | 32-bit      | Global temp integer variables                           |
| `rtc0-rtc6`      | various     | RTC: year, month, day, hour, min, sec, weekday          |
| `rand`           | read-only   | Random value (set range with `randset min,max`)         |

## Return Codes

Return data is also terminated with 0xFF 0xFF 0xFF. First byte = type:

| Code | Meaning                                      |
| ---- | -------------------------------------------- |
| 0x00 | Invalid instruction                          |
| 0x01 | Success                                      |
| 0x05 | **Invalid font ID**                          |
| 0x65 | Touch event (pageID, compID, event)          |
| 0x70 | String data response                         |
| 0x71 | Numeric data response (4-byte little-endian) |
| 0x86 | Entered sleep mode                           |
| 0x87 | Woke from sleep                              |
| 0x88 | **Nextion Ready** (sent after boot)          |

## Startup Sequence

On power-on the Nextion sends:
```
0x00 0x00 0x00 0xFF 0xFF 0xFF    // startup
0x88 0xFF 0xFF 0xFF              // ready
```

Wait for `0x88` (or use `delay(1000)`) before sending commands.

## HMI Project Workflow

### Nextion Editor (Windows only)

The Nextion Editor is required to create HMI projects and font resources.
No macOS native version -- use a Windows VM, Boot Camp, or Wine.

1. Create new project, select model **NX8048P050-011C**
2. **Tools > Font Generator** to create `.zi` font files (e.g. Arial 16/24/32pt)
3. Import fonts into Font Resource pane (assigned IDs starting at 0)
4. Optionally design pages with components, or leave blank for serial-driven UI
5. Set baud in Program.s: `bauds=115200`
6. Compile: **File > TFT File Output** produces a `.tft` file

### Upload via microSD Card

1. FAT32 format, max 32 GB, Class 10
2. Place exactly ONE `.tft` file on root -- no other files
3. **macOS creates hidden files** (`.Spotlight-V100`, `.fseventsd`, `.Trashes`)
   that confuse the Nextion. Format on Windows, or clean with `dot_clean`
4. Power off Nextion, insert card, power on
5. Auto-uploads (progress bar on screen), then reboot
6. Remove card

### Upload via Serial

Connect USB-to-TTL adapter directly to Nextion, use Editor's Upload function.
Or programmatic upload: send `whmi-wri filesize,baud,0`, wait for `0x05`,
send `.tft` in 4096-byte chunks, wait for `0x05` after each.

## Operational Commands

| Command    | Syntax             | Description                                         |
| ---------- | ------------------ | --------------------------------------------------- |
| `page`     | `page N`           | Switch to page N                                    |
| `ref`      | `ref compID`       | Force-refresh a component                           |
| `vis`      | `vis compID,0/1`   | Hide/show component                                 |
| `click`    | `click compID,1/0` | Simulate press/release                              |
| `tsw`      | `tsw compID,0/1`   | Disable/enable touch on component                   |
| `get`      | `get attr`         | Request value (Nextion sends 0x70 or 0x71 response) |
| `print`    | `print val`        | Send numeric to MCU                                 |
| `doevents` | `doevents`         | Force screen refresh during long loops              |
| `code_c`   | `code_c`           | Clear serial command buffer                         |

## Waveform Commands

| Command | Syntax               | Description                   |
| ------- | -------------------- | ----------------------------- |
| `add`   | `add wfID,ch,val`    | Add data point (0-255)        |
| `addt`  | `addt wfID,ch,count` | Bulk-add via transparent mode |
| `cle`   | `cle wfID,ch`        | Clear (ch 255 = all)          |

## EEPROM Commands

| Command | Syntax           | Description                   |
| ------- | ---------------- | ----------------------------- |
| `wepo`  | `wepo val,addr`  | Write to EEPROM (addr 0-1023) |
| `repo`  | `repo dest,addr` | Read from EEPROM              |

## GPIO Commands

| Command  | Syntax                 | Description                              |
| -------- | ---------------------- | ---------------------------------------- |
| `cfgpio` | `cfgpio pin,mode,comp` | Configure pin (0=input, 2=output, 3=PWM) |

Access via `pio0`-`pio7` (digital), `pwm6`-`pwm7` (PWM duty 0-100), `pwmf` (frequency Hz).

## Common Pitfalls

1. **Power from Arduino** -- Display flickers, Arduino resets. Use separate 5V/1A supply.
2. **No fonts loaded** -- `xstr` fails with 0x05. Must upload HMI project with fonts.
3. **TX/RX swapped** -- No communication. Cross the wires.
4. **Missing 0xFF terminator** -- Commands silently ignored.
5. **Commands before boot** -- Lost. Wait for 0x88 or delay 1 second.
6. **macOS SD card** -- Hidden files break upload. Format on Windows or `dot_clean`.
7. **Wrong model in Editor** -- "Model does not match" error on upload.
8. **Baud mismatch** -- Garbage data. Start at 9600, change both sides together.
9. **Serial buffer overflow** -- Don't blast >4096 bytes without pauses.
10. **Integer-only math** -- No floats. Use fixed-point (multiply by 100, divide at display).
