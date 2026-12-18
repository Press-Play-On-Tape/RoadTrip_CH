#pragma once

#include <CHGame.h>
#include "Constants.h"

// ----------------------------------------------------------------------------
//  The Pokitto's cookie: the high scores (five a level, with initials), the
//  radio station and whether the music is muted. On CHGame it is a save::
//  record in flash.
//
//  The game changes the copy in RAM and calls saveCookie(); flush() writes
//  it, between gfx_wait() and the next flush (RoadTrip_CH.ino).
//
class GameCookie {

    public:

        static constexpr uint32_t Magic = save::magic("RdTp");
        static constexpr uint8_t Version = 1;
        static constexpr uint8_t Initialised = 32;

        struct Record {
            uint8_t initialised;
            uint8_t theme;
            uint8_t mute;
            uint8_t lastScoreIndex;
            uint16_t lastScore;
            uint16_t score[3][5];
            uint8_t initials[3][5][3];      // 0 - 25: A - Z
        };

        static_assert(sizeof(Record) <= save::MAX_DATA, "the save must fit one flash page");

        Record data;

        void load();
        void flush();

        void initialise();
        void saveCookie()                                   { dirty = true; }

        uint8_t getScoreIndex() const                       { return data.lastScoreIndex; }
        void setScoreIndex(uint8_t val)                     { data.lastScoreIndex = val; }

        uint8_t setLastScore(GameLevel gameLevel, uint16_t score);
        uint16_t getHighScore(GameLevel gameLevel) const    { return data.score[(uint8_t)gameLevel][0]; }

        uint8_t &initial(GameLevel gameLevel, uint8_t slot, uint8_t index) {
            return data.initials[(uint8_t)gameLevel][slot][index];
        }

        uint16_t score(GameLevel gameLevel, uint8_t slot) const { return data.score[(uint8_t)gameLevel][slot]; }

    private:

        bool dirty = false;

};

extern GameCookie cookie;
