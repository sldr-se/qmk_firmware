# A Workman layout with a numpad for the ID75 v1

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

## Numpad

The three rightmost columns are a numpad, sort of. A real one has four columns,
so the operators live on the function layer.

| Base               | With FN                    |
| ------------------ | -------------------------- |
| Bksp, PrSc, NumLk  | Del, nothing, bootloader   |
| 7, 8, 9            | /, \*, Insert              |
| 4, 5, 6            | -, +, RGB toggle           |
| 1, 2, 3            | F11, F12, nothing          |
| ., 0, Enter        | `LY_DN`, `LY_UP`, build    |

"Nothing" means the key does the same as without FN.

## Mac mode

FN + Z swaps Ctrl and Cmd (Super), so copy and paste stay under the same finger
on a Mac. The board remembers it when unplugged, and the lights turn white until
you press it again.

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
one-shot, white in Mac mode, and red when waiting to be flashed.

The effect shows the rest: a snake while FN is held, breathing while Caps Lock
is on.

All of it is decided in `update_lighting()`.
