#include "leds.h"

void Leds::begin() {
  for (uint8_t i = 0; i < LED_COUNT; i++) {
    pinMode(PIN_LED_BASE + i, OUTPUT);
    digitalWrite(PIN_LED_BASE + i, LOW);
  }
}

void Leds::set(uint8_t index, bool state) {
  if (index < LED_COUNT) {
    digitalWrite(PIN_LED_BASE + index, state ? HIGH : LOW);
  }
}

void Leds::setAll(uint8_t mask) {
  for (uint8_t i = 0; i < LED_COUNT; i++) {
    digitalWrite(PIN_LED_BASE + i, (mask & (1 << i)) ? HIGH : LOW);
  }
}

void Leds::clear() {
  setAll(0x00);
}
