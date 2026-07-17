#include "config.h"
#include "display.h"
#include "input.h"
#include "menu.h"

Display   display;
Input     input;
Menu      menu;
AppState  state;

void setup() {
  Serial.begin(115200);
  Serial.println(F("\n=== GrooveBox v1 — Test LCD + Pot + Botones ==="));
  Serial.println();

  display.begin();
  input.begin();
  menu.begin(state);

  Serial.println(F("Listo. Controles:"));
  Serial.println(F("  <- ->  : navegar menu"));
  Serial.println(F("  OK     : entrar/salir edicion"));
  Serial.println(F("  BACK   : salir edicion"));
  Serial.println(F("  Pot    : modificar valor seleccionado"));
  Serial.println();
}

void logState() {
  static uint8_t  lastMenu     = 99;
  static bool     lastEditing  = false;
  static uint16_t lastBpm      = 0;
  static uint8_t  lastPat      = 0;
  static uint8_t  lastStep     = 99;
  static uint8_t  lastMode     = 99;

  bool menuChanged   = (state.menu.selected != lastMenu) || (state.menu.editing != lastEditing);
  bool bpmChanged    = (state.bpm != lastBpm);
  bool patChanged    = (state.pattern != lastPat);
  bool stepChanged   = (state.currentStep != lastStep);
  bool modeChanged   = (state.mode != lastMode);

  if (menuChanged || bpmChanged || patChanged || stepChanged || modeChanged) {
    lastMenu    = state.menu.selected;
    lastEditing = state.menu.editing;
    lastBpm     = state.bpm;
    lastPat     = state.pattern;
    lastStep    = state.currentStep;
    lastMode    = state.mode;

    Serial.print("Menu: ");
    switch (state.menu.selected) {
      case MENU_BPM:     Serial.print("BPM");     break;
      case MENU_PATTERN: Serial.print("PATTERN"); break;
      case MENU_STEP:    Serial.print("STEP");    break;
      case MENU_MODE:    Serial.print("MODE");    break;
    }
    Serial.print(state.menu.editing ? " [EDIT]" : " [NAV]");
    Serial.print("  |  BPM=");
    Serial.print(state.bpm);
    Serial.print("  P=");
    Serial.print(state.pattern);
    Serial.print("  S=");
    Serial.print(state.currentStep + 1);
    Serial.print("  M=");
    switch (state.mode) {
      case MODE_PLAY: Serial.print("PLAY"); break;
      case MODE_EDIT: Serial.print("EDIT"); break;
      case MODE_MUTE: Serial.print("MUTE"); break;
    }
    Serial.print("  |  Pot=");
    Serial.println(input.potRaw());
  }
}

void loop() {
  input.update();
  menu.update(state, input);

  logState();

  // Refrescar LCD cada ~80ms
  static unsigned long lastDisplay = 0;
  if (millis() - lastDisplay >= 80) {
    display.update(state);
    lastDisplay = millis();
  }

  delay(10);
}
