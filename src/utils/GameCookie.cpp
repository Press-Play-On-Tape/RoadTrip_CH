#include "GameCookie.h"

#include <string.h>

GameCookie cookie;

void GameCookie::load() {

    if (!save::load(Magic, Version, data) || data.initialised != Initialised) {
        initialise();
    }

}

void GameCookie::flush() {

    if (dirty) {
        save::store(Magic, Version, data);
        dirty = false;
    }

}

void GameCookie::initialise() {

    memset(&data, 0, sizeof(data));
    data.initialised = Initialised;

    for (uint8_t z = 0; z < 3; z++) {

        data.score[z][0] = 500;
        data.score[z][1] = 400;
        data.score[z][2] = 300;
        data.score[z][3] = 200;
        data.score[z][4] = 100;

        for (uint8_t x = 0; x < 5; x++) {

            for (uint8_t y = 0; y < 3; y++) {

                data.initials[z][x][y] = x;                 // AAA, BBB, CCC ...

            }

        }

    }

    data.lastScore = 0;
    data.lastScoreIndex = 0;
    data.theme = 0;
    data.mute = false;
    saveCookie();

}

// Puts a score in the table if it makes it, with blank (AAA) initials, and
// remembers where (or NO_SCORE).
uint8_t GameCookie::setLastScore(GameLevel gameLevel, uint16_t score) {

    uint8_t level = (uint8_t)gameLevel;
    uint8_t index = NO_SCORE;

    for (uint8_t x = 0; x < 5; x++) {

        if (score >= data.score[level][x]) {
            index = x;
            break;
        }

    }

    if (index != NO_SCORE) {

        for (int8_t x = 3; x >= (int8_t)index; x--) {

            data.score[level][x + 1] = data.score[level][x];
            data.initials[level][x + 1][0] = data.initials[level][x][0];
            data.initials[level][x + 1][1] = data.initials[level][x][1];
            data.initials[level][x + 1][2] = data.initials[level][x][2];

        }

        data.score[level][index] = score;
        data.initials[level][index][0] = 0;
        data.initials[level][index][1] = 0;
        data.initials[level][index][2] = 0;

    }

    data.lastScore = score;
    data.lastScoreIndex = index;

    return index;

}
