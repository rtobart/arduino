#pragma once
#include <Arduino.h>
#include "config.h"

class Input {
public:
  void begin();
  void update();

  bool leftPressed();
  bool rightPressed();
  bool okPressed();
  bool backPressed();

  int readPot(int minVal, int maxVal);
  int potRaw();

private:
  bool _debounced[4];
  bool _lastReported[4];
  bool _pressed[4];
  int _potRaw;
  int _potSmooth;
};
