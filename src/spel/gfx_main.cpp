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

// GLOBAL: SPEL 0x49e72c
extern int display_width;
// GLOBAL: SPEL 0x49e730
extern int display_height;

// Where the parts of the overlay stand: the animation (-1 for text) and the place, 84 for each of the two
// resolutions. The compiler fills the rows from the first with a size of the screen on when the game starts.
struct OverlayElement {
    int anim;                // +0x00
    int x, y;                // +0x04
};
// GLOBAL: SPEL 0x488510
OverlayElement overlay_elements[168] = {
    {-1, 190, 180},
    {-1, 206, 164},
    {-1, 112, 3},
    {22, 266, 144},
    {20, 204, 189},
    {-1, 6, 5},
    {-1, 260, 4},
    {-1, 283, 133},
    {-1, 30, 30},
    {-1, 46, 4},
    {-1, 278, 176},
    {-1, 4, 130},
    {-1, 0, 0},
    {-1, 175, 162},
    {18, 246, 177},
    {43, 0, 0},
    {-1, 10, 400},
    {-1, 100, 100},
    {-1, 49, 60},
    {-1, 49, 85},
    {-1, 49, 110},
    {-1, 210, 60},
    {-1, 199, 85},
    {-1, 199, 110},
    {-1, 49, 140},
    {-1, 210, 140},
    {-1, 280, 25},
    {-1, 160, 100},
    {-1, 40, 135},
    {16, 160, 50},
    {-1, 8, 56},
    {-1, 8, 69},
    {-1, 65, 90},
    {-1, 65, 90},
    {15, 160, 100},
    {-1, 160, 67},
    {-1, 160, 86},
    {-1, 160, 100},
    {-1, 271, 1},
    {-1, 258, 11},
    {-1, 263, 23},
    {-1, 238, 33},
    {-1, 278, 33},
    {-1, 238, 42},
    {-1, 278, 42},
    {-1, 238, 51},
    {-1, 278, 51},
    {-1, 284, 68},
    {-1, 288, 79},
    {-1, 290, 91},
    {-1, 288, 102},
    {8, 233, 6},
    {10, 235, 139},
    {-1, 289, 152},
    {20, 266, 163},
    {-1, 278, 171},
    {-1, 254, 180},
    {13, 239, 6},
    {-1, 254, 25},
    {-1, 258, 35},
    {-1, 284, 49},
    {-1, 288, 59},
    {7, 23, 20},
    {-1, 29, 32},
    {2, 246, 35},
    {-1, 116, 62},
    {-1, 116, 74},
    {-1, 116, 97},
    {-1, 184, 116},
    {-1, 184, 130},
    {-1, 184, 144},
    {-1, 184, 168},
    {5, 23, 20},
    {1, 117, 6},
    {-1, 160, 6},
    {-1, 160, 12},
    {-1, 160, 40},
    {-1, 160, 10},
    {-1, 184, 93},
    {-1, 184, 107},
    {-1, 184, 121},
    {-1, 184, 145},
    {-1, 144, 64},
    {-1, 0, 0},
    // At 640x480.
    {-1, 380, 431},
    {-1, 487, 381},
    {-1, 221, 6},
    {23, 541, 349},
    {21, 406, 456},
    {-1, 11, 9},
    {-1, 520, 9},
    {-1, 571, 329},
    {-1, 60, 72},
    {-1, 90, 9},
    {-1, 557, 421},
    {-1, 8, 345},
    {-1, 0, 0},
    {-1, 350, 389},
    {19, 489, 425},
    {44, 0, 0},
    {-1, 30, 350},
    {-1, 64, 109},
    {-1, 74, 120},
    {-1, 74, 170},
    {-1, 74, 220},
    {-1, 408, 120},
    {-1, 385, 170},
    {-1, 385, 220},
    {-1, 74, 300},
    {-1, 408, 300},
    {-1, 560, 100},
    {-1, 320, 240},
    {-1, 80, 277},
    {17, 320, 120},
    {-1, 8, 112},
    {-1, 8, 138},
    {-1, 120, 200},
    {-1, 120, 200},
    {14, display_width / 2, display_height / 2},
    {-1, display_width / 2, 170},
    {-1, display_width / 2, 220},
    {-1, display_width / 2, 246},
    {-1, 546, 4},
    {-1, 502, 24},
    {-1, 532, 54},
    {-1, 484, 75},
    {-1, 553, 75},
    {-1, 484, 92},
    {-1, 553, 92},
    {-1, 484, 109},
    {-1, 553, 109},
    {-1, 567, 139},
    {-1, 571, 159},
    {-1, 580, 189},
    {-1, 571, 209},
    {9, 474, 15},
    {11, 484, 340},
    {-1, 582, 368},
    {21, 540, 388},
    {-1, 559, 409},
    {-1, 505, 428},
    {12, 485, 15},
    {-1, 522, 56},
    {-1, 514, 76},
    {-1, 564, 107},
    {-1, 567, 127},
    {6, 49, 46},
    {-1, 68, 78},
    {3, 494, 83},
    {-1, 256, 159},
    {-1, 256, 186},
    {-1, 256, 237},
    {-1, 388, 281},
    {-1, 388, 309},
    {-1, 388, 337},
    {-1, 388, 390},
    {4, 49, 46},
    {0, 235, 15},
    {-1, display_width / 2, 12},
    {-1, display_width / 2, 24},
    {-1, display_width / 2, 80},
    {-1, display_width / 2, 20},
    {-1, 388, 207},
    {-1, 388, 235},
    {-1, 388, 263},
    {-1, 388, 316},
    {-1, 294, 157},
    {-1, 580, 349},
};
// SYNTHETIC: SPEL 0x41b860
// $E10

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

// The texts of the game, 256 characters each.
// GLOBAL: SPEL 0x4dcc5c
extern char game_texts[][256];
// FUNCTION: SPEL 0x431d30
int check_text(int index);
// GLOBAL: SPEL 0x4d9ab4
extern int pause_mode;
// GLOBAL: SPEL 0x4d9b00
extern int overlay_detail;
// GLOBAL: SPEL 0x4d9e34
extern int player_speed;
// FUNCTION: SPEL 0x428050
int get_turbo_tank();
// FUNCTION: SPEL 0x466910
int is_key_down(int key);

// The window with the text of a pause, or with the question whether to stop.
// FUNCTION: SPEL 0x419300
void draw_pause(int focus)
{
    switch (pause_mode) {
    case 2:
        draw_2d_item(focus, 34, 0, 1, 0, 0);
        draw_2d_text(focus, 35, &fonts[check_resolution(font_resolution)][check_font(10)], 1, game_texts[check_text(27)]);
        draw_2d_text(focus, 36, &fonts[check_resolution(font_resolution)][check_font(6)], 1, game_texts[check_text(28)]);
        draw_2d_text(focus, 37, &fonts[check_resolution(font_resolution)][check_font(6)], 1, game_texts[check_text(29)]);
        break;
    case 1:
        draw_2d_item(focus, 34, 0, 1, 0, 0);
        draw_2d_text(focus, 35, &fonts[check_resolution(font_resolution)][check_font(10)], 1, game_texts[check_text(24)]);
        draw_2d_text(focus, 36, &fonts[check_resolution(font_resolution)][check_font(6)], 1, game_texts[check_text(25)]);
        draw_2d_text(focus, 37, &fonts[check_resolution(font_resolution)][check_font(6)], 1, game_texts[check_text(26)]);
        break;
    }
}

// GLOBAL: SPEL 0x4d9acc
extern int best_race;
// GLOBAL: SPEL 0x4d9e5c
extern int race_time;
// GLOBAL: SPEL 0x4d9e60
extern int player_position;
// GLOBAL: SPEL 0x4dc964
extern int cops_hit;
// GLOBAL: SPEL 0x4dc970
extern int lap_times[];
// GLOBAL: SPEL 0x4d9ac8
extern int best_lap;
// GLOBAL: SPEL 0x4d9ad4
extern int laps_done;
// GLOBAL: SPEL 0x4d9ad0
extern int lap_time;
// GLOBAL: SPEL 0x4d9ad8
extern int nr_laps;
// FUNCTION: SPEL 0x4214d0
int read_timer(int timer);
// FUNCTION: SPEL 0x428140
int get_score();
// FUNCTION: SPEL 0x4280c0
int get_prize();

// The results after a race in the city.
// FUNCTION: SPEL 0x4194e0
void draw_city_results(int focus)
{
    draw_2d_item(focus, 62, 0, 0, 0, 0);
    draw_2d_item(focus, 64, player_position, 1, 0, 0);
    draw_2d_text(focus, 63, &fonts[check_resolution(font_resolution)][check_font(14)], 0, game_texts[check_text(17)]);
    draw_2d_text(focus, 65, &fonts[check_resolution(font_resolution)][check_font(15)], 0, "%02d:%02d:%d", lap_times[0] / 1000 / 60, lap_times[0] / 1000 % 60, lap_times[0] / 100 % 10);
    draw_2d_text(focus, 66, &fonts[check_resolution(font_resolution)][check_font(15)], 0, "%02d:%02d:%d", lap_times[1] / 1000 / 60, lap_times[1] / 1000 % 60, lap_times[1] / 100 % 10);
    draw_2d_text(focus, 67, &fonts[check_resolution(font_resolution)][check_font(15)], 0, "%02d:%02d:%d", race_time / 1000 / 60, race_time / 1000 % 60, race_time / 100 % 10);
    int score = get_score();
    int prize = get_prize();
    int bonus = cops_hit * 2000;
    draw_2d_text(focus, 68, &fonts[check_resolution(font_resolution)][check_font(15)], 0, " %d", score);
    draw_2d_text(focus, 69, &fonts[check_resolution(font_resolution)][check_font(15)], 0, "+%d", prize);
    draw_2d_text(focus, 70, &fonts[check_resolution(font_resolution)][check_font(15)], 0, "+%d", bonus);
    draw_2d_text(focus, 71, &fonts[check_resolution(font_resolution)][check_font(15)], 0, " %d", bonus + prize + score);
}

// The results after a race outside the city.
// FUNCTION: SPEL 0x419870
void draw_results(int focus)
{
    draw_2d_item(focus, 72, 0, 0, 0, 0);
    draw_2d_text(focus, 63, &fonts[check_resolution(font_resolution)][check_font(14)], 0, game_texts[check_text(17)]);
    draw_2d_item(focus, 64, player_position, 1, 0, 0);
    draw_2d_text(focus, 82, &fonts[check_resolution(font_resolution)][check_font(15)], 0, "%02d:%02d:%d", race_time / 1000 / 60, race_time / 1000 % 60, race_time / 100 % 10);
    int score = get_score();
    int prize = get_prize();
    int bonus = cops_hit * 2000;
    draw_2d_text(focus, 78, &fonts[check_resolution(font_resolution)][check_font(15)], 0, " %d", score);
    draw_2d_text(focus, 79, &fonts[check_resolution(font_resolution)][check_font(15)], 0, "+%d", prize);
    draw_2d_text(focus, 80, &fonts[check_resolution(font_resolution)][check_font(15)], 0, "+%d", bonus);
    draw_2d_text(focus, 81, &fonts[check_resolution(font_resolution)][check_font(15)], 0, " %d", bonus + prize + score);
}

// The race's time, the best one and the place, on the stages outside the city.
// FUNCTION: SPEL 0x419b10
void draw_race_times(int focus)
{
    if (overlay_detail > 2) {
        draw_2d_item(focus, 57, 0, 0, 0, 0);
        int time = read_timer(3);
        int seconds = time / 1000;
        draw_2d_text(focus, 38, &fonts[check_resolution(font_resolution)][check_font(10)], 0, game_texts[check_text(33)]);
        draw_2d_text(focus, 39, &fonts[check_resolution(font_resolution)][check_font(11)], 0, "%02d:%02d:%d", seconds / 60, seconds % 60, time / 100 % 10);
        draw_2d_text(focus, 58, &fonts[check_resolution(font_resolution)][check_font(10)], 0, game_texts[check_text(52)]);
        if (best_race == 0xfffffff)
            draw_2d_text(focus, 59, &fonts[check_resolution(font_resolution)][check_font(11)], 0, "--:--:-");
        else
            draw_2d_text(focus, 59, &fonts[check_resolution(font_resolution)][check_font(11)], 0, "%02d:%02d:%d", best_race / 1000 / 60, best_race / 1000 % 60, best_race / 100 % 10);
        draw_2d_text(focus, 60, &fonts[check_resolution(font_resolution)][check_font(10)], 0, game_texts[check_text(38)]);
        draw_2d_text(focus, 61, &fonts[check_resolution(font_resolution)][check_font(11)], 0, "%d/4", player_position + 1);
    }
}

// The same for the city, with the laps.
// FUNCTION: SPEL 0x419e00
void draw_lap_times(int focus)
{
    if (overlay_detail > 2) {
        draw_2d_item(focus, 51, 0, 0, 0, 0);
        int time = read_timer(3);
        int seconds = time / 1000;
        draw_2d_text(focus, 38, &fonts[check_resolution(font_resolution)][check_font(10)], 0, game_texts[check_text(33)]);
        draw_2d_text(focus, 39, &fonts[check_resolution(font_resolution)][check_font(11)], 0, "%02d:%02d:%d", seconds / 60, seconds % 60, time / 100 % 10);
        draw_2d_text(focus, 40, &fonts[check_resolution(font_resolution)][check_font(10)], 0, game_texts[check_text(34)]);
        time = read_timer(0);
        seconds = time / 1000;
        draw_2d_text(focus, 41, &fonts[check_resolution(font_resolution)][check_font(13)], 0, game_texts[check_text(35)]);
        draw_2d_text(focus, 42, &fonts[check_resolution(font_resolution)][check_font(12)], 0, "%02d:%02d:%d", seconds / 60, seconds % 60, time / 100 % 10);
        draw_2d_text(focus, 43, &fonts[check_resolution(font_resolution)][check_font(13)], 0, game_texts[check_text(36)]);
        if (best_lap == 0xfffffff)
            draw_2d_text(focus, 44, &fonts[check_resolution(font_resolution)][check_font(12)], 0, "--:--:-");
        else
            draw_2d_text(focus, 44, &fonts[check_resolution(font_resolution)][check_font(12)], 0, "%02d:%02d:%d", best_lap / 1000 / 60, best_lap / 1000 % 60, best_lap / 100 % 10);
        draw_2d_text(focus, 45, &fonts[check_resolution(font_resolution)][check_font(13)], 0, game_texts[check_text(37)]);
        if (laps_done == 0)
            draw_2d_text(focus, 46, &fonts[check_resolution(font_resolution)][check_font(12)], 0, "--:--:-");
        else
            draw_2d_text(focus, 46, &fonts[check_resolution(font_resolution)][check_font(12)], 0, "%02d:%02d:%d", lap_time / 1000 / 60, lap_time / 1000 % 60, lap_time / 100 % 10);
        draw_2d_text(focus, 47, &fonts[check_resolution(font_resolution)][check_font(10)], 0, game_texts[check_text(38)]);
        draw_2d_text(focus, 48, &fonts[check_resolution(font_resolution)][check_font(11)], 0, "%d/4", player_position + 1);
        int laps = nr_laps;
        if (laps > 9)
            laps = 9;
        draw_2d_text(focus, 49, &fonts[check_resolution(font_resolution)][check_font(10)], 0, game_texts[check_text(39)]);
        draw_2d_text(focus, 50, &fonts[check_resolution(font_resolution)][check_font(11)], 0, "%d/%d", laps_done + 1, laps);
    }
}

// The speed, the turbo's tank and the damage.
// FUNCTION: SPEL 0x41a410
void draw_meters(int focus)
{
    if (overlay_detail > 1) {
        draw_2d_item(focus, 52, 0, 0, 0, 0);
        draw_2d_text(focus, 53, &fonts[check_resolution(font_resolution)][check_font(10)], 0, game_texts[check_text(53)]);
        draw_2d_text(focus, 55, &fonts[check_resolution(font_resolution)][check_font(10)], 0, game_texts[check_text(54)]);
        draw_2d_text(focus, 7, &fonts[check_resolution(font_resolution)][check_font(10)], 0, game_texts[check_text(55)]);
        draw_2d_text(focus, 56, &fonts[check_resolution(font_resolution)][check_font(0)], 0, "%03d", abs(player_speed));
        int tank = get_turbo_tank();
        int frames = *(int *)&anims[screen_items[!lores][54].anim];
        int frame = (int)(tank * (100.0 / 101.0)) * frames / 100;
        if (frame < 0)
            frame = 0;
        if (frame >= frames)
            frame = frames - 1;
        draw_2d_item(focus, 54, frame, 0, 0, 0);
        draw_damage(focus);
    }
}

// GLOBAL: SPEL 0x4d9aa0
extern int race_over;
// GLOBAL: SPEL 0x4882c0
extern int radio_message;
// The message on the screen, and since when.
// GLOBAL: SPEL 0x4882c4
extern int shown_message;
// GLOBAL: SPEL 0x4a7d84
extern int message_time;
// GLOBAL: SPEL 0x4d9b24
extern int follow_allowed;
// FUNCTION: SPEL 0x410a10
int faces_road(int object);
// FUNCTION: SPEL 0x420760
int get_config_489629();
// GLOBAL: SPEL 0x4d9e44
extern int player_chunk;

// What stands on the screen over the road.
// FUNCTION: SPEL 0x41a8a0
void draw_dashboard()
{
    trace("draw_dashboard()\n");
    int focus = get_config_489629();
    if (!race_over) {
        if ((GetTickCount() / 300 & 1) && !faces_road(player_object))
            draw_2d_item(focus, 29, 0, 1, 0, 0);
        int focus2 = get_config_489629();
        if (!tracks[etappe].city)
            draw_race_times(focus2);
        else
            draw_lap_times(focus2);
        draw_meters(focus2);
        if (!tracks[etappe].city)
            draw_checkpoint_time(focus);
        else
            draw_time_difference(focus);
        if (radio_message != -1) {
            shown_message = radio_message;
            message_time = GetTickCount();
            radio_message = -1;
        }
        if (GetTickCount() - message_time <= 2000 && shown_message != -1 && (GetTickCount() / 100 & 1))
            draw_2d_text(focus, 76, &fonts[check_resolution(font_resolution)][check_font(10)], 1, game_texts[check_text(shown_message)]);
    }
    if (pause_mode)
        draw_pause(focus);
    if (follow_allowed && is_key_down('L')) {
        set_font(&fonts[check_resolution(font_resolution)][check_font(11)]);
        print_text(focus, 0, 100, "%d", player_chunk);
    }
    trace("end of draw_dashboard()\n");
}
