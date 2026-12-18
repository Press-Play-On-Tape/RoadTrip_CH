#pragma once

#include <stdint.h>

// ----------------------------------------------------------------------------
//  The game's sounds on CHGame's buzzer. The Pokitto streamed a soundtrack
//  and spoken voices ("three", "two", "one", "go!", "game over" ...) from its
//  SD card; CHGame has one buzzer, so the voices are short tunes here (the
//  Arduboy version's, where it had them) and the soundtrack is melodies.
//
namespace Sound {

    // In the order of the Pokitto's SoundEffects.
    enum class Effect : uint8_t {
        Auto,           // the automatic gearbox is chosen
        Manual,         // the manual gearbox is chosen
        Three,          // the start lights
        Two,
        One,
        Go,
        GameOver,
        Winner,         // a new high score
        Gentlemen,      // "gentlemen, start your engines"
        HurryUp,
        TimeExtension,  // a new day
        NewRecord,      // passing the high score
        Perfect,        // the last car to pass is passed
        Bump,
        Passing,
        ButtonPress,
        Beep,
        Skid,
    };

    void begin();

    // Plays an effect. The ones that stood for the Pokitto's voices take
    // over from a lesser effect; with doNotCut, not from one still playing.
    void play(Effect effect, bool doNotCut = false);

    // The music: Themes::Radio1 .. Radio3 (the radio's stations), Intro and
    // HighScore; all round and round.
    void playTheme(uint8_t theme);
    void stopMusic();

}
