#include "piezo.h"
#include "config.h"

// A hit makes the neighbouring pads vibrate a little too, so after a trigger
// we compare all pads for a short time and pick the strongest one.
int8_t readPad() {
  bool triggered = false;
  for (uint8_t i = 0; i < NUM_PADS; i++) {
    if (analogRead(PIEZO_PINS[i]) > THRESHOLD) triggered = true;
  }
  if (!triggered) return -1;

  int peak[NUM_PADS] = {0, 0, 0, 0};
  unsigned long start = millis();
  while (millis() - start < PEAK_MS) {
    for (uint8_t i = 0; i < NUM_PADS; i++) {
      int v = analogRead(PIEZO_PINS[i]);
      if (v > peak[i]) peak[i] = v;
    }
  }

  int8_t best = 0;
  for (uint8_t i = 1; i < NUM_PADS; i++) {
    if (peak[i] > peak[best]) best = i;
  }

  delay(LOCKOUT_MS);   // ignore the ringing of this hit
  return best;
}
