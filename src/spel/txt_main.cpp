// txt_main.cpp: the pictures that are put into textures during the race. The file is named by its
// __FILE__; the names are ours.
// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);

struct TextureSpot {
    int lores_anim;          // +0x00
    int anim;                // +0x04
    int x, y;                // +0x08 where it goes
    char pad10[0x44];
    int texture;             // +0x54
};
// GLOBAL: SPEL 0x48c968
extern TextureSpot texture_spots[16];
struct TextureInfo {
    int f00;
    int surface;             // +0x04
    char pad08[0x1c];
    int width;               // +0x24
    int height;              // +0x28
    char pad2c[8];
    float u, v;              // +0x34 where it is in its page
    char pad3c[12];
};
// GLOBAL: SPEL 0x4eaa28
extern TextureInfo *d3d_texture_list;
struct Anim {
    int count;               // +0x00
    int f04, f08;
};
// GLOBAL: SPEL 0x4efc64
extern Anim *anims;
struct Sprite {
    int data;
    int surface;             // +0x04
    int width;               // +0x08
    int height;              // +0x0c
    int f10, f14, f18, f1c;
};
struct Rect {
    int left, top, right, bottom;
};
// GLOBAL: SPEL 0x4eff90
extern Sprite *track_data;
// GLOBAL: SPEL 0x4d9aa4
extern int f_4d9aa4;
// GLOBAL: SPEL 0x4d9aac
extern int f_4d9aac;
// GLOBAL: SPEL 0x4d9a70
extern int lores;
// FUNCTION: SPEL 0x41bf70
int anim_frame_index(const char *file, int line, int anim, int frame);
// FUNCTION: SPEL 0x4697c0
int blit_surface(int from, int to, int sx, int sy, int sw, int sh, int x, int y, int x2, int y2, int mode);
// FUNCTION: SPEL 0x45bae0
void reload_texture(int i);

#define TXT_MAIN "C:\\work\\A2racII\\Game\\txt_main.cpp"

// FUNCTION: SPEL 0x42ae90
void blit_anim_frame_to_texture(int spot, int frame)
{
    int anim;
    if (!f_4d9aa4)
        return;
    if (spot < 0 || spot >= 16)
        fatal_error("%s (%d) Index in array incorrect: %d", TXT_MAIN, 89, spot);
    int texture = texture_spots[spot].texture;
    int px, py;
    if (!f_4d9aac) {
        px = (int)(d3d_texture_list[0].width * d3d_texture_list[texture].u);
        py = (int)(d3d_texture_list[0].height * d3d_texture_list[texture].v);
    } else {
        px = 0;
        py = 0;
    }
    if (lores)
        anim = texture_spots[spot].lores_anim;
    else
        anim = texture_spots[spot].anim;
    int x = texture_spots[spot].x + px;
    int y = texture_spots[spot].y + py;
    int count = anims[anim].count;
    if (frame < 0 || frame >= count)
        fatal_error("%s (%d) Incorrect animation frame while trying to blit to texture!\n Texture index: %d, frame: %d", TXT_MAIN, 125, spot, frame);
    Sprite *s = &track_data[anim_frame_index(TXT_MAIN, 129, anim, frame)];
    int width = s->width;
    int from = s->surface;
    int height = s->height;
    int page = f_4d9aac ? texture : 0;
    int page_width = d3d_texture_list[page].width;
    int page_height = d3d_texture_list[page].height;
    int to = d3d_texture_list[page].surface;
    Rect from_part, to_part;
    from_part.left = 0;
    from_part.top = 0;
    from_part.right = width - 1;
    from_part.bottom = height - 1;
    to_part.left = x;
    to_part.top = y;
    to_part.right = x + width - 1;
    to_part.bottom = y + height - 1;
    if (to_part.left < 0 || to_part.top < 0 || to_part.right >= page_width || to_part.bottom >= page_height)
        fatal_error("%s (%d) Blitting texture outside texture surface! \nCoords: %d, %d, %d, %d   Texture dimensions: %d, %d", TXT_MAIN, 169, to_part.left, to_part.top, to_part.right, to_part.bottom, page_width, page_height);
    blit_surface(from, to, from_part.left, from_part.top, from_part.right, from_part.bottom,
        to_part.left, to_part.top, to_part.right, to_part.bottom, 0);
    reload_texture(page);
}
