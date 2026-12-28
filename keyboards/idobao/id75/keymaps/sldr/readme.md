# A split-layout Workman layout for the ID75 v1

Also includes some other fun quirks. It is very much a work in progress and a
learning experience.

Only works on the v1. The v2 uses RGB Matrix rather than RGB Light, so the
lighting code won't build there.

    qmk compile -kb idobao/id75/v1 -km sldr

## Layers

| Layer  | What                | How                                             |
| ------ | ------------------- | ----------------------------------------------- |
| `_QW`  | QWERTY              | Always on, at the bottom                        |
| `_WM`  | Workman             | On at startup. `LY_UP` turns it on, `LY_DN` off |
| `_FN`  | Function keys       | Hold either FN key, or hold Escape              |
| `_OSM` | Caps Lock on Shifts | Tap OSL, applies to the next key                |

`_WM` only contains the keys that differ from QWERTY, everything else falls
through.

Arrow keys in the bottom right are ordered like Vim keys, except up and down
are flipped, because I prefer having Up under the middle finger.

## Combos

| Keys        | Result    |
| ----------- | --------- |
| A + O       | Å         |
| A + E       | Ä         |
| E + O       | Ö         |
| E + J       | É         |
| Both Shifts | Caps Lock |

The letters are sent as AltGr combinations, so the host needs a layout that has
them in the right places.

## Blinkenlights

Color shows the layer: orange for Workman, cyan-ish for QWERTY, green for
one-shot, and red when waiting to be flashed.

The effect shows the rest: a snake while FN is held, breathing while Caps Lock
is on.

All of it is decided in `update_lighting()`.
