#pragma once
#include <Arduino.h>

// ---------------- Pins (from the block diagram) ----------------
#define NUM_PADS       4
#define LEDS_PER_RING  20

const uint8_t PIEZO_PINS[NUM_PADS] = {A0, A1, A2, A3};
const uint8_t LED_PINS[NUM_PADS]   = {3, 4, 5, 6};

// OLED (I2C) uses A4 (SDA) and A5 (SCL)

// Not used yet:
const uint8_t PIN_MODE_SWITCH = 2;
const uint8_t PIN_BUTTON_1    = 7;
const uint8_t PIN_BUTTON_2    = 8;
const uint8_t PIN_DF_BUSY     = 9;
const uint8_t PIN_DF_RX       = 10;   // Arduino receives from DFPlayer TX
const uint8_t PIN_DF_TX       = 11;   // Arduino sends to DFPlayer RX

// ---------------- Tuning ----------------
const int      THRESHOLD   = 300;   // hit level (0-1023). Tune with the Serial Monitor
const uint16_t PEAK_MS     = 10;    // measure all pads this long to find the strongest
const uint16_t LOCKOUT_MS  = 150;   // ignore the ringing after a hit
const uint16_t SHOW_MS     = 600;   // how long a pad is lit when the sequence is shown
const uint16_t GAP_MS      = 300;   // pause between pads in the sequence
const uint8_t  BRIGHTNESS  = 80;    // 0-255, also limits current

const uint8_t  SEQ_LEN        = 1;  // Level 1 = one hit
const uint8_t  GOOD_JOB_EVERY = 4;  // show "Good job!" every 4th success
