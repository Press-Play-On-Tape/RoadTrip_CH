#pragma once

#include <stdint.h>
#include "RoadSegment.h"
#include "VecMovement.h"
#include "../utils/Constants.h"

#define ROAD_SEGMENTS 16
#define DRAW_DISTANCE 10

// The road ahead: a ring of segments, each a UPM long, added to as the
// camera moves on.
struct World {

    private:

        VecMovement vecHeight = { MovementType::Vertical, Direction::None, 10, 0 };
        VecMovement vecTurn = { MovementType::Horizontal, Direction::None, 10, 0 };

        RoadSegment roadSegments[ROAD_SEGMENTS];

    public:

        void decZ() {

            for (uint8_t i = 0; i < ROAD_SEGMENTS; i++) {

                roadSegments[i].setZ(roadSegments[i].getZ() - Constants::ZReduction);

            }

        }

        void addRoadSegment(uint8_t index, bool noCurves, uint16_t day, uint16_t timeOfDay, GameLevel gameLevel) {

            uint8_t modOld = index % ROAD_SEGMENTS;
            uint8_t modNew = (index + 1) % ROAD_SEGMENTS;

            RoadSegment &segmentOld = roadSegments[modOld];
            RoadSegment segmentNew = segmentOld.clone();

            segmentNew.setZ(segmentOld.getZ() + UPM);
            segmentNew.setY(vecHeight.getMovement());

            if (!noCurves) {
                segmentNew.setX(vecTurn.getMovement());
            }

            vecHeight.update();
            vecTurn.update();


            // Tunnels, mid-morning on even days ..

            switch (gameLevel) {

                case GameLevel::Auto:
                case GameLevel::Manual:

                    if (day % 2 == 0 && day % 8 != 6 && timeOfDay >= 900 && timeOfDay < 1300) {
                        segmentNew.setSegmentType(RoadSegmentType::Tunnel);
                    }
                    else {
                        segmentNew.setSegmentType(RoadSegmentType::Normal);
                    }

                    break;

                case GameLevel::Easy:

                    if (day % 2 == 0 && timeOfDay >= 900 && timeOfDay < 1300) {
                        segmentNew.setSegmentType(RoadSegmentType::Tunnel);
                    }
                    else {
                        segmentNew.setSegmentType(RoadSegmentType::Normal);
                    }

                    break;

            }

            roadSegments[modNew] = segmentNew;

        }

        RoadSegment getRoadSegment(uint16_t index) const {

            return roadSegments[index % ROAD_SEGMENTS];

        }

        RoadSegment getRoadSegment(int16_t zMin, int16_t zMax) const {

            RoadSegment result;

            for (uint8_t i = 0; i < ROAD_SEGMENTS; i++) {

                if (roadSegments[i].getZ() > zMin && roadSegments[i].getZ() <= zMax) {

                    result = roadSegments[i];
                    break;

                }

            }

            return result;

        }

        int16_t roadHeightAt(int16_t roadPosition) const {

            uint16_t index = roadPosition / UPM;
            int16_t fract = roadPosition % UPM;

            int16_t h1 = getRoadSegment(index).getY();
            int16_t h2 = getRoadSegment((uint16_t)(index + 1)).getY();

            return h1 + ((h2 - h1) * fract) / UPM;

        }

        // Returns: x, y = screen position, z = screen scale. The screen is
        // taller than the Pokitto's, so the vanishing point is lower
        // (Screen::HorizonY) and, for the road to fill it, so is the camera
        // (Constants::CameraHeight); the road keeps its width
        // (Constants::RoadScale).
        Vec3 perspective(const Vec3 &worldPosition, const Vec3 &cameraPosition) const {

            Vec3 result;
            Vec3 relativeWorldPos = worldPosition - cameraPosition;

            // prevent division by zero
            if (relativeWorldPos.getZ() == 0) relativeWorldPos.setZ(1);

            int32_t relZ = relativeWorldPos.getZ();

            result.setX(Screen::CentreX + ((int32_t)relativeWorldPos.getX() * UPM) / relZ);
            result.setY(Screen::HorizonY - ((int32_t)relativeWorldPos.getY() * UPM) / relZ);
            result.setZ(((int32_t)64 * Constants::RoadScale) / relZ);

            return result;

        }

        void reset() {

            for (uint8_t i = 0; i < ROAD_SEGMENTS; i++) {

                this->roadSegments[i].setX(0);
                this->roadSegments[i].setY(0);
                this->roadSegments[i].setZ((i * UPM) - 50);
                this->roadSegments[i].setSegmentType(RoadSegmentType::Normal);

            }

            this->vecHeight.setDirection(Direction::None);
            this->vecHeight.setCount(static_cast<uint8_t>(platform.random(5, 20)));

            this->vecTurn.setDirection(Direction::None);
            this->vecTurn.setCount(static_cast<uint8_t>(platform.random(5, 20)));

        }

};
