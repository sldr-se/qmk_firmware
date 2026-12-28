/* Copyright 2017 Benjamin Kesselring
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

#pragma once

// Timing, in milliseconds
#define ONESHOT_TIMEOUT 3000
#define COMBO_TERM 50

// Allow the Make keycode
#define ENABLE_COMPILE_KEYCODE

// NKRO on by default. Only applies when the EEPROM is reset; NK_TOGG changes it.
#define NKRO_DEFAULT_ON true

// Colors, as hue, saturation, value
#define BOOT_LED_HSV HSV_RED
#define WM_LED_HSV 5, 255, 255
#define QW_LED_HSV 100, 255, 255
#define OSM_LED_HSV HSV_GREEN
#define MAC_LED_HSV 0, 0, 128

// Effects. The number added picks a variant of the effect.
#define STATIC_EFFECT RGBLIGHT_MODE_STATIC_LIGHT
#define FN_EFFECT (RGBLIGHT_MODE_SNAKE + 5)
#define CAPS_EFFECT (RGBLIGHT_MODE_BREATHING + 3)

// Skyrim macro stuff
#define SKY_INTERACT_KEY KC_R
#define SKY_READY_KEY KC_T
#define SKY_KEY_DELAY 25

// USB device descriptor
#undef VENDOR_ID
#undef PRODUCT_ID
#undef DEVICE_VER
#undef MANUFACTURER
#undef PRODUCT
#define VENDOR_ID       0x51dc
#define PRODUCT_ID      0x005e
#define DEVICE_VER      0x0001
#define MANUFACTURER    "SLDR"
#define PRODUCT         "ID75 (idobo)"
