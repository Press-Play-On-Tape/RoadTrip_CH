#!/usr/bin/env python3
"""Builds src/images/Sprites.h and Sprites.cpp, the art of Road Trip on
CHGame.

    python3 scripts/make_art.py            (from the sketch folder)

Every sprite is a PNG in art/, named as the game names it (art/Banner.png
is Images::Banner), drawn at the size it appears on the 128 x 128 screen:
nothing is scaled. Edit them freely and run this again. A PNG may be RGB(A)
or indexed: each colour goes to the nearest of the game's eleven sprite
colours (SPRITE_PAL below, the same as Palettes::Game in
src/utils/Palettes.h); see-through pixels, or magenta (255, 0, 255), are
clear. art/palette.png shows the eleven colours, 0 to 10 from the left, and
art/palette/RoadTrip.clr / .ase hold them for paint programs
(scripts/make_swatches.py).

The palette's other five entries (11 - 15) are not for sprites: the game
recolours them every frame for the time of day (the sky, the road and the
verges, as the Pokitto's palette ramps did). See src/utils/Palettes.h.

Frames are numbered: art/Rock_00.png .. Rock_03.png make Images::Rock_00
.. Rock_03 and an array, Images::Rock[4] (and Images::Rock_Count), when
there is no art/Rock.png and the numbers run from 00 with none missing.

art/Splash_*.png, the Press Play On Tape splash (from The Curse of
AstaroK), are in a palette of their own (SPLASH_PAL), loaded while it shows.

art/sheet.png is a preview of them all, 3x.

Each sprite is in CHGame's span4 format (sprite4(): w, h, then each row's
runs, colour 15 = clear), packed to fit the flash: LZ-compressed where that
is smaller (pack()). The game unpacks a sprite into RAM to draw it
(Images::unpack() in src/images/Images.cpp).
"""

import re
import sys
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parent.parent
ART = ROOT / "art"
OUT = ROOT / "src" / "images"
SHEET = "sheet.png"
SWATCHES = "palette.png"

CLEAR = 15
FRAME = re.compile(r"^(.*)_(\d\d)$")

# The sprites' colours, as Palettes::Game (src/utils/Palettes.h) has them in
# RGB444: change the two together. Each nibble times 17 is the RGB here.
SPRITE_PAL_444 = [
    0x000,      #  0 black
    0xFFF,      #  1 white
    0xCCD,      #  2 light grey
    0x89A,      #  3 grey
    0x445,      #  4 dark grey
    0xC33,      #  5 red
    0x612,      #  6 dark red
    0xFB1,      #  7 gold
    0x8B3,      #  8 green
    0x353,      #  9 dark green
    0x26A,      # 10 blue
]
SPRITE_PAL = [((c >> 8 & 15) * 17, (c >> 4 & 15) * 17, (c & 15) * 17) for c in SPRITE_PAL_444]
NAMES = ["black", "white", "light grey", "grey", "dark grey", "red", "dark red", "gold", "green",
         "dark green", "blue"]
MAGENTA = (255, 0, 255)

# The palette as load_png() matches against it: the sprite colours, then
# nothing in 11 - 14 (the game's own, never in a sprite), and clear.
PAL = SPRITE_PAL + [None] * (CLEAR - len(SPRITE_PAL)) + [MAGENTA]

# The splash screen's own colours, as Palettes::Splash.
SPLASH_PAL = [(0, 0, 0), (255, 255, 255), (0, 0, 255), (37, 155, 255), (251, 0, 61), (253, 146, 9),
              (255, 255, 10), (15, 119, 64)] + [None] * 7 + [MAGENTA]


def palette_of(name):
    return SPLASH_PAL if name.startswith("Splash_") else PAL


def nearest(p, pal):
    """The index of the palette colour nearest p (redmean distance); None entries are skipped."""
    def d2(c):
        rm = (p[0] + c[0]) / 2
        dr, dg, db = p[0] - c[0], p[1] - c[1], p[2] - c[2]
        return (2 + rm / 256) * dr * dr + 4 * dg * dg + (2 + (255 - rm) / 256) * db * db
    return min((i for i, c in enumerate(pal) if c is not None), key=lambda i: d2(pal[i]))


def load_png(path, pal):
    im = Image.open(path).convert("RGBA")
    cache = {}

    def colour(p):
        if p not in cache:
            # The nearest of the palette's colours, magenta (clear) among them: a
            # paint program that saves in another colour profile shifts them all
            # a little, (255, 0, 255) to (251, 0, 255) say.
            n = nearest(p[:3], pal)
            cache[p] = CLEAR if p[3] < 128 or n == CLEAR else n
        return cache[p]
    return [[colour(im.getpixel((x, y))) for x in range(im.width)] for y in range(im.height)]


def span4(pixels):
    """w, h, then per row: the number of runs, then each run as (length - 1) << 4 | colour."""
    h = len(pixels)
    w = len(pixels[0]) if h else 0
    out = [w, h]
    for row in pixels:
        row = list(row)
        while row and row[-1] == CLEAR:
            row.pop()
        runs = []
        i = 0
        while i < len(row):
            c = row[i]
            n = 1
            while i + n < len(row) and row[i + n] == c and n < 16:
                n += 1
            runs.append(((n - 1) << 4) | c)
            i += n
        out.append(len(runs))
        out += runs
    return out


# Packing: [0, w, h, span4 rows ...] as it is, or [1, w, h, length (2 bytes,
# low first), LZ data] where the LZ form is smaller. The LZ data is a flags
# byte for each eight items (lowest bit first): 0 a byte as it is, 1 a copy
# of 3 to 34 bytes from up to 2048 back in the rows, as two bytes:
# (back - 1) & 255, then ((back - 1) >> 8) << 5 | (length - 3).
LZ_BACK, LZ_MIN, LZ_MAX = 2048, 3, 34


def lz(data):
    out, items = bytearray(), []
    heads = {}
    i = 0
    while i < len(data):
        best = back = 0
        for j in reversed(heads.get(bytes(data[i:i + LZ_MIN]), [])):
            if i - j > LZ_BACK:
                break
            n = 0
            while i + n < len(data) and data[j + n] == data[i + n] and n < LZ_MAX:
                n += 1
            if n > best:
                best, back = n, i - j
        step = best if best >= LZ_MIN else 1
        items.append((back, best) if best >= LZ_MIN else data[i])
        for k in range(i, i + step):
            heads.setdefault(bytes(data[k:k + LZ_MIN]), []).append(k)
        i += step
    for g in range(0, len(items), 8):
        group = items[g:g + 8]
        out.append(sum(1 << b for b, it in enumerate(group) if isinstance(it, tuple)))
        for it in group:
            if isinstance(it, tuple):
                back, n = it
                out += bytes(((back - 1) & 255, ((back - 1) >> 8) << 5 | (n - LZ_MIN)))
            else:
                out.append(it)
    return bytes(out)


def unlz(packed, length):
    out, i = bytearray(), 0
    while len(out) < length:
        flags = packed[i]; i += 1
        for b in range(8):
            if len(out) >= length:
                break
            if flags >> b & 1:
                back = (packed[i] | (packed[i + 1] >> 5) << 8) + 1
                n = (packed[i + 1] & 31) + LZ_MIN
                i += 2
                for _ in range(n):
                    out.append(out[-back])
            else:
                out.append(packed[i]); i += 1
    return bytes(out)


def pack(data):
    body = bytes(data[2:])
    packed = lz(body)
    assert unlz(packed, len(body)) == body
    if len(packed) + 3 < len(body):
        return [1, data[0], data[1], len(body) & 255, len(body) >> 8] + list(packed)
    return [0] + list(data)


def c_bytes(data, per_line=24):
    return "\n".join("    " + ", ".join(f"0x{b:02x}" for b in data[i:i + per_line]) + ","
                     for i in range(0, len(data), per_line))


def main():
    pngs = sorted(p for p in ART.glob("*.png") if p.name not in (SHEET, SWATCHES))
    if not pngs:
        sys.exit("no PNGs in art/")

    images = {p.stem: load_png(p, palette_of(p.stem)) for p in pngs}

    h = ["// Generated by scripts/make_art.py from art/*.png: do not edit.", "", "#pragma once", "",
         "#include <stdint.h>", "", "namespace Images {", ""]
    cpp = ["// Generated by scripts/make_art.py from art/*.png: do not edit.", "", '#include "Sprites.h"', "",
           "namespace Images {", ""]
    total = raw = unpacked = 0
    for name, px in images.items():
        if not px or not px[0]:
            sys.exit(f"art/{name}.png is empty")
        data = span4(px)
        raw += len(data)
        packed = pack(data)
        if packed[0] == 1:
            unpacked = max(unpacked, len(data))
        total += len(packed)
        h.append(f"    extern const uint8_t {name}[];{' ' * max(1, 30 - len(name))}// {len(px[0])} x {len(px)}")
        cpp.append(f"const uint8_t {name}[] = {{\n{c_bytes(packed)}\n}};\n")

    # Numbered frames make an array, when nothing else has the name.
    groups = {}
    for name in images:
        m = FRAME.match(name)
        if m and m.group(1) not in images:
            groups.setdefault(m.group(1), []).append(int(m.group(2)))
    h += ["", "    // Frames, in order."]
    arrays = 0
    for base, numbers in sorted(groups.items()):
        numbers.sort()
        if numbers != list(range(len(numbers))):
            continue
        arrays += 1
        h.append(f"    constexpr uint8_t {base}_Count = {len(numbers)};")
        h.append(f"    extern const uint8_t * const {base}[{len(numbers)}];")
        cpp.append(f"const uint8_t * const {base}[{len(numbers)}] = {{ "
                   + ", ".join(f"{base}_{i:02}" for i in numbers) + " };\n")
        total += 4 * len(numbers)

    h += ["", "    // The RAM a packed sprite unpacks into (Images::unpack()).",
          f"    constexpr uint16_t UnpackSize = {max(unpacked, 1)};", "", "}", ""]
    cpp += ["}", ""]

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "Sprites.h").write_text("\n".join(h))
    (OUT / "Sprites.cpp").write_text("\n".join(cpp))

    # A sheet of every sprite, 3x, on a mauve grey, to look at.
    x = y = rowh = 0
    W = 420
    place = []
    for name, px in images.items():
        w, hh = len(px[0]), len(px)
        if x + w > W:
            x, y, rowh = 0, y + rowh + 3, 0
        place.append((name, px, x, y))
        x += w + 3
        rowh = max(rowh, hh)
    sheet = Image.new("RGB", (W, y + rowh), (120, 100, 120))
    for name, px, ox, oy in place:
        pal = palette_of(name)
        for yy, row in enumerate(px):
            for xx, c in enumerate(row):
                if c != CLEAR:
                    sheet.putpixel((ox + xx, oy + yy), pal[c])
    sheet.resize((sheet.width * 3, sheet.height * 3), Image.NEAREST).save(ART / SHEET)

    # The sprite colours, 0 to 10 from the left, to paint with.
    n = len(SPRITE_PAL)
    sw = Image.new("RGB", (16 * n, 16), (0, 0, 0))
    for i, c in enumerate(SPRITE_PAL):
        sw.paste(c, (i * 16, 0, i * 16 + 15, 16))
    sw.resize((sw.width * 2, sw.height * 2), Image.NEAREST).save(ART / SWATCHES)

    print(f"{len(images)} sprites, {total} bytes packed ({raw} unpacked), {arrays} frame sets. "
          f"Sheet: art/{SHEET}")


if __name__ == "__main__":
    main()
