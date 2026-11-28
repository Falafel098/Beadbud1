#include "screen.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// 0.96" OLED, 128x64, I2C. For a 128x32 screen change 64 to 32 and move the message line up.
static Adafruit_SSD1306 display(128, 64, &Wire, -1);

bool screenBegin() {
  return display.begin(SSD1306_SWITCHCAPVCC, 0x3C);   // 0x3C = usual I2C address
}

void drawScreen(uint8_t level, const __FlashStringHelper* message) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(0, 0);
  display.print(F("Level "));
  display.print(level);
  display.setCursor(0, 32);
  display.print(message);
  display.display();
}
