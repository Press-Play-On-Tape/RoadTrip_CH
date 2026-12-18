#!/usr/bin/env python3
"""Writes the sprite colours as swatch files, to draw the art/*.png with:

    art/palette/RoadTrip.clr          the Mac's colour picker (Colour Palettes tab, the
                                      menu > Open...; or copy it to ~/Library/Colors)
    art/palette/RoadTrip.ase          Adobe Swatch Exchange: Photoshop, Illustrator,
                                      Aseprite, Affinity, Pixelmator...
    art/palette/RoadTrip_Splash.*     the same for the splash's own colours (Splash_*.png)

The colours are scripts/make_art.py's (SPRITE_PAL_444, SPLASH_PAL): change
them there, then run this again. The last swatch, magenta, is "clear".
The .clr is made with AppKit, through osascript (so on a Mac only; the .ase
is written anywhere).
"""
import pathlib
import platform
import struct
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "scripts"))
from make_art import SPRITE_PAL, NAMES, SPLASH_PAL, MAGENTA  # noqa: E402

SPLASH_NAMES = ["black", "white", "blue", "light blue", "red", "orange", "yellow", "dark green"]


def write_ase(path, title, colours):
    def utf16(s):
        s += "\0"
        return struct.pack(">H", len(s)) + s.encode("utf-16-be")

    blocks = [struct.pack(">HI", 0xC001, len(utf16(title))) + utf16(title)]
    for name, (r, g, b) in colours:
        body = utf16(name) + b"RGB " + struct.pack(">fffH", r / 255, g / 255, b / 255, 2)  # 2: normal
        blocks.append(struct.pack(">HI", 0x0001, len(body)) + body)
    blocks.append(struct.pack(">HI", 0xC002, 0))
    path.write_bytes(b"ASEF" + struct.pack(">HHI", 1, 0, len(blocks)) + b"".join(blocks))


def write_clr(path, title, colours):
    # AppKit's NSColorList, through JavaScript for Automation (osascript).
    lines = [f'l.setColorForKey($.NSColor.colorWithSRGBRedGreenBlueAlpha({r / 255:.6f}, {g / 255:.6f}, {b / 255:.6f}, 1), {n!r});'
             for n, (r, g, b) in colours]
    src = "ObjC.import('AppKit');\n" \
          f"var l = $.NSColorList.alloc.initWithName({title!r});\n" + "\n".join(lines) + "\n" \
          f"if (!l.writeToURLError($.NSURL.fileURLWithPath({str(path)!r}), null)) throw 'not written';\n"
    subprocess.run(["osascript", "-l", "JavaScript", "-e", src], check=True, capture_output=True)
    if not path.exists():
        sys.exit(f"{path} was not written")


def main():
    out = ROOT / "art" / "palette"
    out.mkdir(parents=True, exist_ok=True)
    game = [(f"{i:02d} {n}", c) for i, (n, c) in enumerate(zip(NAMES, SPRITE_PAL))] + [("15 clear", MAGENTA)]
    splash = [(f"{i:02d} {n}", SPLASH_PAL[i]) for i, n in enumerate(SPLASH_NAMES)] + [("15 clear", MAGENTA)]
    for title, file, colours in (("Road Trip", "RoadTrip", game),
                                 ("Road Trip Splash", "RoadTrip_Splash", splash)):
        write_ase(out / f"{file}.ase", title, colours)
        made = ".ase"
        if platform.system() == "Darwin":
            (out / f"{file}.clr").unlink(missing_ok=True)
            write_clr(out / f"{file}.clr", title, colours)
            made += ", .clr"
        print(f"art/palette/{file}{made}: {len(colours)} colours")


if __name__ == "__main__":
    main()
