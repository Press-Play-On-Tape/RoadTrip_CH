#pragma once
// Host stand-ins for the parts of CHGame and CHGfx this game uses: enough to
// run its logic on a Mac and see its frames (run.sh).
#include <stdint.h>
#include <string.h>

#define A_BUTTON      (1u << 0)
#define B_BUTTON      (1u << 1)
#define UP_BUTTON     (1u << 2)
#define DOWN_BUTTON   (1u << 3)
#define LEFT_BUTTON   (1u << 4)
#define RIGHT_BUTTON  (1u << 5)
#define START_BUTTON  (1u << 6)
#define SELECT_BUTTON (1u << 7)

struct HostChGame {
    uint32_t frameCount = 0;
    uint8_t now = 0, before = 0;
    uint8_t justPressedMask() const { return now & ~before; }
    uint8_t buttons() const { return now; }
    bool everyXFrames(uint8_t n) const { return frameCount % n == 0; }
};
extern HostChGame chgame;

#define GFX_W 128
#define GFX_H 128
#define GFX_FB_STRIDE (GFX_W / 2)
extern uint8_t gfx_fb[GFX_FB_STRIDE * GFX_H];
extern bool hostInverted;
void gfx_clear(uint8_t c);
void gfx_pixel(int x, int y, uint8_t c);
void gfx_hline(int x, int y, int w, uint8_t c);
void gfx_vline(int x, int y, int h, uint8_t c);
void gfx_fillRect(int x, int y, int w, int h, uint8_t c);
void gfx_rect(int x, int y, int w, int h, uint8_t c);
void gfx_line(int x0, int y0, int x1, int y1, uint8_t c);
extern int hostClip[4];
inline void gfx_setClip(int x, int y, int w, int h) { hostClip[0] = x; hostClip[1] = y; hostClip[2] = x + w; hostClip[3] = y + h; }
inline void gfx_resetClip() { hostClip[0] = 0; hostClip[1] = 0; hostClip[2] = GFX_W; hostClip[3] = GFX_H; }
inline void gfx_setInverted(bool on) { hostInverted = on; }
inline void gfx_wait() {}
#define SPR_FLIP_H 1
#define SPR_FLIP_V 2
void sprite4(const uint8_t *spr, int x, int y, const uint8_t *remap = nullptr, int scale = 256, uint8_t flags = 0);

namespace audio {
    struct Step { uint8_t hz, endHz, ms; };
    struct Effect { const Step *steps; uint8_t count, flags; };
    struct Melody { const uint8_t *notes; uint8_t count, unitMs, gapMs; };
    enum : uint8_t { SOFT = 0x80 };
    extern int sfxCount; extern bool music, soundOn;
    inline void begin(const Effect *, uint8_t, bool on = true) { soundOn = on; }
    inline void setOn(bool on) { soundOn = on; }
    inline bool on() { return soundOn; }
    inline void sfx(uint8_t) { sfxCount++; }
    inline void melody(const Melody &, bool loop) { music = true; (void)loop; }
    inline void stopMusic() { music = false; }
    inline bool playing() { return false; }
}
#define AUDIO_STEP(hz, end, ms) { (uint8_t)((hz) / 20), (uint8_t)((end) / 20), (uint8_t)(((ms) + 1) / 2) }
#define AUDIO_REST(ms) { 0, 0, (uint8_t)(((ms) + 1) / 2) }
#define AUDIO_STEPS(name) static const audio::Step name[]
#define AUDIO_EFFECT(steps, flags) { steps, (uint8_t)(sizeof(steps) / sizeof((steps)[0])), (uint8_t)(flags) }

namespace save {
    constexpr uint16_t MAX_DATA = 244;
    constexpr uint32_t magic(const char (&s)[5]) { return (uint32_t)s[0] | ((uint32_t)s[1] << 8) | ((uint32_t)s[2] << 16) | ((uint32_t)s[3] << 24); }
    extern int stores; extern uint8_t data[MAX_DATA]; extern bool have;
    template <class T> bool load(uint32_t, uint8_t, T &t) { if (!have) return false; memcpy(&t, data, sizeof t); return true; }
    template <class T> void store(uint32_t, uint8_t, const T &t) { stores++; memcpy(data, &t, sizeof t); have = true; }
}
namespace pal {
    extern uint16_t current[16];
    inline void init(const uint16_t *p) { memcpy(current, p, sizeof current); }
    inline void setFx(uint8_t i, uint16_t c) { current[i & 15] = c; }
}
inline uint32_t micros() { static uint32_t t = 12345; return t += 25013; }
