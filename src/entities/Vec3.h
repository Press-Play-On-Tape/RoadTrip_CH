#pragma once

#include "../utils/Constants.h"

struct Vec3 {

    private:

        int16_t x = 0; // horizontal
        int16_t y = 0; // vertical
        int16_t z = 0; // forward/backward

    public:

        Vec3() {}

        Vec3(int16_t x, int16_t y, int16_t z) {

            this->x = x;
            this->y = y;
            this->z = z;

        }

        int16_t getX() const                { return this->x; }
        int16_t getY() const                { return this->y; }
        int16_t getZ() const                { return this->z; }

        void setX(int16_t val)              { this->x = val; }
        void setY(int16_t val)              { this->y = val; }
        void setZ(int16_t val)              { this->z = val; }

        Vec3 operator-(const Vec3 &another) const {

            Vec3 result;

            result.x = this->x - another.getX();
            result.y = this->y - another.getY();
            result.z = this->z - another.getZ();

            return result;

        }

        Vec3 clone() const {

            return *this;

        }

        void decZ() {

            this->z = this->z - Constants::ZReduction;

        }

};
