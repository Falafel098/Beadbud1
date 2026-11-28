#pragma once
#include <Arduino.h>

// Returns false if the OLED is not found
bool screenBegin();

// Shows "Level N" on the top line and a message below it
void drawScreen(uint8_t level, const __FlashStringHelper* message);
