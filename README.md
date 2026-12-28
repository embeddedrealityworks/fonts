# fonts
Free fonts for MCU use: bitmaps for TFTs, OLEDs and the like, one header a font.
Only the fonts a program uses take flash.

| Font (`erworks::fonts`) | Cell | Characters | Bytes |
|---|---|---|---|
| `aileron_digits_32` | 22x32 | `0123456789+-.,:/°` | 1728 |
| `aileron_digits_48` | 33x48 | `0123456789+-.,:/°` | 4320 |
| `aileron_digits_64` | 44x64 | `0123456789+-.,:/°` | 6912 |
| `fixed_10x20` | 10x20 | Latin-1 | 7640 |
| `fixed_4x6` | 4x6 | Latin-1 | 1146 |
| `fixed_6x13` | 6x13 | Latin-1 | 2483 |
| `fixed_6x13_bold` | 6x13 | Latin-1 | 2483 |
| `fixed_7x14` | 7x14 | Latin-1 | 2674 |
| `fixed_7x14_bold` | 7x14 | Latin-1 | 2674 |
| `fixed_8x13` | 8x13 | Latin-1 | 2483 |
| `fixed_8x13_bold` | 8x13 | Latin-1 | 2483 |
| `fixed_9x15` | 9x15 | Latin-1 | 5730 |
| `fixed_9x15_bold` | 9x15 | Latin-1 | 5730 |
| `fixed_9x18` | 9x18 | Latin-1 | 6876 |
| `fixed_9x18_bold` | 9x18 | Latin-1 | 6876 |
| `font_5x7` | 6x8 | ASCII | 760 |
| `spleen_12x24` | 12x24 | Latin-1 | 9168 |
| `spleen_16x32` | 16x32 | Latin-1 | 12224 |
| `spleen_32x64` | 32x64 | Latin-1 | 48896 |
| `spleen_5x8` | 5x8 | ASCII | 760 |
| `spleen_6x12` | 6x12 | Latin-1 | 2292 |
| `spleen_8x16` | 8x16 | Latin-1 | 3056 |
| `vegur_digits_48` | 29x48 | `0123456789+-.,:/` | 3264 |

Text is UTF-8. With Latin-1 a font has the likes of ä, ö, å, ° and µ; a character it does
not have is drawn as `?`, in the fonts for numbers as a space.

The displays in `devices` take any of them, and draw `font_5x7` without one:

```cpp
#include <fonts/spleen_12x24.hpp>

lcd::text(10, 10, "21 °C", lcd::white, lcd::black, 1, erworks::fonts::spleen_12x24);
```

A font can also be in an EEPROM or other memory and not in the program: `devices`'
`hal/device/stored_font.hpp`, for the TFTs.

## Adding a font

From a BDF file whose characters all fill one cell:

    python3 scripts/bdf2hpp.py font.bdf my_font "copyright, licence" > include/fonts/my_font.hpp

From a TrueType or OpenType font, 24 pixels high (`pip install freetype-py`):

    python3 scripts/ttf2hpp.py font.ttf 24 my_font "copyright, licence" > include/fonts/my_font.hpp

Every character gets the same cell, as wide as the widest, so words in a font whose letters
vary in width look widely spaced. Numbers don't: name the characters, a space first, and the
cell is only as wide as they need:

    python3 scripts/ttf2hpp.py font.ttf 48 my_digits "copyright, licence" " 0123456789+-.," > include/fonts/my_digits.hpp

A pixel is on or off, so letters under about 16 pixels look better from a bitmap font.

Put its licence in `licenses/`, and the font in the table above and in
`tests/fonts_test.cpp`.

## Licences

The code is MIT. No notice is needed for `font_5x7` and the X11 "misc-fixed" fonts `fixed_*`
(public domain, [licenses/fixed.txt](licenses/fixed.txt)), nor for the digits of
[Aileron](https://www.fontsquirrel.com/fonts/aileron) and
[Vegur](https://www.fontsquirrel.com/fonts/vegur) (CC0 1.0,
[licenses/cc0.txt](licenses/cc0.txt)). [Spleen](https://github.com/fcambus/spleen)
is BSD 2-Clause ([licenses/spleen.txt](licenses/spleen.txt)): a product that contains it has
to show that notice, for example in its manual.
