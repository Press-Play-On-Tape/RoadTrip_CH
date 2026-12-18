#pragma once

// ----------------------------------------------------------------------------
//  Road Trip on CHGame: the Pokitto version's Game class (pokitto/src/RoadTrip.h)
//  and its functions, in src/Game_*.cpp as they were in RoadTrip_*.cpp.
//

#include <CHGame.h>

#include "entities/Entities.h"
#include "images/Images.h"
#include "sounds/Sounds.h"
#include "utils/Constants.h"
#include "utils/GameCookie.h"
#include "utils/GamePlayVars.h"
#include "utils/Palettes.h"
#include "utils/Platform.h"
#include "utils/Structs.h"

class Game {

    public:

        Vec3 roadSide[Constants::NumberOfRoadSide];
        Vec3 snowFlakes[Constants::NumberOfSnowFlakes];

        Vec3 cameraPos;
        Car car;
        World world;
        OtherCar otherCars[Constants::NumberOfOtherCars];
        GameState gameState = GameState::Splash_Init;

        SplashScreenVariables splashScreenVariables;
        HighScoreVars highScoreVars;
        GamePlayVars gamePlayVars;
        GameOverVars gameOverVars;
        TitleVars titleVars;

    public:

        void setup();
        void loop();

    private:

        // Play
        void game_Init();
        void game();
        void draw(bool drawOtherCars, bool noCurves);

        // Render
        void renderHud(bool renderTacho);
        void renderPlayerCar();
        void renderDayBanner();
        void renderGameOver();
        void renderLights();
        void renderLights_Shown(uint8_t lights);

        // Game Over
        void gameOver_Init();
        void gameOver();

        // Splash Screen
        void splashScreen_Init();
        void splashScreen();

        // Title
        void title_Init();
        void title();

        // Radio
        void radio_Init();
        void radio();

        // Utils
        void sort(OtherCar arr[], uint8_t n);
        void moveCar(int16_t xMovement, int16_t zMovement, Collision &collision);
        void moveOtherCars();
        void houseKeeping();
        bool nudgeCarForward(uint8_t carIdx);
        uint8_t getFrameCount(uint8_t mod) const;
        bool getFrameCountHalf(uint8_t mod) const;
        bool isFrameCount(uint8_t mod) const;
        void displayClearToPattern();
        void applyPalette();
        void playTheme(uint8_t themeToPlay, uint8_t &currentTheme, bool mute, bool updateTheme);
        void playSoundEffect(Sound::Effect soundEffect, bool doNotCut = false);
        void moveRoadSide();
        void placeRoadSide();

        // High Score
        void highScore_Init();
        void renderHighScore();

};

extern Game game;
