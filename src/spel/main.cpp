// main.cpp: the start of the program. The file is named by its __FILE__; "Calling '...'" gives some
// of the names, the others are ours.
#include "spel.h"

// Built so that the functions are called, not taken in as /Ob2 would.
#pragma auto_inline(off)

// FUNCTION: SPEL 0x4209b0
void read_config(const char *file);
// FUNCTION: SPEL 0x420750
int get_config_489635();
// FUNCTION: SPEL 0x420760
int get_config_489629();
// FUNCTION: SPEL 0x464c80
void set_4eac10(int a, int b);
// FUNCTION: SPEL 0x431d60
void fn_431d60();
// FUNCTION: SPEL 0x421b40
void write_not_finished();
// FUNCTION: SPEL 0x421fd0
void fn_421fd0();
// FUNCTION: SPEL 0x420fe0
void init_2d(void *instance, int show);
// FUNCTION: SPEL 0x44c7b0
void init_3d(int device, int a, int b, int zbuffer);
// FUNCTION: SPEL 0x41c1f0
void init_progress();
// FUNCTION: SPEL 0x423d20
void init_game();
// FUNCTION: SPEL 0x41c410
void progress_step();
// FUNCTION: SPEL 0x41c2b0
void end_progress_bar();
// FUNCTION: SPEL 0x425450
void fps_begin();

// FUNCTION: SPEL 0x431610
void init_main(void *instance, int show)
{
    read_config("raser.ini");
    if (get_config_489635())
        set_4eac10(0, 1);
    else
        set_4eac10(0, 0);
    fn_431d60();
    write_not_finished();
    fn_421fd0();
    trace("Initing 2d skelet\n");
    init_2d(instance, show);
    switch (get_config_489629()) {
    case 1:
        init_3d(1, 10, 10, 0x1000);
        break;
    case 2:
        init_3d(2, 10, 10, 0x1000);
        break;
    default:
        fatal_error("%s(%d) - (init_main) - Illegal renderfocus.\n", "C:\\work\\A2racII\\Game\\Main.cpp", 131);
    }
    init_progress();
    trace("Initing game\n");
    init_game();
    trace("Initing game timer.\n");
    game_timer.init();
    trace("Calling 'handle_progress_bar'");
    progress_step();
    trace("Calling 'end_progress_bar'");
    end_progress_bar();
    trace("Calling 'start_framecount_timing'");
    fps_begin();
}
