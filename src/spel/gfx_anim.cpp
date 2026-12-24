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
void fn_419870(int n);
// FUNCTION: SPEL 0x4194e0
void fn_4194e0(int n);
// FUNCTION: SPEL 0x41ad40
void fn_41ad40();
// FUNCTION: SPEL 0x42b220
int get_texture(const char *name);

// FUNCTION: SPEL 0x419ad0
void draw_background()
{
    int n = get_config_489629();
    if (tracks[etappe].city == 0)
        fn_419870(n);
    else
        fn_4194e0(n);
}

// SYNTHETIC: SPEL 0x41ab90
// $E1
// GLOBAL: SPEL 0x4a7dd0
LVertex anim_vertices[10][34];

// FUNCTION: SPEL 0x41abc0
void anim_tick(int texture)
{
    anim_frames = (int)(2.0f / game_timer.get_dt());
    if (anim_frame >= anim_frames)
        anim_frame = 0;
    anim_texture = texture;
}

// FUNCTION: SPEL 0x41aea0
void init_anim_tick()
{
    fn_41ad40();
    anim_frames = (int)(2.0f / game_timer.get_dt());
    anim_frame = 0;
    anim_texture = 0;
    sfx_texture = get_texture("S_SFX.PCX");
}
