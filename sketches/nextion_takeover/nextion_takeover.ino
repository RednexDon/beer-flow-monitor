// Nextion Takeover -- attempt to interrupt factory demo and draw
// Strategy: reboot display, wait for ready signal, then blast commands

#define nextion Serial1
#define NEXTION_BAUD 9600

void sendCmd(const char *cmd) {
  nextion.print(cmd);
  nextion.write(0xFF);
  nextion.write(0xFF);
  nextion.write(0xFF);
  delay(10);
}

bool waitForReady(unsigned long timeoutMs) {
  unsigned long start = millis();
  int ffCount = 0;
  bool got88 = false;

  while (millis() - start < timeoutMs) {
    if (nextion.available()) {
      byte b = nextion.read();
      Serial.print("[0x");
      if (b < 0x10) Serial.print("0");
      Serial.print(b, HEX);
      Serial.print("]");

      if (b == 0x88) got88 = true;
      if (b == 0xFF) ffCount++;
      else ffCount = 0;

      // 0x88 followed by 0xFF 0xFF 0xFF = Nextion Ready
      if (got88 && ffCount >= 3) {
        Serial.println(" <- Nextion Ready!");
        return true;
      }
    }
  }
  Serial.println(" (timeout)");
  return false;
}

void draw() {
  // Try to kill any running timers (factory demo likely uses these)
  for (int i = 0; i < 10; i++) {
    char buf[20];
    snprintf(buf, sizeof(buf), "tm%d.en=0", i);
    sendCmd(buf);
  }
  delay(50);

  // Clear to black
  sendCmd("cls 0");
  delay(100);

  // Blue header bar
  sendCmd("fill 0,0,800,60,31");
  delay(50);

  // Six tap circles
  int colors[] = {2016, 2016, 63488, 2016, 65504, 2016};
  for (int i = 0; i < 6; i++) {
    int cx = 67 + i * 133;
    char buf[60];
    snprintf(buf, sizeof(buf), "cir %d,200,40,65535", cx);
    sendCmd(buf);
    snprintf(buf, sizeof(buf), "cirs %d,200,35,%d", cx, colors[i]);
    sendCmd(buf);
  }

  // Divider
  sendCmd("line 20,260,780,260,33840");
  delay(50);

  // Three data panels with bar fills
  for (int i = 0; i < 3; i++) {
    int x = 20 + i * 260;
    char buf[60];
    snprintf(buf, sizeof(buf), "draw %d,280,%d,380,33840", x, x + 240);
    sendCmd(buf);
    int barH = 30 + i * 25;
    snprintf(buf, sizeof(buf), "fill %d,%d,%d,%d,2016", x + 10, 380 - barH, 220, barH);
    sendCmd(buf);
  }

  // Blue footer
  sendCmd("fill 0,420,800,60,31");

  Serial.println("Drawing complete.");
}

void setup() {
  Serial.begin(115200);
  nextion.begin(NEXTION_BAUD);
  delay(500);

  // --- Attempt 1: Try to stop demo on the running display ---
  Serial.println("=== Attempt 1: Stop demo in-place ===");
  // Flush
  while (nextion.available()) nextion.read();

  // Try stopping timers and page changes
  for (int i = 0; i < 10; i++) {
    char buf[20];
    snprintf(buf, sizeof(buf), "tm%d.en=0", i);
    sendCmd(buf);
  }
  sendCmd("bkcmd=3");
  delay(100);
  sendCmd("cls 0");
  delay(500);

  // Check if cls worked by reading responses
  Serial.print("Response after cls: ");
  while (nextion.available()) {
    byte b = nextion.read();
    Serial.print("[0x");
    if (b < 0x10) Serial.print("0");
    Serial.print(b, HEX);
    Serial.print("]");
  }
  Serial.println();

  // --- Attempt 2: Reboot and race ---
  Serial.println("=== Attempt 2: Reboot and take over ===");
  sendCmd("rest");
  Serial.print("Waiting for ready: ");
  bool ready = waitForReady(5000);

  if (ready) {
    Serial.println("Got ready signal, drawing now...");
    delay(200);
    draw();
  } else {
    Serial.println("No ready signal, drawing anyway...");
    delay(1000);
    draw();
  }

  // Monitor for 5 seconds to see if demo takes back over
  Serial.println("Monitoring for 5 seconds...");
  unsigned long start = millis();
  while (millis() - start < 5000) {
    if (nextion.available()) {
      byte b = nextion.read();
      Serial.print("[0x");
      if (b < 0x10) Serial.print("0");
      Serial.print(b, HEX);
      Serial.print("]");
    }
  }
  Serial.println();
  Serial.println("Done monitoring.");
}

void loop() {
}
