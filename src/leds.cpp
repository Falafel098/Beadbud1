#include "leds.h"
#include "config.h"
#include <Adafruit_NeoPixel.h>

// WS2813 = GRB colour order, 800 kHz
static Adafruit_NeoPixel ring0(LEDS_PER_RING, LED_PINS[0], NEO_GRB + NEO_KHZ800);
static Adafruit_NeoPixel ring1(LEDS_PER_RING, LED_PINS[1], NEO_GRB + NEO_KHZ800);
static Adafruit_NeoPixel ring2(LEDS_PER_RING, LED_PINS[2], NEO_GRB + NEO_KHZ800);
static Adafruit_NeoPixel ring3(LEDS_PER_RING, LED_PINS[3], NEO_GRB + NEO_KHZ800);
static Adafruit_NeoPixel* rings[NUM_PADS] = {&ring0, &ring1, &ring2, &ring3};

static const uint32_t colors[NUM_PADS] = {
  Adafruit_NeoPixel::Color(0,   0,   255),  // pad 0 blue
  Adafruit_NeoPixel::Color(0,   255, 0),    // pad 1 green
  Adafruit_NeoPixel::Color(255, 0,   0),    // pad 2 red
  Adafruit_NeoPixel::Color(255, 150, 0)     // pad 3 yellow
};

void ledsBegin() {
  for (uint8_t i = 0; i < NUM_PADS; i++) {
    rings[i]->begin();
    rings[i]->setBrightness(BRIGHTNESS);
    rings[i]->clear();
    rings[i]->show();
  }
}

void lightPad(uint8_t pad, uint16_t ms) {
  rings[pad]->fill(colors[pad]);
  rings[pad]->show();
  // SOUND: start the sound for this pad here (pad = 0..3)
  delay(ms);
  rings[pad]->clear();
  rings[pad]->show();
}
