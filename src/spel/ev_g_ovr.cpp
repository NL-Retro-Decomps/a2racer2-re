// ev_g_ovr.cpp: the "game over" sequence. The functions' names are ours.
#include "spel.h"

struct Surface {
    virtual int __stdcall QueryInterface(const void *id, void **object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};
struct OverText {
    int ready;               // +0x00
    int f04;                 // +0x04 1 while it is shown
    int leaves;              // +0x08 1 while it goes away
    Surface *surface;        // +0x0c
    int target;              // +0x10
    int width;               // +0x14
    int height;              // +0x18
    int y;                   // +0x1c
    int steps;               // +0x20
    int step;                // +0x24
    char pad28[0x18];
};
// GLOBAL: SPEL 0x4a7548
extern OverText game_over_text;
// GLOBAL: SPEL 0x4a7588
extern OverText press_key_text;

static void exit_text(OverText *t)
{
    if (!t->ready)
        fatal_error("%s (%d) Text not initted yet!", "C:\\work\\A2racII\\Game\\ev_g_ovr.cpp", 441);
    t->surface->Release();
    t->f04 = 0;
    t->ready = 0;
}

// GLOBAL: SPEL 0x49e72c
extern int display_width;
// GLOBAL: SPEL 0x49b018
extern int angle_mask;
// GLOBAL: SPEL 0x4ea418
extern float *sin_table;
// GLOBAL: SPEL 0x4ea4b4
extern float *cos_table;
inline float sine(int angle) { return sin_table[angle & angle_mask]; }
inline float cosine(int angle) { return cos_table[angle & angle_mask]; }
// FUNCTION: SPEL 0x4697c0
int blit_surface(void *from, int to, int sx, int sy, int sw, int sh, int x, int y, int x2, int y2, int mode);

#pragma auto_inline(off)
// A text whose lines come in from the left and the right by turns; 1 when it is there or gone.
// FUNCTION: SPEL 0x415e80
int draw_over_text(OverText *t)
{
    if (!t->ready)
        fatal_error("%s (%d) Text structure not initted yet!", "C:\\work\\A2racII\\Game\\ev_g_ovr.cpp", 316);
    if (t->f04) {
        int x = (display_width - t->width) / 2;
        int y = t->y;
        if (t->step == t->steps - 1 && !t->leaves) {
            blit_surface(t->surface, t->target, 0, 0, t->width, t->height, x, y, x + t->width, y + t->height, 8);
            return 1;
        }
        int angle = 1024 / t->steps * t->step;
        for (int i = 0; i < t->height; i++) {
            int left;
            if (i & 1) {
                int start = -t->width;
                left = (int)(sine(angle) * (x - start)) + start;
            } else
                left = display_width - (int)(sine(angle) * (display_width - x));
            int width = t->width;
            if (left + width > 0 && left < display_width) {
                int from = 0;
                if (left < 0) {
                    from = -left;
                    width = left + width;
                    left = 0;
                } else if (left + width > display_width)
                    width = display_width - left;
                blit_surface(t->surface, t->target, from, i, from + width, i + 1, left, y + i, left + width, y + i + 1, 8);
            }
        }
        if (!t->leaves) {
            t->step++;
            if (t->step >= t->steps) {
                t->step = t->steps - 1;
                return 1;
            }
        } else {
            t->step--;
            if (t->step < 0) {
                t->step = 0;
                return 1;
            }
        }
    }
    return 0;
}

// GLOBAL: SPEL 0x4d9e30
extern int player_damage;
// The camera goes round the car.
// GLOBAL: SPEL 0x4a74fc
extern float over_radius;
// GLOBAL: SPEL 0x4a7504
extern int over_angle;
// GLOBAL: SPEL 0x4a7508
extern int over_turn;
// GLOBAL: SPEL 0x4a7510
extern float over_height;
// GLOBAL: SPEL 0x4867a8
extern int over_time;
// GLOBAL: SPEL 0x4a7090
extern int path_camera;
struct Camera {
    // FUNCTION: SPEL 0x447770
    void set_position_offset(D3DVECTOR offset);
    char pad[0x160];
};
// GLOBAL: SPEL 0x4e66a0
extern T_ARRAY<Camera> cameras;
// FUNCTION: SPEL 0x466910
int is_key_down(int key);
// FUNCTION: SPEL 0x4159a0
void smoke_from_car();

inline void show_text(OverText *t)
{
    if (!t->ready)
        fatal_error("%s (%d) Text structure not initted yet!", "C:\\work\\A2racII\\Game\\ev_g_ovr.cpp", 180);
    t->f04 = 1;
}

// FUNCTION: SPEL 0x4162e0
int game_over_tick()
{
    if (player_damage >= 99)
        smoke_from_car();
    D3DVECTOR offset;
    offset.x = cosine(over_angle) * over_radius;
    offset.y = over_height;
    offset.z = sine(over_angle) * over_radius;
    cameras[path_camera].set_position_offset(offset);
    over_angle += over_turn;
    int there = draw_over_text(&game_over_text);
    if (draw_over_text(&press_key_text))
        game_over_text.leaves = 1;
    if (there)
        show_text(&press_key_text);
    if (over_time == -1)
        over_time = GetTickCount();
    if (GetTickCount() - over_time < 1000)
        return 0;
    if (is_key_down(27) || is_key_down(13) || is_key_down(' '))
        return 1;
    return 0;
}

// FUNCTION: SPEL 0x416440
void game_over_end()
{
    exit_text(&game_over_text);
    exit_text(&press_key_text);
    set_game_mode(4);
}
