#pragma once

#include <stdint.h>

// ----------------------------------------------------------------------------
//  The palettes, RGB444.
//
//  Colours 0 - 10 are the sprites' (SPRITE_PAL_444 in scripts/make_art.py:
//  change the two together, then run make_art.py and make_swatches.py).
//
//  Colours 11 - 15 are never in a sprite: the game recolours them every frame
//  (Game::applyPalette()) from the ramps below, which are the Pokitto's
//  'duel' palette ramps. The Pokitto picked a darker palette index for the
//  sky, the road and the verges as the day went on; here those five palette
//  entries change instead, so the pixels keep their index.
//
namespace Palettes {

    static const uint16_t Game[16] = {
        0x000,      //  0 black
        0xFFF,      //  1 white
        0xCCD,      //  2 light grey
        0x89A,      //  3 grey
        0x445,      //  4 dark grey
        0xC33,      //  5 red
        0x612,      //  6 dark red
        0xFB1,      //  7 gold
        0x8B3,      //  8 green
        0x353,      //  9 dark green
        0x26A,      // 10 blue
        0x889,      // 11 the road, odd stripes   (set each frame)
        0xA98,      // 12 the road, even stripes  (set each frame)
        0xEC8,      // 13 the verge, even stripes (set each frame)
        0xBA8,      // 14 the verge, odd stripes  (set each frame)
        0x5CF,      // 15 the sky                 (set each frame)
    };

    // The Press Play On Tape splash's own colours (The Curse of AstaroK's).
    static const uint16_t Splash[16] = {
        0x000,      //  0 black
        0xFFF,      //  1 white
        0x00F,      //  2 blue
        0x29F,      //  3 light blue
        0xF04,      //  4 red
        0xF91,      //  5 orange
        0xFF1,      //  6 yellow
        0x174,      //  7 dark green
        0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000,
        0xF0F,      // 15 clear: never drawn
    };

    namespace SplashColour {
        constexpr uint8_t White = 1;
    }


    // The ramps: index 0 is night, the last is full day (the Pokitto's
    // 'pattern', 0 - 6, Constants::Sky_B______XD .. Sky_BX______D).

    // The sky (duel 56 - 62).
    static const uint16_t Sky[7] = { 0x123, 0x235, 0x246, 0x368, 0x38B, 0x4AD, 0x5CF };

    // The road: odd stripes grey (duel 1 - 4), even brown (8 - 11), by pattern / 2.
    static const uint16_t RoadOdd[4] = { 0x222, 0x444, 0x667, 0x889 };
    static const uint16_t RoadEven[4] = { 0x655, 0x876, 0x987, 0xA98 };

    // The verges, for each scenery: odd stripes, then even (the Pokitto's
    // Constants::ColourRoadSide, 96 / 120, 48 / 49, 0 / 1, 128 / 129, 16 / 17).
    static const uint16_t Verge[5][2][7] = {
        { { 0x322, 0x434, 0x644, 0x755, 0x765, 0x986, 0xBA8 },          // desert
          { 0x432, 0x644, 0x764, 0x975, 0xA86, 0xCA6, 0xEC8 } },
        { { 0x021, 0x032, 0x142, 0x251, 0x361, 0x582, 0x7A3 },          // tropical
          { 0x032, 0x142, 0x251, 0x361, 0x582, 0x7A3, 0xAC3 } },
        { { 0x000, 0x222, 0x444, 0x667, 0x889, 0xAAB, 0xCCD },          // snow
          { 0x222, 0x444, 0x667, 0x889, 0xAAB, 0xCCD, 0xEFF } },
        { { 0x612, 0x623, 0x844, 0xA65, 0xB76, 0xC97, 0xEB7 },          // lights
          { 0x623, 0x844, 0xA65, 0xB76, 0xC97, 0xEB7, 0xEC9 } },
        { { 0x532, 0x743, 0x854, 0x964, 0xA65, 0xD86, 0xFA8 },          // corn field
          { 0x743, 0x854, 0x964, 0xA65, 0xD86, 0xFA8, 0xFC7 } },
    };

}

namespace Colour {

    constexpr uint8_t Black = 0;
    constexpr uint8_t White = 1;
    constexpr uint8_t LightGrey = 2;
    constexpr uint8_t Grey = 3;
    constexpr uint8_t DarkGrey = 4;
    constexpr uint8_t Red = 5;
    constexpr uint8_t DarkRed = 6;
    constexpr uint8_t Gold = 7;
    constexpr uint8_t Green = 8;
    constexpr uint8_t DarkGreen = 9;
    constexpr uint8_t Blue = 10;

    // Recoloured each frame (Game::applyPalette()).
    constexpr uint8_t RoadOdd = 11;
    constexpr uint8_t RoadEven = 12;
    constexpr uint8_t VergeEven = 13;
    constexpr uint8_t VergeOdd = 14;
    constexpr uint8_t Sky = 15;

    // The lane lines and snow (the Pokitto's duel 4 + pattern / 2).
    static const uint8_t Lines[4] = { Grey, Grey, LightGrey, White };

    // The tunnel, nearest first (the Pokitto's Constants::ColourTunnel).
    static const uint8_t Tunnel[11] = { DarkGrey, DarkGrey, White, LightGrey, Grey, Grey, DarkGrey, DarkGrey,
                                        Black, Black, Black };

}
