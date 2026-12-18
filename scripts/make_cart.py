#!/usr/bin/env python3
"""Makes docs/cart.png, the game's picture in CHGame's visual menu (128 x 128):
the title screen, from a frame of the game (scripts/host_test/shots/Title.ppm,
made by run.sh), without its START / HIGH SCORE menu.

    sh scripts/host_test/run.sh && python3 scripts/make_cart.py

The menu allows 11 colours besides its own four (#FFF4D6, #808080, #000000,
#D62020: the SDK's spec/card.md), so the game's black, white, grey and red
become those; if there are still more than 11, the least used become the
nearest of the rest. Run it again after changing the art, or paint docs/cart.png
by hand instead (and stop running this).
"""
from collections import Counter
from pathlib import Path

from PIL import Image

from make_art import SPRITE_PAL_444

ROOT = Path(__file__).resolve().parent.parent
SHOT = ROOT / "scripts" / "host_test" / "shots" / "Title.ppm"


def rgb(c):
    return ((c >> 8 & 15) * 17, (c >> 4 & 15) * 17, (c & 15) * 17)


def nearest(p, colours):
    return min(colours, key=lambda c: sum((a - b) ** 2 for a, b in zip(p, c)))


# black, white, grey and red (make_art.py's 0, 1, 3 and 5)
TO_MENU = {rgb(SPRITE_PAL_444[0]): (0, 0, 0), rgb(SPRITE_PAL_444[1]): (255, 244, 214),
           rgb(SPRITE_PAL_444[3]): (128, 128, 128), rgb(SPRITE_PAL_444[5]): (214, 32, 32)}
MENU = set(TO_MENU.values())


def main():
    shot = Image.open(SHOT).convert("RGB")
    cart = shot.copy()

    # The START / HIGH SCORE line (Layout::TitleMenuY, 86) becomes more road: the rows below it, moved up.
    cart.paste(shot.crop((0, 96, 128, 128)), (0, 84))
    cart.paste(shot.crop((0, 124, 128, 128)), (0, 116))

    cart.putdata([TO_MENU.get(p, p) for p in cart.getdata()])

    # Too many colours: the least used become the nearest of the rest, until 11 are left.
    while True:
        counts = Counter(p for p in cart.getdata() if p not in MENU)
        if len(counts) <= 11:
            break
        rare = min(counts, key=counts.get)
        into = nearest(rare, [c for c in set(cart.getdata()) if c != rare])
        print(f"  merged {rare} ({counts[rare]} px) into {into}")
        cart.putdata([into if p == rare else p for p in cart.getdata()])

    own = set(cart.getdata()) - MENU
    (ROOT / "docs").mkdir(exist_ok=True)
    cart.save(ROOT / "docs" / "cart.png")
    print(f"docs/cart.png: {len(own)} colours of its own, and {len(set(cart.getdata()) & MENU)} of the menu's")


if __name__ == "__main__":
    main()
