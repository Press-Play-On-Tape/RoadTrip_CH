#include "Game.h"


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void Game::game_Init() {

    this->world.reset();
    this->car.reset();
    this->gamePlayVars.reset();
    this->gameOverVars.reset();

    this->cameraPos.setX(0);
    this->cameraPos.setY(Constants::CameraHeight);
    this->cameraPos.setZ(0);

    for (uint8_t i = 0; i < Constants::NumberOfOtherCars; i++) {

        OtherCar &otherCar = otherCars[i];

        otherCar.setX(0);
        otherCar.setXWorld(0);
        otherCar.setZ(200 + (i * 140));
        otherCar.setSpeed(platform.random(7, 10) * Constants::SpeedDiv);

    }

    placeRoadSide();

    this->gameState = GameState::Game;


    // Snowflakes ..

    for (uint8_t x = 0; x < Constants::NumberOfSnowFlakes; x++) {

        Vec3 &snowFlake = this->snowFlakes[x];

        snowFlake.setX(platform.random(-2, Screen::Width - 2));
        snowFlake.setY(platform.random(-40, -20));
        snowFlake.setZ(platform.random(2, 7));

    }

    this->playTheme(cookie.data.theme, this->gamePlayVars.theme, cookie.data.mute, false);

}


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
//  A accelerates and B brakes; LEFT / RIGHT steer; with the manual gearbox
//  UP and DOWN change gear. SELECT (the Pokitto's C) brings up the radio.
//
void Game::game() {


    // Play voices ..

    if (this->gamePlayVars.getTime() == 2800 && this->gamePlayVars.carsPassed > 0) {
        this->playSoundEffect(Sound::Effect::HurryUp, true);
    }

    if (!this->gamePlayVars.getNewRecord() && absT<int32_t>((int32_t)cookie.getHighScore(this->gamePlayVars.getGameLevel()) - this->gamePlayVars.distance) < 2) {
        this->playSoundEffect(Sound::Effect::NewRecord, true);
        this->gamePlayVars.setNewRecord(true);
    }

    switch (this->car.getTransmissionType()) {

        case TransmissionType::Manual:

            if (platform.pressed(Button::Up)) {

                if (this->gamePlayVars.showDayBannerCount <= 20 || this->gamePlayVars.getDay() > 1) {
                    this->car.incGear();
                }
                else {

                    if (this->gamePlayVars.cloudCount == 0 || this->gamePlayVars.cloudType == CloudType::Flick) {

                        this->gamePlayVars.cloudCount = Constants::BrakeCloud_DownGear;
                        this->gamePlayVars.cloudSize = Direction::Both;
                        this->gamePlayVars.cloudType = CloudType::Normal;

                    }

                }

            }

            if (platform.pressed(Button::Down)) {

                bool brakes = this->car.decGear();

                if (brakes) {

                    this->gamePlayVars.cloudCount = Constants::BrakeCloud_DownGear;
                    this->gamePlayVars.cloudSize = Direction::Both;
                    this->gamePlayVars.cloudType = CloudType::Normal;

                }

            }

            break;

        case TransmissionType::Auto:

            if (this->car.getTacho() == 1 && this->car.getGear() > 1) {

                this->car.decGear();

            }

            if (!this->car.getOffroad()) {

                if (this->car.getTacho() == 8 && this->car.getGear() > 0) {

                    if (this->gamePlayVars.showDayBannerCount <= 20 || this->gamePlayVars.getDay() > 1) {

                        this->car.incGear();

                        if (this->gamePlayVars.showDayBannerCount == 20 && this->gamePlayVars.getDay() == 1 && this->gamePlayVars.cloudCount > 0) {
                            this->gamePlayVars.cloudCount = this->gamePlayVars.cloudCount + 18;
                        }

                    }
                    else {

                        if (this->gamePlayVars.cloudCount == 0 || this->gamePlayVars.cloudType == CloudType::Flick) {

                            this->gamePlayVars.cloudCount = Constants::BrakeCloud_DownGear;
                            this->gamePlayVars.cloudSize = Direction::Both;
                            this->gamePlayVars.cloudType = CloudType::Normal;

                        }

                    }

                }

            }

            break;

    }


    // Render screen ..

    draw(true, false);
    renderPlayerCar();
    renderHud(true);

    if (this->gamePlayVars.getDay() > 1) {
        renderDayBanner();
    }
    else {
       renderLights();
    }


    // Do some house keeping ..

    houseKeeping();
    moveRoadSide();


    // Sort the snow flakes out ..

    for (uint8_t x = 0; x < Constants::NumberOfSnowFlakes; x++) {

        Vec3 &snowFlake = this->snowFlakes[x];

        snowFlake.setY(snowFlake.getY() + snowFlake.getZ());

        if (snowFlake.getY() > Screen::Height * 2) {

            snowFlake.setX(platform.random(-2, Screen::Width - 2));
            snowFlake.setY(platform.random(-40, -20));
            snowFlake.setZ(platform.random(2, 7));

        }

    }


    // When moving left or right, the speed must be > 0 ..

    uint8_t speed = this->car.getSpeed_Display();


    // This prevents the car from moving on the start line ..

    if (this->gamePlayVars.showDayBannerCount > 20 && this->gamePlayVars.getDay() == 1) {

        speed = 0;

    }


    // Radio ..

    if (platform.pressed(Button::C)) {

        this->gameState = GameState::Radio_Init;
        return;

    }


    // Steering ..

    uint8_t speedForSteering = Constants::SpeedSteering[absT<int8_t>(this->car.getSteeringCounter())];
    RoadSegment segClosest = this->world.getRoadSegment((int16_t)0, this->car.getZ());
    RoadSegment segNext = this->world.getRoadSegment(this->car.getZ(), (int16_t)(this->car.getZ() + UPM));
    this->car.setSteeringDirection(Direction::None);
    int16_t carOffsetOnRoad = this->car.getX() - ((segClosest.getX() + segNext.getX()) / 2);

    bool turnLeft = platform.repeat(Button::Left, 1);
    bool turnRight = platform.repeat(Button::Right, 1);

    if ((turnLeft || this->car.getSteeringCounter() < 0) && carOffsetOnRoad > -300 && !turnRight) {


        // We were turning right previously, so snap back to the counter back to zero to accelerate the left turn ..

        if (this->car.getSteeringCounter() > 0) {
            this->car.setSteeringCounter(0);
        }


        // Avoid increasing the left turn amount if the player hasn't actually pressed left - ie. the player is not
        // pressing left or right and we are just coasting back to a straight ahead stance ..

        else if (turnLeft) {

            if (this->car.getSteeringCounter() > -speed) {
                this->car.setSteeringCounter(this->car.getSteeringCounter() - 1);
            }
            else if (this->car.getSteeringCounter() < -speed) {
                this->car.setSteeringCounter(-speed);
            }


            // Are we skidding?

            if (this->car.getSteeringCounter() >= -speed * 0.9f && speed > 20) {

                if (this->gamePlayVars.cloudCount == 0) {

                    this->gamePlayVars.cloudCount = Constants::BrakeCloud_Turn;
                    this->gamePlayVars.cloudSize = Direction::Right;
                    this->gamePlayVars.cloudType = CloudType::Flick;
                    this->playSoundEffect(Sound::Effect::Skid);

                }

            }

        }


        Collision collision;

        moveCar(-speedForSteering, 0, collision);

        if (!collision.collision) {

            this->cameraPos.setX(this->cameraPos.getX() - speedForSteering);
            this->car.setX(this->car.getX() - speedForSteering);
            this->car.setSteeringDirection(Direction::Left);

            if (segClosest.getSegmentType() == RoadSegmentType::Tunnel) {

                int16_t newCarOffsetOnRoad = this->car.getX() - ((segClosest.getX() + segNext.getX()) / 2);


                // Inside the tunnel and hitting left hand wall ..

                if (newCarOffsetOnRoad > -Constants::OffRoad_Column_Edge && newCarOffsetOnRoad < -Constants::OffRoad_OneWheel) {

                    this->cameraPos.setX(this->cameraPos.getX() - (newCarOffsetOnRoad + Constants::OffRoad_OneWheel));
                    this->car.setX(this->car.getX() - (newCarOffsetOnRoad + Constants::OffRoad_OneWheel));
                    this->car.setSteeringDirection(Direction::None);

                }


                // Outside the tunnel and hitting right hand wall ..

                if (newCarOffsetOnRoad < Constants::OffRoad_Column_Edge && newCarOffsetOnRoad > Constants::OffRoad_OneWheel + 20) {

                    this->cameraPos.setX(this->cameraPos.getX() + (Constants::OffRoad_Column_Edge - newCarOffsetOnRoad));
                    this->car.setX(this->car.getX() + (Constants::OffRoad_Column_Edge - newCarOffsetOnRoad));
                    this->car.setSteeringDirection(Direction::None);

                }

            }

        }

    }

    if ((turnRight || this->car.getSteeringCounter() > 0) && carOffsetOnRoad < 300 && !turnLeft) {


        // We were turning left previously, so snap back to the counter back to zero to accelerate the right turn ..

        if (this->car.getSteeringCounter() < 0) {
            this->car.setSteeringCounter(0);
        }


        // Avoid increasing the right turn amount if the player hasn't actually pressed right - ie. the player is not
        // pressing left or right and we are just coasting back to a straight ahead stance ..

        else if (turnRight) {

            if (this->car.getSteeringCounter() < speed) {
                this->car.setSteeringCounter(this->car.getSteeringCounter() + 1);
            }
            else if (this->car.getSteeringCounter() > speed) {
                this->car.setSteeringCounter(speed);
            }


            // Are we skidding?

            if (this->car.getSteeringCounter() >= speed * 0.9f && speed > 20) {

                if (this->gamePlayVars.cloudCount == 0) {

                    this->gamePlayVars.cloudCount = Constants::BrakeCloud_Turn;
                    this->gamePlayVars.cloudSize = Direction::Left;
                    this->gamePlayVars.cloudType = CloudType::Flick;
                    this->playSoundEffect(Sound::Effect::Skid);

                }

            }

        }


        Collision collision;

        moveCar(speedForSteering, 0, collision);

        if (!collision.collision) {

            this->cameraPos.setX(this->cameraPos.getX() + speedForSteering);
            this->car.setX(this->car.getX() + speedForSteering);
            this->car.setSteeringDirection(Direction::Right);

            if (segClosest.getSegmentType() == RoadSegmentType::Tunnel) {

                int16_t newCarOffsetOnRoad = this->car.getX() - ((segClosest.getX() + segNext.getX()) / 2);


                // Inside the tunnel and hitting right hand wall ..

                if (newCarOffsetOnRoad < Constants::OffRoad_Column_Edge && newCarOffsetOnRoad > Constants::OffRoad_OneWheel) {

                    this->cameraPos.setX(this->cameraPos.getX() - (newCarOffsetOnRoad - Constants::OffRoad_OneWheel));
                    this->car.setX(this->car.getX() - (newCarOffsetOnRoad - Constants::OffRoad_OneWheel));
                    this->car.setSteeringDirection(Direction::None);

                }


                // Outside the tunnel and hitting left hand wall ..

                if (newCarOffsetOnRoad > -Constants::OffRoad_Column_Edge && newCarOffsetOnRoad < -Constants::OffRoad_OneWheel - 20) {

                    this->cameraPos.setX(this->cameraPos.getX() - (newCarOffsetOnRoad + Constants::OffRoad_Column_Edge));
                    this->car.setX(this->car.getX() - (newCarOffsetOnRoad + Constants::OffRoad_Column_Edge));
                    this->car.setSteeringDirection(Direction::None);

                }

            }

        }

    }


    // No steering happening? Revert steering back to centre ..

    if (!turnLeft && !turnRight) {

        switch (this->car.getSteeringCounter()) {

            case -100 ... -5:
                this->car.setSteeringCounter(this->car.getSteeringCounter() + 4);
                break;

            case -4 ... -3:
                this->car.setSteeringCounter(this->car.getSteeringCounter() + 2);
                break;

            case -2 ... -1:
                this->car.setSteeringCounter(this->car.getSteeringCounter() + 1);
                break;

            case 1 ... 2:
                this->car.setSteeringCounter(this->car.getSteeringCounter() - 1);
                break;

            case 3 ... 4:
                this->car.setSteeringCounter(this->car.getSteeringCounter() - 2);
                break;

            case 5 ... 100:
                this->car.setSteeringCounter(this->car.getSteeringCounter() - 4);
                break;

            default: break;

        }

    }

    if (speed > 0 && (this->gamePlayVars.cloudCount == 0 || this->gamePlayVars.cloudType == CloudType::Flick)) {

        switch (carOffsetOnRoad) {

            case -Constants::OffRoad_Max ... -Constants::OffRoad_BothWheels:

                this->gamePlayVars.cloudCount = Constants::BrakeCloud_OffRoad;
                this->gamePlayVars.cloudSize = Direction::Both;
                this->gamePlayVars.cloudType = CloudType::Normal;
                this->car.setOffroad(true);
                break;

            case -Constants::OffRoad_BothWheels + 1 ... -Constants::OffRoad_OneWheel:

                this->gamePlayVars.cloudCount = Constants::BrakeCloud_OffRoad;
                this->gamePlayVars.cloudSize = Direction::Left;
                this->gamePlayVars.cloudType = CloudType::Normal;
                this->car.setOffroad(true);
                break;

            case Constants::OffRoad_OneWheel ... Constants::OffRoad_BothWheels - 1:

                this->gamePlayVars.cloudCount = Constants::BrakeCloud_OffRoad;
                this->gamePlayVars.cloudSize = Direction::Right;
                this->gamePlayVars.cloudType = CloudType::Normal;
                this->car.setOffroad(true);
                break;

            case Constants::OffRoad_BothWheels ... Constants::OffRoad_Max:

                this->gamePlayVars.cloudCount = Constants::BrakeCloud_OffRoad;
                this->gamePlayVars.cloudSize = Direction::Both;
                this->gamePlayVars.cloudType = CloudType::Normal;
                this->car.setOffroad(true);
                break;

            default:
                this->car.setOffroad(false);
                break;

        }

    }


    bool accelerate = platform.repeat(Button::A, 1);
    Collision collision;

    if (this->isFrameCount(4)) {

        uint8_t tacho = this->car.getTacho();

        moveCar(0, speed, collision);

        CarMovement carMovement = CarMovement::NoMovement;

        if (!collision.collision) {

            if (!this->car.getOffroad() || this->car.getGear() == 1) {

                if (accelerate && ((this->car.getGear() == 1 || tacho > 1) && tacho < 8)) {


                    // If accelerating from a stand still, render the dirt cloud ..

                    if (static_cast<uint16_t>(this->car.getSpeed()) == 0) {

                        this->gamePlayVars.cloudCount = Constants::BrakeCloud_Accelerate * 4;
                        this->gamePlayVars.cloudSize = Direction::Both;
                        this->gamePlayVars.cloudType = CloudType::Normal;

                    }

                    carMovement = CarMovement::Accelerate;

                }
                else if (accelerate && (tacho == 8 || (this->car.getGear() > 1 && tacho == 1))) {

                    carMovement = CarMovement::NoMovement;

                }
                else {

                    carMovement = CarMovement::Coast;

                }

            }
            else {

                carMovement = CarMovement::Coast;

            }


            // Braking: B, without A (the Arduboy version's test; the Pokitto's
            // looked for A on the frame it was let go).

            if (!accelerate && platform.repeat(Button::B, 1)) {

                carMovement = CarMovement::Decelerate;

            }

            this->car.changeSpeed(carMovement);

        }
        else {

            if (collision.collision && !collision.nudged) {

                OtherCar &otherCar = otherCars[collision.carIndex];

                if (accelerate) {

                    this->car.setSpeed(otherCar.getSpeed());

                }
                else {

                    if (!this->car.getOffroad()) {
                        this->car.changeSpeed(CarMovement::NoMovement);
                    }
                    else {
                        this->car.changeSpeed(CarMovement::Coast);
                    }

                }

            }

        }

    }
    else {

        moveCar(0, speed, collision);

        if (collision.collision) {

            OtherCar &otherCar = otherCars[collision.carIndex];

            if (otherCar.getZ() > this->car.getZ()) {

                this->car.setSpeed(otherCar.getSpeed());

                if (!collision.nudged) {

                    otherCar.setZ(this->car.getZ() + Constants::PlayerCarLengthUnits);

                }

            }

        }

    }


    // Now, after adjusting the car's speed for collisions, move the car forward ..

    if ((this->gamePlayVars.showDayBannerCount < 20 && this->gamePlayVars.getDay() == 1) || this->gamePlayVars.getDay() > 1) {

        speed = this->car.getSpeed_Display();

        this->car.setZ(this->car.getZ() + speed);
        this->cameraPos.setZ(this->cameraPos.getZ() + speed);
        this->cameraPos.setY(this->world.roadHeightAt(this->cameraPos.getZ() + 2 * UPM) + Constants::CameraHeight);

        moveOtherCars();

    }

}


// ----------------------------------------------------------------------------
//  Render the screen: the road from the horizon forward, a segment at a
//  time, with the cars, the tunnels and the scenery on each.
//
void Game::draw(bool drawOtherCars, bool noCurves) {

    applyPalette();

    Vec3 startPos, endPos;

    uint16_t indexFrom = this->cameraPos.getZ() / UPM;
    uint16_t indexTo = indexFrom + DRAW_DISTANCE;

    Scenery scenery = this->gamePlayVars.getScenery();
    TimeOfDay timeOfDay = this->gamePlayVars.getTimeOfDay();
    uint8_t patternForRoad = this->gamePlayVars.getTimeOfDay_PatternForRoad();


    // draw road segments starting with the backmost one first ..
    // IndexTo is the last position and is an ever increasing value.

    if (this->gamePlayVars.oldIndexTo != indexTo + 5) {
        this->world.addRoadSegment(indexTo + 5, noCurves, this->gamePlayVars.getDay(), this->gamePlayVars.getTime(), this->gamePlayVars.getGameLevel());
        this->gamePlayVars.oldIndexTo = indexTo + 5;
    }

    for (uint16_t i = indexTo; i > indexFrom; --i) {

        RoadSegment startVec = this->world.getRoadSegment(i);
        RoadSegment endVec = this->world.getRoadSegment((uint16_t)(i + 1));

        startPos = this->world.perspective(startVec, this->cameraPos);
        startPos.setY(startPos.getY() - ((i - 1) - indexFrom));
        endPos   = this->world.perspective(endVec, this->cameraPos);
        endPos.setY(endPos.getY() - (i - indexFrom));


        // The road's edges: 1.15 and 2.3 of the scale, in whole numbers.

        int32_t x1Bottom = startPos.getX() - (int32_t)startPos.getZ() * 115 / 100;
        int32_t x2Bottom = x1Bottom + (int32_t)startPos.getZ() * 23 / 10;
        int32_t x1Top = endPos.getX() - (int32_t)endPos.getZ() * 115 / 100;
        int32_t x2Top = x1Top + (int32_t)endPos.getZ() * 23 / 10;

        int32_t x1Diff = x1Top - x1Bottom;
        int32_t x2Diff = x2Top - x2Bottom;


        // Draw Horizon ..

        if (i == indexTo) {

            RoadSegment frontMost = this->world.getRoadSegment(indexFrom);
            this->gamePlayVars.horizonX = 64 + frontMost.getX() / 4;

            const uint8_t *horizon = (timeOfDay == TimeOfDay::Day ? Images::Horizon_00 : Images::Horizon_01);

            // From the first copy that reaches the screen (the Pokitto started two to the left).
            for (int16_t h = (int16_t)((((int16_t)this->gamePlayVars.horizonX % 128) + 128) % 128) - 128; h < Screen::Width; h = h + 128) {

                Images::draw(horizon, h, endPos.getY() - 9);

            }

        }


        bool odd = i % 2;

        // if visible (ie leaning towards camera) ..

        if (startPos.getY() > endPos.getY() && startPos.getZ() > 0 && endPos.getZ() > 0) {

            int16_t segmentHeight = startPos.getY() - endPos.getY();
            int16_t y = startPos.getY();


            // Skip the rows below the screen.

            int16_t j = 0;

            if (y >= Screen::Height) {
                j = y - (Screen::Height - 1);
                y = Screen::Height - 1;
            }

            uint8_t verge = odd ? Colour::VergeOdd : Colour::VergeEven;
            uint8_t road = odd ? Colour::RoadOdd : Colour::RoadEven;

            for (; j < segmentHeight && y >= 0; ++j) {

                int32_t pos1 = x1Bottom + (j * x1Diff) / segmentHeight;
                int32_t pos2 = x2Bottom + (j * x2Diff) / segmentHeight;

                if (pos1 < 0) pos1 = 0;
                if (pos2 > Screen::Width) pos2 = Screen::Width;


                // The verge, the road and the verge (the Pokitto's renderRoadEdge(), renderRoad() and renderRoadEdge()).

                if (pos1 >= Screen::Width) {
                    Draw::row(0, Screen::Width - 1, y, verge);
                }
                else if (pos2 <= 0) {
                    Draw::row(0, Screen::Width - 1, y, verge);
                }
                else {
                    Draw::row(0, pos1 + 1, y, verge);
                    Draw::row(pos1, pos2, y, road);
                    Draw::row(pos2, Screen::Width, y, verge);
                }

                y--;

            }


            // Draw lines ..

            if (odd) {

                int32_t pos1Top = x1Bottom + x1Diff;
                int32_t pos2Top = x2Bottom + x2Diff;

                int32_t pBottom = (x2Bottom - x1Bottom) / 6;
                int32_t pTop = (pos2Top - pos1Top) / 6;

                int32_t centreTop = (x1Top + x2Top) / 2;
                int32_t centreBottom = (x1Bottom + x2Bottom) / 2;

                uint8_t colour = Colour::Lines[patternForRoad / 2];

                Draw::line(centreBottom - pBottom, startPos.getY(), centreTop - pTop, endPos.getY() + 1, colour);

                switch (i - indexFrom) {

                    case 0 ... 2:
                        Draw::line(centreBottom - pBottom - 1, startPos.getY(), centreTop - pTop - 1, endPos.getY() + 1, colour);
                        break;

                    case 3 ... 4:
                        Draw::line(centreBottom - pBottom - 1, startPos.getY(), centreTop - pTop, endPos.getY() + 1, colour);
                        break;

                    default: break;

                }

                Draw::line(centreBottom + pBottom, startPos.getY(), centreTop + pTop, endPos.getY() + 1, colour);

                switch (i - indexFrom) {

                    case 0 ... 2:
                        Draw::line(centreBottom + pBottom + 1, startPos.getY(), centreTop + pTop + 1, endPos.getY() + 1, colour);
                        break;

                    case 3 ... 4:
                        Draw::line(centreBottom + pBottom + 1, startPos.getY(), centreTop + pTop, endPos.getY() + 1, colour);
                        break;

                    default: break;

                }

            }

        }

        if (startPos.getZ() > 0 && endPos.getZ() > 0) {

            if (startVec.getSegmentType() == RoadSegmentType::Tunnel) {

                RoadSegment tunnelStartVec = startVec.clone();
                RoadSegment tunnelStartVec2 = startVec.clone();

                tunnelStartVec.setY(tunnelStartVec.getY() + 150);
                tunnelStartVec2.setY(tunnelStartVec.getY() + 30);

                Vec3 tunnelStartPos = this->world.perspective(tunnelStartVec, this->cameraPos);
                Vec3 tunnelStartPos2 = this->world.perspective(tunnelStartVec2, this->cameraPos);

                int32_t tz = tunnelStartPos.getZ();
                int32_t x1TunnelLeft = tunnelStartPos.getX() - tz * 155 / 100;
                int32_t x2TunnelRight = x1TunnelLeft + tz * 31 / 10;

                int32_t x1PostLeft = tunnelStartPos.getX() - tz * 145 / 100;
                int32_t x2PostLeft = tunnelStartPos.getX() - tz * 115 / 100;

                int32_t x1PostRight = tunnelStartPos.getX() + tz * 115 / 100;
                int32_t x2PostRight = tunnelStartPos.getX() + tz * 145 / 100;

                uint8_t colour = Colour::Tunnel[i - indexFrom];
                int32_t roofHeight = tunnelStartPos.getY() - tunnelStartPos2.getY();
                int32_t postHeight = startPos.getY() - tunnelStartPos.getY();

                // Cut to the screen: the nearest are thousands of pixels across.
                auto fill = [colour](int32_t x, int32_t y, int32_t w, int32_t h) {
                    if (x < -1) { w += x + 1; x = -1; }
                    if (x + w > Screen::Width + 1) w = Screen::Width + 1 - x;
                    if (y < -1) { h += y + 1; y = -1; }
                    if (y + h > Screen::Height + 1) h = Screen::Height + 1 - y;
                    if (w > 0 && h >= 0) Draw::fillRect(x, y, w, h, colour);
                };

                fill(x1TunnelLeft, tunnelStartPos.getY(), x2TunnelRight - x1TunnelLeft, roofHeight);
                fill(x1PostLeft, tunnelStartPos.getY() + 2, x2PostLeft - x1PostLeft, postHeight);
                fill(x1PostRight, tunnelStartPos.getY() + 2, x2PostRight - x1PostRight, postHeight);

            }

        }


        if (drawOtherCars) {

            // draw other cars ..

            for (uint8_t j = 0; j < this->gamePlayVars.numberOfOtherCars; j++) {

                OtherCar &otherCar = otherCars[j];


                // If the other car is within the road segment being rendered then render it ..

                if (otherCar.getZ() > startVec.getZ() && otherCar.getZ() <= endVec.getZ()) {


                    // Add the average road segement x value to the car ..

                    otherCar.setXWorld((startVec.getX() + endVec.getX()) / 2);
                    otherCar.setY(this->world.roadHeightAt(otherCar.getZ()));

                    Vec3 otherCarNonRef = otherCar.clone();
                    otherCarNonRef.setX(otherCar.getX() + otherCar.getXWorld());

                    Vec3 carPerspective = this->world.perspective(otherCarNonRef, this->cameraPos);
                    carPerspective.setY(carPerspective.getY() - (i - indexFrom) + 2);
                    int16_t distToCar = otherCar.getZ() - this->cameraPos.getZ();


                    // Only render the cars if they are visible ..

                    if (distToCar > -50 && distToCar < 650) {

                        uint8_t index = 0;

                        switch (distToCar) {

                            case 460 ... 650:   index = 5;  break;
                            case 360 ... 459:   index = 4;  break;
                            case 270 ... 359:   index = 3;  break;
                            case 170 ... 269:   index = 2;  break;
                            case 120 ... 169:   index = 1;  break;
                            default:            index = 0;  break;

                        }


                        // Render cars based on time of day ..

                        const uint8_t *image = (timeOfDay == TimeOfDay::Night ? Images::OppCar_Night[index] : Images::OppCar_Day[index]);

                        Images::draw(image, carPerspective.getX() - (Images::width(image) / 2), carPerspective.getY() - Images::height(image) + 1);

                    }

                }

            }

        }


        // Draw RoadSide

        if (startVec.getSegmentType() != RoadSegmentType::Tunnel) {

            if (scenery == Scenery::Desert || scenery == Scenery::Tropical || scenery == Scenery::Snow) {

                for (uint8_t j = 0; j < Constants::NumberOfRoadSide; j++) {

                    Vec3 &roadSidePos = roadSide[j];

                    if (roadSidePos.getZ() > startVec.getZ() && roadSidePos.getZ() <= endVec.getZ()) {

                        uint8_t roadSideIdx = 0;

                        if (i > indexFrom + 2 && i < indexFrom + 4)     roadSideIdx = 4;
                        if (i >= indexFrom + 4 && i < indexFrom + 6)    roadSideIdx = 3;
                        if (i >= indexFrom + 6 && i < indexFrom + 8)    roadSideIdx = 2;
                        if (i >= indexFrom + 8 && i < indexFrom + 10)   roadSideIdx = 1;
                        if (i >= indexFrom + 10)                        roadSideIdx = 0;

                        const uint8_t *image = (scenery == Scenery::Desert ? Images::Cactus[roadSideIdx] :
                                                scenery == Scenery::Tropical ? Images::PalmTree[roadSideIdx] :
                                                Images::PineTree[roadSideIdx]);

                        int16_t w = Images::width(image), h = Images::height(image);

                        if (roadSidePos.getX() == 0) {
                            Images::draw(image, x1Bottom - 12 - (w / 2), startPos.getY() - h);
                        }
                        else {
                            Images::draw(image, x2Bottom + 13 - (w / 2), startPos.getY() - h);
                        }

                    }

                }

            }


            // Street lights / rocks ..

            switch (scenery) {

                case Scenery::Desert:
                case Scenery::Snow:
                case Scenery::Tropical:

                    if (odd && i > indexFrom + 1) {

                        uint8_t rockIdx = 0;

                        if (i > indexFrom + 2 && i < indexFrom + 4)     rockIdx = 3;
                        if (i >= indexFrom + 4 && i < indexFrom + 6)    rockIdx = 2;
                        if (i >= indexFrom + 6 && i < indexFrom + 10)   rockIdx = 1;
                        if (i >= indexFrom + 10)                        rockIdx = 0;

                        const uint8_t *image = Images::Rock[rockIdx];
                        int16_t spriteSize = Images::width(image);

                        Images::draw(image, x1Bottom - spriteSize, startPos.getY() - spriteSize);
                        Images::draw(image, x2Bottom, startPos.getY() - spriteSize);

                    }

                    break;

                case Scenery::Lights:

                    if (odd && i > indexFrom + 1) {

                        uint8_t postIdx = 0;

                        if (i > indexFrom + 2 && i < indexFrom + 4)     postIdx = 3;
                        if (i >= indexFrom + 4 && i < indexFrom + 6)    postIdx = 2;
                        if (i >= indexFrom + 6 && i < indexFrom + 10)   postIdx = 1;
                        if (i >= indexFrom + 10)                        postIdx = 0;

                        const uint8_t *image = Images::Post[postIdx];
                        int16_t spriteSize = Images::width(image);

                        Images::draw(image, x1Bottom - spriteSize, startPos.getY() - spriteSize);
                        Images::draw(image, x2Bottom, startPos.getY() - spriteSize);

                    }
                    else {

                        uint8_t lightIdx = 0;

                        if (i < indexFrom + 3)      { lightIdx = 7; }
                        if (i == indexFrom + 3)     { lightIdx = 6; }
                        if (i == indexFrom + 4)     { lightIdx = 5; }
                        if (i == indexFrom + 5)     { lightIdx = 4; }
                        if (i == indexFrom + 6)     { lightIdx = 3; }
                        if (i == indexFrom + 7)     { lightIdx = 2; }
                        if (i == indexFrom + 8)     { lightIdx = 1; }
                        if (i >= indexFrom + 9)     { lightIdx = 0; }

                        const uint8_t *left = Images::StreetLight_Left[lightIdx];
                        const uint8_t *right = Images::StreetLight_Right[lightIdx];

                        Images::draw(left, x1Bottom - Images::width(left), startPos.getY() - Images::height(left));
                        Images::draw(right, x2Bottom, startPos.getY() - Images::height(right));

                    }

                    break;

                case Scenery::CornField:
                    {
                        uint8_t cornIdx = 0;

                        if (i <= indexFrom + 3)     { cornIdx = 3; }
                        if (i == indexFrom + 4)     { cornIdx = 2; }
                        if (i == indexFrom + 5)     { cornIdx = 2; }
                        if (i == indexFrom + 6)     { cornIdx = 1; }
                        if (i == indexFrom + 7)     { cornIdx = 1; }
                        if (i >= indexFrom + 8)     { cornIdx = 0; }

                        const uint8_t *image = (timeOfDay == TimeOfDay::Day ? Images::CornField_Day[cornIdx] :
                                                timeOfDay == TimeOfDay::Dawn ? Images::CornField_Dawn[cornIdx] :
                                                Images::CornField_Night[cornIdx]);

                        int16_t w = Images::width(image), h = Images::height(image);

                        Images::draw(image, x1Bottom - 1 - (w * 2), startPos.getY() - h);
                        Images::draw(image, x1Bottom - 1 - w, startPos.getY() - h);
                        Images::draw(image, x2Bottom + 1, startPos.getY() - h);
                        Images::draw(image, x2Bottom + 1 + w, startPos.getY() - h);

                    }
                    break;

            }

        }

    }


    // The snow ..

    if (scenery == Scenery::Snow) {

        uint8_t colour = Colour::Lines[this->gamePlayVars.getTimeOfDay_Pattern() / 2];

        for (uint8_t x = 0; x < Constants::NumberOfSnowFlakes; x++) {

            Vec3 &snowFlake = this->snowFlakes[x];

            if (x % 2 == 0) {
                gfx_pixel(snowFlake.getX(), snowFlake.getY() / 2, colour);
            }
            else {
                Draw::drawRect(snowFlake.getX(), snowFlake.getY() / 2, 1, 1, colour);
            }

        }

    }

}
