#include "Sounds.h"

#include <CHGame.h>
#include "../utils/Constants.h"

namespace {

    // The effects: (Hz, the Hz it sweeps to or 0, ms). The Arduboy version's
    // tones where it had them (its Sounds.h): the start lights, the crash,
    // passing a car, the alert and the game over tune.

    AUDIO_STEPS(AUTO) = { AUDIO_STEP(1047, 0, 60), AUDIO_STEP(1319, 0, 60), AUDIO_STEP(1568, 0, 90) };
    AUDIO_STEPS(MANUAL) = { AUDIO_STEP(1568, 0, 60), AUDIO_STEP(1319, 0, 60), AUDIO_STEP(1047, 0, 90) };

    // NOTE_F5 60 (the Arduboy's Lights_Short), a little longer for the buzzer.
    AUDIO_STEPS(LIGHT) = { AUDIO_STEP(698, 0, 100) };

    // NOTE_F6 300 (Lights_Long).
    AUDIO_STEPS(GO) = { AUDIO_STEP(1397, 0, 300) };

    // The Arduboy's GameOver: 262 Hz 1050 ms, 330 175, rest 350, 330 350,
    // rest 175, 262 700, 247 525, 262 700 (a step is at most 510 ms).
    AUDIO_STEPS(GAME_OVER) = { AUDIO_STEP(262, 0, 350), AUDIO_STEP(262, 0, 350), AUDIO_STEP(262, 0, 350),
                               AUDIO_STEP(330, 0, 175), AUDIO_REST(350), AUDIO_STEP(330, 0, 350), AUDIO_REST(175),
                               AUDIO_STEP(262, 0, 350), AUDIO_STEP(262, 0, 350), AUDIO_STEP(247, 0, 263),
                               AUDIO_STEP(247, 0, 262), AUDIO_STEP(262, 0, 350), AUDIO_STEP(262, 0, 350) };

    AUDIO_STEPS(WINNER) = { AUDIO_STEP(1047, 0, 100), AUDIO_STEP(1319, 0, 100), AUDIO_STEP(1568, 0, 100),
                            AUDIO_STEP(2093, 0, 300) };

    // An engine revving.
    AUDIO_STEPS(GENTLEMEN) = { AUDIO_STEP(150, 600, 400), AUDIO_STEP(600, 300, 200), AUDIO_STEP(300, 900, 400) };

    // NOTE_C6 125 (the Arduboy's Alert), three times.
    AUDIO_STEPS(HURRY_UP) = { AUDIO_STEP(1047, 0, 125), AUDIO_REST(60), AUDIO_STEP(1047, 0, 125), AUDIO_REST(60),
                              AUDIO_STEP(1047, 0, 125) };

    AUDIO_STEPS(TIME_EXTENSION) = { AUDIO_STEP(784, 0, 80), AUDIO_STEP(988, 0, 80), AUDIO_STEP(1175, 0, 80),
                                    AUDIO_STEP(1568, 0, 200) };

    // NOTE_F5 300, NOTE_G5 300 (the Arduboy's Success).
    AUDIO_STEPS(NEW_RECORD) = { AUDIO_STEP(698, 0, 300), AUDIO_STEP(784, 0, 300) };

    AUDIO_STEPS(PERFECT) = { AUDIO_STEP(1568, 0, 100), AUDIO_STEP(2093, 0, 100), AUDIO_STEP(1568, 0, 100),
                             AUDIO_STEP(2093, 0, 250) };

    // NOTE_C2 90, NOTE_E2 15, NOTE_D2 80, NOTE_A2 26 (the Arduboy's Crash), an octave up.
    AUDIO_STEPS(BUMP) = { AUDIO_STEP(131, 0, 90), AUDIO_STEP(165, 0, 15), AUDIO_STEP(147, 0, 80),
                          AUDIO_STEP(220, 0, 26) };

    // NOTE_D6 60, NOTE_C6 60 (the Arduboy's PassCar).
    AUDIO_STEPS(PASSING) = { AUDIO_STEP(1175, 0, 60), AUDIO_STEP(1047, 0, 60) };

    AUDIO_STEPS(BUTTON_PRESS) = { AUDIO_STEP(1500, 0, 16) };

    // NOTE_C6 125 (the Arduboy's Alert).
    AUDIO_STEPS(BEEP) = { AUDIO_STEP(1047, 0, 125) };

    AUDIO_STEPS(SKID) = { AUDIO_STEP(1800, 1400, 120) };

    // In the order of Sound::Effect. The voices' stand-ins outrank the rest.
    const audio::Effect EFFECTS[] = {
        AUDIO_EFFECT(AUTO, 5),
        AUDIO_EFFECT(MANUAL, 5),
        AUDIO_EFFECT(LIGHT, 5),
        AUDIO_EFFECT(LIGHT, 5),
        AUDIO_EFFECT(LIGHT, 5),
        AUDIO_EFFECT(GO, 5),
        AUDIO_EFFECT(GAME_OVER, 6),
        AUDIO_EFFECT(WINNER, 6),
        AUDIO_EFFECT(GENTLEMEN, 5),
        AUDIO_EFFECT(HURRY_UP, 5),
        AUDIO_EFFECT(TIME_EXTENSION, 5),
        AUDIO_EFFECT(NEW_RECORD, 5),
        AUDIO_EFFECT(PERFECT, 5),
        AUDIO_EFFECT(BUMP, 2),
        AUDIO_EFFECT(PASSING, 1),
        AUDIO_EFFECT(BUTTON_PRESS, 2),
        AUDIO_EFFECT(BEEP, 1),
        AUDIO_EFFECT(SKID, 1 | audio::SOFT),
    };


    // The music: (MIDI note, length) pairs, 0 = a rest; C6 is 84.

    // Station 1: the Arduboy version's theme, an octave up (A4 E5 .. F4 C5).
    const uint8_t RADIO1_NOTES[] = {
        81,3, 88,1, 88,3, 81,1, 81,3, 88,1, 88,3, 81,1,
        81,3, 88,2, 88,1, 0,1, 88,1, 0,4, 88,4, 77,3,
        84,1, 84,3, 77,1, 77,3, 84,1, 84,3, 77,1, 77,3,
        84,2, 84,1, 0,1, 84,1, 0,4, 84,4, 81,3, 88,1,
        88,3,
    };

    // Station 2: arpeggios round C, Am, F and G, then a run down.
    const uint8_t RADIO2_NOTES[] = {
        84,1, 88,1, 91,1, 88,1, 84,1, 88,1, 91,1, 88,1,
        81,1, 84,1, 88,1, 84,1, 81,1, 84,1, 88,1, 84,1,
        77,1, 81,1, 84,1, 81,1, 77,1, 81,1, 84,1, 81,1,
        79,1, 83,1, 86,1, 83,1, 79,1, 83,1, 86,1, 91,1,
        96,2, 95,2, 93,2, 91,2, 93,3, 88,1, 88,4,
        89,2, 88,2, 86,2, 84,2, 86,3, 83,1, 79,4,
    };

    // Station 3: a shuffle in E.
    const uint8_t RADIO3_NOTES[] = {
        88,2, 88,1, 91,2, 93,1, 94,2, 95,1, 93,3, 91,2, 88,1, 91,3, 88,3, 0,3,
        93,2, 93,1, 96,2, 98,1, 99,2, 100,1, 98,3, 96,2, 93,1, 96,3, 93,3, 0,3,
        88,2, 88,1, 91,2, 93,1, 94,2, 95,1, 93,3, 91,2, 88,1, 86,3, 88,6, 0,3,
    };

    // The title.
    const uint8_t INTRO_NOTES[] = {
        81,2, 0,1, 81,1, 84,2, 86,2, 88,3, 86,1, 84,2, 81,2,
        79,2, 81,2, 84,4, 0,2,
        81,2, 0,1, 81,1, 84,2, 86,2, 88,3, 91,1, 93,2, 91,2,
        88,2, 86,2, 88,6, 0,2,
    };

    // The high score table.
    const uint8_t HIGH_SCORE_NOTES[] = {
        84,4, 91,4, 88,2, 89,2, 91,4, 93,2, 91,2, 89,2, 88,2, 86,4,
        84,2, 86,2, 88,4, 86,4, 0,4,
        84,4, 91,4, 88,2, 89,2, 91,4, 96,4, 95,2, 93,2, 91,2, 89,2,
        88,8, 0,4,
    };

    // In the order of Themes.
    const audio::Melody THEMES[] = {
        { RADIO1_NOTES, sizeof(RADIO1_NOTES) / 2, 125, 20 },
        { RADIO2_NOTES, sizeof(RADIO2_NOTES) / 2, 110, 15 },
        { RADIO3_NOTES, sizeof(RADIO3_NOTES) / 2, 120, 20 },
        { INTRO_NOTES, sizeof(INTRO_NOTES) / 2, 120, 20 },
        { HIGH_SCORE_NOTES, sizeof(HIGH_SCORE_NOTES) / 2, 150, 25 },
    };

}

namespace Sound {

    void begin() {

        audio::begin(EFFECTS, sizeof(EFFECTS) / sizeof(EFFECTS[0]), true);

    }

    void play(Effect effect, bool doNotCut) {

        if (doNotCut && audio::playing()) return;


        // The bump and the skid sound for as long as they last, not restarted
        // each frame they happen.

        if ((effect == Effect::Bump || effect == Effect::Skid) && audio::playing()) return;

        audio::sfx((uint8_t)effect);

    }

    void playTheme(uint8_t theme) {

        if (theme < sizeof(THEMES) / sizeof(THEMES[0])) {
            audio::melody(THEMES[theme], true);
        }

    }

    void stopMusic() {

        audio::stopMusic();

    }

}
