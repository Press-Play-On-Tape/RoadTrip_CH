#pragma once

#include "Vec3.h"
#include "../utils/Constants.h"

struct RoadSegment : Vec3 {

    public:

        RoadSegmentType segmentType = RoadSegmentType::Normal;

        RoadSegment() {}

        RoadSegment(int16_t x, int16_t y, int16_t z, RoadSegmentType segmentType) {

            this->setX(x);
            this->setY(y);
            this->setZ(z);
            this->segmentType = segmentType;

        }

        RoadSegmentType getSegmentType() const              { return this->segmentType; }

        void setSegmentType(RoadSegmentType val)            { this->segmentType = val; }

        RoadSegment clone() const {

            return *this;

        }

};
