/* Copyright 2015-2021 Jack Humbert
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
#ifdef AUDIO_ENABLE
#    include "muse.h"
#endif
#include "print.h"
#include "sldr_combos.h"

enum planck_layers {
  _QWERTY,
  _WM,
  _LOWER,   // Keep _LOWER and _RAISE adjacent, their keymap is set as a range
  _RAISE,
  _ADJUST,
};

// Layer clamps
#define _BOTTOM_LAYER _QWERTY
#define _TOP_LAYER _WM

// Variable declarations
static uint8_t topmost_active_layer;
static bool mouse_on;

// Layer switch function
void move_layer(bool up);
void move_layer_helper(uint8_t target);

enum planck_keycodes {
  LY_UP = SAFE_RANGE,
  LY_DN,
  MS_TOG,
  MUS_TOG,    // Muse mode on/off
  MUS_SLO,    // Muse slower
  MUS_FST,    // Muse faster
  MUS_LO,     // Muse down an octave
  MUS_HI      // Muse up an octave
};

#define LOWER MO(_LOWER)
#define RAISE MO(_RAISE)

// Sound options
#ifdef AUDIO_ENABLE
  #define _NONE (_ADJUST + 1)
  #define _MSON (_ADJUST + 2)
  #define _MSOFF (_ADJUST + 3)
  float nope_sound[][2] = SONG(TERMINAL_SOUND);
  float qw_sound[][2] = SONG(QWERTY_SOUND);
  float wm_sound[][2] = SONG(WORKMAN_SOUND);
  float mouse_yes_sound[][2] = SONG(SCROLL_LOCK_ON_SOUND);
  float mouse_no_sound[][2] = SONG(SCROLL_LOCK_OFF_SOUND);
  #define PLAY_SONG_BY_INDEX(index) \
    do { \
      if ((index) == _NONE) { \
        PLAY_SONG(nope_sound); \
      } else if ((index) == _QWERTY) { \
        PLAY_SONG(qw_sound); \
      } else if ((index) == _WM) { \
        PLAY_SONG(wm_sound); \
      } else if ((index) == _MSON) { \
        PLAY_SONG(mouse_yes_sound); \
      } else if ((index) == _MSOFF) { \
        PLAY_SONG(mouse_no_sound); \
      } \
    } while (0)
#endif

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

/* Qwerty
 * ,-----------------------------------------------------------------------------------.
 * | Tab  |   Q  |   W  |   E  |   R  |   T  |   Y  |   U  |   I  |   O  |   P  | Bksp |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | Ctrl |   A  |   S  |   D  |   F  |   G  |   H  |   J  |   K  |   L  |   ;  |  '   |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | Shift|   Z  |   X  |   C  |   V  |   B  |   N  |   M  |   ,  |   .  |   /  | Shift|
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | Esc  | Super| RAlt | Alt  |Lower | Space| Enter|Raise | Left | Up   | Down |Right |
 * `-----------------------------------------------------------------------------------'
 */
[_QWERTY] = LAYOUT_planck_grid(
    KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSPC,
    KC_LCTL, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
    KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
    KC_ESC,  KC_LGUI, KC_RALT, KC_LALT, LOWER,   KC_SPC,  KC_ENT,  RAISE,   KC_LEFT, KC_UP,   KC_DOWN, KC_RGHT
),

/* Workman
 * ,-----------------------------------------------------------------------------------.
 * |      |      |   D  |   R  |   W  |   B  |   J  |   F  |   U  |   P  |   ;  |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |   H  |   T  |      |   Y  |   N  |   E  |   O  |   I  |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |   M  |   C  |   V  |   K  |   L  |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_WM] = LAYOUT_planck_grid(
    _______, _______, KC_D,    KC_R,    KC_W,    KC_B,    KC_J,    KC_F,    KC_U,    KC_P,    KC_SCLN, _______,
    _______, _______, _______, KC_H,    KC_T,    _______, KC_Y,    KC_N,    KC_E,    KC_O,    KC_I,    _______,
    _______, _______, _______, KC_M,    KC_C,    KC_V,    KC_K,    KC_L,    _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
),

/* Lower and Raise. Same keys on both, but they must be separate layers, since
 * Adjust is what you get from holding the two together.
 * ,-----------------------------------------------------------------------------------.
 * |   `  |   1  |   2  |   3  |   4  |   5  |   6  |   7  |   8  |   9  |   0  |  Del |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |  F1  |  F2  |  F3  |  F4  |  F5  |  F6  |   [  |   ]  |   -  |   =  |   \  |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |  F7  |  F8  |  F9  |  F10 |  F11 |  F12 |   (  |   )  |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | Del  |      |      |      |      |      |      |      | Home | PgUp | PgDn | End  |
 * `-----------------------------------------------------------------------------------'
 */
[_LOWER ... _RAISE] = LAYOUT_planck_grid(
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_DEL,
    _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_LBRC, KC_RBRC, KC_MINS, KC_EQL,  KC_BSLS,
    _______, KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_LPRN, KC_RPRN, _______, _______, _______,
    KC_DEL,  _______, _______, _______, _______, _______, _______, _______, KC_HOME, KC_PGUP, KC_PGDN, KC_END
),

/* Adjust (Lower + Raise)
 * ,-----------------------------------------------------------------------------------.
 * | MAKE | Reset|Debug |      |      |      |      |      |      |      |      | Mouse|
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |Aud on|Audoff|AGnorm|AGswap|MuSlow|MuFast|MuLow |MuHigh|      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |Mus on|Musoff| Muse |      |      | MWUp | MWDn |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |Lclick|Rclick|      | MLeft| M/LUp| M/LDn| MRght|
 * `-----------------------------------------------------------------------------------'
 */
[_ADJUST] = LAYOUT_planck_grid(
    QK_MAKE, QK_BOOT, DB_TOGG, _______, _______, _______, _______, _______, _______, _______, _______, MS_TOG,
    _______, _______, _______, AU_ON,   AU_OFF,  AG_NORM, AG_SWAP, MUS_SLO, MUS_FST, MUS_LO,  MUS_HI,  _______,
    _______, _______, _______, MU_ON,   MU_OFF,  MUS_TOG, _______, _______, MS_WHLU, MS_WHLD, _______, _______,
    _______, _______, _______, _______, _______, MS_BTN1, MS_BTN2, _______, MS_LEFT, LY_UP,   LY_DN,   MS_RGHT
)

};

// INIT FUNCTION ///////////////////////////////////////////////////////////////

void keyboard_post_init_user(){
  topmost_active_layer = _WM;
  mouse_on = false;

  layer_on(_QWERTY);
  layer_on(_WM);
}

// LAYER CONTROL ///////////////////////////////////////////////////////////////

void move_layer(bool up) {
  #ifdef CONSOLE_ENABLE
    uprintf("move_layer: %u\n", up);
  #endif
  uint8_t target = topmost_active_layer;
  // Set target with clamping
  if (up && target < _TOP_LAYER) {
    target++;
  } else if (!up && target > _BOTTOM_LAYER) {
    target--;
  }
  move_layer_helper(target);
}

void move_layer_helper(uint8_t target){
  #ifdef CONSOLE_ENABLE
    uprintf("move_layer_helper: target: %x, current: %x\n", target, topmost_active_layer);
  #endif
  if (target != topmost_active_layer) {
    if (target > topmost_active_layer) {
      layer_on(target);
    } else {
      layer_off(topmost_active_layer);
    }
    topmost_active_layer = target;
    PLAY_SONG_BY_INDEX(target);
  } else {
    PLAY_SONG_BY_INDEX(_NONE);
  }
}

// MUSE MODE ///////////////////////////////////////////////////////////////////

// The keyboard improvises a tune by itself. Great for meetings.

// Time between steps in the tune, in milliseconds. Lower is faster.
#define MUSE_STEP_MIN 20
#define MUSE_STEP_MAX 400
#define MUSE_STEP_CHANGE 20

// Lowest note of the tune, as a MIDI note number. 12 is one octave.
#define MUSE_OFFSET_MIN 34
#define MUSE_OFFSET_MAX 94
#define MUSE_OFFSET_CHANGE 12

static bool muse_mode = false;
static uint16_t muse_step_ms = 120;
static uint8_t muse_offset = 70;
static uint8_t last_muse_note = 0;
static uint16_t last_muse_step = 0;

void set_muse_mode(bool on) {
  if (on == muse_mode) {
    return;
  }
  muse_mode = on;
  last_muse_note = 0;
  if (!on) {
    stop_all_notes();
  }
}

// Runs constantly, so it has to return quickly when there is nothing to play.
void matrix_scan_user(void) {
  if (!muse_mode || timer_elapsed(last_muse_step) < muse_step_ms) {
    return;
  }
  last_muse_step = timer_read();

  uint8_t muse_note = muse_offset + SCALE[muse_clock_pulse()];
  if (muse_note != last_muse_note) {
    stop_note(compute_freq_for_midi_note(last_muse_note));
    play_note(compute_freq_for_midi_note(muse_note), 0xF);
    last_muse_note = muse_note;
  }
}

// MISC ////////////////////////////////////////////////////////////////////////

#ifdef AUDIO_ENABLE
  float plover_song[][2]     = SONG(PLOVER_SOUND);
  float plover_gb_song[][2]  = SONG(PLOVER_GOODBYE_SOUND);
#endif

layer_state_t layer_state_set_user(layer_state_t state) {
  return update_tri_layer_state(state, _LOWER, _RAISE, _ADJUST);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  const bool p = record->event.pressed;
  #ifdef CONSOLE_ENABLE
    uprintf("KL: kc: 0x%04X, p: %u\n", keycode, p);
  #endif
  switch (keycode) {
    case MS_TOG:
      if (p) {
        if (mouse_on) {
          PLAY_SONG_BY_INDEX(_MSOFF);
        } else {
          PLAY_SONG_BY_INDEX(_MSON);
        }
        mouse_on = !mouse_on;
      }
      return true;
    case LY_UP:
      if (mouse_on) {
        if (p) {
          register_code16(MS_UP);
        } else {
          unregister_code16(MS_UP);
        }
      } else if (p) {
        move_layer(true);
      }
      return true;
    case LY_DN:
      if (mouse_on) {
        if (p) {
          register_code16(MS_DOWN);
        } else {
          unregister_code16(MS_DOWN);
        }
      } else if (p) {
        move_layer(false);
      }
      return true;
    case MUS_TOG:
      if (p) {
        set_muse_mode(!muse_mode);
      }
      return false;
    case MUS_SLO:
      if (p && muse_step_ms < MUSE_STEP_MAX) {
        muse_step_ms += MUSE_STEP_CHANGE;
      }
      return false;
    case MUS_FST:
      if (p && muse_step_ms > MUSE_STEP_MIN) {
        muse_step_ms -= MUSE_STEP_CHANGE;
      }
      return false;
    case MUS_LO:
      if (p && muse_offset > MUSE_OFFSET_MIN) {
        muse_offset -= MUSE_OFFSET_CHANGE;
      }
      return false;
    case MUS_HI:
      if (p && muse_offset < MUSE_OFFSET_MAX) {
        muse_offset += MUSE_OFFSET_CHANGE;
      }
      return false;
  }
  return true;
}

bool dip_switch_update_user(uint8_t index, bool active) {
    switch (index) {
        case 0: {
#ifdef AUDIO_ENABLE
            static bool play_sound = false;
#endif
            if (active) {
#ifdef AUDIO_ENABLE
                if (play_sound) { PLAY_SONG(plover_song); }
#endif
                layer_on(_ADJUST);
            } else {
#ifdef AUDIO_ENABLE
                if (play_sound) { PLAY_SONG(plover_gb_song); }
#endif
                layer_off(_ADJUST);
            }
#ifdef AUDIO_ENABLE
            play_sound = true;
#endif
            break;
        }
        case 1:
            set_muse_mode(active);
            break;
    }
    return true;
}

bool music_mask_user(uint16_t keycode) {
  switch (keycode) {
    case RAISE:
    case LOWER:
      return false;
    default:
      return true;
  }
}
