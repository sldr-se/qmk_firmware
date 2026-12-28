/* Copyright 2018 Milton Griffin
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#include QMK_KEYBOARD_H

// Higher layers win, so the order matters.
enum layers {
  _QW,    // QWERTY, always on at the bottom
  _WM,    // Workman, overlaid on QWERTY
  _FN,    // Function keys, held
  _OSM,   // One-shot
};

enum custom_keycodes {
  LY_UP = SAFE_RANGE,   // Go up a layer
  LY_DN,                // Go down a layer
  SKY_S1,               // Skyrim, sell 1
  SKY_MK,               // Skyrim, make thing
  SKY_MK2,              // Skyrim, make thing but differently
};

// Helper macros
#define ALSFT A(KC_LSFT)
#define ALCTL A(KC_LCTL)
#define KCLCA C(KC_LALT)
#define ESCFN LT(_FN, KC_ESC)
#define KCOSL OSL(_OSM)

// COMBOS /////////////////////////////////////////////////////////////////////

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

// KEYMAPS ////////////////////////////////////////////////////////////////////

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

 /* QWERTY (Keeping QWERTY on the bottom, layering WM on top)
* .--------------------------------------------------------------------------------------------------------------------------------------.
 * | GRAVE  | 1      | 2      | 3      | 4      | 5      | INSERT | PSCR   | BREAK  | 6      | 7      | 8      | 9      | 0      | BACKSP |
 * |--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+-----------------|
 * | TAB    | Q      | W      | E      | R      | T      | PREV   | PLAY   | NEXT   | Y      | U      | I      | O      | P      | \      |
 * |--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+-----------------+--------|
 * | LCTRL  | A      | S      | D      | F      | G      | ALCTL  | MUTE   | VOL+   | H      | J      | K      | L      | ;      | '      |
 * |--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------------------------+--------|
 * | LSHIFT | Z      | X      | C      | V      | B      | ALSFT  | NOOP   | LCA    | N      | M      | ,      | .      | /      | RSHFT  |
 * |--------+--------+--------+--------+--------+-----------------+--------+--------+--------+--------+-----------------+--------+--------|
 * | ESC/FN | LGUI   | OSL    | LALT   | FN     | SPACE  | LALT   | CAPS   | RALT   | ENTER  | FN     | LEFT   | UP     | DOWN   | RIGHT  |
 * '--------------------------------------------------------------------------------------------------------------------------------------'
 */

  [_QW] = LAYOUT_ortho_5x15( /* QWERTY */
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_INS,  KC_PSCR, KC_PAUS, KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_BSPC, \
    KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_MPRV, KC_MPLY, KC_MNXT, KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSLS, \
    KC_LCTL, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    ALCTL,   KC_MUTE, KC_VOLU, KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT, \
    KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    ALSFT,   XXXXXXX, KCLCA,   KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT, \
    ESCFN,   KC_LGUI, KCOSL,   KC_LALT, MO(_FN), KC_SPC,  KC_LALT, KC_CAPS, KC_RALT, KC_ENT,  MO(_FN), KC_LEFT, KC_UP,   KC_DOWN, KC_RGHT  \
 ),

/* WORKMAN (Partially transparent layer to handle Workman remappings; () means unchanged key, [] means to be changed key)
 * .--------------------------------------------------------------------------------------------------------------------------------------.
 * |        |        |        |        |        |        |        |        |        |        |        |        |        |        |        |
 * |--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+-----------------|
 * |        | (Q)    | [D]    | [R]    | [W]    | [B]    |        |        |        | [J]    | [F]    | [U]    | [P]    | [;]    |        |
 * |--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+-----------------+--------|
 * |        | (A)    | (S)    | [H]    | [T]    | (G)    |        |        |        | [Y]    | [N]    | [E]    | [O]    | [I]    |        |
 * |--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------------------------+--------|
 * |        | (Z)    | (X)    | [M]    | [C]    | [V]    |        |        |        | [K]    | [L]    |        |        |        |        |
 * |--------+--------+--------+--------+--------+-----------------+--------+--------+--------+--------+-----------------+--------+--------|
 * |        |        |        |        |        |        |        |        |        |        |        |        |        |        |        |
 * '--------------------------------------------------------------------------------------------------------------------------------------'
 */

  [_WM] = LAYOUT_ortho_5x15( /* Workman overlayer */
    _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
    _______, _______, KC_D,    KC_R,    KC_W,    KC_B,    _______, _______, _______, KC_J,    KC_F,    KC_U,    KC_P,    KC_SCLN, _______, \
    _______, _______, _______, KC_H,    KC_T,    _______, _______, _______, _______, KC_Y,    KC_N,    KC_E,    KC_O,    KC_I,    _______, \
    _______, _______, _______, KC_M,    KC_C,    KC_V,    _______, _______, _______, KC_K,    KC_L,    _______, _______, _______, _______, \
    _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______ \
 ),

/* FUNCTION
 * .--------------------------------------------------------------------------------------------------------------------------------------.
 * |        | F1     | F2     | F3     | F4     | F5     | F11    | BOOT   | F12    | F6     | F7     | F8     | F9     | F10    | DEL    |
 * |--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------|
 * |        | SKY S1 | SKY MK | SKY MK2|        |        |        | STOP   |        |        |        |        |        |        |        |
 * |--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------|
 * |        |        |        |        |        |        |        |        |        |        | [      | ]      | MINS   | EQL    |        |
 * |--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------|
 * |        |        |        |        |        |        |        | RGB TOG|        |        | (      | )      |        |        |        |
 * |--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------|
 * |        |        |        |        | [TRNS] |        | L DOWN | BUILD  | L UP   |        | [TRNS] | HOME   | PG UP  | PG DN  | END    |
 * '--------------------------------------------------------------------------------------------------------------------------------------'
 */

 [_FN] = LAYOUT_ortho_5x15( /* FUNCTION */
    _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F11,  RESET,   KC_F12,  KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_DEL,  \
    _______, SKY_S1,  SKY_MK,  SKY_MK2, _______, _______, _______, KC_MSTP, _______, _______, _______, _______, _______, _______, _______, \
    _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, KC_LBRC, KC_RBRC, KC_MINS, KC_EQL,  _______, \
    _______, _______, _______, _______, _______, _______, _______, RGB_TOG, _______, _______, KC_LPRN, KC_RPRN, _______, _______, _______, \
    _______, _______, _______, _______, KC_TRNS, _______, LY_DN,   QK_MAKE, LY_UP,   _______, KC_TRNS, KC_HOME, KC_PGUP, KC_PGDN, KC_END   \
 ),

/* SUPER ONE-SHOT STUFF
 * .--------------------------------------------------------------------------------------------------------------------------------------.
 * |        |        |        |        |        |        |        |        |        |        |        |        |        |        |        |
 * |--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------|
 * |        |        |        |        |        |        |        |        |        |        |        |        |        |        |        |
 * |--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------|
 * |        |        |        |        |        |        |        |        |        |        |        |        |        |        |        |
 * |--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------|
 * | CAPS   |        |        |        |        |        |        |        |        |        |        |        |        |        | CAPS   |
 * |--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------|
 * |        |        |        |        | NOOP   |        |        |        |        |        | NOOP   |        |        |        |        |
 * '--------------------------------------------------------------------------------------------------------------------------------------'
 */

  [_OSM] = LAYOUT_ortho_5x15( /* ONE SHOT LAYER */
    _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
    _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
    _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
    KC_CAPS, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, KC_CAPS, \
    _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______  \
 ),
};

// LIGHTING ///////////////////////////////////////////////////////////////////

// The only place that picks lights, apart from the bootloader warning below.
// Everything is derived from the active layers and the host's Caps Lock state,
// so there is nothing to keep in sync.
//
// Always use the _noeeprom functions here: the others write to EEPROM on every
// call, and it only survives about 100k writes.
static void update_lighting(layer_state_t layers, bool caps) {
  uint8_t mode = STATIC_EFFECT;
  if (layer_state_cmp(layers, _FN)) {
    mode = FN_EFFECT;
  } else if (caps) {
    mode = CAPS_EFFECT;
  }

  // Setting the mode restarts its animation, so only do it on a change.
  if (rgblight_get_mode() != mode) {
    rgblight_mode_noeeprom(mode);
  }

  if (layer_state_cmp(layers, _OSM)) {
    rgblight_sethsv_noeeprom(OSM_LED_HSV);
  } else if (layer_state_cmp(layers, _WM)) {
    rgblight_sethsv_noeeprom(WM_LED_HSV);
  } else {
    rgblight_sethsv_noeeprom(QW_LED_HSV);
  }
}

// QMK HOOKS //////////////////////////////////////////////////////////////////

// Runs once at startup.
void keyboard_post_init_user(void) {
  layer_on(_WM);
}

// Runs whenever a layer turns on or off, whichever key caused it.
layer_state_t layer_state_set_user(layer_state_t state) {
  update_lighting(state, host_keyboard_led_state().caps_lock);
  return state;
}

// Runs when the host changes Caps Lock (or Num Lock, or Scroll Lock).
bool led_update_user(led_t led_state) {
  update_lighting(layer_state, led_state.caps_lock);
  return true;
}

// Runs just before a reset. Red means the board is waiting to be flashed.
bool shutdown_user(bool jump_to_bootloader) {
  if (jump_to_bootloader) {
    rgblight_mode_noeeprom(STATIC_EFFECT);
    rgblight_sethsv_noeeprom(BOOT_LED_HSV);
  }
  return true;
}

// Returning false means "handled, QMK need not do anything else".
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  if (!record->event.pressed) {
    return true;
  }

  switch (keycode) {
    case LY_UP:
      layer_on(_WM);
      return false;
    case LY_DN:
      layer_off(_WM);
      return false;

    case SKY_S1:
      tap_code(KC_ENT);
      wait_ms(SKY_KEY_DELAY);
      tap_code(KC_HOME);
      wait_ms(SKY_KEY_DELAY);
      tap_code(KC_ENT);
      return false;
    case SKY_MK:
      tap_code(SKY_INTERACT_KEY);
      wait_ms(SKY_KEY_DELAY);
      tap_code(KC_Y);
      return false;
    case SKY_MK2:
      tap_code(SKY_READY_KEY);
      wait_ms(SKY_KEY_DELAY);
      tap_code(KC_Y);
      return false;
  }
  return true;
}
