#include "Game.h"

Game game;

void Game::setup() {

    this->gameState = GameState::Splash_Init;

}


// ----------------------------------------------------------------------------
//  A frame: update the state and draw the whole screen (the Pokitto's
//  Game::loop()).
//
void Game::loop() {

    platform.update();
    gfx_clear(Colour::Black);

    switch (this->gameState) {

        case GameState::Splash_Init:

            splashScreen_Init();
            splashScreen();
            break;

        case GameState::Splash:

            splashScreen();
            break;

        case GameState::Title_Init:

            title_Init();
            this->displayClearToPattern();
            title();
            break;

        case GameState::Title:

            this->displayClearToPattern();
            title();
            break;

        case GameState::Game_Init:

            game_Init();
            this->displayClearToPattern();
            game();
            break;

        case GameState::Game:

            this->displayClearToPattern();
            game();
            break;

        case GameState::GameOver_Init:

            this->displayClearToPattern();
            gameOver_Init();
            gameOver();
            break;

        case GameState::GameOver:

            this->displayClearToPattern();
            gameOver();
            break;

        case GameState::SaveScore:

            cookie.setLastScore(this->gamePlayVars.getGameLevel(), this->gamePlayVars.distance);

            if (cookie.getScoreIndex() != NO_SCORE) {
                cookie.saveCookie();            // kept now, in case the initials are never finished
                this->playSoundEffect(Sound::Effect::Winner);
            }

            this->gameState = GameState::HighScore_Init;
            this->playTheme(Themes::HighScore, this->gamePlayVars.theme, cookie.data.mute, false);
            [[fallthrough]];

        case GameState::HighScore_Init:

            platform.update();                  // as the Pokitto's extra poll: the press that came here is not a new one
            highScore_Init();
            [[fallthrough]];

        case GameState::HighScore:

            renderHighScore();
            break;

        case GameState::Radio_Init:

            platform.update();
            radio_Init();
            [[fallthrough]];

        case GameState::Radio:

            this->displayClearToPattern();
            radio();
            break;

    }

}


// ----------------------------------------------------------------------------
//  The Press Play On Tape splash, as The Curse of AstaroK has it
//  (art/Splash_*.png), in its own palette (Palettes::Splash, loaded in
//  setup()); any button leaves it, after a short wait. The game's palette
//  comes in when it is left. The Pokitto's intro music starts here, as it
//  did there.
//
static constexpr uint8_t ppotFrames = 64;

void Game::splashScreen_Init() {

    this->splashScreenVariables.reset();
    this->gameState = GameState::Splash;
    this->playTheme(Themes::Intro, this->gamePlayVars.theme, cookie.data.mute, false);

}

void Game::splashScreen() {

    // Update ..

    if (this->splashScreenVariables.buttonCounter > 0) {

        this->splashScreenVariables.buttonCounter--;

    }
    else if (chgame.justPressedMask() != 0) {

        platform.seed(chgame.frameCount * 2654435761u + micros());
        pal::init(Palettes::Game);
        this->gameState = GameState::Title_Init;
        return;

    }


    // Render ..

    constexpr int16_t CentreY = 32;

    Images::draw(Images::Splash_PPOT, 32, CentreY + 17);

    uint8_t y = 17;

    switch (this->getFrameCount(ppotFrames)) {

        case (ppotFrames * 1 / 4) ... (ppotFrames * 2 / 4) - 1:
            y = 30;
            [[fallthrough]];

        case 0 ... (ppotFrames * 1 / 4) - 1:
            Images::draw(Images::Splash_Arrow, 91, CentreY + 25);
            break;

        case (ppotFrames * 2 / 4) ... (ppotFrames * 3 / 4) - 1:
            y = 31;
            break;

        default:
            y = 32;
            break;

    }

    // At y = 17 the dot sits on the tape's border, so it is not drawn.

    if (y != 17) gfx_pixel(52, CentreY + y, Palettes::SplashColour::White);

    if (y % 2 == 0) {
        Images::draw(Images::Splash_Spindle, 45, CentreY + 28);
    }

}


// ----------------------------------------------------------------------------
//  The sky, the road and the verges: the five palette entries the Pokitto
//  did with palette indices (Palettes.h). Set as the scene is drawn, so they
//  match what it was drawn for; they go out with this frame.
//
void Game::applyPalette() {

    uint8_t pattern = this->gamePlayVars.getTimeOfDay_Pattern();
    uint8_t roadPattern = this->gamePlayVars.getTimeOfDay_PatternForRoad();
    uint8_t scenery = static_cast<uint8_t>(this->gamePlayVars.getScenery());

    pal::setFx(Colour::Sky, Palettes::Sky[pattern]);
    pal::setFx(Colour::VergeOdd, Palettes::Verge[scenery][0][roadPattern]);
    pal::setFx(Colour::VergeEven, Palettes::Verge[scenery][1][roadPattern]);
    pal::setFx(Colour::RoadOdd, Palettes::RoadOdd[roadPattern / 2]);
    pal::setFx(Colour::RoadEven, Palettes::RoadEven[roadPattern / 2]);

}

// The Pokitto filled the screen with the sky's colour for the time of day.
void Game::displayClearToPattern() {

    gfx_clear(Colour::Sky);

}
