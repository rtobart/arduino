#include "input.h"

static const uint8_t BTN_PINS[4] = {
  PIN_BTN_LEFT,
  PIN_BTN_RIGHT,
  PIN_BTN_OK,
  PIN_BTN_BACK
};

void Input::begin() {
  for (int i = 0; i < 4; i++) {
    pinMode(BTN_PINS[i], INPUT_PULLUP);
    _debounced[i] = false;
    _lastReported[i] = false;
    _pressed[i] = false;
  }
  pinMode(PIN_POT, INPUT);
  _potRaw = analogRead(PIN_POT);
  _potSmooth = _potRaw;
}

void Input::update() {
  // --- Debounce de botones con detección de flanco ---
  static bool lastReading[4] = {false, false, false, false};
  static unsigned long lastDebounce[4] = {0, 0, 0, 0};

  for (int i = 0; i < 4; i++) {
    bool reading = !digitalRead(BTN_PINS[i]); // LOW = presionado (pull-up)

    if (reading != lastReading[i]) {
      lastDebounce[i] = millis();
    }

    if ((millis() - lastDebounce[i]) > DEBOUNCE_DELAY) {
      _debounced[i] = reading;
    }

    lastReading[i] = reading;

    // Detectar flanco ascendente (justo cuando se presiona)
    _pressed[i] = _debounced[i] && !_lastReported[i];
    _lastReported[i] = _debounced[i];
  }

  // --- Lectura del potenciómetro ---
  _potRaw = analogRead(PIN_POT);
  // Suavizado exponencial para evitar saltos por ruido
  _potSmooth = (_potSmooth * 7 + _potRaw) / 8;
}

bool Input::leftPressed()  { return _pressed[0]; }
bool Input::rightPressed() { return _pressed[1]; }
bool Input::okPressed()    { return _pressed[2]; }
bool Input::backPressed()  { return _pressed[3]; }

int Input::readPot(int minVal, int maxVal) {
  return map(_potSmooth, 0, 1023, minVal, maxVal);
}

int Input::potRaw() {
  return _potRaw;
}
