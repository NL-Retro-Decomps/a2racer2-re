// gm_body.cpp: the end of the race program, and four settings. The file is named by its __FILE__;
// the names are ours.
#include "com.h"

// GLOBAL: SPEL 0x4895b0
extern int config_4895b0;
// GLOBAL: SPEL 0x489631
extern int config_489631;
// GLOBAL: SPEL 0x489635
extern int config_489635;
// GLOBAL: SPEL 0x489629
extern int config_489629;
// GLOBAL: SPEL 0x4895f9
extern int sound_on;
// GLOBAL: SPEL 0x4d9a80
extern int no_sky;
// GLOBAL: SPEL 0x4eabd8
extern IDirectDrawSurface_ *back_buffer;

// FUNCTION: SPEL 0x467200
void stop_all_sounds();
// FUNCTION: SPEL 0x465b90
void fn_465b90(int a, int b);
// FUNCTION: SPEL 0x464ef0
void flip();
// FUNCTION: SPEL 0x46daf0
void exit_fileio();
// FUNCTION: SPEL 0x467480
void exit_sound();
// FUNCTION: SPEL 0x464d40
void exit_xvga();

// FUNCTION: SPEL 0x420730
int get_config_4895b0()
{
    return config_4895b0;
}

// FUNCTION: SPEL 0x420740
int get_config_489631()
{
    return config_489631;
}

// FUNCTION: SPEL 0x420750
int get_config_489635()
{
    return config_489635;
}

// FUNCTION: SPEL 0x420760
int get_config_489629()
{
    return config_489629;
}

// FUNCTION: SPEL 0x4211c0
void exit_2d()
{
    if (sound_on) {
        trace("Stopping all sounds\n");
        stop_all_sounds();
    }
    trace("Clear screen on exit\n");
    if (!back_buffer->IsLost()) {
        fn_465b90(config_489629, 0);
        flip();
        fn_465b90(config_489629, 0);
        flip();
    }
    trace("Exit fileio\n");
    exit_fileio();
    trace("Exit sound lib\n");
    exit_sound();
    trace("Exit xvga lib\n");
    exit_xvga();
}
