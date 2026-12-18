# Road Trip for CHGame

Drive across the country through desert, tropics, snow, city lights and corn fields, by day and by night. You have to pass enough cars each day to earn another day. If you fall short, the trip is over.

This is Press Play On Tape's Pokitto game, ported to CHGame. The Pokitto source is kept unchanged in [pokitto/](pokitto/). There is also an Arduboy version, and its graphics, sounds and controls were used where they helped.

## Controls

| Button | Title / menus | Driving |
|---|---|---|
| D-pad | LEFT / RIGHT choose | LEFT / RIGHT steer; UP / DOWN change gear (manual) |
| A | Confirm | Accelerate |
| B | — | Brake (while A is released) |
| SELECT | — | Raise or lower the radio |
| START | Hold 3 s to go back to the CHGame menu | Same |

- **On the radio:** UP and DOWN change the station, and A or B turns the music off or on. Off silences the music only; the sound effects keep playing.
- **Easy level:** hold UP while pressing A on the "aim" panel. This is hidden, as it was on the Pokitto.
- **High scores, after a game:** LEFT / RIGHT pick a letter, UP / DOWN change it, and A saves.
- **High scores, from the title:** LEFT / RIGHT switch between the Automatic and Manual tables. Hold LEFT and RIGHT together for about 2 seconds to reset them.

## Screen layout

The Pokitto's screen is 110 × 88. Nothing was scaled to fit 128 × 128; the space is used like this:

- The road is drawn at the same width, so the driving feels the same.
- The horizon is at row 62, and the car is at the bottom (48, 111). The extra height gives a taller sky and more road.
- The HUD runs across the top: the gearbox and rev counter on the left, the odometer in the middle, the cars still to pass on the right.
- Panels (title, aim, gearbox, high scores, radio) are centred, moved 9 px right and, where there was room, 20 px down.

The settings for all of this are in [src/utils/Constants.h](src/utils/Constants.h), under `Screen` and `Layout`.

## Art

Every image is a PNG in [art/](art/), at the size it is drawn. Edit them with any paint program, then rebuild the image data:

```
python3 scripts/make_art.py
```

This writes [src/images/Sprites.h](src/images/Sprites.h) and [Sprites.cpp](src/images/Sprites.cpp), plus `art/sheet.png` and `art/palette.png` so you can check the result.

- **Animation frames** are named `Name_00.png`, `Name_01.png`, and so on. For example, `Player_00`–`05` are two frames each of driving straight, left and right.
- **Transparency:** magenta (#FF00FF) is see-through. Fully transparent pixels work too.
- **Colours:** every other colour becomes the nearest of the 11 sprite colours. Stick to the palette to get what you painted.
- **Splash screen:** the `Splash_*` images come from The Curse of AstaroK, as does the splash logic.

### Palette files

[art/palette/](art/palette/) holds the palettes as swatches for paint programs:

| File | For |
|---|---|
| `RoadTrip.ase` | Aseprite, Photoshop, Illustrator |
| `RoadTrip.clr` | macOS colour picker |
| `RoadTrip_Splash.ase` / `.clr` | The splash screen's own palette |

The game uses 16 colours:

- **0–10** are fixed: black, white, light grey, grey, dark grey, red, dark red, gold, green, dark green and blue.
- **11–15** are the two road stripes, the two verge stripes and the sky. These change each frame with the scenery and time of day. Their ramps are in [src/utils/Palettes.h](src/utils/Palettes.h).

To regenerate the swatch files, run `python3 scripts/make_swatches.py`.

## Building

Open `RoadTrip_CH.ino` in the Arduino IDE with the CHGame board package, then choose board rev0 or rev1. A build uses about 46.0 KB of the 50.9 KB of flash, and 14.4 KB of the 18.4 KB of RAM.

Ready-built programs are in `build/rev0/RoadTrip_CH.bin` and `build/rev1/RoadTrip_CH.bin`.

To pack both into `build/RoadTrip_CH.chgame` for the SD card menu:

```
python3 scripts/make_chgame.py
```

This writes the zip in the same layout as the CHGame cart library. To use that library instead, which also checks the cart against the spec, add `--sdk ~/path/to/CHGame` (the repository with `tools/chcart`).

The menu picture is [docs/cart.png](docs/cart.png). Remake it from the title screen with `python3 scripts/make_cart.py`, after a host test run.

### Host test

[scripts/host_test/](scripts/host_test/) runs the game on a Mac against stand-ins for the CHGame library. A random driver plays it and saves a picture of each screen it reaches to `scripts/host_test/shots/`. Undefined behaviour stops the run.

```
sh scripts/host_test/run.sh 250000 7 cheat
```

With `cheat`, every day's cars count as passed, so it drives through every scenery and time of day.

## Changes from the Pokitto version

- **Sound:** the Pokitto played voices and music from its SD card, which CHGame can't do.
  - The voices ("three, two, one, go", "hurry up", "time extension"…) are now buzzer effects, using the Arduboy version's sounds where it had them.
  - Radio 1 is the Arduboy theme. Radio 2, Radio 3 and the title and high-score tunes are new, simple melodies.
- **Colour:** with 11 fixed colours, a few things changed. The pink Easy-level car is red, and the purple "TOP DRIVERS" is grey.
- **Removed:** the Pokitto splash and the music-credit screen. The CHGame splash from The Curse of AstaroK is used instead.
- **Buttons:** SELECT raises and lowers the radio (the Pokitto's C button).
- **Bugs fixed:**
  - **Braking** only happened at the moment A was released. B now brakes whenever A is not held, as on the Arduboy.
  - **Resetting the high scores** could never happen. It now happens after holding LEFT + RIGHT.
  - **Entering initials:** A now saves them, as on the Arduboy. The Pokitto wouldn't save initials containing an A.
  - **New high scores** are saved right away, so they aren't lost if you leave before entering initials.
  - **The gearbox screen** now sets the level you choose. It used to keep the level from the last game.
  - **The rev counter** is kept within its eight images.
