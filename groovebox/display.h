#pragma once
#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include "config.h"

class Display {
public:
  void begin();
  void update(const AppState &state);

private:
  LiquidCrystal_I2C _lcd{LCD_ADDR, LCD_COLS, LCD_ROWS};
};
