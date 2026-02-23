// Nextion Hello World
// Sends raw Nextion commands over Serial1 (pins 18/19) to display text.
// No library needed -- just serial + Nextion instruction set.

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
  delay(500);

  // Clear screen, set background to black
  sendCmd("cls BLACK");
  delay(100);

  // Draw title text (x, y, width, height, font, pointColor, backColor, hCenter, vCenter, text)
  // Font 0 = small, 1 = medium, 2 = large (depends on Nextion firmware defaults)
  sendCmd("xstr 100,50,600,60,2,WHITE,BLACK,1,1,\"REDNEX DRAFT SYSTEM\"");
  delay(50);

  // Draw subtitle
  sendCmd("xstr 100,140,600,40,1,65535,0,1,1,\"6-Tap Flow Monitor\"");
  delay(50);

  // Draw a horizontal line
  sendCmd("line 50,200,750,200,WHITE");
  delay(50);

  // Draw tap status labels
  for (int i = 0; i < 6; i++) {
    char buf[80];
    int x = 50 + (i % 3) * 240;
    int y = 230 + (i / 3) * 100;

    snprintf(buf, sizeof(buf), "xstr %d,%d,200,30,1,WHITE,BLACK,0,0,\"Tap %d\"", x, y, i + 1);
    sendCmd(buf);
    delay(20);

    snprintf(buf, sizeof(buf), "xstr %d,%d,200,30,0,GREEN,BLACK,0,0,\"Ready\"", x, y + 35);
    sendCmd(buf);
    delay(20);
  }

  // Footer
  sendCmd("xstr 100,430,600,30,0,GRAY,BLACK,1,1,\"POC v0.1 -- Hardware Connected\"");

  Serial.println("Nextion hello world sent.");
}

void loop() {
  // Nothing for now
}
