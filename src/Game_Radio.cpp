#include "Game.h"


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void Game::radio_Init() {

    this->gamePlayVars.radioOffset = 0;
    this->gamePlayVars.radioDirection = Direction::Up;
    this->gameState = GameState::Radio;

}


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
//  The radio rises from the bottom while the game waits. UP and DOWN change
//  station, A or B turns the music off and on, SELECT puts the radio away.
//
void Game::radio() {

    constexpr int16_t ox = Screen::OffsetX;
    constexpr int16_t bottom = Screen::Height;          // the Pokitto's 88

    this->draw(true, false);

    this->renderPlayerCar();
    this->renderHud(true);
    this->renderGameOver();

    if (platform.pressed(Button::C)) {

        this->gamePlayVars.radioDirection = Direction::Down;

    }

    if (this->gamePlayVars.radioOffset == Layout::RadioRise) {

        if (platform.pressed(Button::A) || platform.pressed(Button::B)) {

            this->gamePlayVars.radioButton = RadioButton::Off;
            this->gamePlayVars.radioButtonCount = 16;

            cookie.data.mute = !cookie.data.mute;
            cookie.saveCookie();

            this->playSoundEffect(Sound::Effect::ButtonPress);
            this->gamePlayVars.theme = 255;
            this->playTheme(cookie.data.theme, this->gamePlayVars.theme, cookie.data.mute, true);

        }

        if (platform.pressed(Button::Up)) {

            if (cookie.data.theme < 2) {

                this->gamePlayVars.radioButtonCount = 16;
                this->gamePlayVars.radioButton = RadioButton::Up;

                cookie.data.theme++;
                cookie.data.mute = false;
                cookie.saveCookie();

                this->playSoundEffect(Sound::Effect::ButtonPress);
                this->playTheme(cookie.data.theme, this->gamePlayVars.theme, cookie.data.mute, true);

            }

        }

        if (platform.pressed(Button::Down)) {

            if (cookie.data.theme > 0) {

                this->gamePlayVars.radioButtonCount = 16;
                this->gamePlayVars.radioButton = RadioButton::Down;

                cookie.data.theme--;
                cookie.data.mute = false;
                cookie.saveCookie();

                this->playSoundEffect(Sound::Effect::ButtonPress);
                this->playTheme(cookie.data.theme, this->gamePlayVars.theme, cookie.data.mute, true);

            }

        }

    }

    switch (this->gamePlayVars.radioDirection) {

        case Direction::Up:
            if (this->gamePlayVars.radioOffset < Layout::RadioRise - 1) this->gamePlayVars.radioOffset = this->gamePlayVars.radioOffset + 4;
            break;

        case Direction::Down:
            if (this->gamePlayVars.radioOffset > 0) this->gamePlayVars.radioOffset = this->gamePlayVars.radioOffset - 4;
            if (this->gamePlayVars.radioOffset == 0) {

                this->gameState = GameState::Game;

            }
            break;

        default: break;

    }


    int16_t y = bottom - this->gamePlayVars.radioOffset;

    // Radio.png is 114 wide, centred: its insides are 2 px in from the
    // Pokitto's 110, so the dial and buttons below keep their places.
    Images::draw(Images::Radio, (Screen::Width - Images::width(Images::Radio)) / 2, y);

    if (!cookie.data.mute) {
        Images::draw(Images::Radio_Pointer, Constants::radioPointerX[cookie.data.theme] + ox, y + 17);
    }

    if (this->gamePlayVars.radioButtonCount > 0) {

        this->gamePlayVars.radioButtonCount--;

        switch (this->gamePlayVars.radioButton) {

            case RadioButton::Up:
                Images::draw(Images::Radio_Up, 20 + ox, y + 26);
                break;

            case RadioButton::Down:
                Images::draw(Images::Radio_Down, 44 + ox, y + 26);
                break;

            case RadioButton::Off:
                Images::draw(Images::Radio_Off, 67 + ox, y + 26);
                break;

            default: break;

        }

    }

}
