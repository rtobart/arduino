#pragma once
#include <Arduino.h>

// ============================================================
// PINES — Arduino Mega 2560
// ============================================================

// --- LCD I2C (SDA=20, SCL=21 son fijos en el Mega) ---
#define LCD_ADDR          0x27    // Dirección I2C: 0x27 o 0x3F (escanear si falla)
#define LCD_COLS          16
#define LCD_ROWS          2

// --- Potenciómetro ---
#define PIN_POT           A0

// --- Botones (INPUT_PULLUP: conectar entre pin y GND) ---
#define PIN_BTN_LEFT      38
#define PIN_BTN_RIGHT     39
#define PIN_BTN_OK        40
#define PIN_BTN_BACK      41

// --- LEDs indicadores (ánodo a pin, cátodo a GND via resistencia) ---
#define PIN_LED_BASE      30      // LEDs en pines consecutivos 30, 31, ... 37
#define LED_COUNT         8

// --- 74HC595 + Display 7 segmentos ---
#define PIN_SEG_DATA      22      // SER  (pin 14 del 74HC595)
#define PIN_SEG_CLOCK     23      // SRCLK (pin 11 del 74HC595)
#define PIN_SEG_LATCH     24      // RCLK (pin 12 del 74HC595)

// ============================================================
// CONSTANTES
// ============================================================

#define BPM_MIN           40
#define BPM_MAX           300
#define BPM_DEFAULT       120

#define MENU_COUNT        4
#define DEBOUNCE_DELAY    50      // milisegundos

#define PATTERN_MIN       1
#define PATTERN_MAX       99
#define STEP_MAX          7       // 0-7 para el secuenciador de 8 pasos

// ============================================================
// ENUMS Y ESTRUCTURAS
// ============================================================

enum MenuItem {
  MENU_BPM     = 0,
  MENU_PATTERN = 1,
  MENU_STEP    = 2,
  MENU_MODE    = 3
};

enum SeqMode {
  MODE_PLAY = 0,
  MODE_EDIT = 1,
  MODE_MUTE = 2,
  MODE_COUNT = 3
};

struct MenuState {
  MenuItem selected;
  bool editing;
};

struct AppState {
  MenuState menu;
  uint16_t bpm;
  uint8_t pattern;
  uint8_t currentStep;
  SeqMode mode;
};
