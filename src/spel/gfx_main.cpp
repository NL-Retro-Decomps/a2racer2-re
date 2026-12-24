// gfx_main.cpp: surfaces and animations. The file is named by its __FILE__; the functions' names
// are ours.
#include "spel.h"

// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);
// GLOBAL: SPEL 0x4d9a70
extern int lores;
// GLOBAL: SPEL 0x4eabd8
extern void *back_buffer;
// GLOBAL: SPEL 0x4eabdc
extern void *front_buffer;
// GLOBAL: SPEL 0x4eabc0
extern void *third_surface;
// GLOBAL: SPEL 0x4a0cb8
extern int track_count;
struct AnimFrame {
    int f00;
    int index;               // +0x04
};
struct Anim {
    char pad00[8];
    AnimFrame *frames;       // +0x08
};
// GLOBAL: SPEL 0x4efc64
extern Anim *anims;

// FUNCTION: SPEL 0x431900
int init_anims(int n);
// FUNCTION: SPEL 0x431970
int load_anims_lores();
// FUNCTION: SPEL 0x431a60
int load_anims_hires();
// FUNCTION: SPEL 0x431a10
int free_anims_lores();
// FUNCTION: SPEL 0x431b00
int free_anims_hires();
// FUNCTION: SPEL 0x41a8a0
int fn_41a8a0();

// FUNCTION: SPEL 0x41bd10
void *get_surface(int focus)
{
    switch (focus) {
    case 0:
        return back_buffer;
    case 1:
        return front_buffer;
    case 2:
        return third_surface;
    default:
        fatal_error("%s (%d) Unknown surface : focus=%d!\n", "C:\\work\\A2racII\\Game\\gfx_main.cpp", 239, focus);
        return 0;
    }
}

// FUNCTION: SPEL 0x41bd50
int load_anims()
{
    if (lores) {
        trace("\tLoading anims for 8 bit mode\n");
        init_anims(2);
        return load_anims_lores();
    } else {
        trace("\tLoading anims for 16 bit mode\n");
        init_anims(2);
        return load_anims_hires();
    }
}

// FUNCTION: SPEL 0x41bda0
int free_anims()
{
    if (lores) {
        trace("Freeing anims for 8 bit mode\n");
        return free_anims_lores();
    } else {
        trace("Freeing anims for 16 bit mode\n");
        return free_anims_hires();
    }
}

// FUNCTION: SPEL 0x41bdd0
int fn_41bdd0()
{
    return fn_41a8a0();
}

// FUNCTION: SPEL 0x41bf70
int anim_frame_index(const char *file, int line, int anim, int frame)
{
    int index = anims[anim].frames[frame].index;
    if (index < 0 || index > track_count)
        fatal_error("%s(%d), (Anim: %d, Frame:%d ) : Illegal index %d\n", file, line, anim, frame, index);
    return index;
}
