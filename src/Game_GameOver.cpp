#include "Game.h"


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void Game::gameOver_Init() {

    this->gameState = GameState::GameOver;

}


// ----------------------------------------------------------------------------
//  Handle state updates: the car rolls on under GAME OVER until A.
//
void Game::gameOver() {

    draw(false, true);

    renderPlayerCar();
    renderHud(false);
    renderGameOver();

    if (platform.pressed(Button::A)) {

        this->gameState = GameState::SaveScore;

    }

    houseKeeping();
    moveRoadSide();

    this->cameraPos.setZ(this->cameraPos.getZ() + this->gameOverVars.finalSpeed);
    this->cameraPos.setY(this->world.roadHeightAt(this->cameraPos.getZ() + 2 * UPM) + Constants::CameraHeight);

    this->gamePlayVars.setTime(700);

}
