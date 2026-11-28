#include <Arduino.h>
#include "leds.h"
#include "screen.h"
#include "game.h"

void setup() {
  Serial.begin(9600);
  ledsBegin();

  if (!screenBegin()) {
    Serial.println(F("OLED not found"));
    for (;;) { }                       // stop here
  }

  gameBegin();
}

void loop() {
  gameUpdate();
}
