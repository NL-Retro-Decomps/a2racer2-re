// gfx_radr.cpp: the radar. The file is named by its __FILE__; the names are ours.

// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);
// FUNCTION: SPEL 0x464ca0
void trace(const char *fmt, ...);
// GLOBAL: SPEL 0x4d9a6c
extern int display_size;
// GLOBAL: SPEL 0x4ac99c
extern int radar_texture;
// GLOBAL: SPEL 0x48e1c8
extern int radar_texture_0;
// GLOBAL: SPEL 0x48e1d4
extern int radar_texture_1;
// GLOBAL: SPEL 0x4acab0
extern int radar_ready;
// FUNCTION: SPEL 0x41c5a0
void fn_41c5a0();
// FUNCTION: SPEL 0x41cda0
void fn_41cda0();

// FUNCTION: SPEL 0x41cf20
void init_radar()
{
    trace("Entry init_radar\n");
    switch (display_size) {
    case 0:
        radar_texture = radar_texture_0;
        break;
    case 1:
        radar_texture = radar_texture_1;
        break;
    default:
        fatal_error("%s (%d) Illegal value for display resolution! \nValue=%d", "C:\\work\\A2racII\\Game\\gfx_radr.cpp", 620, display_size);
    }
    fn_41c5a0();
    fn_41cda0();
    radar_ready = 1;
}

#include "spel.h"

struct RadarRect {
    int left;
    int top;
    int right;
    int bottom;
};
struct RadarSize {
    int w;
    int h;
};
struct ScreenItem {
    int anim;
    int x;
    int y;
};
struct AnimFrame {
    int f00;
    int index;
};
struct Anim {
    int count;
    int f04;
    AnimFrame *frames;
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
// GLOBAL: SPEL 0x4efc64
extern Anim *anims;
// GLOBAL: SPEL 0x4eff90
extern Sprite *track_data;
// GLOBAL: SPEL 0x4d9a70
extern int lores;
// GLOBAL: SPEL 0x4acab8
extern RadarRect road_box;
// GLOBAL: SPEL 0x4ac990
extern int radar_width;
// GLOBAL: SPEL 0x4aca28
extern int radar_height;
// GLOBAL: SPEL 0x489040
extern RadarRect radar_windows[2];
// FUNCTION: SPEL 0x41bf70
int anim_frame_index(const char *file, int line, int anim, int frame);
// FUNCTION: SPEL 0x4697c0
int blit_surface(int from, int to, int sx, int sy, int sw, int sh, int x, int y, int x2, int y2, int mode);

// FUNCTION: SPEL 0x41c790
void chunk_to_radar(int chunk, int *x, int *y)
{
    if (chunk < 0 || chunk > chunk_count)
        fatal_error("%s (%d) Illegal chunk drawing radar!\nChunk was: %d", "C:\\work\\A2racII\\Game\\gfx_radr.cpp", 170, chunk);
    D3DVECTOR pos = *(D3DVECTOR *)chunks.data[chunk].pos;
    *x = ((int)pos.x - road_box.left) / 60;
    *y = (road_box.bottom - (int)pos.z) / 60;
    if (*x < 0)
        *x = 0;
    if (*x >= radar_width)
        *x = radar_width - 1;
    if (*y < 0)
        *y = 0;
    if (*y >= radar_height)
        *y = radar_height - 1;
}

// FUNCTION: SPEL 0x41c880
void blit_to_radar(int surface, int x, int y, int frame)
{
    RadarSize sizes[2] = {{64, 64}, {128, 128}};
    int anim = screen_items[!lores][15].anim;
    if (frame < 0 || frame >= anims[anim].count)
        fatal_error("%s (%d) Illegal frame blitting to radar surface! \nFrame was: %d", "C:\\work\\A2racII\\Game\\gfx_radr.cpp", 227, frame);
    Sprite *s = &track_data[anim_frame_index("C:\\work\\A2racII\\Game\\gfx_radr.cpp", 230, anim, frame)];
    int from = s->surface;
    int w = s->width;
    int h = s->height;
    int half_w = w >> 1;
    if (w & 1)
        half_w++;
    int half_h = h >> 1;
    if (h & 1)
        half_h++;
    x -= half_w;
    y -= half_h;
    x++;
    y++;
    int x2 = x + w;
    int y2 = y + h;
    if (x >= 4 && y >= 4 && x2 <= sizes[display_size].w - 4 && y2 <= sizes[display_size].h - 4)
        blit_surface(from, surface, 0, 0, w, h, x, y, x2, y2, 8);
}

// FUNCTION: SPEL 0x41cc90
void get_road_bounding_box(RadarRect *box)
{
    trace("Entry get_road_bounding_box\n");
    box->left = 32767;
    box->top = 32767;
    box->right = -32767;
    box->bottom = -32767;
    int count = chunk_count;
    for (int i = 0; i < count; i++) {
        D3DVECTOR pos = *(D3DVECTOR *)chunks.data[i].pos;
        if (box->left > pos.x)
            box->left = (int)pos.x;
        else if (box->right < pos.x)
            box->right = (int)pos.x;
        if (box->top > pos.z)
            box->top = (int)pos.z;
        else if (box->bottom < pos.z)
            box->bottom = (int)pos.z;
    }
    box->left -= 3840;
    box->top -= 3840;
    box->right += 3840;
    box->bottom += 3840;
}

// FUNCTION: SPEL 0x41cf90
void place_radar_window(RadarRect *r, int x, int y)
{
    int w = radar_windows[display_size].right - radar_windows[display_size].left;
    int h = radar_windows[display_size].bottom - radar_windows[display_size].top;
    r->left = x - w / 2;
    r->top = y - h / 2;
    if (r->left < 0) {
        r->left = 0;
        r->right = w - 1;
    } else if (r->left + w >= radar_width) {
        r->right = radar_width - 1;
        r->left = r->right - w;
    } else
        r->right = r->left + w - 1;
    if (r->top < 0) {
        r->top = 0;
        r->bottom = h - 1;
    } else if (r->top + h >= radar_height) {
        r->bottom = radar_height - 1;
        r->top = r->bottom - h;
    } else
        r->bottom = r->top + h - 1;
}
