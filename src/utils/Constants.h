#pragma once

#include <stdint.h>

// ----------------------------------------------------------------------------
//  The Pokitto's constants (pokitto/src/utils/Constants.h), and where things
//  go on the 128 x 128 screen.
//

#define UPM 64 // units per meter
#define NO_SCORE 255


// ----------------------------------------------------------------------------
//  The screen. The Pokitto's was 110 x 88; the sprites are drawn at the same
//  size here, so the scene has more room around it.
//
namespace Screen {

    constexpr int16_t Width = 128;
    constexpr int16_t Height = 128;

    // The road's vanishing point: the perspective's centre (the Pokitto's
    // DISPLAY_WIDTH / 2, DISPLAY_HEIGHT / 2 = 55, 44).
    constexpr int16_t CentreX = 64;
    constexpr int16_t HorizonY = 62;

    // The Pokitto's layouts were 110 wide: this centres them.
    constexpr int16_t OffsetX = 9;

}


namespace Constants {

    // The camera's height above the road (the Pokitto's was UPM). Higher, the
    // road fills more of the taller screen; the car stays on it, its bottom
    // at the bottom of the screen.
    constexpr int16_t CameraHeight = 96;

    // The road's width and the verges' sprites' spacing scale with this, as
    // they did with the Pokitto's DISPLAY_WIDTH: kept at 110 so the road is as
    // wide as it was (off-road and collisions are tuned to it).
    constexpr int16_t RoadScale = 110;

    // Where the player's car is drawn: centred, its bottom two rows above the
    // screen's (the Pokitto's 39, 86 - PlayerCarHeightPX).
    constexpr int16_t PlayerCarX = 48;
    constexpr int16_t PlayerCarY = 111;

    constexpr uint8_t NoCollision = 127;
    constexpr uint8_t NumberOfOtherCars = 4;
    constexpr uint8_t NumberOfRoadSide = 3;
    constexpr uint8_t NumberOfSnowFlakes = 100;

    constexpr uint8_t PlayerCarWidthUnits = 54;
    constexpr uint8_t PlayerCarLengthUnits = 50;
    constexpr uint8_t PlayerCarWidthPX = 31;
    constexpr uint8_t PlayerCarHeightPX = 15;
    constexpr uint8_t OtherCarWidthUnits = 42;
    constexpr uint8_t OtherCarLengthUnits = 50;
    constexpr uint8_t CollisionTollerance_X = 65;
    constexpr uint8_t CollisionTollerance_Z = 50;

    constexpr uint16_t SpeedDiv = 1800;
    constexpr uint16_t ZReduction = 8192;
    constexpr int16_t ZMax = 8192 + 2048;
    constexpr int16_t DistToRenewCars = 50;

    constexpr uint8_t BrakeCloud_Turn = 6;
    constexpr uint8_t BrakeCloud_Accelerate = 10;
    constexpr uint8_t BrakeCloud_DownGear = 10;
    constexpr uint8_t BrakeCloud_OffRoad = 4;

    constexpr uint16_t Gear0Max = 0;
    constexpr uint16_t Gear1Max = 6400;
    constexpr uint16_t Gear2Max = 11200;
    constexpr uint16_t Gear3Max = 21000;
    constexpr uint16_t Gear4Max = 40000;
    constexpr uint16_t Gear5Max = 50000;

    constexpr uint16_t GearsMax[] = { Gear0Max, Gear1Max, Gear2Max, Gear3Max, Gear4Max, Gear5Max };

    constexpr uint8_t GearboxX[] = { 0, 1, 1, 7, 7, 13 };
    constexpr uint8_t GearboxY[] = { 0, 1, 13, 1, 13, 1 };

    constexpr uint8_t NewDayBannerDelay = 100;
    constexpr uint8_t NewDayBannerDelay_CountDown = 130;

    constexpr uint8_t CarsToPass_Normal_Init = 30;
    constexpr uint8_t CarsToPass_Normal_Increase = 5;

    constexpr uint8_t CarsToPass_Easy_Init = 20;
    constexpr uint8_t CarsToPass_Easy_Increase = 4;

    constexpr uint8_t GameOver_MaxOffset = 108;
    constexpr uint8_t Title_MaxOffset = 111;
    constexpr uint8_t NudgeDistance = 10;

    constexpr uint16_t OffRoad_Max = 1000;
    constexpr uint8_t OffRoad_BothWheels = 139;
    constexpr uint8_t OffRoad_OneWheel = 103;
    constexpr uint8_t OffRoad_Column_Edge = 180;

    // Hold LEFT and RIGHT this many frames on the high score screen to clear the scores.
    constexpr uint8_t ClearScoresHold = 61;


    // Sky brightness: the 'pattern', an index into the ramps of Palettes.h.

    constexpr uint8_t Sky_BX______D = 6;
    constexpr uint8_t Sky_B_X_____D = 5;
    constexpr uint8_t Sky_B__X____D = 4;
    constexpr uint8_t Sky_B___X___D = 3;
    constexpr uint8_t Sky_B____X__D = 2;
    constexpr uint8_t Sky_B_____X_D = 1;
    constexpr uint8_t Sky_B______XD = 0;

    constexpr uint8_t MaxNumberOfScores = 5;

                                       // 00, 01, 02, 03, 04, 05, 06, 07, 08, 09, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30
    constexpr uint8_t SpeedSteering[] = {  0,  5,  5,  5,  5,  6,  7,  8,  8,  9,  9, 10, 10, 10, 10, 10, 11, 11, 11, 11, 11, 11, 11, 12, 12, 12, 12, 12, 12, 12, 12  };
    constexpr uint8_t radioPointerX[] = { 32, 57, 70 };

}


// ----------------------------------------------------------------------------
//  Where each screen's pieces go (the Pokitto's positions, moved to suit the
//  128 x 128 screen).
//
namespace Layout {

    // The HUD, along the top. The left-hand pieces are where the Pokitto had
    // them; the odometer is centred and the cars-to-pass panel is against the
    // right edge.
    constexpr int16_t OdometerX = 45;
    constexpr int16_t CarPassX = 104;

    // The day banner and the start lights, in the sky under the HUD.
    constexpr int16_t BannerX = 7 + Screen::OffsetX;
    constexpr int16_t BannerY = 30;
    constexpr int16_t LightsX = 46 + Screen::OffsetX;
    constexpr int16_t LightsY = 30;

    // GAME OVER: the two halves slide in to these.
    constexpr int16_t GameOverY0 = 35;
    constexpr int16_t GameOverY1 = 54;

    // The title: ROAD and TRIP slide in to these, the menu under them.
    constexpr int16_t TitleRoadY = 30;
    constexpr int16_t TitleTripY = 56;
    constexpr int16_t TitleMenuY = 86;

    // The title's pop-ups (the aim, the gearbox) and the high score table:
    // moved down by this from the Pokitto's.
    constexpr int16_t PanelOffsetY = 20;

    // The radio slides up from the bottom by this much.
    constexpr uint8_t RadioRise = 52;

}


// ----------------------------------------------------------------------------
//  Enums.
//
enum class GameState : uint8_t {
    Splash_Init,
    Splash,
    Title_Init,
    Title,
    Game_Init,
    Game,
    GameOver_Init,
    GameOver,
    SaveScore,
    HighScore_Init,
    HighScore,
    Radio_Init,
    Radio
};

enum class Direction : uint8_t {
    None,
    Up,
    Down,
    Left,
    Right,
    Both,
    LeftRight,
    FrontBack,
};

enum class TimeOfDay : uint8_t {
    Day,
    Dawn,
    Night
};

enum class MovementType : uint8_t {
    Horizontal,
    Vertical
};

enum class CarMovement : uint8_t {
    Accelerate,
    Coast,
    Decelerate,
    NoMovement
};

enum class TransmissionType : uint8_t {
    Auto,
    Manual,
};

enum class TitleState : uint8_t {
    StartGame,
    Aim,
    SelectTransmission,
};

enum class RadioButton : uint8_t {
    None,
    Up,
    Down,
    Off
};

enum class Scenery : uint8_t {
    Desert,
    Tropical,
    Snow,
    Lights,
    CornField,
};

enum class RoadSegmentType : uint8_t {
    Normal,
    Tunnel
};

enum class GameLevel : uint8_t {
    Auto,
    Manual,
    Easy
};

enum class CloudType : uint8_t {
    None,
    Normal,
    Flick
};

enum Themes : uint8_t {
    Radio1,
    Radio2,
    Radio3,
    Intro,
    HighScore,
};
