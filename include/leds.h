#pragma once
#include <Arduino.h>

void ledsBegin();

// Lights the whole ring of one pad (0-3) for 'ms' milliseconds, then turns it off
void lightPad(uint8_t pad, uint16_t ms);
