#include "sevenseg.h"

// Tabla de segmentos para display de cátodo común
// Conexión 74HC595: Q0=a, Q1=b, Q2=c, Q3=d, Q4=e, Q5=f, Q6=g, Q7=dp
// Usamos MSBFIRST → el byte se envía como [Q7 Q6 Q5 Q4 Q3 Q2 Q1 Q0]
// Cada bit: 1 = segmento encendido (cátodo común)
// Layout:   dp  g  f  e  d  c  b  a
static const uint8_t SEG_MAP[] PROGMEM = {
  0b00111111, // 0: a b c d e f
  0b00000110, // 1:     b c
  0b01011011, // 2: a b   d e   g
  0b01001111, // 3: a b c d     g
  0b01100110, // 4:   b c     f g
  0b01101101, // 5: a   c d   f g
  0b01111101, // 6: a   c d e f g
  0b00000111, // 7: a b c
  0b01111111, // 8: a b c d e f g
  0b01101111, // 9: a b c d   f g
};

void SevenSeg::begin() {
  pinMode(PIN_SEG_DATA,  OUTPUT);
  pinMode(PIN_SEG_CLOCK, OUTPUT);
  pinMode(PIN_SEG_LATCH, OUTPUT);
  digitalWrite(PIN_SEG_LATCH, LOW);
  clear();
}

void SevenSeg::showDigit(uint8_t digit) {
  if (digit > 9) return;
  uint8_t segments = pgm_read_byte(&SEG_MAP[digit]);
  shiftOut595(segments);
}

void SevenSeg::clear() {
  shiftOut595(0x00); // todos los segmentos apagados
}

void SevenSeg::showOff() {
  shiftOut595(0x00);
}

// Envia 8 bits al 74HC595 usando MSBFIRST
// El primer bit (MSB, bit 7) se desplaza hasta Q7
// El último bit (LSB, bit 0) queda en Q0
//
// IMPORTANTE: Si los segmentos aparecen invertidos al probar,
// cambia MSBFIRST por LSBFIRST en la línea de abajo.
void SevenSeg::shiftOut595(uint8_t data) {
  digitalWrite(PIN_SEG_LATCH, LOW);
  ::shiftOut(PIN_SEG_DATA, PIN_SEG_CLOCK, MSBFIRST, data);
  digitalWrite(PIN_SEG_LATCH, HIGH);
}
