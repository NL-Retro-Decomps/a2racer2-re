// gfx_main.cpp: surfaces and animations. The file is named by its __FILE__; the functions' names
// are ours.
#include <string.h>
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

// Where the parts of the game screen stand: anim, x and y, for the high and the low resolution.
struct ScreenItem {
    int anim;
    int x;
    int y;
};
// GLOBAL: SPEL 0x488510
extern ScreenItem screen_items[2][84];
// GLOBAL: SPEL 0x4d9a6c
extern int display_size;
struct Font {
    char pad00[0x68];
    struct FontInfo *info;   // +0x68
    char pad6c[0x28];
};
struct FontInfo {
    char pad00[0x30c];
    AnimFrame *letters;      // +0x30c
};
struct LetterSize {
    char pad00[8];
    int height;              // +0x08
};
// GLOBAL: SPEL 0x4ead08
extern Font *current_font;
// FUNCTION: SPEL 0x469fb0
void set_font(Font *font);
// FUNCTION: SPEL 0x46a900
int text_width(const char *text);
// FUNCTION: SPEL 0x46a270
int print_text(int x, int y, int focus, const char *fmt, ...);
// FUNCTION: SPEL 0x468db0
int clip_blit(int focus, int index, int x, int y, int mode);
// FUNCTION: SPEL 0x4707f0
extern "C" int __cdecl vsprintf(char *to, const char *fmt, char *args);

// FUNCTION: SPEL 0x41bfc0
void draw_2d_text(int focus, int item, Font *font, int centred, const char *fmt, ...)
{
    char text[400];
    if (item < 0 || item > 84)
        fatal_error("%s (%d) (draw_2d_text) illegal info index", "C:\\work\\A2racII\\Game\\gfx_main.cpp", 455);
    if (focus <= 0 || focus > 2)
        fatal_error("%s (%d) (draw_2d_text) illegal focus", "C:\\work\\A2racII\\Game\\gfx_main.cpp", 466);
    int x = screen_items[!lores][item].x;
    int y = screen_items[!lores][item].y;
    if (display_size == 1 && lores)
        x += 320;
    vsprintf(text, fmt, (char *)(&fmt + 1));
    set_font(font);
    if (!centred)
        print_text(focus, x, y, text);
    else {
        int height = ((LetterSize *)current_font->info->letters)->height;
        int width = text_width(text);
        print_text(focus, x - width / 2, y - height / 2, text);
    }
}

// FUNCTION: SPEL 0x41c0f0
void draw_2d_item(int focus, int item, int frame, int solid, int dx, int dy)
{
    if (item < 0 || item > 84)
        fatal_error("(draw_2d_item) illegal info index");
    if (focus <= 0 || focus > 2)
        fatal_error("(draw_2d_item) illegal focus");
    int anim = screen_items[!lores][item].anim;
    int x = screen_items[!lores][item].x + dx;
    int y = screen_items[!lores][item].y + dy;
    if (display_size == 1 && lores)
        x += 320;
    if (frame >= *(int *)&anims[anim])
        fatal_error("(draw_2d_item) Frame(%d) is not in the anim (%d)", frame, anim);
    int index = anims[anim].frames[frame].index;
    if (solid)
        clip_blit(focus, index, x, y, 1);
    else
        clip_blit(focus, index, x, y, 3);
}

// FUNCTION: SPEL 0x418290
int check_font(int font);
// FUNCTION: SPEL 0x4182c0
int check_resolution(int resolution);
// GLOBAL: SPEL 0x486d08
extern Font fonts[2][17];
// GLOBAL: SPEL 0x4a7c50
extern int font_resolution;
// GLOBAL: SPEL 0x4dcaa0
extern int lap_time_new;
// GLOBAL: SPEL 0x4dca98
extern int lap_time_difference;
// GLOBAL: SPEL 0x4a7d80
extern unsigned long lap_time_shown;
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

// The difference with the last time, for two seconds, blinking.
// FUNCTION: SPEL 0x41a780
void draw_time_difference(int focus)
{
    if (lap_time_new) {
        lap_time_shown = GetTickCount();
        lap_time_new = 0;
    }
    if (GetTickCount() - lap_time_shown <= 2000 && (GetTickCount() / 100 & 1)) {
        if (lap_time_difference < 0)
            draw_2d_text(focus, 77, &fonts[check_resolution(font_resolution)][check_font(15)], 1, "-%02d.%d", abs(lap_time_difference) / 1000 % 60, abs(lap_time_difference) / 100 % 10);
        else
            draw_2d_text(focus, 77, &fonts[check_resolution(font_resolution)][check_font(15)], 1, "+%02d.%d", abs(lap_time_difference) / 1000 % 60, abs(lap_time_difference) / 100 % 10);
    }
}

// FUNCTION: SPEL 0x4281b0
int get_damage();

// The damage meter; above 80 it blinks.
// FUNCTION: SPEL 0x41aa90
void draw_damage(int focus)
{
    int frames = *(int *)&anims[screen_items[!lores][3].anim];
    int damage = get_damage();
    int frame = (int)(damage / (100.0f / (frames - 1)));
    if (frame < 0)
        frame = 0;
    if (frame >= frames)
        frame = frames - 1;
    if (damage >= 80 && (GetTickCount() / 200 & 1))
        return;
    draw_2d_item(focus, 3, frame, 0, 0, 0);
    if (!lores && display_size == 1)
        draw_2d_text(focus, 83, &fonts[check_resolution(font_resolution)][check_font(16)], 0, "%2d@", get_damage());
}

// GLOBAL: SPEL 0x4aa9b0
extern char wait_names[9][13];
struct WaitSurface {
    virtual long __stdcall QueryInterface(const void *id, void **out) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};
// GLOBAL: SPEL 0x4eac68
extern int pixel_format[8];
// FUNCTION: SPEL 0x46b0b0
void load_pcx_screen(int focus, const char *name, int a);
// FUNCTION: SPEL 0x4636d0
WaitSurface *load_tga(const char *name, int *width, int *height, int caps, void *format);
// FUNCTION: SPEL 0x4697c0
int blit_surface(void *from, void *to, int sx, int sy, int sw, int sh, int x, int y, int x2, int y2, int mode);

// FUNCTION: SPEL 0x41bde0
void show_wait_screen(int focus, int index)
{
    if (index < 0 || index >= 9)
        fatal_error("%s (%d) Incorrect pcx index: %d", "C:\\work\\A2racII\\Game\\gfx_main.cpp", 361, index);
    if (display_size < 0 || display_size >= 2)
        fatal_error("%s (%d) Illegal value for game_info_display:%d", "C:\\work\\A2racII\\Game\\gfx_main.cpp", 367, display_size);
    if (lores) {
        trace("Loading wait screen for 8-bit mode\n");
        load_pcx_screen(focus, wait_names[index], 25);
    } else {
        char name[64];
        int width, height;
        trace("Loading wait screen for 16-bit mode\n");
        strncpy(name, wait_names[index], 14);
        name[15] = 0;
        char *dot = strstr(name, ".");
        if (dot)
            *dot = 0;
        strcat(name, ".tga");
        WaitSurface *surface = load_tga(name, &width, &height, 0x800, &pixel_format);
        blit_surface(surface, get_surface(focus), 0, 0, width, height, 0, 0, width, height, 0);
        surface->Release();
    }
}

// GLOBAL: SPEL 0x4d9b00
extern int overlay_detail;
// GLOBAL: SPEL 0x4a7d7c
extern unsigned long extra_time_shown;
// FUNCTION: SPEL 0x4214d0
int read_timer(int timer);

// The time that is left to the next checkpoint. At a checkpoint "EXTRA TIJD" blinks for two seconds.
// FUNCTION: SPEL 0x41a5f0
void draw_checkpoint_time(int focus)
{
    if (overlay_detail > 2) {
        draw_2d_item(focus, 73, 0, 0, 0, 0);
        draw_2d_text(focus, 74, &fonts[check_resolution(font_resolution)][check_font(10)], 1, "CHECKPOINT");
        int time = read_timer(11);
        draw_2d_text(focus, 75, &fonts[check_resolution(font_resolution)][check_font(11)], 1, "%02d:%02d:%d", time / 1000 / 60, time / 1000 % 60, time / 100 % 10);
        if (lap_time_new) {
            extra_time_shown = GetTickCount();
            lap_time_new = 0;
        }
        if (GetTickCount() - extra_time_shown <= 2000 && (GetTickCount() / 100 & 1))
            draw_2d_text(focus, 76, &fonts[check_resolution(font_resolution)][check_font(10)], 1, "EXTRA TIJD");
    }
}
