#include "Game.h"


// ----------------------------------------------------------------------------
//  The HUD, along the top: the gearbox and the rev counter on the left, the
//  odometer in the middle and the cars still to pass on the right.
//
void Game::renderHud(bool renderTacho) {


    // Gearbox ..

    switch (this->car.getTransmissionType()) {

        case TransmissionType::Manual:
            {
                uint8_t frame = (this->getFrameCount(8)) / 2;
                Images::draw(Images::Gearstick, 1, 1);

                switch (this->car.getGear()) {

                    case 0:
                        Images::draw(Images::Gearstick_Knob, 7 + ((frame % 3) - 1), 7 + ((frame % 3) - 1));
                        break;

                    case 1 ... 5:
                        Images::draw(Images::Gearstick_Knob, Constants::GearboxX[this->car.getGear()], Constants::GearboxY[this->car.getGear()]);
                        break;

                    default: break;

                }

            }

            break;

        case TransmissionType::Auto:

            Images::draw(Images::AutoD, 3, 1);

            // The gear's digit replaces the D (AutoD.png's 4 x 5 at 17, 6); clipped
            // to it, so the digit's black box leaves the art around it alone.
            if (this->car.getGear() >= 1 && this->car.getGear() <= 5) {
                gfx_setClip(20, 7, 4, 5);
                Images::draw(Images::AutoNumber[this->car.getGear() - 1], 20, 7);
                gfx_resetClip();
            }

            break;

    }


    // Render Tacho ..

    if (renderTacho) {

        uint8_t tacho = this->car.getTacho();
        if (tacho < 1) tacho = 1;
        if (tacho > Images::Tacho_Count) tacho = Images::Tacho_Count;

        Images::draw(Images::Tacho[tacho - 1], 1, this->car.getTransmissionType() == TransmissionType::Manual ? 20 : 18);   // a row below the gearbox

    }


    // Render distance travelled ..

    {
        constexpr int16_t ox = Layout::OdometerX - 36;

        Images::draw(Images::Odometer, Layout::OdometerX, 1);

        uint8_t digits[5] = {};
        extractDigits(digits, static_cast<uint16_t>(this->gamePlayVars.distance / 10));

        for (uint8_t i = 0, x2 = 61 + ox; i < 5; ++i, x2 -= 6) {
            Images::draw(Images::Font3x5[digits[i]], x2, 2, Images::InBlack);
        }

        Images::draw(Images::Font3x5[this->gamePlayVars.distance % 10], 67 + ox, 2);

    }


    // Render car counter ..

    constexpr int16_t ox = Layout::CarPassX - 86;

    Images::draw(Images::CarPassPanel, Layout::CarPassX, 1);

    if (this->gamePlayVars.carsPassed > 0 && (this->gamePlayVars.getTime() > 3000) && getFrameCount(32) == 0) {

        this->playSoundEffect(Sound::Effect::Beep);

    }

    if (this->gamePlayVars.carsPassed == 0) {

        for (uint8_t i = 0, x2 = 101 + ox; i < 3; ++i, x2 -= 6) {
            Images::draw(Images::CarPassPanel_Check, x2, 4);
        }

    }
    else if ((this->gamePlayVars.carsPassed > 0 && this->gamePlayVars.getTime() > 3000 && this->getFrameCountHalf(32)) || this->gamePlayVars.getTime() <= 3000) {

        uint8_t digits[3] = {};
        extractDigits(digits, this->gamePlayVars.carsPassed);

        for (uint8_t i = 0, x2 = 101 + ox; i < 3; ++i, x2 -= 6) {
            Images::draw(Images::Font3x5[digits[i]], x2, 4, Images::InBlack);
        }

    }

}


// ----------------------------------------------------------------------------
//  The player's car, at the bottom of the screen, and its dirt clouds.
//
void Game::renderPlayerCar() {


    // Calculate an index for the wheel graphic using the speed ..

    uint8_t index = 0;
    uint8_t carSpeed = this->car.getSpeed_Display();

    switch (carSpeed) {

        case 0 ... 1:
            index = 1;
            break;

        case 2 ... 14:
            index = 9 - (carSpeed / 2);
            break;

        default:
            index = 2;
            break;

    }

    index = this->getFrameCountHalf(index);

    switch (this->car.getSteeringDirection()) {

        case Direction::Left:
            index = index + 2;
            break;

        case Direction::Right:
            index = index + 4;
            break;

        default: break;

    }


    // Set car X to camera X (as car is always in the middle of screen) ..

    this->car.setX(this->cameraPos.getX());
    this->car.setY(this->world.roadHeightAt(this->car.getZ()));


    // Render the car ..

    Images::draw(this->gamePlayVars.getGameLevel() == GameLevel::Easy ? Images::PlayerEasy[index] : Images::Player[index],
                 Constants::PlayerCarX, Constants::PlayerCarY);


    // Render brake cloud if braking ..

    if (this->gamePlayVars.cloudCount > 0) {

        constexpr int16_t left = Constants::PlayerCarX - 8;          // the Pokitto's 31 and 59, by its car at 39
        constexpr int16_t right = Constants::PlayerCarX + 20;
        constexpr int16_t y = Constants::PlayerCarY + 9;             // its 80, by its car at 71

        this->gamePlayVars.cloudCount--;

        uint8_t idx = (this->gamePlayVars.cloudCount / 2) % 3;

        switch (this->gamePlayVars.cloudType) {

            case CloudType::Normal:

                if (this->gamePlayVars.cloudSize != Direction::Right)     Images::draw(Images::DirtCloud_Left[idx], left, y);
                if (this->gamePlayVars.cloudSize != Direction::Left)      Images::draw(Images::DirtCloud_Right[idx], right, y);
                break;

            case CloudType::Flick:

                if (this->gamePlayVars.cloudSize != Direction::Right)     Images::draw(Images::FlickCloud_Left[idx], left, y - 1);
                if (this->gamePlayVars.cloudSize != Direction::Left)      Images::draw(Images::FlickCloud_Right[idx], right, y - 1);
                break;

            default: break;

        }

        if (this->gamePlayVars.cloudCount == 0) this->gamePlayVars.cloudType = CloudType::None;

    }

}


// ----------------------------------------------------------------------------
//  "Day N", each new day.
//
void Game::renderDayBanner() {

    constexpr int16_t ox = Layout::BannerX - 7;
    constexpr int16_t oy = Layout::BannerY - 14;

    int16_t x = 0;

    if (this->gamePlayVars.showDayBannerCount > 0) {

        Images::draw(Images::Banner, Layout::BannerX, Layout::BannerY);

        switch (this->gamePlayVars.getDay()) {

            case 1 ... 9:
                x = 39 + 6;
                break;

            case 10 ... 99:
                x = 39 + 2;
                break;

            default:
                x = 39;
                break;

        }

        x = x + ox;

        Images::draw(Images::Day, x, 24 + oy);
        x = x + 18;

        {
            uint8_t newDay = this->gamePlayVars.getDay();
            uint8_t origNewDay = newDay;

            if (newDay >= 100)                      { Images::draw(Images::Font4x6_Orange[newDay / 100], x, 24 + oy);  newDay = newDay - ((newDay / 100) * 100); x = x + 5; }
            if (newDay >= 10 || origNewDay > 100)   { Images::draw(Images::Font4x6_Orange[newDay / 10], x, 24 + oy);  newDay = newDay % 10; x = x + 5; }
            Images::draw(Images::Font4x6_Orange[newDay], x, 24 + oy);

        }

    }

}


// ----------------------------------------------------------------------------
//  GAME OVER, its halves sliding in from either side.
//
void Game::renderGameOver() {

    // The Pokitto's halves met at its middle (55): these meet at 64.
    Images::draw(Images::GameOver_00, Screen::Width - this->gameOverVars.offset + 12, Layout::GameOverY0);
    Images::draw(Images::GameOver_01, -59 + this->gameOverVars.offset - 15, Layout::GameOverY1);

}


// ----------------------------------------------------------------------------
//  The start lights, on the first day: red, yellow, green, GO!
//
void Game::renderLights() {

    if (this->gamePlayVars.showDayBannerCount > 0) {

        Images::draw(Images::Lights, Layout::LightsX, Layout::LightsY);

        switch (this->gamePlayVars.showDayBannerCount) {

            case 0 ... 19:
                renderLights_Shown(7);
                break;

            case 20:
                renderLights_Shown(7);
                this->playSoundEffect(Sound::Effect::Go);
                break;

            case 21 ... 49:
                renderLights_Shown(7);
                break;

            case 50:
                renderLights_Shown(7);
                this->playSoundEffect(Sound::Effect::One);
                break;

            case 51 ... 79:
                renderLights_Shown(3);
                break;

            case 80:
                renderLights_Shown(3);
                this->playSoundEffect(Sound::Effect::Two);
                break;

            case 81 ... 109:
                renderLights_Shown(1);
                break;

            case 110:
                renderLights_Shown(1);
                this->playSoundEffect(Sound::Effect::Three);
                break;

            default:
                break;

        }

    }

}

void Game::renderLights_Shown(uint8_t lights) {

    constexpr int16_t x = Layout::LightsX + 6;
    constexpr int16_t y = Layout::LightsY + 4;

    if (lights == 7)    Images::draw(Images::Light_Green, x, y + 12);
    if (lights == 3)    Images::draw(Images::Light_Yellow, x, y + 6);
    if (lights == 1)    Images::draw(Images::Light_Red, x, y);

}
