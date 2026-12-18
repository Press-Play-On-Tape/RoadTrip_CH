#pragma once

#include <stddef.h>
#include <CHGame.h>
#include "Palettes.h"

// ----------------------------------------------------------------------------
//  What the game asked of the Pokitto, on CHGame: its buttons (with the
//  Pokitto's pressed / repeat / released), the frame count, random numbers
//  and its drawing calls, with the Pokitto's sizes (its fillRect() and
//  drawRect() are a pixel taller than CHGfx's, for instance).
//

// The Pokitto's buttons, as CHGame's. The Pokitto's C (the radio) is SELECT.
enum class Button : uint8_t {
    A = A_BUTTON,
    B = B_BUTTON,
    C = SELECT_BUTTON,
    Up = UP_BUTTON,
    Down = DOWN_BUTTON,
    Left = LEFT_BUTTON,
    Right = RIGHT_BUTTON,
};

class Platform {

    public:

        // Count how long each button has been held: once a frame, after
        // chgame.pollButtons().
        void update();

        // The Pokitto's: true on the frame a button goes down.
        bool pressed(Button b) const;

        // The Pokitto's: held, for 1; else every 'period' frames from the press.
        bool repeat(Button b, uint8_t period) const;

        // Held now.
        bool held(Button b) const                   { return chgame.buttons() & (uint8_t)b; }

        // Not held now.
        bool notHeld(Button b) const                { return !held(b); }

        uint32_t frameCount() const                 { return chgame.frameCount; }

        // min .. max - 1, as the Pokitto's (Arduino's) random(); min when there is no range.
        int32_t random(int32_t min, int32_t max);

        void seed(uint32_t s)                       { if (s) rnd ^= s; if (!rnd) rnd = 0x2545F491; }

    private:

        uint8_t counts[8] = {};
        uint32_t rnd = 0x2545F491;

        static uint8_t buttonIndex(Button b);

};

extern Platform platform;


// ----------------------------------------------------------------------------
//  The Pokitto's drawing calls, with its sizes.
//
namespace Draw {

    // Pixels x0 .. x1 (inclusive) of row y.
    void row(int16_t x0, int16_t x1, int16_t y, uint8_t c);

    // fillRect(): w wide and h + 1 tall.
    inline void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t c) {
        if (w > 0 && h >= 0) gfx_fillRect(x, y, w, h + 1, c);
    }

    // drawRect(): w + 1 wide and h + 1 tall.
    inline void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t c) {
        gfx_rect(x, y, w + 1, h + 1, c);
    }

    // drawFastHLine(): w wide.
    inline void hLine(int16_t x, int16_t y, int16_t w, uint8_t c) {
        gfx_hline(x, y, w, c);
    }

    // drawFastVLine(): h + 1 tall.
    inline void vLine(int16_t x, int16_t y, int16_t h, uint8_t c) {
        gfx_vline(x, y, h + 1, c);
    }

    // drawLine(), cut to the screen's rows first (a near road segment's
    // lines start thousands of rows below the screen).
    void line(int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint8_t c);

}


// ----------------------------------------------------------------------------
//  Utilities.
//
template <typename T> constexpr T absT(T v) { return v < 0 ? -v : v; }

// The digits of a number, least significant first.
template <size_t size> void extractDigits(uint8_t (&buffer)[size], uint16_t value) {

    for (uint8_t i = 0; i < size; ++i) {
        buffer[i] = value % 10;
        value /= 10;
    }

}
