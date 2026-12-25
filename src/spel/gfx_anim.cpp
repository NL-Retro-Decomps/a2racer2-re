// gfx_anim.cpp: the counter of the animated textures, and what picks a track's look. The file's
// name is not known; this one and the functions' names are ours.
#include "spel.h"

struct LVertex {
    D3DVECTOR pos;           // +0x00
    int reserved;            // +0x0c
    unsigned color;          // +0x10
    unsigned specular;       // +0x14
    float tu, tv;            // +0x18
};
// GLOBAL: SPEL 0x4aa850
extern int anim_frames;
// GLOBAL: SPEL 0x4aa854
extern int anim_frame;
// GLOBAL: SPEL 0x4aa858
extern int anim_texture;
// GLOBAL: SPEL 0x4a7d88
extern int sfx_texture;

// FUNCTION: SPEL 0x420760
int get_config_489629();
// FUNCTION: SPEL 0x419870
void draw_results(int focus);
// FUNCTION: SPEL 0x4194e0
void draw_city_results(int focus);
// FUNCTION: SPEL 0x41ad40
void init_flag();
// FUNCTION: SPEL 0x42b220
int get_texture(const char *name);

// FUNCTION: SPEL 0x419ad0
void draw_background()
{
    int n = get_config_489629();
    if (tracks[etappe].city == 0)
        draw_results(n);
    else
        draw_city_results(n);
}

// SYNTHETIC: SPEL 0x41ab90
// $E10
// GLOBAL: SPEL 0x4a7dd0
struct FlagStrip {
    LVertex vertices[34];
};
FlagStrip anim_vertices[10];

// FUNCTION: SPEL 0x41abc0
void anim_tick(int texture)
{
    anim_frames = (int)(2.0f / game_timer.get_dt());
    if (anim_frame >= anim_frames)
        anim_frame = 0;
    anim_texture = texture;
}

// The picture of the finish flag: where it is on its texture, and how big.
// GLOBAL: SPEL 0x47f660
extern const float flag_u;
// GLOBAL: SPEL 0x47f66c
extern const float flag_v;
// GLOBAL: SPEL 0x47f670
extern const float flag_width;
// GLOBAL: SPEL 0x47f674
extern const float flag_height;

// The finish flag: ten strips of 17 by 2 corners.
// FUNCTION: SPEL 0x41ad40
void init_flag()
{
    for (int r = 0; r < 10; r++)
        for (int c = 0; c < 17; c++) {
            anim_vertices[r].vertices[c * 2].pos.x = c * 12.5f - 100.0f;
            anim_vertices[r].vertices[c * 2].pos.y = r * 15.0f - 75.0f;
            anim_vertices[r].vertices[c * 2].pos.z = 100.0f;
            anim_vertices[r].vertices[c * 2].color = 0xffffffff;
            anim_vertices[r].vertices[c * 2].specular = 0;
            anim_vertices[r].vertices[c * 2].tu = c * flag_width * 0.0625f + flag_u;
            anim_vertices[r].vertices[c * 2].tv = flag_v - r * flag_height * 0.1f;
            anim_vertices[r].vertices[c * 2 + 1].pos.x = c * 12.5f - 100.0f;
            anim_vertices[r].vertices[c * 2 + 1].pos.y = (r + 1) * 15.0f - 75.0f;
            anim_vertices[r].vertices[c * 2 + 1].pos.z = 100.0f;
            anim_vertices[r].vertices[c * 2 + 1].color = 0xffffffff;
            anim_vertices[r].vertices[c * 2 + 1].specular = 0;
            anim_vertices[r].vertices[c * 2 + 1].tu = c * flag_width * 0.0625f + flag_u;
            anim_vertices[r].vertices[c * 2 + 1].tv = flag_v - (r + 1) * flag_height * 0.1f;
        }
}

// FUNCTION: SPEL 0x41aea0
void init_anim_tick()
{
    init_flag();
    anim_frames = (int)(2.0f / game_timer.get_dt());
    anim_frame = 0;
    anim_texture = 0;
    sfx_texture = get_texture("S_SFX.PCX");
}

// GLOBAL: SPEL 0x49b018
extern int angle_mask;
// GLOBAL: SPEL 0x4ea418
extern float *sin_table;

inline float flag_wave(int angle) { return sin_table[angle & angle_mask] * 10.0f; }
inline unsigned flag_shade(float wave)
{
    int light = 256 - (int)((wave + 10.0f) * 6.4f);
    if (light < 128)
        light = 128;
    if (light > 255)
        light = 255;
    return (100 << 24) | (light << 16) | (light << 8) | light;
}

// Waves the finish flag: every point moves on a sine, and is darker the further it is from the front.
// FUNCTION: SPEL 0x41ac00
void wave_flag()
{
    for (int r = 0; r < 10; r++)
        for (int c = 0; c < 17; c++) {
            int phase = 4096 / anim_frames * anim_frame;
            float wave = flag_wave(phase + r * 64 + c * 128);
            unsigned shade = flag_shade(wave);
            anim_vertices[r].vertices[c * 2].pos.z = wave + 100.0f;
            anim_vertices[r].vertices[c * 2].color = shade;
            wave = flag_wave(phase + (r + 1) * 64 + c * 128);
            shade = flag_shade(wave);
            anim_vertices[r].vertices[c * 2 + 1].pos.z = wave + 100.0f;
            anim_vertices[r].vertices[c * 2 + 1].color = shade;
        }
}
