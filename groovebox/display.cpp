#include "display.h"

void Display::begin() {
  _lcd.init();
  _lcd.backlight();
  _lcd.clear();
  _lcd.setCursor(0, 0);
  _lcd.print("GrooveBox v1");
  _lcd.setCursor(0, 1);
  _lcd.print("Iniciando...");
  delay(1000);
  _lcd.clear();
}

void Display::update(const AppState &state) {
  _lcd.clear();

  // --- Fila 0: BPM y Pattern ---
  _lcd.setCursor(0, 0);
  _lcd.print("B:");
  _lcd.print(state.bpm);

  _lcd.setCursor(7, 0);
  _lcd.print("P:");
  if (state.pattern < 10) {
    _lcd.print('0');
  }
  _lcd.print(state.pattern);

  // --- Fila 1: Step y Mode ---
  _lcd.setCursor(0, 1);
  _lcd.print("S:");
  uint8_t stepDisplay = state.currentStep + 1;
  if (stepDisplay < 10) {
    _lcd.print('0');
  }
  _lcd.print(stepDisplay);

  _lcd.setCursor(7, 1);
  _lcd.print("M:");
  switch (state.mode) {
    case MODE_PLAY: _lcd.print("PLAY"); break;
    case MODE_EDIT: _lcd.print("EDIT"); break;
    case MODE_MUTE: _lcd.print("MUTE"); break;
  }
  _lcd.print("   ");

  // --- Cursor parpadeante sobre el valor en edición ---
  if (state.menu.editing) {
    switch (state.menu.selected) {
      case MENU_BPM:
        _lcd.setCursor(2, 0); break;
      case MENU_PATTERN:
        _lcd.setCursor(9, 0); break;
      case MENU_STEP:
        _lcd.setCursor(2, 1); break;
      case MENU_MODE:
        _lcd.setCursor(9, 1); break;
    }
    _lcd.blink();
  } else {
    _lcd.noBlink();
  }
}
