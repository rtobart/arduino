#pragma once
#include <Arduino.h>
#include "config.h"

class Leds {
public:
  void begin();
  void set(uint8_t index, bool state);
  void setAll(uint8_t mask);   // bit 0 = LED del pin 30, bit 1 = pin 31, ...
  void clear();
};
