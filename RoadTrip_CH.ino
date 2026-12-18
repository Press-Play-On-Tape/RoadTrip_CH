// Road Trip, for CHGame.
//
// Drive across the country, passing enough cars each day to earn another.
// The original is Press Play On Tape's Pokitto game (its files are kept in
// pokitto/); there is an Arduboy version too.
//
// The Pokitto's 110 x 88 picture is laid out on the 128 x 128 screen without
// scaling anything: the road is drawn at the same width, with a taller sky
// and more road below, and the panels are moved to fit.
//
// The art is in art/*.png, at the size it is drawn: edit those, then run
// python3 scripts/make_art.py to rebuild src/images/Sprites.*.

// Arduino finds libraries from the sketch's own includes, so both are named here.
#include <CHGame.h>
#include <CHGfx.h>

#include "src/Game.h"

void setup() {

  chgame.boot();
  dbg::begin("RDTP 1.0");
  gfx_begin(GFX_DIV2, GFX_12BPP);
  pal::init(Palettes::Splash);          // the splash's own colours; the game's come in after it
  pal::setCycling(false);               // 14 and 15 are the road and sky, not FX_A/FX_B
  chgame.setFrameRate(35);              // the Pokitto's rate: its timings count frames

  cookie.load();
  Sound::begin();
  game.setup();

}

void loop() {

  dbg::poll();
  if (!chgame.nextFrame()) return;
  chgame.pollButtons();

  pal::tick();
  audio::update();
  gfx_wait();                           // the last frame has gone: draw this one
  cookie.flush();                       // a changed save is written here, clear of the flush

  game.loop();                          // each state updates and draws the whole frame; the
                                        // road's colours for the time of day are set as it draws
  pal::commit();
  gfx_flushAsync();

}
