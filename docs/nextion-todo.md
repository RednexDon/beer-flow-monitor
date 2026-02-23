# Nextion Editor -- Setup TODO

Minimal HMI project to get font resources onto the display. Once fonts are
loaded, the Arduino drives everything over serial. No need to design a UI in
the editor.

## Steps (Windows Machine)

1. **Download & install [Nextion Editor](https://nextion.tech/nextion-editor/)** (free, Windows only)

2. **Create new project**
   - Select model **NX8048P050-011C** (must match exactly or upload fails)
   - Pick display orientation (horizontal for bar setup)

3. **Generate fonts** -- this is the key part
   - **Tools > Font Generator**
   - Create 2-3 `.zi` font files at useful sizes:
     - Arial 16pt (small labels)
     - Arial 24pt (tap names)
     - Arial 32pt (flow numbers, big readouts)
   - Each font gets an ID starting at 0 -- these are the `fontID` values
     used in `xstr` commands from the Arduino

4. **Import fonts** into the Font Resource pane (bottom-left in editor)

5. **Set baud rate** in `Program.s` (startup script):
   ```
   bauds=9600
   ```
   Or `115200` for faster comms -- just match it on the Arduino side.

6. **Leave the page blank** -- one blank page with fonts loaded is enough.
   Arduino draws everything via `xstr`, `fill`, `cls`, etc.

7. **Compile** -- **File > TFT File Output** -- produces a `.tft` file

## Upload via SD Card

1. FAT32 format, max 32 GB, Class 10
2. Place **only** the `.tft` file on root -- nothing else
3. **Format the card on Windows** -- macOS drops hidden files
   (`.Spotlight-V100`, `.fseventsd`, `.Trashes`) that confuse the Nextion
4. Power off display, insert card, power on
5. Auto-uploads (progress bar on screen), then reboots
6. Remove card

## After Upload

Once the `.tft` is loaded, `xstr` works from the Arduino over serial. The
Windows machine is only needed for this initial font generation + compile
step. Only go back if adding new fonts or picture resources.
