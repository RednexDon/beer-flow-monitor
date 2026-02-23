// Nextion Draw Test -- no HMI project/fonts required
// Uses only raw drawing commands (cls, fill, line, draw, cir, cirs)
// Connected on Serial1 (pins 18/19) at 9600 baud

#define nextion Serial1
#define NEXTION_BAUD 9600

void sendCmd(const char *cmd) {
  nextion.print(cmd);
  nextion.write(0xFF);
  nextion.write(0xFF);
  nextion.write(0xFF);
}

void setup() {
  Serial.begin(115200);
  nextion.begin(NEXTION_BAUD);

  Serial.println("Waiting for Nextion to boot...");
  delay(2000);  // wait for Nextion ready

  // Flush any startup data
  while (nextion.available()) nextion.read();

  // Enable error reporting so we can see what comes back
  sendCmd("bkcmd=3");
  delay(50);

  // Clear screen to black
  Serial.println("Sending: cls 0 (black)");
  sendCmd("cls 0");
  delay(200);

  // Top bar -- blue fill
  Serial.println("Sending: blue header bar");
  sendCmd("fill 0,0,800,60,31");
  delay(100);

  // Six tap indicators as filled circles in a row
  // Green = ready, spaced across the screen
  int colors[] = {2016, 2016, 63488, 2016, 65504, 2016};
  //               green green red    green yellow green
  const char *labels[] = {"Tap1:OK", "Tap2:OK", "Tap3:POUR", "Tap4:OK", "Tap5:LOW", "Tap6:OK"};

  for (int i = 0; i < 6; i++) {
    int cx = 67 + i * 133;  // center x for each circle
    int cy = 200;
    char buf[60];

    // Outer ring (white)
    snprintf(buf, sizeof(buf), "cir %d,%d,40,65535", cx, cy);
    Serial.print("Sending: "); Serial.println(buf);
    sendCmd(buf);
    delay(50);

    // Filled circle (status color)
    snprintf(buf, sizeof(buf), "cirs %d,%d,35,%d", cx, cy, colors[i]);
    Serial.print("Sending: "); Serial.println(buf);
    sendCmd(buf);
    delay(50);
  }

  // Divider line under circles
  sendCmd("line 20,260,780,260,33840");
  delay(50);

  // Bottom section -- draw rectangles as "data panels"
  for (int i = 0; i < 3; i++) {
    int x = 20 + i * 260;
    char buf[60];
    snprintf(buf, sizeof(buf), "draw %d,280,%d,380,33840", x, x + 240);
    sendCmd(buf);
    delay(50);

    // Small fill bar inside each panel (simulating a level indicator)
    int barHeight = 30 + i * 25;
    snprintf(buf, sizeof(buf), "fill %d,%d,%d,%d,2016", x + 10, 380 - barHeight, 220, barHeight);
    sendCmd(buf);
    delay(50);
  }

  // Bottom bar
  sendCmd("fill 0,420,800,60,31");
  delay(100);

  // Small decorative circles in the bottom bar
  for (int i = 0; i < 8; i++) {
    char buf[40];
    snprintf(buf, sizeof(buf), "cirs %d,450,5,65535", 100 + i * 85);
    sendCmd(buf);
    delay(30);
  }

  Serial.println("All draw commands sent.");
  Serial.println("Checking for Nextion responses...");
  delay(500);

  // Print any responses from the Nextion
  while (nextion.available()) {
    byte b = nextion.read();
    Serial.print("[0x");
    if (b < 0x10) Serial.print("0");
    Serial.print(b, HEX);
    Serial.print("]");
  }
  Serial.println();
  Serial.println("Done.");
}

void loop() {
}
