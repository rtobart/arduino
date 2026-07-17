#pragma once
#include <Arduino.h>
#include "config.h"

class SevenSeg {
public:
  void begin();
  void showDigit(uint8_t digit);
  void clear();
  void showOff();

private:
  void shiftOut595(uint8_t data);
};
