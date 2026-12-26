// gfx_pbar.cpp: the bar that shows how far the loading is. The file is named by its __FILE__; the
// functions' names are ours.
#include "spel.h"

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *to, const char *fmt, ...);
struct ScreenItem {
    int anim;
    int x;
    int y;
};
struct Sprite {
    int f00;
    int surface;             // +0x04
    int width;               // +0x08
    int height;              // +0x0c
    char pad10[0x10];
};
// GLOBAL: SPEL 0x488510
extern ScreenItem screen_items[2][84];
// GLOBAL: SPEL 0x4eff90
extern Sprite *track_data;
// GLOBAL: SPEL 0x4d9a70
extern int lores;
// GLOBAL: SPEL 0x4eabdc
extern int front_buffer;
// GLOBAL: SPEL 0x4ac988
extern int progress_on;
// GLOBAL: SPEL 0x4ac98c
extern int progress_calculate;
// GLOBAL: SPEL 0x4ab9e0
extern int progress_start;
// GLOBAL: SPEL 0x4ab9e4
extern int progress_calls;
// GLOBAL: SPEL 0x4aaa40
extern int progress_times[1000];
// GLOBAL: SPEL 0x4ab9e8
extern int progress_percents[1000];
// FUNCTION: SPEL 0x46a960
void open_ini(const char *name);
// FUNCTION: SPEL 0x46aad0
int read_ini_value_setting(const char *section, const char *name);
// FUNCTION: SPEL 0x46aa70
void write_ini_value_setting(const char *section, const char *name, int value);
// GLOBAL: SPEL 0x4fd408
extern unsigned long (__stdcall *get_milliseconds)();
// FUNCTION: SPEL 0x41bf70
int anim_frame_index(const char *file, int line, int anim, int frame);
// FUNCTION: SPEL 0x41bde0
void fn_41bde0(int a, int b);
// FUNCTION: SPEL 0x4697c0
int blit_surface(int from, int to, int sx, int sy, int sw, int sh, int x, int y, int x2, int y2, int mode);
// FUNCTION: SPEL 0x464ef0
int flip();

// FUNCTION: SPEL 0x41c1f0
void init_progress()
{
    progress_on = 1;
    progress_start = GetTickCount();
    progress_calls = 0;
    open_ini("raser.ini");
    progress_calculate = read_ini_value_setting("PROGRESS", "CALCULATE");
    int count = read_ini_value_setting("PROGRESS", "COUNT");
    if (count < 0 || count > 1000)
        fatal_error("%s (%d) nr_percents read incorrect: %d!", "C:\\work\\A2racII\\Game\\gfx_pbar.cpp", 67, count);
    for (int i = 0; i < count; i++) {
        char name[64];
        wsprintfA(name, "percent%d", i);
        progress_percents[i] = read_ini_value_setting("PROGRESS", name);
    }
}

inline void write_percents()
{
    open_ini("raser.ini");
    write_ini_value_setting("PROGRESS", "COUNT", progress_calls);
    if (progress_calls < 0 || progress_calls > 1000)
        fatal_error("%s (%d) g_nr_times_called incorrect: %d!", "C:\\work\\A2racII\\Game\\gfx_pbar.cpp", 103, progress_calls);
    for (int i = 0; i < progress_calls; i++) {
        char name[64];
        wsprintfA(name, "percent%d", i);
        write_ini_value_setting("PROGRESS", name, progress_percents[i]);
    }
}

// Ends the loading. When it was timed, the times become the percentages for the next one.
// FUNCTION: SPEL 0x41c2b0
void exit_progress()
{
    if (!progress_on)
        fatal_error("%s (%d) Progress clock wasn't initted!", "C:\\work\\A2racII\\Game\\gfx_pbar.cpp", 157);
    if (progress_calculate) {
        if (progress_calls < 0 || progress_calls > 1000)
            fatal_error("%s (%d) g_nr_times_called incorrect: %d!", "C:\\work\\A2racII\\Game\\gfx_pbar.cpp", 168, progress_calls);
        int total = get_milliseconds() - progress_start;
        for (int i = 0; i < progress_calls; i++) {
            int percent = progress_times[i] * (100.0 / total);
            if (percent < 0)
                percent = 0;
            if (percent > 100)
                percent = 100;
            progress_percents[i] = percent;
        }
        write_percents();
    }
    progress_on = 0;
}

#pragma auto_inline(off)
// FUNCTION: SPEL 0x41c4c0
void draw_progress(int percent)
{
    int index;
    int from;
    int width;
    int height;
    int w;
    int x;
    int y;
    x = screen_items[!lores][14].x;
    y = screen_items[!lores][14].y;
    index = anim_frame_index("C:\\work\\A2racII\\Game\\gfx_pbar.cpp", 278, screen_items[!lores][14].anim, 0);
    from = track_data[index].surface;
    width = track_data[index].width;
    height = track_data[index].height;
    w = width * percent / 100;
    if (w <= 1)
        w = 2;
    if (w > width)
        w = width;
    fn_41bde0(1, etappe);
    if (percent > 0)
        blit_surface(from, front_buffer, 0, 0, w, height - 1, x, y, w + x, y + height - 1, 0);
    flip();
}

// FUNCTION: SPEL 0x41c410
void progress_step()
{
    if (progress_calculate) {
        if (progress_calls < 0 || progress_calls >= 1000)
            fatal_error("%s (%d) g_nr_times_called incorrect: %d!", "C:\\work\\A2racII\\Game\\gfx_pbar.cpp", 222, progress_calls);
        progress_times[progress_calls] = GetTickCount() - progress_start;
    } else {
        if (progress_calls < 0 || progress_calls >= 1000)
            fatal_error("%s (%d) g_nr_times_called incorrect: %d!", "C:\\work\\A2racII\\Game\\gfx_pbar.cpp", 237, progress_calls);
        int percent = progress_percents[progress_calls];
        if (percent < 0)
            percent = 0;
        if (percent > 100)
            percent = 100;
        draw_progress(percent);
    }
    progress_calls++;
}
