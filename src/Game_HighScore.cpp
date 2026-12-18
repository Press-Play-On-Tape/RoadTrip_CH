#include "Game.h"


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void Game::highScore_Init() {

    this->cameraPos.setX(0);
    this->cameraPos.setY(Constants::CameraHeight);
    this->cameraPos.setZ(-40);

    this->world.reset();
    this->gamePlayVars.reset();
    this->gameState = GameState::HighScore;

    this->highScoreVars.cursor = 0;
    this->highScoreVars.clearScores = 0;

    placeRoadSide();

}


// --------------------------------------------------------------------------------------
//  Render High Score screen ..
//
//  After a game that made the table: LEFT / RIGHT choose a letter, UP / DOWN
//  change it, A saves. Otherwise LEFT / RIGHT swap the automatic and manual
//  tables, LEFT and RIGHT held together clear them all, and A goes back to
//  the title.
//
void Game::renderHighScore() {

    constexpr int16_t ox = Screen::OffsetX;
    constexpr int16_t oy = Layout::PanelOffsetY;

    GameLevel level = this->gamePlayVars.getGameLevel();
    uint8_t index = cookie.getScoreIndex();

    int16_t xOffset = 25 + ox;
    int16_t yOffset = 26 + oy;

    draw(false, true);

    Draw::fillRect(14 + ox, 12 + oy, 82, 64, Colour::Black);
    Draw::vLine(15 + ox, 24 + oy, 51, Colour::White);
    Draw::vLine(94 + ox, 24 + oy, 51, Colour::White);
    Draw::hLine(16 + ox, 75 + oy, 78, Colour::White);

    Images::draw(level == GameLevel::Easy ? Images::HighScore_Easy : Images::HighScore_Normal, 7 + ox, 6 + oy);

    switch (level) {

        case GameLevel::Auto:
            Images::draw(Images::Automatic, 28 + ox, 78 + oy);
            break;

        case GameLevel::Manual:
            Images::draw(Images::Manual, 28 + ox, 78 + oy);
            break;

        default: break;

    }


    for (uint8_t x = 0; x < Constants::MaxNumberOfScores; x++) {

        Images::draw(Images::Font4x6[cookie.initial(level, x, 0)], xOffset, yOffset);
        Images::draw(Images::Font4x6[cookie.initial(level, x, 1)], xOffset + 6, yOffset);
        Images::draw(Images::Font4x6[cookie.initial(level, x, 2)], xOffset + 12, yOffset);


        // Score ..
        {
            uint8_t digits[6] = {};
            extractDigits(digits, cookie.score(level, x));

            for (uint8_t i = 0, x2 = xOffset + 54; i < 6; ++i, x2 -= 5) {
                Images::draw(Images::Font4x6[digits[i] + 26], x2, yOffset);
            }

        }

        yOffset = yOffset + 10;

    }

    if (index != NO_SCORE) {

        yOffset = 26 + oy;
        this->highScoreVars.alternate++;

        if (this->highScoreVars.alternate < 24) {

            Images::draw(Images::Arrow, xOffset - 5, yOffset + (index * 10) - 1);
            Images::draw(Images::Arrow, xOffset + 62, yOffset + (index * 10) - 1);

        }
        else if (this->highScoreVars.alternate > 48) {

            this->highScoreVars.alternate = 0;

        }

        // Handle buttons ..

        if (platform.pressed(Button::Left) && this->highScoreVars.cursor > 0) {
            this->highScoreVars.cursor--;
        }

        if (platform.pressed(Button::Right) && this->highScoreVars.cursor < 2) {
            this->highScoreVars.cursor++;
        }

        if (platform.repeat(Button::Up, 16)) {

            uint8_t &val = cookie.initial(level, index, this->highScoreVars.cursor);
            val = (val >= 25 ? 0 : val + 1);

        }

        if (platform.repeat(Button::Down, 16)) {

            uint8_t &val = cookie.initial(level, index, this->highScoreVars.cursor);
            val = (val == 0 || val > 25 ? 25 : val - 1);

        }


        // A saves the initials (the Arduboy version's; the Pokitto's only
        // saved them when none was an A).

        if (platform.pressed(Button::A)) {

            cookie.saveCookie();
            cookie.setScoreIndex(NO_SCORE);

        }
        else {

            for (uint8_t c = 0; c < 3; c++) {

                int16_t x = xOffset + (c * 6);
                int16_t y = yOffset + (index * 10);
                const uint8_t *glyph = Images::Font4x6[cookie.initial(level, index, c)];

                if (this->highScoreVars.cursor != c) {
                    Images::draw(glyph, x, y);
                }
                else {
                    Draw::fillRect(x - 1, y - 1, 6, 7, Colour::White);
                    Images::draw(glyph, x, y, Images::InBlack);
                }

            }

        }

    }
    else {


       // Clear scores: LEFT and RIGHT held together ..

        if (platform.repeat(Button::Left, 1) && platform.repeat(Button::Right, 1)) {

            this->highScoreVars.clearScores++;

            if (this->highScoreVars.clearScores == Constants::ClearScoresHold) {

                this->highScoreVars.clearScores = 0;
                cookie.initialise();
                cookie.setLastScore(level, 0);
                cookie.setScoreIndex(NO_SCORE);
                return;

            }

        }
        else {

            if (platform.pressed(Button::Left) || platform.pressed(Button::Right)) {

                switch (level) {

                    case GameLevel::Auto:
                        this->gamePlayVars.setGameLevel(GameLevel::Manual);
                        break;

                    case GameLevel::Manual:
                        this->gamePlayVars.setGameLevel(GameLevel::Auto);
                        break;

                    default: break;

                }

            }

            this->highScoreVars.clearScores = 0;

        }

        if (platform.pressed(Button::A)) {

            this->gameState = GameState::Title_Init;

        }

    }


    houseKeeping();
    moveRoadSide();

    this->cameraPos.setZ(this->cameraPos.getZ() + 6);
    this->cameraPos.setY(this->world.roadHeightAt(this->cameraPos.getZ() + 2 * UPM) + Constants::CameraHeight);
    this->gamePlayVars.setTime(1700);

}
