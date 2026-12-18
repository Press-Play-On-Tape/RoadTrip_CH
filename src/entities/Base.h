#pragma once

#include "Vec3.h"
#include "../utils/Constants.h"

struct Base : Vec3 {

    private:

        float speed = 0;

    public:

        float getSpeed() const              { return this->speed; }

        void setSpeed(float val)            { this->speed = val; }

        uint8_t getSpeed_Display() const {

            return static_cast<uint8_t>(this->speed / Constants::SpeedDiv);

        }

};
