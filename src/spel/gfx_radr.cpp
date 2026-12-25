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
void init_radar_square();
// FUNCTION: SPEL 0x41cda0
void create_radar();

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
    init_radar_square();
    create_radar();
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

// update_radar calls these two; without this /Ob2 takes them in.
#pragma auto_inline(off)
// FUNCTION: SPEL 0x41c790
void chunk_to_radar(int chunk, int *x, int *y)
{
    if (chunk < 0 || chunk > chunk_count)
        fatal_error("%s (%d) Illegal chunk drawing radar!\nChunk was: %d", "C:\\work\\A2racII\\Game\\gfx_radr.cpp", 170, chunk);
    D3DVECTOR pos = chunks[chunk].pos;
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

#pragma auto_inline(on)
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
        D3DVECTOR pos = chunks[i].pos;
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

// The game was compiled with its own copy of the library's headers.
#define D3DEV_INL "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl"
#include "d3dev.h"

struct ColorKey {
    unsigned long low;
    unsigned long high;
};
struct RadarSurface;
struct RadarSurfaceVtbl {
    void *before[29];
    long (__stdcall *SetColorKey)(RadarSurface *, unsigned long flags, ColorKey *key); // +0x74
};
struct RadarSurface {
    RadarSurfaceVtbl *lpVtbl;
};
// The whole road, one dot for 60 units; the radar shows a part of it.
// GLOBAL: SPEL 0x4ac994
extern RadarSurface *radar_surface;
// FUNCTION: SPEL 0x465690
RadarSurface *create_surface(int width, int height);
// FUNCTION: SPEL 0x465670
void restore_surface(RadarSurface *surface);
// FUNCTION: SPEL 0x465500
void *lock_surface_pitch(RadarSurface *surface, int *pitch);
// FUNCTION: SPEL 0x468380
unsigned long palette_color(unsigned long colour, int bits);
// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result);
// FUNCTION: SPEL 0x465900
void clear_surface(RadarSurface *surface, unsigned long colour);
// FUNCTION: SPEL 0x41c9a0
void draw_road_in_radar_surface();

inline void clear_radar()
{
    trace("Entry clear_radar\n");
    RadarSurface *surface = (RadarSurface *)d3d_texture_list[radar_texture].surface;
    clear_surface(surface, palette_color(254, 8));
    clear_surface(radar_surface, palette_color(254, 8));
}

// FUNCTION: SPEL 0x41cda0
void create_radar()
{
    trace("Entry create_radar\n");
    get_road_bounding_box(&road_box);
    radar_width = (road_box.right - road_box.left) / 60;
    radar_height = (road_box.bottom - road_box.top) / 60;
    if (radar_width <= 0 || radar_height <= 0)
        fatal_error("%s (%d) Illegal value for width/height radar!\n (width:%d, height:%d)", "C:\\work\\A2racII\\Game\\gfx_radr.cpp", 571, radar_width, radar_height);
    trace("Creating radar: width=%d, height=%d\n", radar_width, radar_height);
    radar_surface = create_surface(radar_width, radar_height);
    restore_surface(radar_surface);
    ColorKey key;
    unsigned long colour = palette_color(255, 8);
    key.low = colour;
    key.high = colour;
    long result = radar_surface->lpVtbl->SetColorKey(radar_surface, 8, &key);
    if (result)
        fatal_error("Error setting color key %s!", dd_error(result));
    clear_radar();
    draw_road_in_radar_surface();
}

struct RadarCamera {
    char pad00[8];
    D3DVECTOR pos;           // +0x08
    char pad14[0x40];
    D3DVECTOR target;        // +0x54
    D3DVECTOR direction() { return target - pos; }
    char pad60[0x100];
};
// GLOBAL: SPEL 0x4e66a0
extern T_ARRAY<RadarCamera> cameras;
// GLOBAL: SPEL 0x4a70c8
extern int active_camera;
// D3DTLVERTEX
struct ScreenVertex {
    float x, y, z, w;
    unsigned long colour;
    unsigned long specular;
    float u, v;
};
// GLOBAL: SPEL 0x4ac998
extern D3DVECTOR radar_middle;
// GLOBAL: SPEL 0x4ac9a8
extern ScreenVertex radar_vertices[4];
// GLOBAL: SPEL 0x4aca30
extern ScreenVertex radar_corners[4];
// FUNCTION: SPEL 0x450550
void vec_normalize(D3DVECTOR *v);
// FUNCTION: SPEL 0x41d040
void update_radar();

// Turns the radar's square the way the camera looks. It takes the number of the active camera for its
// index in cameras.
// FUNCTION: SPEL 0x41d280
void rotate_radar()
{
    D3DVECTOR d;
    d = cameras[active_camera].direction();
    d.y = 0.0f;
    d.x = -d.x;
    vec_normalize(&d);
    for (int i = 0; i < 4; i++) {
        float x = radar_corners[i].x - radar_middle.x;
        float y = radar_corners[i].y - radar_middle.z;
        radar_vertices[i].x = x * d.z - y * d.x + radar_middle.x;
        radar_vertices[i].y = x * d.x + y * d.z + radar_middle.z;
    }
}

inline void draw_radar_square()
{
    if (d3_device.device->DrawPrimitive(6, 3, radar_vertices, 4, 1))
        fatal_error("%s[%d] DP error\n", "C:\\work\\A2racII\\Game\\gfx_radr.cpp", 148);
}

// FUNCTION: SPEL 0x41d360
void draw_radar()
{
    if (!radar_ready)
        fatal_error("%s (%d) Radar not initted!", "C:\\work\\A2racII\\Game\\gfx_radr.cpp", 838);
    update_radar();
    rotate_radar();
    int texture = radar_texture;
    material_ptr[current_material]->set_texture_index(texture);
    d3_device.set_texture(texture);
    draw_radar_square();
}

// Both squares: the one that is drawn and the one that is not turned.
// FUNCTION: SPEL 0x41c5a0
void init_radar_square()
{
    float left = (float)radar_windows[display_size].left;
    float top = (float)radar_windows[display_size].top;
    float right = (float)radar_windows[display_size].right;
    float bottom = (float)radar_windows[display_size].bottom;
    float w = (right - left) * 0.7f;
    float h = (bottom - top) * 0.7f;
    radar_vertices[0].x = left;
    radar_vertices[0].y = top;
    radar_vertices[0].z = 0.0f;
    radar_vertices[0].w = 1.0f;
    radar_vertices[0].colour = 0xffffff;
    radar_vertices[0].specular = 0xff000000;
    radar_vertices[0].u = 0.0f;
    radar_vertices[0].v = 0.0f;
    radar_vertices[1].x = radar_vertices[0].x + w;
    radar_vertices[1].y = top;
    radar_vertices[1].z = 0.0f;
    radar_vertices[1].w = 1.0f;
    radar_vertices[1].colour = 0xffffff;
    radar_vertices[1].specular = 0xff000000;
    radar_vertices[1].u = 1.0f;
    radar_vertices[1].v = 0.0f;
    radar_vertices[2].x = radar_vertices[0].x + w;
    radar_vertices[2].y = radar_vertices[0].y + h;
    radar_vertices[2].z = 0.0f;
    radar_vertices[2].w = 1.0f;
    radar_vertices[2].colour = 0xffffff;
    radar_vertices[2].specular = 0xff000000;
    radar_vertices[2].u = 1.0f;
    radar_vertices[2].v = 1.0f;
    radar_vertices[3].x = radar_vertices[0].x;
    radar_vertices[3].y = radar_vertices[0].y + h;
    radar_vertices[3].z = 0.0f;
    radar_vertices[3].w = 1.0f;
    radar_vertices[3].colour = 0xffffff;
    radar_vertices[3].specular = 0xff000000;
    radar_vertices[3].u = 0.0f;
    radar_vertices[3].v = 1.0f;
    radar_middle.x = (radar_vertices[1].x - radar_vertices[0].x) * 0.5f + radar_vertices[0].x;
    radar_middle.z = (radar_vertices[2].y - radar_vertices[0].y) * 0.5f + radar_vertices[0].y;
    memcpy(radar_corners, radar_vertices, sizeof(radar_corners));
}

// GLOBAL: SPEL 0x4d9e44
extern int player_chunk;
// FUNCTION: SPEL 0x45bae0
void reload_texture(int texture);

// Draws the road round the player in the radar's texture, with the racers, the police cars that have
// their siren on and the player.
// FUNCTION: SPEL 0x41d040
void update_radar()
{
    int cops = 0;
    if (!radar_ready)
        fatal_error("%s (%d) Radar not initted!", "C:\\work\\A2racII\\Game\\gfx_radr.cpp", 725);
    int *info = (int *)&d3d_texture_list[radar_texture];
    int width = info[9];
    int height = info[10];
    int surface = info[1];
    int x, y, x0, y0, x1, y1, x2, y2;
    int cop_x[20], cop_y[20];
    RadarRect r;
    chunk_to_radar(player_chunk, &x, &y);
    chunk_to_radar(vehicles[racer_slots[0].object].chunk, &x0, &y0);
    chunk_to_radar(vehicles[racer_slots[1].object].chunk, &x1, &y1);
    chunk_to_radar(vehicles[racer_slots[2].object].chunk, &x2, &y2);
    for (int i = 0; i < 20; i++)
        if (siren_list[i] != -1) {
            chunk_to_radar(vehicles[siren_list[i]].chunk, &cop_x[cops], &cop_y[cops]);
            cops++;
        }
    place_radar_window(&r, x, y);
    blit_surface((int)radar_surface, surface, r.left, r.top, r.right, r.bottom, 2, 2, width - 2, height - 2, 0);
    blit_to_radar(surface, x0 - r.left, y0 - r.top, 0);
    blit_to_radar(surface, x1 - r.left, y1 - r.top, 0);
    blit_to_radar(surface, x2 - r.left, y2 - r.top, 0);
    for (i = 0; i < cops; i++)
        blit_to_radar(surface, cop_x[i] - r.left, cop_y[i] - r.top, 2);
    blit_to_radar(surface, x - r.left, y - r.top, 1);
    reload_texture(radar_texture);
}

// FUNCTION: SPEL 0x465620
void unlock_surface(RadarSurface *surface, void *data);

// Draws the whole road once: a dark line and a light one in it. The name is the game's own.
// FUNCTION: SPEL 0x41c9a0
void draw_road_in_radar_surface()
{
    trace("Entry draw_road_in_radar_surface\n");
    if (!road_box.left && !road_box.top && !road_box.right && !road_box.bottom)
        fatal_error("%s (%d) Road bounding box not initted!", "C:\\work\\A2racII\\Game\\gfx_radr.cpp", 296);
    int count = chunk_count;
    int pitch;
    unsigned char *bytes;
    unsigned short *words;
    if (lores)
        bytes = (unsigned char *)lock_surface_pitch(radar_surface, &pitch);
    else
        words = (unsigned short *)lock_surface_pitch(radar_surface, &pitch);
    unsigned long light = palette_color(13, 8);
    unsigned long dark = palette_color(0, 8);
    for (int i = 0; i < count; i++) {
        D3DVECTOR pos = chunks[i].pos;
        int x = ((int)pos.x - road_box.left) / 60;
        int y = (road_box.bottom - (int)pos.z) / 60;
        if (x < 0)
            x = 0;
        if (x >= radar_width)
            x = radar_width - 1;
        if (y < 0)
            y = 0;
        if (y >= radar_height)
            y = radar_height - 1;
        int j, k;
        if (lores) {
            bytes[y * pitch + x] = (unsigned char)light;
            for (j = -2; j < 2; j++)
                for (k = -2; k < 2; k++) {
                    int at = (k + y) * pitch + j + x;
                    if (bytes[at] != light)
                        bytes[at] = (unsigned char)dark;
                }
            for (j = -1; j < 2; j++)
                for (k = -1; k < 2; k++)
                    bytes[(k + y) * pitch + j + x] = (unsigned char)light;
        } else {
            words[(pitch >> 1) * y + x] = (unsigned short)light;
            for (j = -3; j < 4; j++)
                for (k = -3; k < 4; k++) {
                    int at = (k + y) * (pitch >> 1) + j + x;
                    if (words[at] != light)
                        words[at] = (unsigned short)dark;
                }
            for (j = -1; j < 2; j++)
                for (k = -1; k < 2; k++)
                    words[(k + y) * (pitch >> 1) + j + x] = (unsigned short)light;
        }
    }
    if (lores)
        unlock_surface(radar_surface, bytes);
    else
        unlock_surface(radar_surface, words);
}
