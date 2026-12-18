#include "Game.h"


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void Game::title_Init() {

    this->cameraPos.setX(0);
    this->cameraPos.setY(Constants::CameraHeight);
    this->cameraPos.setZ(-40);

    this->world.reset();
    this->gamePlayVars.reset();
    this->titleVars.reset();

    this->gameState = GameState::Title;

    placeRoadSide();

}


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
//  ROAD and TRIP slide in; LEFT / RIGHT and A choose START or HIGH SCORE.
//  The first START shows the aim, then the gearbox: LEFT / RIGHT and A. A
//  with UP held on the aim (or on HIGH SCORE) is the Easy level, as on the
//  Pokitto.
//
void Game::title() {

    constexpr int16_t ox = Screen::OffsetX;
    constexpr int16_t oy = Layout::PanelOffsetY;


    // Update position of text ..

    if (this->titleVars.flyIn && this->titleVars.offset < Constants::Title_MaxOffset) {

        this->titleVars.offset = this->titleVars.offset + 3;

    }

    if (!this->titleVars.flyIn) {

        if (this->titleVars.offset > 0) {
            this->titleVars.offset = this->titleVars.offset - 3;
        }
        else {

            switch (this->titleVars.cursor) {

                case 0:

                    if (this->titleVars.seenAim)  {
                        this->titleVars.titleState = TitleState::SelectTransmission;
                        this->playSoundEffect(this->car.getTransmissionType() == TransmissionType::Auto ? Sound::Effect::Auto : Sound::Effect::Manual);
                    }
                    else {
                        this->titleVars.titleState = TitleState::Aim;
                        this->titleVars.seenAim = true;
                        this->playSoundEffect(Sound::Effect::Gentlemen);
                    }

                    this->titleVars.flyIn = true;
                    break;

                case 1:

                    this->gamePlayVars.setGameLevel(platform.repeat(Button::Up, 1) ? GameLevel::Easy : this->car.getTransmissionType() == TransmissionType::Auto ? GameLevel::Auto : GameLevel::Manual);
                    cookie.setScoreIndex(NO_SCORE);
                    this->gameState = GameState::HighScore_Init;
                    break;

            }

        }

    }


    draw(false, true);

    switch (this->titleVars.titleState) {

        case TitleState::StartGame:

            Images::draw(Images::Title_Road, Screen::Width - this->titleVars.offset - ox, Layout::TitleRoadY);
            Images::draw(Images::Title_Trip, -69 + this->titleVars.offset + ox, Layout::TitleTripY);

            if (this->titleVars.offset == Constants::Title_MaxOffset) {

                if (platform.pressed(Button::A)) {
                    this->titleVars.flyIn = false;
                }

                if (platform.pressed(Button::Left)) {
                    this->titleVars.cursor = 0;
                }

                if (platform.pressed(Button::Right)) {
                    this->titleVars.cursor = 1;
                }

                Draw::drawRect(16 + ox + (this->titleVars.cursor == 1 ? 30 : 0), Layout::TitleMenuY + 1, 2, 2, Colour::Black);

                Images::draw(Images::Title_Start, 22 + ox, Layout::TitleMenuY);
                Images::draw(Images::Title_HighScore, 52 + ox, Layout::TitleMenuY);

            }

            break;

        case TitleState::Aim:

            Draw::fillRect(15 + ox, 14 + oy, 80, 38, Colour::Black);
            Images::draw(Images::Corner_TL, 13 + ox, 12 + oy);
            Images::draw(Images::Corner_BL, 13 + ox, 46 + oy);
            Images::draw(Images::Corner_TR, 94 + ox, 12 + oy);
            Images::draw(Images::Corner_BR, 94 + ox, 46 + oy);

            Draw::hLine(16 + ox, 12 + oy, 78, Colour::Black);
            Draw::hLine(16 + ox, 53 + oy, 78, Colour::Black);
            Draw::vLine(13 + ox, 20 + oy, 32, Colour::Black);
            Draw::vLine(96 + ox, 20 + oy, 32, Colour::Black);

            Draw::hLine(16 + ox, 13 + oy, 78, Colour::White);
            Draw::hLine(16 + ox, 52 + oy, 78, Colour::White);
            Draw::vLine(14 + ox, 20 + oy, 31, Colour::White);
            Draw::vLine(95 + ox, 20 + oy, 31, Colour::White);

            Images::draw(Images::Aim, 18 + ox, 16 + oy);

            if (platform.pressed(Button::A)) {

                if (platform.repeat(Button::Up, 1)) {

                    this->gamePlayVars.setGameLevel(GameLevel::Easy);
                    this->car.setTransmissionType(TransmissionType::Auto);
                    this->gameState = GameState::Game_Init;

                }
                else {

                    this->titleVars.titleState = TitleState::SelectTransmission;
                    this->playSoundEffect(this->car.getTransmissionType() == TransmissionType::Auto ? Sound::Effect::Auto : Sound::Effect::Manual);

                }

            }

            break;

        case TitleState::SelectTransmission:

            Images::draw(Images::TransmissionType_Auto, 18 + ox, 16 + oy);
            Images::draw(Images::TransmissionType_Manual, 60 + ox, 16 + oy);
            Images::draw(Images::TransmissionType_Highlight, 16 + ox + (this->car.getTransmissionType() == TransmissionType::Manual ? 42 : 0), 14 + oy);

            if (platform.pressed(Button::A)) {

                // The level follows the gearbox (on the Pokitto only once it was changed here).
                this->gamePlayVars.setGameLevel(this->car.getTransmissionType() == TransmissionType::Auto ? GameLevel::Auto : GameLevel::Manual);
                this->gameState = GameState::Game_Init;

            }

            if (platform.pressed(Button::Left) && this->car.getTransmissionType() == TransmissionType::Manual) {

                this->playSoundEffect(Sound::Effect::Auto);
                this->car.setTransmissionType(TransmissionType::Auto);
                this->gamePlayVars.setGameLevel(GameLevel::Auto);

            }

            if (platform.pressed(Button::Right) && this->car.getTransmissionType() == TransmissionType::Auto) {

                this->playSoundEffect(Sound::Effect::Manual);
                this->car.setTransmissionType(TransmissionType::Manual);
                this->gamePlayVars.setGameLevel(GameLevel::Manual);

            }

            break;

    }


    houseKeeping();
    moveRoadSide();

    this->cameraPos.setZ(this->cameraPos.getZ() + 6);
    this->cameraPos.setY(this->world.roadHeightAt(this->cameraPos.getZ() + 2 * UPM) + Constants::CameraHeight);


    // Reset the time to ensure a white (day) screen ..

    this->gamePlayVars.setTime(700);

}
