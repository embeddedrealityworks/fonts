# fonts
Free fonts for MCU use: bitmaps for TFTs, OLEDs and the like, one header a font.
Only the fonts a program uses take flash.

| Font (`erworks::fonts`) | Cell | Characters | Bytes |
|---|---|---|---|
| `font_5x7` | 6x8 | ASCII | 760 |
| `spleen_5x8` | 5x8 | ASCII | 760 |
| `spleen_6x12` | 6x12 | Latin-1 | 2292 |
| `spleen_8x16` | 8x16 | Latin-1 | 3056 |
| `spleen_12x24` | 12x24 | Latin-1 | 9168 |
| `spleen_16x32` | 16x32 | Latin-1 | 12224 |
| `spleen_32x64` | 32x64 | Latin-1 | 48896 |

Text is UTF-8. With Latin-1 a font has the likes of ä, ö, å, ° and µ; a character it does
not have is drawn as `?`.

The displays in `devices` take any of them, and draw `font_5x7` without one:

```cpp
#include <fonts/spleen_12x24.hpp>

lcd::text(10, 10, "21 °C", lcd::white, lcd::black, 1, erworks::fonts::spleen_12x24);
```

## Adding a font

From a BDF file whose characters all fill one cell:

    python3 scripts/bdf2hpp.py font.bdf my_font "copyright, licence" > include/fonts/my_font.hpp

Put its licence in `licenses/`, and the font in the table above and in
`tests/fonts_test.cpp`.

## Licences

The code is MIT, `font_5x7` is public domain. [Spleen](https://github.com/fcambus/spleen)
is BSD 2-Clause ([licenses/spleen.txt](licenses/spleen.txt)): a product that contains it has
to show that notice, for example in its manual.
