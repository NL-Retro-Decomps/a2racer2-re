// gfx_3dft.cpp: texts of 3D letters that fly in, hold still and leave. The names of the array and its
// type are in its strings; the functions' and the fields' are ours.
#include <stdlib.h>
#include "spel.h"

struct Vec3 {
    float x, y, z;
};

// One letter. An effect changes it over a number of steps.
struct t_3d_effect_object {
    Vec3 to;            // +0x00
    Vec3 from;          // +0x0c
    char pad18[0xc];
    int height;              // +0x24 the bounce
    int angle;               // +0x28
    int letter;              // +0x2c its place in the text
    int object;              // +0x30
    int steps;               // +0x34
    int style;               // +0x38 index into effect_styles
    int stage;               // +0x3c
    int step;                // +0x40
};
struct EffectStyle {
    int count;
    int effects[10];
};
struct EffectKind {
    void (*begin)(int object);
    int (*tick)(int object);
};
// GLOBAL: SPEL 0x486ae0
extern EffectStyle effect_styles[];
// GLOBAL: SPEL 0x486ab8
extern EffectKind effect_kinds[];
// GLOBAL: SPEL 0x4a7c48
extern int font3d_anim;
// GLOBAL: SPEL 0x4a7c4c
extern int font3d_ready;
// GLOBAL: SPEL 0x49b018
extern int angle_mask;
// GLOBAL: SPEL 0x4ea418
extern float *sin_table;
// FUNCTION: SPEL 0x42b310
int get_anim_name_index(const char *name);
// FUNCTION: SPEL 0x457060
void free_object3d(int i);
// FUNCTION: SPEL 0x458fd0
int move_object3d(int object);

// GLOBAL: SPEL 0x4a7c00
T_ARRAY<t_3d_effect_object> letters("g_3d_effect_object", "t_3d_effect_object");
// SYNTHETIC: SPEL 0x417010
// $E1
// SYNTHETIC: SPEL 0x4170e0
// $E2
// SYNTHETIC: SPEL 0x418200
// ?get_new@?$T_ARRAY@Ut_3d_effect_object@@@@QAEHXZ

// FUNCTION: SPEL 0x417720
void init_text3d()
{
    letters.init(30);
    font3d_anim = get_anim_name_index("FONT3D_ANIM");
    font3d_ready = 1;
}

// FUNCTION: SPEL 0x417810
void exit_text3d()
{
    letters.exit();
}

#pragma auto_inline(off)
inline float sine(int angle) { return sin_table[angle & angle_mask]; }
inline C3dObject &object3d(int i) { return d3d_objects.data[i]; }
inline t_3d_effect_object &letter(int e) { return letters.data[e]; }
inline t_3d_effect_object &effect_of(int object) { return letters.data[d3d_objects.data[object].effect]; }

// FUNCTION: SPEL 0x4179e0
void next_effect(int object)
{
    int e = d3d_objects.data[object].effect;
    if (++letter(e).stage >= effect_styles[letters.data[e].style].count) {
        letters.used[d3d_objects.data[object].effect] = 0;
        free_object3d(object);
        return;
    }
    int kind = effect_styles[letters.data[e].style].effects[letters.data[e].stage];
    if (effect_kinds[kind].begin)
        effect_kinds[kind].begin(object);
    d3d_objects.data[object].tick = effect_kinds[kind].tick;
}

// FUNCTION: SPEL 0x417a90
void bounce_begin(int object)
{
    int e = d3d_objects.data[object].effect;
    int angle = letters.data[e].letter * 75;
    if (angle > 2047)
        angle -= 2047;
    letters.data[e].height = 80;
    letters.data[e].angle = angle;
    letter(e).steps = (int)(3.0f / game_timer.get_dt());
    letters.data[e].step = 0;
}

// FUNCTION: SPEL 0x417b20
int bounce_tick(int object)
{
    int e = d3d_objects.data[object].effect;
    letters.data[e].angle += 4096 / letters.data[e].steps;
    if (letters.data[e].angle >= 2047)
        letters.data[e].angle = 0;
    D3DVECTOR pos = *(D3DVECTOR *)&letters.data[e].from;
    if (letters.data[e].height > 25) {
        int d = 60 / letters.data[e].steps;
        if (d <= 0)
            d = 1;
        letters.data[e].height -= d;
    }
    d3d_objects.data[object].pos.y = pos.y + sine(letters.data[e].angle) * letters.data[e].height;
    if (++letter(e).step >= letters.data[e].steps)
        next_effect(object);
    return 1;
}

// FUNCTION: SPEL 0x417c30
void scatter_begin(int object)
{
    int e = d3d_objects.data[object].effect;
    D3DVECTOR to = *(D3DVECTOR *)&letters.data[e].to;
    D3DVECTOR pos = d3d_objects.data[object].pos;
    D3DVECTOR d = pos - to;
    d3d_objects.data[object].velocity.x = d.x * 0.2f;
    d3d_objects.data[object].velocity.z = d.z * 0.2f;
    d3d_objects.data[object].velocity.y = 15.0f;
    object3d(object).spin.x = rand() % 200;
    object3d(object).spin.y = rand() % 200;
    object3d(object).spin.z = rand() % 200;
    letters.data[e].steps = 25;
}

// FUNCTION: SPEL 0x417d50
int move_tick(int object)
{
    move_object3d(object);
    if (--effect_of(object).steps == 0)
        next_effect(object);
    return 1;
}

// FUNCTION: SPEL 0x417da0
void leave_begin(int object)
{
    int e = d3d_objects.data[object].effect;
    D3DVECTOR pos = d3d_objects.data[object].pos;
    D3DVECTOR car = d3d_objects.data[vehicles.data[player_object].d3d].pos;
    letter(e).steps = (int)(0.8f / game_timer.get_dt());
    D3DVECTOR d = pos - car;
    d3d_objects.data[object].velocity.x = d.x * -0.9f / letters.data[e].steps;
    d3d_objects.data[object].velocity.z = d.z * -0.9f / letters.data[e].steps;
    d3d_objects.data[object].velocity.y = 0.0f;
    d3d_objects.data[object].spin.x = 4096 / letters.data[e].steps;
}

// FUNCTION: SPEL 0x417ec0
void hold_begin(int object)
{
    effect_of(object).steps = (int)(0.2f / game_timer.get_dt());
}

// FUNCTION: SPEL 0x417f10
int hold_tick(int object)
{
    if (--effect_of(object).steps == 0)
        next_effect(object);
    return 1;
}
