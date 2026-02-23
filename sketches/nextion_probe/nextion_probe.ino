// Nextion Display Probe
// Scans Serial1, Serial2, Serial3 on the Mega for a connected Nextion display.
// Sends an empty command (three 0xFF terminators) and checks for a response.

#define BAUD_NEXTION 9600

void probePort(HardwareSerial &port, const char *name) {
  Serial.print("Probing ");
  Serial.print(name);
  Serial.print(" at ");
  Serial.print(BAUD_NEXTION);
  Serial.println(" baud...");

  port.begin(BAUD_NEXTION);
  delay(100);

  // Flush any garbage
  while (port.available()) port.read();

  // Send empty command (three 0xFF = Nextion terminator)
  port.write(0xFF);
  port.write(0xFF);
  port.write(0xFF);
  delay(200);

  // Send "connect" command
  port.print("connect");
  port.write(0xFF);
  port.write(0xFF);
  port.write(0xFF);
  delay(500);

  int count = port.available();
  if (count > 0) {
    Serial.print("  RESPONSE (");
    Serial.print(count);
    Serial.print(" bytes): ");
    while (port.available()) {
      byte b = port.read();
      if (b >= 0x20 && b <= 0x7E) {
        Serial.write(b);
      } else {
        Serial.print("[0x");
        if (b < 0x10) Serial.print("0");
        Serial.print(b, HEX);
        Serial.print("]");
      }
    }
    Serial.println();
    Serial.print("  >>> Nextion likely found on ");
    Serial.println(name);
  } else {
    Serial.println("  No response.");
  }

  port.end();
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("=== Nextion Display Probe ===");
  Serial.println("Mega 2560 hardware serial ports:");
  Serial.println("  Serial1: TX1=18, RX1=19");
  Serial.println("  Serial2: TX2=16, RX2=17");
  Serial.println("  Serial3: TX3=14, RX3=15");
  Serial.println();

  probePort(Serial1, "Serial1 (pins 18/19)");
  probePort(Serial2, "Serial2 (pins 16/17)");
  probePort(Serial3, "Serial3 (pins 14/15)");

  Serial.println();
  Serial.println("=== Probe complete ===");
}

void loop() {
  // Nothing -- one-shot probe
}
