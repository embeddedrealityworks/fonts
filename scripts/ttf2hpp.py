#!/usr/bin/env python3
"""A TrueType or OpenType font -> a header for fonts/font.hpp, one bit a pixel.

Usage: ttf2hpp.py <font.ttf> <cell height> <name> <license line> [characters]
           > include/fonts/<name>.hpp

The font at the largest size whose characters fit the height. The cell is as
wide as the widest one, and each is centred in it. Takes ASCII 0x20 to 0x7E, and
0xA0 to 0xFF if the font has all that print; or only the characters given, a
space first: " 0123456789+-.,:" for numbers, whose cell is then narrower.

Needs freetype-py: pip install freetype-py
"""

import sys
from pathlib import Path

import freetype

sys.path.insert(0, str(Path(__file__).parent))
from bdf2hpp import ASCII, LATIN1, write_header  # noqa: E402

BLANK = (0x20, 0xA0, 0xAD)  # may be missing or empty


def render(face: freetype.Face, codes: list[int], size: int) -> dict[int, tuple]:
    """Each character's left, top, advance and rows of pixels."""
    face.set_pixel_sizes(0, size)
    glyphs = {}
    for c in codes:
        if not face.get_char_index(c):
            glyphs[c] = (0, 0, 0, [])
            continue
        face.load_char(c, freetype.FT_LOAD_RENDER | freetype.FT_LOAD_TARGET_MONO)
        g, b = face.glyph, face.glyph.bitmap
        bits, pitch = b.buffer, b.pitch  # each access copies it all
        rows = [[bits[y * pitch + x // 8] >> (7 - x % 8) & 1 for x in range(b.width)]
                for y in range(b.rows)]
        glyphs[c] = (g.bitmap_left, g.bitmap_top, round(g.advance.x / 64), rows)
    return glyphs


def extent(glyphs: dict[int, tuple]) -> tuple[int, int]:
    """The highest row above the baseline and the lowest below it."""
    inked = [g for g in glyphs.values() if g[3]]
    return max(g[1] for g in inked), max(len(g[3]) - g[1] for g in inked)


def main() -> None:
    if len(sys.argv) not in (5, 6):
        sys.exit(__doc__)
    path, height, name, license_line = sys.argv[1], int(sys.argv[2]), *sys.argv[3:5]
    only = sys.argv[5] if len(sys.argv) == 6 else ""
    face = freetype.Face(path)
    if only:
        codes = [ord(c) for c in only]
        if codes[0] != 0x20 or len(set(codes)) != len(codes) or any(
                c not in ASCII and c not in LATIN1 or chr(c) in '"\\' for c in codes):
            sys.exit('Error: the characters: a space first, each once, up to U+00FF, no " or \\')
    else:
        latin1 = all(face.get_char_index(c) for c in LATIN1 if c not in BLANK)
        codes = [*ASCII, *(LATIN1 if latin1 else ())]
    if missing := [chr(c) for c in codes if c not in BLANK and not face.get_char_index(c)]:
        sys.exit(f"Error: the font has no {' '.join(missing)}")

    size = next((s for s in range(2 * height, 0, -1)
                 if sum(extent(render(face, codes, s))) <= height), None)
    if size is None:
        sys.exit(f"Error: does not fit {height} rows")
    glyphs = render(face, codes, size)
    top, below = extent(glyphs)
    base = (height - top - below) // 2 + top  # the baseline's row
    # A character's room: its advance, and its ink where that sticks out.
    width = max(max(adv, left + len(rows[0])) - min(left, 0)
                for left, _, adv, rows in glyphs.values() if rows)

    cells = {}
    for c, (left, up, adv, rows) in glyphs.items():
        cell = [0] * height
        if rows:
            start = min(left, 0)
            room = max(adv, left + len(rows[0])) - start
            x0 = (width - room) // 2 + left - start
            for y, row in enumerate(rows):
                for x, on in enumerate(row):
                    assert 0 <= x0 + x < width and 0 <= base - up + y < height
                    cell[base - up + y] |= on << (width - 1 - x0 - x)
        stride = (width + 7) // 8
        cells[c] = b"".join((r << (stride * 8 - width)).to_bytes(stride, "big") for r in cell)
    write_header(name, width, height, cells,
                 f"scripts/ttf2hpp.py from {Path(path).name}, {size} pixels an em", license_line, only)


if __name__ == "__main__":
    main()
