// ev_g_ovr.cpp: the "game over" sequence. The functions' names are ours.
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "spel.h"

struct ColorKey {
    unsigned long low, high;
};
struct Surface {
    virtual int __stdcall QueryInterface(const void *id, void **object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0;
    virtual void __stdcall m1c() = 0;
    virtual void __stdcall m20() = 0;
    virtual void __stdcall m24() = 0;
    virtual void __stdcall m28() = 0;
    virtual void __stdcall m2c() = 0;
    virtual void __stdcall m30() = 0;
    virtual void __stdcall m34() = 0;
    virtual void __stdcall m38() = 0;
    virtual void __stdcall m3c() = 0;
    virtual void __stdcall m40() = 0;
    virtual void __stdcall m44() = 0;
    virtual void __stdcall m48() = 0;
    virtual void __stdcall m4c() = 0;
    virtual void __stdcall m50() = 0;
    virtual void __stdcall m54() = 0;
    virtual void __stdcall m58() = 0;
    virtual void __stdcall m5c() = 0;
    virtual void __stdcall m60() = 0;
    virtual void __stdcall m64() = 0;
    virtual void __stdcall m68() = 0;
    virtual void __stdcall m6c() = 0;
    virtual void __stdcall m70() = 0;
    virtual long __stdcall SetColorKey(unsigned long flags, ColorKey *key) = 0;   // +0x74
};
struct OverText {
    int ready;               // +0x00
    int f04;                 // +0x04 1 while it is shown
    int leaves;              // +0x08 1 while it goes away
    Surface *surface;        // +0x0c
    int target;              // +0x10
    int width;               // +0x14
    int height;              // +0x18
    int y;                   // +0x1c
    int steps;               // +0x20
    int step;                // +0x24
    char text[20];           // +0x28
    char pad3c[4];
};
// GLOBAL: SPEL 0x4a7548
extern OverText game_over_text;
// GLOBAL: SPEL 0x4a7588
extern OverText press_key_text;

static void exit_text(OverText *t)
{
    if (!t->ready)
        fatal_error("%s (%d) Text not initted yet!", "C:\\work\\A2racII\\Game\\ev_g_ovr.cpp", 441);
    t->surface->Release();
    t->f04 = 0;
    t->ready = 0;
}

// GLOBAL: SPEL 0x49e72c
extern int display_width;
// GLOBAL: SPEL 0x49b018
extern int angle_mask;
// GLOBAL: SPEL 0x4ea418
extern float *sin_table;
// GLOBAL: SPEL 0x4ea4b4
extern float *cos_table;
inline float sine(int angle) { return sin_table[angle & angle_mask]; }
inline float cosine(int angle) { return cos_table[angle & angle_mask]; }
// FUNCTION: SPEL 0x4697c0
int blit_surface(void *from, int to, int sx, int sy, int sw, int sh, int x, int y, int x2, int y2, int mode);

#pragma auto_inline(off)
// Where the player's car is. The name is ours.
// GLOBAL: SPEL 0x4d9e48
extern D3DVECTOR player_place;
// GLOBAL: SPEL 0x4a75c4
extern int smoke_time;
// FUNCTION: SPEL 0x41fff0
void add_clouds(D3DVECTOR pos, D3DVECTOR direction);

// The sequence that does nothing.
// FUNCTION: SPEL 0x415990
void sequence_none()
{
}

// Smoke from the player's car, every 200 ms.
// FUNCTION: SPEL 0x4159a0
void smoke_from_car()
{
    int now = GetTickCount();
    if (now - smoke_time >= 200) {
        smoke_time = now;
        float z = rand() % 6 - 3 + 16.0f;
        int angle = (int)d3d_objects[vehicles[player_object].d3d].yaw;
        float x = rand() % 18 - 9;
        float dx = 0.0f, dz = 0.0f;
        D3DVECTOR direction;
        direction.x = cosine(angle) * dx - sine(angle) * dz;
        direction.y = 0.0f;
        direction.z = sine(angle) * dx + cosine(angle) * dz;
        D3DVECTOR pos;
        float px = player_place.x + (cosine(angle) * x - sine(angle) * z);
        pos.x = px;
        pos.y = (player_place.y + 5.0f);
        pos.z = player_place.z + ((sine(angle) * x) + (cosine(angle) * z));
        add_clouds(pos, direction);
    }
}

struct GlyphImage {
    void *surface;           // +0x00
    int width;               // +0x04
    int height;              // +0x08
};
struct Glyph {
    GlyphImage *image;       // +0x00
    int picture;             // +0x04
    int kind;                // +0x08
};
struct Font {
    char pad00[0x64];
    int count;               // +0x64
    Glyph *glyphs;           // +0x68
    char pad6c[0x28];
};
// GLOBAL: SPEL 0x4ead08
extern Font *current_font;
// GLOBAL: SPEL 0x4eabc0
extern Surface *third_surface;
// FUNCTION: SPEL 0x469fb0
void set_font(Font *font);
// FUNCTION: SPEL 0x46a900
int text_width(const char *text);
// FUNCTION: SPEL 0x420760
int get_config_489629();
// FUNCTION: SPEL 0x41bd10
int get_surface(int focus);
// FUNCTION: SPEL 0x465690
Surface *create_surface(int width, int height);
// FUNCTION: SPEL 0x465670
void restore_surface(Surface *surface);
// FUNCTION: SPEL 0x468380
unsigned long palette_color(unsigned long colour, int bits);
// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result);
// FUNCTION: SPEL 0x465900
void clear_surface(Surface *surface, unsigned long colour);
// FUNCTION: SPEL 0x465a20
void fill_rect(int focus, int x, int y, int x2, int y2, unsigned long colour);
// FUNCTION: SPEL 0x46a270
int print_text(int focus, int x, int y, const char *fmt, ...);

// A buffer that is not on the screen, to draw the text in first.
inline int other_focus()
{
    int focus;
    switch (get_config_489629()) {
    default:
        fatal_error("%s (%d) Unknown renderfocus. Focus: %d", "C:\\work\\A2racII\\Game\\ev_g_ovr.cpp", 256, get_config_489629());
        break;
    case 1:
        focus = 2;
        break;
    case 0:
    case 2:
        focus = 1;
        break;
    }
    return focus;
}

// Draws a text once in a surface of its own.
// FUNCTION: SPEL 0x415c50
void init_over_text(OverText *t, const char *text, Font *font, int y, float seconds, int shown)
{
    long result;
    ColorKey key;
    set_font(font);
    t->width = text_width(text);
    t->height = current_font->glyphs['A'].image->height;
    t->y = y;
    t->target = get_surface(get_config_489629());
    t->surface = create_surface(t->width, t->height);
    restore_surface(t->surface);
    key.high = key.low = palette_color(255, 8);
    result = t->surface->SetColorKey(8, &key);
    if (result)
        fatal_error("Error setting color key %s!", dd_error(result));
    clear_surface(t->surface, palette_color(255, 8));
    result = third_surface->SetColorKey(8, &key);
    if (result)
        fatal_error("Error setting color key %s!", dd_error(result));
    int focus = other_focus();
    fill_rect(focus, 0, 0, t->width, t->height, palette_color(255, 8));
    print_text(focus, 0, 0, text);
    int drawn = get_surface(focus);
    blit_surface((void *)drawn, (int)t->surface, 0, 0, t->width, t->height, 0, 0, t->width, t->height, 8);
    t->steps = (int)(seconds / game_timer.get_dt());
    t->step = 0;
    if (strlen(text) >= 20)
        fatal_error("%s (%d) String too long for gfx\n Length: %d", "C:\\work\\A2racII\\Game\\ev_g_ovr.cpp", 282, strlen(text));
    strcpy(t->text, text);
    t->f04 = shown;
    t->leaves = 0;
    t->ready = 1;
}

// A text whose lines come in from the left and the right by turns; 1 when it is there or gone.
// FUNCTION: SPEL 0x415e80
int draw_over_text(OverText *t)
{
    int from;
    int start;
    int left;
    int angle;
    int width;
    int i;
    int y;
    int x;
    if (!t->ready)
        fatal_error("%s (%d) Text structure not initted yet!", "C:\\work\\A2racII\\Game\\ev_g_ovr.cpp", 316);
    if (t->f04) {
        x = (display_width - t->width) / 2;
        y = t->y;
        if (t->step == t->steps - 1 && !t->leaves) {
            blit_surface(t->surface, t->target, 0, 0, t->width, t->height, x, y, x + t->width, y + t->height, 8);
            return 1;
        }
        angle = 1024 / t->steps * t->step;
        for (i = 0; i < t->height; i++) {
            if (i & 1) {
                start = -t->width;
                left = (int)(sine(angle) * (x - start)) + start;
            } else
                left = display_width - (int)(sine(angle) * (display_width - x));
            if (left + t->width > 0 && left < display_width) {
                from = 0;
                width = t->width;
                if (left < 0) {
                    from = -left;
                    width = left + t->width;
                    left = 0;
                } else if (left + t->width > display_width)
                    width = display_width - left;
                blit_surface(t->surface, t->target, from, i, from + width, i + 1, left, y + i, left + width, y + i + 1, 8);
            }
        }
        int leaves = t->leaves;
        if (!leaves) {
            t->step++;
            if (t->step >= t->steps) {
                t->step = t->steps - 1;
                return 1;
            }
        } else {
            t->step--;
            if (t->step < 0) {
                t->step = 0;
                return 1;
            }
        }
    }
    return 0;
}

// GLOBAL: SPEL 0x4d9e30
extern int player_damage;
// The camera goes round the car.
// GLOBAL: SPEL 0x4a74fc
extern float over_radius;
// GLOBAL: SPEL 0x4a7504
extern int over_angle;
// GLOBAL: SPEL 0x4a7508
extern int over_turn;
// Where it is from the car at first.
// GLOBAL: SPEL 0x4a750c
extern D3DVECTOR over_offset;
// GLOBAL: SPEL 0x4867a8
extern int over_time;
// GLOBAL: SPEL 0x4a7090
extern int path_camera;
struct Camera {
    // FUNCTION: SPEL 0x447770
    void set_position_offset(D3DVECTOR offset);
    // FUNCTION: SPEL 0x447720
    D3DVECTOR get_position_offset();
    char pad[0x160];
};
// GLOBAL: SPEL 0x4e66a0
extern T_ARRAY<Camera> cameras;
// FUNCTION: SPEL 0x466910
int is_key_down(int key);

inline void show_text(OverText *t)
{
    if (!t->ready)
        fatal_error("%s (%d) Text structure not initted yet!", "C:\\work\\A2racII\\Game\\ev_g_ovr.cpp", 180);
    t->f04 = 1;
}

// FUNCTION: SPEL 0x4162e0
int game_over_tick()
{
    if (player_damage >= 99)
        smoke_from_car();
    D3DVECTOR offset;
    offset.x = cosine(over_angle) * over_radius;
    offset.y = over_offset.y;
    offset.z = sine(over_angle) * over_radius;
    cameras[path_camera].set_position_offset(offset);
    over_angle += over_turn;
    int there = draw_over_text(&game_over_text);
    if (draw_over_text(&press_key_text))
        game_over_text.leaves = 1;
    if (there)
        show_text(&press_key_text);
    if (over_time == -1)
        over_time = GetTickCount();
    if (GetTickCount() - over_time < 1000)
        return 0;
    if (is_key_down(27) || is_key_down(13) || is_key_down(' '))
        return 1;
    return 0;
}

// FUNCTION: SPEL 0x416440
void game_over_end()
{
    exit_text(&game_over_text);
    exit_text(&press_key_text);
    set_game_mode(4);
}

// GLOBAL: SPEL 0x4867a4
extern int race_end;
// GLOBAL: SPEL 0x49e730
extern int display_height;
// GLOBAL: SPEL 0x4a7c50
extern int font_resolution;
// GLOBAL: SPEL 0x486d08
extern Font fonts[2][17];
// The texts of the game, 256 characters each.
// GLOBAL: SPEL 0x4dcc5c
extern char game_texts[][256];
// GLOBAL: SPEL 0x4a7078
extern int camera_ids[10];
// GLOBAL: SPEL 0x4a70c8
extern int active_camera;
// GLOBAL: SPEL 0x4a74f8
extern int over_steps;
// GLOBAL: SPEL 0x4a7500
extern int over_step;
// FUNCTION: SPEL 0x414b70
void set_view(int view);
// FUNCTION: SPEL 0x415b20
void follow_with_path_camera();
// FUNCTION: SPEL 0x4182c0
int check_resolution(int resolution);
// FUNCTION: SPEL 0x418290
int check_font(int font);
// FUNCTION: SPEL 0x431d30
int check_text(int index);

// FUNCTION: SPEL 0x416060
void game_over_begin()
{
    set_view(1);
    follow_with_path_camera();
    switch (race_end) {
    case -1:
        fatal_error("%s (%d) No game over mode set!", "C:\\work\\A2racII\\Game\\ev_g_ovr.cpp", 479);
        break;
    case 0:
        init_over_text(&game_over_text, game_texts[check_text(40)], &fonts[check_resolution(font_resolution)][check_font(14)], display_height / 4, 1.5f, 1);
        break;
    case 1:
        init_over_text(&game_over_text, game_texts[check_text(41)], &fonts[check_resolution(font_resolution)][check_font(14)], display_height / 4, 1.5f, 1);
        break;
    case 2:
        init_over_text(&game_over_text, game_texts[check_text(42)], &fonts[check_resolution(font_resolution)][check_font(14)], display_height / 4, 1.5f, 1);
        break;
    default:
        fatal_error("%s (%d) Illegal game over mode set: %d!", "C:\\work\\A2racII\\Game\\ev_g_ovr.cpp", 495, race_end);
    }
    init_over_text(&press_key_text, game_texts[check_text(43)], &fonts[check_resolution(font_resolution)][check_font(14)], display_height / 2, 3.0f, 0);
    over_steps = (int)(8.0f / game_timer.get_dt());
    over_step = 0;
    D3DVECTOR offset;
    offset = cameras[camera_ids[active_camera]].get_position_offset();
    over_radius = (float)sqrt(offset.x * offset.x + offset.z * offset.z);
    over_offset = offset;
    over_angle = -1024;
    over_turn = (int)(4096.0f / over_steps);
}
