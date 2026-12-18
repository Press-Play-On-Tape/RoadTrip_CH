#pragma once

#include <stdint.h>
#include "Constants.h"

struct Collision {

    bool collision = false;
    bool nudged = false;
    uint8_t carIndex = 0;
    Direction direction = Direction::None;

    void reset() {

        this->collision = false;
        this->nudged = false;
        this->carIndex = 0;
        this->direction = Direction::None;

    }

};


struct TitleVars {

    uint8_t cursor = 0;
    uint8_t offset = 0;
    bool flyIn = true;
    TitleState titleState = TitleState::StartGame;
    bool seenAim = false;

    void reset() {

        this->offset = 0;
        this->flyIn = true;
        this->titleState = TitleState::StartGame;

    }

};


// The splash (The Curse of AstaroK's): a short wait, so a press left over
// does not skip it.
struct SplashScreenVariables {

    uint8_t buttonCounter = 0;

    void reset() {

        this->buttonCounter = 16;

    }

};


struct HighScoreVars {

    uint8_t alternate = 0;
    uint8_t clearScores = 0;
    uint8_t cursor = 0;

};


struct GameOverVars {

    uint8_t offset = 0;
    uint8_t finalSpeed = 0;

    void reset() {

        this->offset = 0;
        this->finalSpeed = 0;

    }

};
