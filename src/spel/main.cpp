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

extern "C" int __cdecl sprintf(char *to, const char *fmt, ...);
// FUNCTION: SPEL 0x424e30
void start_game();
// FUNCTION: SPEL 0x424a70
void handle_game();
// FUNCTION: SPEL 0x425470
void fps_frame();
// FUNCTION: SPEL 0x425480
int fps_end();
// FUNCTION: SPEL 0x431540
int my_handle_win_msg();
// FUNCTION: SPEL 0x466910
int is_key_down(int key);
// FUNCTION: SPEL 0x46fbc0
void save_bmp(int focus, const char *name);
// FUNCTION: SPEL 0x421af0
void exit_game();
// FUNCTION: SPEL 0x457320
void exit_objects3d();
// FUNCTION: SPEL 0x44cc80
void exit_d3dlib();
// FUNCTION: SPEL 0x4211c0
void exit_2d();
// GLOBAL: SPEL 0x4dcab4
extern int nr_screenshots;

// Ctrl-Q stops the game at once; Ctrl-F10 saves the screen.
// FUNCTION: SPEL 0x431710
int __stdcall WinMain(void *instance, void *previous, char *arguments, int show)
{
    try {
        init_main(instance, show);
        trace("'init_main' completed.\n");
        trace("Calling 'start_game'");
        start_game();
        trace("Entering main loop\n");
        while (flag_4d9a78) {
            trace("Calling 'handle_game'\n");
            handle_game();
            trace("Calling 'handle_framecount_timing'\n");
            fps_frame();
            trace("Calling 'my_handle_win_msg'\n");
            if (my_handle_win_msg())
                break;
            if (is_key_down(0x11) && is_key_down('Q'))
                fatal_error("%s(%d) : (winmain) - Emergency exit, CTRL-Q pressed.\n", "C:\\work\\A2racII\\Game\\Main.cpp", 220);
            if (is_key_down(0x11) && is_key_down(0x79)) {
                char name[20];
                sprintf(name, "lvl%2.2d_%2.2d.bmp", etappe, nr_screenshots);
                save_bmp(1, name);
                nr_screenshots++;
            }
        }
        trace("Exiting main loop");
        trace("Calling 'exit main'\n");
        fps_end();
        trace("Exiting game\n");
        exit_game();
        trace("Exiting race engine lib\n");
        trace("Exiting objects\n");
        exit_objects3d();
        trace("Exiting 3d lib\n");
        exit_d3dlib();
        trace("Exiting 2d skelet\n");
        exit_2d();
        trace("Ready\n");
    } catch (...) {
        fatal_error("Unhandled exception!");
    }
    return 0;
}
