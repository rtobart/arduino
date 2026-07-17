#pragma once
#include <Arduino.h>
#include "config.h"
#include "input.h"

class Menu {
public:
  void begin(AppState &state);
  void update(AppState &state, Input &input);

private:
  void editBPM(AppState &state, Input &input);
  void editPattern(AppState &state, Input &input);
  void editStep(AppState &state, Input &input);
  void editMode(AppState &state, Input &input);
};
