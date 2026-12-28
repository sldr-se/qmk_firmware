#pragma once

// Combos shared between keyboards. To use them, set COMBO_ENABLE = yes in the
// keymap's rules.mk and include this from its keymap.c, after QMK_KEYBOARD_H.
//
// This has to be a header rather than a .c file, since QMK expects to find
// key_combos in the keymap itself. Only include it from keymap.c.

const uint16_t PROGMEM ao_combo[] = {KC_A, KC_O, COMBO_END};
const uint16_t PROGMEM ae_combo[] = {KC_A, KC_E, COMBO_END};
const uint16_t PROGMEM eo_combo[] = {KC_E, KC_O, COMBO_END};
const uint16_t PROGMEM ej_combo[] = {KC_E, KC_J, COMBO_END};
const uint16_t PROGMEM ss_combo[] = {KC_LSFT, KC_RSFT, COMBO_END};

combo_t key_combos[] = {
  COMBO(ao_combo, RALT(KC_W)),    // Å, å
  COMBO(ae_combo, RALT(KC_A)),    // Ä, ä
  COMBO(eo_combo, RALT(KC_O)),    // Ö, ö
  COMBO(ej_combo, RALT(KC_G)),    // É, é
  COMBO(ss_combo, KC_CAPS),       // Caps via both shifts
};
