#!/usr/bin/env python3
"""Made art/*.png from the Pokitto version's bitmaps (pokitto/src/images/**/*.h,
8 bits a pixel in the 'duel' palette, pokitto/src/utils/DuelPalette.h, 255
see-through): each colour went to the nearest of the game's eleven sprite
colours (make_art.py's SPRITE_PAL), see-through to magenta.

    python3 scripts/convert_pokitto_art.py

It was run once, to start art/ off. art/ is the art now: running this again
overwrites any PNG it makes with the Pokitto's, so don't, unless that is
what you want (--only NAME redoes just the art/NAME.png given).

The names changed a little on the way, so the game's arrays come out of
make_art.py's numbering (OppCar_Day_01 .. _06 became OppCar_Day_00 .. _05,
and so on: RENAMES below). Not brought over: the black fonts (the game draws
the white ones in black), Goal and MG2 (not used), MG (the soundtrack's
credit: CHGame has no soundtrack) and the Pokitto's Press Play On Tape
splash (the game uses The Curse of AstaroK's, art/Splash_*.png).
"""
import argparse
import re
import sys
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from make_art import ART, ROOT, SPRITE_PAL, MAGENTA, nearest  # noqa: E402

POKITTO = ROOT / "pokitto" / "src"
TRANSPARENT = 255


def renames():
    """Pokitto name -> art name."""
    r = {
        "Banner": "Banner", "Day": "Day",
        "GameOver_00": "GameOver_00", "GameOver_01": "GameOver_01",
        "AutoD": "AutoD", "CarPassPanel": "CarPassPanel", "CarPassPanel_Check": "CarPassPanel_Check",
        "Gearstick": "Gearstick", "Gearstick_Knob": "Gearstick_Knob", "Odometer": "Odometer",
        "Arrow": "Arrow", "Automatic": "Automatic", "Manual": "Manual",
        "HighScore_Normal": "HighScore_Normal", "HighScore_Easy": "HighScore_Easy",
        "Light_Green": "Light_Green", "Light_Red": "Light_Red", "Light_Yellow": "Light_Yellow", "Lights": "Lights",
        "Radio": "Radio", "Radio_Down": "Radio_Down", "Radio_Off": "Radio_Off", "Radio_Pointer": "Radio_Pointer",
        "Radio_Up": "Radio_Up",
        "Scenery_00": "Horizon_00", "Scenery_01": "Horizon_01",
        "Aim": "Aim", "Corner_BL": "Corner_BL", "Corner_BR": "Corner_BR", "Corner_TL": "Corner_TL",
        "Corner_TR": "Corner_TR", "RoadTrip_00": "Title_Road", "RoadTrip_01": "Title_Trip",
        "Title_HighScore": "Title_HighScore", "Title_Start": "Title_Start",
        "TransmissionType_Auto": "TransmissionType_Auto", "TransmissionType_Manual": "TransmissionType_Manual",
        "TransmissionType_Highlight": "TransmissionType_Highlight",
    }
    for i in range(5):
        r[f"Cactii_{i:02}"] = f"Cactus_{i:02}"
        r[f"PalmTree_{i:02}"] = f"PalmTree_{i:02}"
        r[f"PineTree_{i:02}"] = f"PineTree_{i:02}"
        r[f"AutoNumber_{i + 1:02}"] = f"AutoNumber_{i:02}"
    for i in range(6):
        r[f"OppCar_Day_{i + 1:02}"] = f"OppCar_Day_{i:02}"
        r[f"OppCar_Night_{i + 1:02}"] = f"OppCar_Night_{i:02}"
    # The player's car: ahead (two wheel frames), turning left, turning right;
    # _1x are the Easy level's car.
    for i, (src, n) in enumerate([("PlayerCar", 0), ("PlayerCar", 1), ("PlayerTurnLeftCar", 0),
                                  ("PlayerTurnLeftCar", 1), ("PlayerTurnRightCar", 0), ("PlayerTurnRightCar", 1)]):
        r[f"{src}_0{n}"] = f"Player_{i:02}"
        r[f"{src}_1{n}"] = f"PlayerEasy_{i:02}"
    for i in range(3):
        r[f"Dirt_Cloud_Left_{i:02}"] = f"DirtCloud_Left_{i:02}"
        r[f"Dirt_Cloud_Right_{i:02}"] = f"DirtCloud_Right_{i:02}"
        r[f"Flick_Left_{i:02}"] = f"FlickCloud_Left_{i:02}"
        r[f"Flick_Right_{i:02}"] = f"FlickCloud_Right_{i:02}"
    for i in range(4):
        r[f"Rock_{i:02}"] = f"Rock_{i:02}"
        r[f"Post_{i:02}"] = f"Post_{i:02}"
        r[f"CornField_00_{i:02}"] = f"CornField_Day_{i:02}"
        r[f"CornField_01_{i:02}"] = f"CornField_Dawn_{i:02}"
        r[f"CornField_02_{i:02}"] = f"CornField_Night_{i:02}"
    for i in range(8):
        r[f"Tacho_{i:02}"] = f"Tacho_{i:02}"
        r[f"StreetLight_Left_{i:02}"] = f"StreetLight_Left_{i:02}"
        r[f"StreetLight_Right_{i:02}"] = f"StreetLight_Right_{i:02}"
    for i in range(10):
        r[f"Font3x5_White_{i:02}"] = f"Font3x5_{i:02}"
        r[f"Font4x6_Orange_{26 + i:02}"] = f"Font4x6_Orange_{i:02}"
    for i in range(36):
        r[f"Font4x6_White_{i:02}"] = f"Font4x6_{i:02}"
    return r


def duel_palette():
    t = (POKITTO / "utils" / "DuelPalette.h").read_text()
    v = [int(x, 16) for x in re.findall(r"0x([0-9a-fA-F]{2})", t)]
    return [tuple(v[i * 3:i * 3 + 3]) for i in range(256)]


def bitmaps():
    """Every Pokitto bitmap: name -> (w, h, pixels)."""
    out = {}
    for p in sorted((POKITTO / "images").rglob("*.h")):
        if p.name == "Images.h":
            continue
        s = p.read_text()
        m = re.search(r"uint8_t\s+(\w+)\[\]", s)
        if not m:
            continue
        body = s[s.index("{") + 1:s.rindex("}")]
        nums = [int(x, 0) for x in re.findall(r"0x[0-9a-fA-F]+|\d+", body)]
        w, h = nums[0], nums[1]
        out[m.group(1)] = (w, h, nums[2:2 + w * h])
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--only", nargs="*", help="art names to redo (default: all)")
    a = ap.parse_args()

    duel = duel_palette()
    to_game = {i: SPRITE_PAL[nearest(duel[i], SPRITE_PAL)] for i in range(256)}
    src = bitmaps()
    ART.mkdir(exist_ok=True)
    made = 0
    for pk, name in sorted(renames().items(), key=lambda kv: kv[1]):
        if a.only and name not in a.only:
            continue
        if pk not in src:
            sys.exit(f"no Pokitto bitmap {pk}")
        w, h, px = src[pk]
        im = Image.new("RGB", (w, h))
        im.putdata([MAGENTA if c == TRANSPARENT else to_game[c] for c in px])
        im.save(ART / f"{name}.png")
        made += 1
    print(f"{made} PNGs in art/")


if __name__ == "__main__":
    main()
