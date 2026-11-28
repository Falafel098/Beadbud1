#include "game.h"
#include "config.h"
#include "leds.h"
#include "piezo.h"
#include "screen.h"

enum State { NEW_SEQUENCE, SHOW_SEQUENCE, WAIT_INPUT };

static State   state     = NEW_SEQUENCE;
static uint8_t level     = 1;
static uint8_t sequence[SEQ_LEN];
static uint8_t inputPos  = 0;   // how many pads the child has hit correctly so far
static uint8_t successes = 0;   // how many times the child got it right

static void makeSequence() {
  for (uint8_t i = 0; i < SEQ_LEN; i++) {
    sequence[i] = random(NUM_PADS);   // random number 0..3
  }
}

static void playSequence() {
  drawScreen(level, F("Watch!"));
  delay(500);
  for (uint8_t i = 0; i < SEQ_LEN; i++) {
    lightPad(sequence[i], SHOW_MS);
    delay(GAP_MS);
  }
  drawScreen(level, F("Your turn!"));
}

static void handleInput() {
  int8_t pad = readPad();
  if (pad < 0) return;                 // nothing hit yet

  lightPad(pad, 200);                  // short light so the child sees what was hit

  if (pad != sequence[inputPos]) {
    // ---- wrong pad ----
    drawScreen(level, F("Try again"));
    // SOUND: play the error sound here
    delay(1500);
    state = SHOW_SEQUENCE;             // the same sequence is shown again
    return;
  }

  // ---- right pad ----
  inputPos++;
  if (inputPos >= SEQ_LEN) {
    successes++;
    if (successes % GOOD_JOB_EVERY == 0) {
      drawScreen(level, F("Good job!"));
      // SOUND: play the victory sound here
      delay(2000);
    }
    state = NEW_SEQUENCE;
  }
}

void gameBegin() {
  randomSeed(analogRead(A6));          // A6 is not connected, so it gives a random start value
  drawScreen(level, F("Get ready"));
  delay(2000);
}

void gameUpdate() {
  switch (state) {
    case NEW_SEQUENCE:
      makeSequence();
      state = SHOW_SEQUENCE;
      break;

    case SHOW_SEQUENCE:
      playSequence();
      inputPos = 0;
      state = WAIT_INPUT;
      break;

    case WAIT_INPUT:
      handleInput();
      break;
  }
}
