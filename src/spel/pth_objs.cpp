// pth_objs.cpp: the smoke emitter and the objects that follow a path. The file's name is not known
// (pth_main.cpp follows); this one and the functions' names are ours.
#include "spel.h"

// Built so that the functions are called, not taken in as /Ob2 would.
#pragma auto_inline(off)

struct Emitter {
    char pad00[0x78];
    int f78;                 // +0x78
    char pad7c[0x58];
    float matrix[16];        // +0xd4
    char pad114[8];
};
struct Matrix {
    float m[16];
};
struct PathObject {
    char pad00[0x10];
    int object;              // +0x10 index into the vehicles, -1 for none
};
// GLOBAL: SPEL 0x4d9af4
extern int particles_on;
// GLOBAL: SPEL 0x4e0460
extern Emitter emitters[1];

// FUNCTION: SPEL 0x431fb0
void fn_431fb0();
// FUNCTION: SPEL 0x432000
void clear_emitter(Emitter *e);
// FUNCTION: SPEL 0x4328b0
void fn_4328b0(Emitter *e);
// FUNCTION: SPEL 0x4142b0
void change_active_camera(int camera);
// FUNCTION: SPEL 0x43f950
void free_object(int object);
// FUNCTION: SPEL 0x428a70
void stop_object_sound(int object);
// FUNCTION: SPEL 0x441700
void fn_441700(int object);
// FUNCTION: SPEL 0x432130
int start_emitter(Emitter *e);

// FUNCTION: SPEL 0x431f10
void fn_431f10()
{
}

// FUNCTION: SPEL 0x431f20
void init_emitters()
{
    if (particles_on) {
        fn_431fb0();
        for (int i = 0; i < 1; i++)
            start_emitter(&emitters[i]);
        fn_4328b0(emitters);
    }
}

// FUNCTION: SPEL 0x432130
int start_emitter(Emitter *e)
{
    clear_emitter(e);
    e->f78 = 0;
    return 1;
}

// FUNCTION: SPEL 0x432590
void set_emitter_matrix(Emitter *e, const Matrix *m)
{
    if (e)
        *(Matrix *)e->matrix = *m;
}

// FUNCTION: SPEL 0x432a70
void camera_0()
{
    change_active_camera(0);
}

// FUNCTION: SPEL 0x432d80
void end_siren_path(PathObject *p)
{
    siren(p->object, 0);
    if (p->object != -1)
        free_object(p->object);
}

// FUNCTION: SPEL 0x433380
void end_sound_path(PathObject *p)
{
    if (p->object != -1) {
        stop_object_sound(p->object);
        fn_441700(p->object);
        free_object(p->object);
    }
}

// FUNCTION: SPEL 0x434140
int path_true()
{
    return 1;
}

// FUNCTION: SPEL 0x434640
void end_path(PathObject *p)
{
    if (p->object != -1) {
        stop_object_sound(p->object);
        free_object(p->object);
    }
}

// FUNCTION: SPEL 0x4348d0
void end_quiet_path(PathObject *p)
{
    if (p->object != -1)
        free_object(p->object);
}
