// Plays Road Trip on this computer (not the board): a driver that mostly holds
// A and steers, saving a frame of each view (once it has settled) it reaches
// to shots/*.ppm (run.sh). UBSan stops it on any undefined behaviour.
//
//     roadtrip_host [frames] [seed] [cheat]
//
// With cheat, the day's cars count as passed, so it drives on through every
// day, time of day and scenery.
#include <stdio.h>
#include <stdlib.h>
#include <set>
#include <string>
#include "CHGame.h"
#include "src/Game.h"

HostChGame chgame;
uint8_t gfx_fb[GFX_FB_STRIDE * GFX_H];
bool hostInverted = false;
int audio::sfxCount = 0; bool audio::music = false, audio::soundOn = true;
int save::stores = 0; uint8_t save::data[save::MAX_DATA]; bool save::have = false;
uint16_t pal::current[16];

static long long offscreen = 0;
int hostClip[4] = { 0, 0, GFX_W, GFX_H };
void gfx_pixel(int x, int y, uint8_t c) {
    if (c > 15) { fprintf(stderr, "bad colour %d\n", c); abort(); }
    if (x < 0 || y < 0 || x >= GFX_W || y >= GFX_H) { offscreen++; return; }
    if (x < hostClip[0] || y < hostClip[1] || x >= hostClip[2] || y >= hostClip[3]) return;
    uint8_t &b = gfx_fb[y * GFX_FB_STRIDE + x / 2];
    b = (x & 1) ? (b & 0x0F) | (c << 4) : (b & 0xF0) | c;
}
static uint8_t px(int x, int y) { uint8_t b = gfx_fb[y * GFX_FB_STRIDE + x / 2]; return (x & 1) ? b >> 4 : b & 15; }
void gfx_clear(uint8_t c) { memset(gfx_fb, c | (c << 4), sizeof gfx_fb); }
void gfx_hline(int x, int y, int w, uint8_t c) { for (int i = 0; i < w; i++) gfx_pixel(x + i, y, c); }
void gfx_vline(int x, int y, int h, uint8_t c) { for (int i = 0; i < h; i++) gfx_pixel(x, y + i, c); }
void gfx_fillRect(int x, int y, int w, int h, uint8_t c) { for (int j = 0; j < h; j++) gfx_hline(x, y + j, w, c); }
void gfx_rect(int x, int y, int w, int h, uint8_t c) { gfx_hline(x, y, w, c); gfx_hline(x, y + h - 1, w, c); gfx_vline(x, y, h, c); gfx_vline(x + w - 1, y, h, c); }
void gfx_line(int x0, int y0, int x1, int y1, uint8_t c) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1, dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1, err = dx + dy;
    for (int n = 0; n < 4000; n++) {
        gfx_pixel(x0, y0, c);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}
void sprite4(const uint8_t *spr, int x, int y, const uint8_t *remap, int, uint8_t flags) {
    int w = spr[0], h = spr[1]; const uint8_t *p = spr + 2;
    for (int r = 0; r < h; r++) {
        int runs = *p++, col = 0;
        for (int k = 0; k < runs; k++) {
            uint8_t b = *p++; int len = (b >> 4) + 1, c = b & 15;
            if (c != 15) for (int i = 0; i < len; i++) {
                int cx = col + i; if (flags & SPR_FLIP_H) cx = w - 1 - cx;
                gfx_pixel(x + cx, y + r, remap ? remap[c] : c);
            }
            col += len;
        }
        if (col > w) { fprintf(stderr, "sprite row %d is %d wide, not %d\n", r, col, w); abort(); }
    }
}

static void shot(const std::string &name) {
    std::string path = "shots/" + name + ".ppm";
    FILE *f = fopen(path.c_str(), "wb"); fprintf(f, "P6 128 128 255\n");
    for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) {
        uint16_t c = pal::current[px(x, y)];
        uint8_t rgb[3] = { (uint8_t)((c >> 8 & 15) * 17), (uint8_t)((c >> 4 & 15) * 17), (uint8_t)((c & 15) * 17) };
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
}

static const char *STATES[] = { "Splash_Init", "Splash", "Title_Init", "Title", "Game_Init", "Game",
    "GameOver_Init", "GameOver", "SaveScore", "HighScore_Init", "HighScore", "Radio_Init", "Radio" };
static const char *SCENERY[] = { "Desert", "Tropical", "Snow", "Lights", "Corn" };
static const char *TIMES[] = { "Day", "Dawn", "Night" };

int main(int argc, char **argv) {
    long frames = argc > 1 ? atol(argv[1]) : 100000;
    srand(argc > 2 ? atoi(argv[2]) : 1);
    bool cheat = argc > 3;
    pal::init(Palettes::Splash);
    cookie.load();
    Sound::begin();
    game.setup();
    std::set<std::string> seen;
    uint8_t held = 0; int hold = 0, games = 0, maxDay = 0;
    GameState lastState = game.gameState;

    for (long f = 0; f < frames; f++) {
        if (--hold <= 0) {
            int r = rand() % 100;
            if (game.gameState == GameState::Game) {        // mostly accelerate, and steer
                held = A_BUTTON | (r < 30 ? LEFT_BUTTON : r < 60 ? RIGHT_BUTTON : r < 62 ? SELECT_BUTTON : r < 66 ? B_BUTTON : r < 70 ? UP_BUTTON : r < 74 ? DOWN_BUTTON : 0);
                hold = 3 + rand() % 30;
            }
            else {
                held = r < 25 ? A_BUTTON : r < 35 ? B_BUTTON : r < 50 ? UP_BUTTON : r < 65 ? DOWN_BUTTON : r < 75 ? LEFT_BUTTON : r < 85 ? RIGHT_BUTTON : r < 87 ? SELECT_BUTTON : 0;
                hold = 1 + rand() % 40;
            }
        }
        chgame.before = chgame.now;
        chgame.now = held;
        game.loop();
        cookie.flush();
        chgame.frameCount++;

        if (cheat && (game.gameState == GameState::Game || game.gameState == GameState::Radio)) game.gamePlayVars.carsPassed = 0;
        if (game.gameState == GameState::Game_Init && lastState != GameState::Game_Init) games++;
        lastState = game.gameState;
        if (game.gamePlayVars.getDay() > maxDay) maxDay = game.gamePlayVars.getDay();

        std::string key = STATES[(int)game.gameState];
        if (game.gameState == GameState::Game || game.gameState == GameState::Radio) {
            key += std::string("_") + SCENERY[(int)game.gamePlayVars.getScenery()] + "_" + TIMES[(int)game.gamePlayVars.getTimeOfDay()];
        }
        static std::string last; static int steady = 0;
        steady = key == last ? steady + 1 : 0; last = key;
        if (steady == 40 && seen.insert(key).second) shot(key);
    }
    printf("%ld frames, %zu views, games %d, best day %d, saves %d, effects %d, offscreen pixels %lld\n",
           frames, seen.size(), games, maxDay, save::stores, audio::sfxCount, offscreen);
}
