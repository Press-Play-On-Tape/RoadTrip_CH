#pragma once

#include "Base.h"
#include "../utils/Constants.h"
#include "../utils/Curves.h"
#include "../utils/Platform.h"

// A car to overtake: it drifts across the road now and then (not on Easy).
struct OtherCar : public Base {

    private:

        Direction direction = Direction::None;
        uint8_t count = 0;
        uint8_t curveIdx = 0;
        int16_t xWorld = 0;

    public:

        int16_t getXWorld() const           { return this->xWorld; }

        void setXWorld(int16_t val)         { this->xWorld = val; }

        void update(GameLevel gameLevel) {

            this->count--;

            if (gameLevel == GameLevel::Easy) return;

            switch (this->direction) {

                case Direction::Left:
                    this->setX(this->getX() - (this->curveIdx * 2));
                    break;

                case Direction::Right:
                    this->setX(this->getX() + (this->curveIdx * 2));
                    break;

                default: break;

            }

            if (this->count == 0) {

                switch (this->direction) {

                    case Direction::Left:
                    case Direction::Right:
                        this->direction = Direction::None;
                        this->count = platform.random(50, 200);
                        break;

                    default:

                        switch (this->getX()) {

                            case -100 ... -20:
                                this->direction = Direction::Right;
                                break;

                            case -19 ... 19:
                                this->direction = platform.random(0, 2) == 0 ? Direction::Left : Direction::Right;
                                break;

                            case 20 ... 100:
                                this->direction = Direction::Left;
                                break;

                        }

                        this->curveIdx = platform.random(0, 2);
                        this->count = Curves::OtherCars::Length[this->curveIdx];
                        break;

                }

            }

        }

        int8_t getXMovement() const {

            if (this->count > 0) {

                switch (this->direction) {

                    case Direction::Left:
                        return -this->curveIdx * 2;

                    case Direction::Right:
                        return this->curveIdx * 2;

                    default:
                        return 0;

                }

            }

            return 0;

        }

};
