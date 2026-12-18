#include "Platform.h"
#include "Constants.h"

Platform platform;

uint8_t Platform::buttonIndex(Button b) {

    uint8_t mask = (uint8_t)b, i = 0;
    while (mask > 1) { mask >>= 1; i++; }
    return i;

}

void Platform::update() {

    uint8_t now = chgame.buttons();

    for (uint8_t i = 0; i < 8; i++) {

        if (now & (1 << i)) {
            counts[i] = (counts[i] == 255) ? 2 : counts[i] + 1;     // the Pokitto's: no wrap back to 'just pressed'
        }
        else {
            counts[i] = 0;
        }

    }

}

bool Platform::pressed(Button b) const {

    return counts[buttonIndex(b)] == 1;

}

bool Platform::repeat(Button b, uint8_t period) const {

    uint8_t n = counts[buttonIndex(b)];

    if (period <= 1) return n > 0;
    return n > 0 && (n % period) == 1;

}

int32_t Platform::random(int32_t min, int32_t max) {

    // xorshift32
    uint32_t x = rnd;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rnd = x;

    if (max <= min) return min;
    return min + (int32_t)(x % (uint32_t)(max - min));

}


namespace Draw {

    void row(int16_t x0, int16_t x1, int16_t y, uint8_t c) {

        if (y < 0 || y >= Screen::Height) return;
        if (x0 > x1) { int16_t t = x0; x0 = x1; x1 = t; }
        if (x1 < 0 || x0 >= Screen::Width) return;
        if (x0 < 0) x0 = 0;
        if (x1 >= Screen::Width) x1 = Screen::Width - 1;

        gfx_hline(x0, y, x1 - x0 + 1, c);

    }

    void line(int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint8_t c) {

        constexpr int32_t top = 0, bottom = Screen::Height - 1;

        if ((y0 < top && y1 < top) || (y0 > bottom && y1 > bottom)) return;

        // Slide each end along the line to the first or last row.

        if (y0 != y1) {

            if (y0 > bottom) { x0 += (x1 - x0) * (bottom - y0) / (y1 - y0); y0 = bottom; }
            if (y0 < top)    { x0 += (x1 - x0) * (top - y0) / (y1 - y0);    y0 = top; }
            if (y1 > bottom) { x1 += (x0 - x1) * (bottom - y1) / (y0 - y1); y1 = bottom; }
            if (y1 < top)    { x1 += (x0 - x1) * (top - y1) / (y0 - y1);    y1 = top; }

        }

        if ((x0 < 0 && x1 < 0) || (x0 >= Screen::Width && x1 >= Screen::Width)) return;
        if (x0 < -1000 || x0 > 1000 || x1 < -1000 || x1 > 1000) return;     // nothing sensible to draw

        gfx_line(x0, y0, x1, y1, c);

    }

}
