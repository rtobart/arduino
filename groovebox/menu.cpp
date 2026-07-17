#include "menu.h"

void Menu::begin(AppState &state) {
  state.menu.selected = MENU_BPM;
  state.menu.editing = false;
  state.bpm = BPM_DEFAULT;
  state.pattern = 1;
  state.currentStep = 0;
  state.mode = MODE_EDIT;
}

void Menu::update(AppState &state, Input &input) {
  MenuState &menu = state.menu;

  if (!menu.editing) {
    // --- Navegación entre items del menú ---
    if (input.leftPressed()) {
      menu.selected = (MenuItem)((menu.selected - 1 + MENU_COUNT) % MENU_COUNT);
    }
    if (input.rightPressed()) {
      menu.selected = (MenuItem)((menu.selected + 1) % MENU_COUNT);
    }
    if (input.okPressed()) {
      menu.editing = true;
    }
  } else {
    // --- Editando un item ---
    switch (menu.selected) {
      case MENU_BPM:     editBPM(state, input);     break;
      case MENU_PATTERN: editPattern(state, input); break;
      case MENU_STEP:    editStep(state, input);    break;
      case MENU_MODE:    editMode(state, input);    break;
    }

    // OK o BACK salen del modo edición
    if (input.okPressed() || input.backPressed()) {
      menu.editing = false;
    }
  }
}

// ============================================================
// Editores individuales
// ============================================================

void Menu::editBPM(AppState &state, Input &input) {
  state.bpm = (uint16_t)input.readPot(BPM_MIN, BPM_MAX);
}

void Menu::editPattern(AppState &state, Input &input) {
  if (input.leftPressed() && state.pattern > PATTERN_MIN) {
    state.pattern--;
  }
  if (input.rightPressed() && state.pattern < PATTERN_MAX) {
    state.pattern++;
  }
}

void Menu::editStep(AppState &state, Input &input) {
  if (input.leftPressed() && state.currentStep > 0) {
    state.currentStep--;
  }
  if (input.rightPressed() && state.currentStep < STEP_MAX) {
    state.currentStep++;
  }
}

void Menu::editMode(AppState &state, Input &input) {
  if (input.leftPressed()) {
    state.mode = (SeqMode)((state.mode - 1 + MODE_COUNT) % MODE_COUNT);
  }
  if (input.rightPressed()) {
    state.mode = (SeqMode)((state.mode + 1) % MODE_COUNT);
  }
}
