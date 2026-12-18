#include "Game.h"


// The other cars, furthest first.
void Game::sort(OtherCar arr[], uint8_t n) {

    for (uint8_t i = 0; i + 1 < n; i++) {

        for (uint8_t j = 0; j + 1 < n - i; j++) {

            if (arr[j].getZ() < arr[j + 1].getZ()) {

                OtherCar temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;

            }

        }

    }

}


// Would the player's car hit another, moved by this much?
void Game::moveCar(int16_t xMovement, int16_t zMovement, Collision &collision) {

    collision.reset();

    for (uint8_t i = 0; i < this->gamePlayVars.numberOfOtherCars; i++) {

        OtherCar &otherCar = otherCars[i];

        int16_t xOverlap = (this->car.getX() + xMovement) - (otherCar.getX() + otherCar.getXWorld());
        int16_t zOverlap = (this->car.getZ() + zMovement) - otherCar.getZ();

        if (absT(xOverlap) < Constants::OtherCarWidthUnits && absT(zOverlap) < Constants::OtherCarLengthUnits / 2) {

            if (xMovement != 0) { // Move left or right ..

                if (absT(zOverlap) < Constants::CollisionTollerance_Z) {

                    collision.collision = true;
                    collision.carIndex = i;
                    collision.direction = Direction::LeftRight;

                    this->playSoundEffect(Sound::Effect::Bump);
                    break;

                }

            }

            if (zMovement != 0) { // Move front or back ..

                if (absT(xOverlap) < Constants::CollisionTollerance_X) {

                    collision.collision = true;
                    collision.carIndex = i;
                    collision.direction = Direction::FrontBack;

                    this->playSoundEffect(Sound::Effect::Bump);

                    if (this->car.getZ() < otherCars[i].getZ() && nudgeCarForward(i)) {

                        collision.nudged = true;

                    }

                    break;

                }

            }

        }

    }

}


// The other cars drive on, unless something is in their way; one that drops
// behind comes round again far ahead, and counts as passed.
void Game::moveOtherCars() {

    // Sort the cars ..

    sort(otherCars, this->gamePlayVars.numberOfOtherCars);

    for (uint8_t i = 0; i < this->gamePlayVars.numberOfOtherCars; i++) {

        bool collide = false;
        OtherCar &otherCar = otherCars[i];

        int16_t otherCarX = otherCar.getX() + otherCar.getXWorld() + otherCar.getXMovement();

        for (uint8_t j = i; j < this->gamePlayVars.numberOfOtherCars; j++) {

            if (i != j) {

                OtherCar &testCar = otherCars[j];

                if (absT<int16_t>((testCar.getX() + testCar.getXWorld()) - otherCarX) < Constants::OtherCarWidthUnits && absT<int16_t>(testCar.getZ() - (otherCar.getZ() + otherCar.getSpeed_Display())) < Constants::OtherCarLengthUnits) {

                    collide = true;

                }

            }

        }


        // What about into the player?

        if (absT<int16_t>(this->car.getX() - otherCarX) < Constants::OtherCarWidthUnits && absT<int16_t>((this->car.getZ() + this->car.getSpeed_Display()) - (otherCar.getZ() + otherCar.getSpeed_Display())) < 8) {

            collide = true;

        }


        // If no collision has occurred then move the car forward ..

        if (!collide) {

            otherCar.setZ(otherCar.getZ() + otherCar.getSpeed_Display());

            if (otherCar.getZ() < this->cameraPos.getZ() + Constants::DistToRenewCars) {

                if (this->gamePlayVars.numberOfOtherCars > 1) {

                    int16_t dist = otherCars[0].getZ() - this->cameraPos.getZ();

                    if (dist < 700) {

                        otherCar.setZ(otherCars[0].getZ() + platform.random(700 - dist, 1200 - dist));

                    }
                    else {

                        otherCar.setZ(this->cameraPos.getZ() + platform.random(700, 1200));

                    }

                }
                else {

                    otherCar.setZ(this->cameraPos.getZ() + platform.random(700, 1200));

                }


                // Position X cars ..

                if (this->gamePlayVars.getGameLevel() == GameLevel::Easy) {

                    switch (platform.random(0, 3)) {

                        case 0:
                            otherCar.setX(-74);
                            break;

                        case 1:
                            otherCar.setX(0);
                            break;

                        case 2:
                            otherCar.setX(74);
                            break;

                    }

                }

                otherCar.setSpeed(platform.random(9, 14) * Constants::SpeedDiv);

                if (this->gamePlayVars.carsPassed > 0 && !this->gamePlayVars.gameOver) {

                    this->gamePlayVars.carsPassed--;

                    if (this->gamePlayVars.carsPassed == 0) {

                        this->playSoundEffect(Sound::Effect::Perfect, true);

                    }
                    else {

                        this->playSoundEffect(Sound::Effect::Passing);

                    }

                }
                else {

                    this->playSoundEffect(Sound::Effect::Passing);

                }

            }

            otherCar.update(this->gamePlayVars.getGameLevel());

        }

    }


    // Has the game finished?

    if (this->gamePlayVars.gameOver) {

        if (this->gameOverVars.offset < Constants::GameOver_MaxOffset) {

            this->gameOverVars.offset = this->gameOverVars.offset + 3;
            renderGameOver();

        }
        else {

            renderGameOver();
            this->gameOverVars.finalSpeed = this->car.getSpeed_Display();
            this->gameState = GameState::GameOver_Init;

        }

    }

}


// The distances wrap round, now and then; the clock ticks; a new day needs
// the day's cars to have been passed, or it is game over.
void Game::houseKeeping() {

    if (this->cameraPos.getZ() > Constants::ZMax) {

        this->cameraPos.decZ();
        this->car.decZ();
        this->world.decZ();
        this->gamePlayVars.decZ();

        for (uint8_t i = 0; i < this->gamePlayVars.numberOfOtherCars; i++) {

            otherCars[i].decZ();

        }

        for (uint8_t i = 0; i < Constants::NumberOfRoadSide; i++) {

            roadSide[i].decZ();

        }

    }


    // Increase the odometer ..

    if (!this->gamePlayVars.gameOver && (this->cameraPos.getZ() - this->gamePlayVars.previousZ > 64)) {

        this->gamePlayVars.previousZ = this->cameraPos.getZ();
        this->gamePlayVars.distance++;

    }


    // Increase time of day ..

    bool newDay = this->gamePlayVars.incTimeOfDay();

    if (newDay) {

        if (this->gamePlayVars.carsPassed > 0) {

            this->gamePlayVars.gameOver = true;
            this->playSoundEffect(Sound::Effect::GameOver);

        }
        else {

            this->gamePlayVars.showDayBannerCount = Constants::NewDayBannerDelay;
            this->gamePlayVars.carsPassed = (this->gamePlayVars.getGameLevel() == GameLevel::Easy ? Constants::CarsToPass_Easy_Init : Constants::CarsToPass_Normal_Init) + (this->gamePlayVars.getDay() * (this->gamePlayVars.getGameLevel() == GameLevel::Easy ? Constants::CarsToPass_Easy_Increase : Constants::CarsToPass_Normal_Increase));
            this->playSoundEffect(Sound::Effect::TimeExtension, true);

        }

    }


    // Decrease banner counter ..

    this->gamePlayVars.decShowDayBannerCount();

}

void Game::moveRoadSide() {

    for (uint8_t i = 0; i < Constants::NumberOfRoadSide; i++) {

        Vec3 &roadSidePos = roadSide[i];

        if (roadSidePos.getZ() < this->cameraPos.getZ() - Constants::DistToRenewCars) {
            roadSidePos.setZ(this->cameraPos.getZ() + platform.random(600, 900));
            roadSidePos.setX(platform.random(0, 2));
        }

    }

}

void Game::placeRoadSide() {

    for (uint8_t i = 1; i <= Constants::NumberOfRoadSide; i++) {

        Vec3 &roadSidePos = roadSide[i - 1];

        roadSidePos.setX(i % 2);
        roadSidePos.setZ(400 + (i * 245));

    }

}

// Push a car the player has driven into forward, if nothing is in its way.
bool Game::nudgeCarForward(uint8_t carIdx) {

    OtherCar &otherCar = otherCars[carIdx];
    bool collide = false;

    int16_t otherCarZ = otherCar.getZ() + otherCar.getSpeed_Display() + Constants::NudgeDistance;
    int16_t otherCarX = otherCar.getX() + otherCar.getXWorld() + otherCar.getXMovement();

    for (uint8_t i = 0; i < this->gamePlayVars.numberOfOtherCars; i++) {

        if (i != carIdx) {

            OtherCar &testCar = otherCars[i];

            if (absT<int16_t>((testCar.getX() + testCar.getXWorld()) - otherCarX) < Constants::OtherCarWidthUnits && absT<int16_t>(testCar.getZ() - otherCarZ) < Constants::OtherCarLengthUnits) {

                collide = true;

            }

        }

    }

    if (!collide) {

        otherCar.setZ(otherCar.getZ() + Constants::NudgeDistance);
        return true;

    }

    return false;

}


uint8_t Game::getFrameCount(uint8_t mod) const {

    return platform.frameCount() % mod;

}

bool Game::getFrameCountHalf(uint8_t mod) const {

    return this->getFrameCount(mod) >= (mod / 2);

}

bool Game::isFrameCount(uint8_t mod) const {

    return (platform.frameCount() % mod) == 0;

}


// The Pokitto's: start a theme unless muted (then stop the music); with
// updateTheme, only if it is not the one playing.
void Game::playTheme(uint8_t themeToPlay, uint8_t &currentTheme, bool mute, bool updateTheme) {

    if (!mute) {

        if (!updateTheme || currentTheme != themeToPlay) {

            Sound::playTheme(themeToPlay);

            if (updateTheme) currentTheme = themeToPlay;

        }

    }
    else {

        Sound::stopMusic();

    }

}

void Game::playSoundEffect(Sound::Effect soundEffect, bool doNotCut) {

    Sound::play(soundEffect, doNotCut);

}
