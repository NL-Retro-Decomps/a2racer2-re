// Clipblit.cpp: the drawing limits. The file is named by its __FILE__; the names are ours.
#include <windows.h>  // clip_blit does not match without these two
#include <stdio.h>

// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);
// GLOBAL: SPEL 0x49e72c
extern int display_width;
// GLOBAL: SPEL 0x49e730
extern int display_height;
// GLOBAL: SPEL 0x4eacc4
extern int clip_bottom;
// GLOBAL: SPEL 0x4eacc8
extern int clip_right;
// GLOBAL: SPEL 0x4eaccc
extern int clip_left;
// GLOBAL: SPEL 0x4eacd0
extern int clip_top;
// GLOBAL: SPEL 0x4eacd8
extern int clip_set;

// FUNCTION: SPEL 0x468940
void set_clip(int left, int top, int right, int bottom)
{
    if (left < 0 || left > right)
        fatal_error(" %s(%d) : illegal clipping limit top x.", "C:\\work\\winlib\\Clipblit.cpp", 59);
    if (top < 0 || top > bottom)
        fatal_error(" %s(%d) : illegal clipping limit top y.", "C:\\work\\winlib\\Clipblit.cpp", 62);
    if (right > display_width)
        fatal_error(" %s(%d) : illegal clipping limit bottom x.", "C:\\work\\winlib\\Clipblit.cpp", 65);
    if (bottom > display_height)
        fatal_error(" %s(%d) : illegal clipping limit bottom y.", "C:\\work\\winlib\\Clipblit.cpp", 68);
    clip_left = left;
    clip_top = top;
    clip_right = right;
    clip_bottom = bottom;
    clip_set = 1;
}

struct ClipSurfaceDescription {
    unsigned long size;      // +0x00
    unsigned long flags;     // +0x04
    long height;             // +0x08
    long width;              // +0x0c
    char pad10[0x5c];
};
struct ClipSurface;
struct ClipSurfaceMethods {
    void *slots[5];
    long (__stdcall *Blt)(ClipSurface *self, void *to, ClipSurface *from, void *part, unsigned long flags, void *effects); // +0x14
    void *slots18[16];
    long (__stdcall *GetSurfaceDesc)(ClipSurface *self, ClipSurfaceDescription *d); // +0x58
    void *slot5c;
    long (__stdcall *IsLost)(ClipSurface *self);                             // +0x60
    void *slots64[2];
    long (__stdcall *Restore)(ClipSurface *self);                            // +0x6c
};
struct ClipSurface {
    ClipSurfaceMethods *lpVtbl;
};
struct ClipRect {
    long left, top, right, bottom;
};
// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result);

// The name is the game's own, by the messages.
// FUNCTION: SPEL 0x469a20
int blt_surf_2_surf(ClipSurface *source, ClipSurface *dest)
{
    ClipRect to, from;
    ClipSurfaceDescription s, d;
    long result;
    s.size = sizeof(s);
    s.flags = 6;
    d.size = sizeof(d);
    d.flags = 6;
    result = source->lpVtbl->GetSurfaceDesc(source, &s);
    if (result)
        fatal_error(" %s(%d) : DDError: blt_surf_2_surf : getting source surface desc (%s).", "C:\\work\\winlib\\Clipblit.cpp", 1498, dd_error(result));
    result = dest->lpVtbl->GetSurfaceDesc(dest, &d);
    if (result)
        fatal_error(" %s(%d) : DDError: blt_surf_2_surf : getting dest surface desc (%s).", "C:\\work\\winlib\\Clipblit.cpp", 1502, dd_error(result));
    from.left = 0;
    from.top = 0;
    from.right = s.width;
    from.bottom = s.height;
    to.left = 0;
    to.top = 0;
    to.right = d.width;
    to.bottom = d.height;
    result = dest->lpVtbl->Blt(dest, &to, source, &from, 0x1000000, 0);
    return result == 0;
}

#define CLIPBLIT "C:\\work\\winlib\\Clipblit.cpp"
struct ClipGlyphImage {
    ClipSurface *surface;    // +0x00
    int width;               // +0x04
    int height;              // +0x08
};
struct ClipGlyph {
    ClipGlyphImage *image;   // +0x00
    int picture;             // +0x04
    int kind;                // +0x08 0: none, 1: its own surface, 2: a picture
};
struct ClipFont {
    char pad00[0x64];
    int count;               // +0x64
    ClipGlyph *glyphs;       // +0x68
};
struct ClipPicture {
    void *data;              // +0x00
    ClipSurface *surface;    // +0x04
    int width;               // +0x08
    int height;              // +0x0c
    int f10, f14, kind, f1c;
};
// GLOBAL: SPEL 0x4ead08
extern ClipFont *current_font;
// GLOBAL: SPEL 0x4eff90
extern ClipPicture *track_data;
// GLOBAL: SPEL 0x4a0268
extern int f_4a0268;
// GLOBAL: SPEL 0x4eabd8
extern ClipSurface *back_buffer;
// GLOBAL: SPEL 0x4eabdc
extern ClipSurface *front_buffer;
// GLOBAL: SPEL 0x4eabc0
extern ClipSurface *third_surface;
// FUNCTION: SPEL 0x465670
void restore_surface(ClipSurface *surface);
// FUNCTION: SPEL 0x464ca0
void trace(const char *fmt, ...);

// Draws a letter within the limits. The errors tell the size of a picture with the letter's number.
// Not matching yet.
// FUNCTION: SPEL 0x4693e0
void draw_glyph(int focus, int c, int x, int y)
{
    ClipRect from, to;
    int w, h, u, v;
    long result;
    u = 0;
    v = 0;
    if (c < 0 || c >= current_font->count)
        fatal_error(" %s(%d) : illegal character index %d (max=%d)\n" CLIPBLIT, 1115, c, current_font->count);
    ClipFont *font = current_font;
    switch (font->glyphs[c].kind) {
    case 0:
        break;
    case 1:
        w = current_font->glyphs[c].image->width;
        h = current_font->glyphs[c].image->height;
        if (!clip_set)
            fatal_error(" %s(%d) : no clipping limit set\n", CLIPBLIT, 1134);
        if (x + w < clip_left || x > clip_right || y + h < clip_top || y > clip_bottom)
            return;
        if (y < clip_top) {
            v = clip_top - y;
            y = clip_top;
            h -= v;
            if (h <= 0)
                return;
        }
        if (y + h > clip_bottom) {
            h = clip_bottom - y;
            if (h <= 0)
                return;
        }
        if (x < clip_left) {
            u = clip_left - x;
            x = clip_left;
            w -= u;
            if (w <= 0)
                return;
        }
        if (x + w > clip_right) {
            w = clip_right - x;
            if (w <= 0)
                return;
        }
        if (f_4a0268)
            x = x / 2 * 2;
        to.left = x;
        to.right = x + w;
        to.top = y;
        to.bottom = y + h;
        from.left = u;
        from.right = u + w;
        from.top = v;
        from.bottom = v + h;
        if (current_font->glyphs[c].image->surface->lpVtbl->IsLost(current_font->glyphs[c].image->surface)) {
            trace(" %s(%d) : had to restore %d\n", CLIPBLIT, 1197, c);
            current_font->glyphs[c].image->surface->lpVtbl->Restore(current_font->glyphs[c].image->surface);
        }
        switch (focus) {
        case 2:
            restore_surface(third_surface);
            result = third_surface->lpVtbl->Blt(third_surface, &to, current_font->glyphs[c].image->surface, &from, 0x1008000, 0);
            if (result)
                fatal_error(" %s(%d) : set mem image (%d) to buffer screen blitting error (%d,%d) , (%d,%d) , (%d,%d) (%d,%d) (%s).", CLIPBLIT, 1223, c, x, y, w, h, u, v, track_data[c].width, track_data[c].height, dd_error(result));
            break;
        case 1:
            restore_surface(front_buffer);
            result = front_buffer->lpVtbl->Blt(front_buffer, &to, current_font->glyphs[c].image->surface, &from, 0x1008000, 0);
            if (result)
                fatal_error(" %s(%d) : set mem image (%d) to back screen blitting error (%d,%d) , (%d,%d) , (%d,%d) (%d,%d) (%s).", CLIPBLIT, 1215, c, x, y, w, h, u, v, track_data[c].width, track_data[c].height, dd_error(result));
            break;
        case 0:
            restore_surface(back_buffer);
            result = back_buffer->lpVtbl->Blt(back_buffer, &to, current_font->glyphs[c].image->surface, &from, 0x1008000, 0);
            if (result)
                fatal_error(" %s(%d) : set mem image (%d) to screen blitting error (%d,%d) , (%d,%d) , (%d,%d) (%d,%d) (%s).", CLIPBLIT, 1207, c, x, y, w, h, u, v, track_data[c].width, track_data[c].height, dd_error(result));
            break;
        }
        break;
    }
}

// Copies a part of a surface to a part of another; the parts are kept within the surfaces.
// FUNCTION: SPEL 0x4697c0
void blit_surface(ClipSurface *source, ClipSurface *dest, int left, int top, int right, int bottom, int to_left, int to_top, int to_right, int to_bottom, int flags)
{
    ClipRect to, from;
    ClipSurfaceDescription s, d;
    unsigned long how = 0x1000000;
    long result;
    s.size = sizeof(s);
    s.flags = 6;
    d.size = sizeof(d);
    d.flags = 6;
    result = source->lpVtbl->GetSurfaceDesc(source, &s);
    if (result)
        fatal_error(" %s(%d) : DDError: blt_surf_2_surf : getting source surface desc (%s).", CLIPBLIT, 1392, dd_error(result));
    result = dest->lpVtbl->GetSurfaceDesc(dest, &d);
    if (result)
        fatal_error(" %s(%d) : DDError: blt_surf_2_surf : getting dest surface desc (%s).", CLIPBLIT, 1396, dd_error(result));
    if (flags & 8)
        how = 0x1008000;
    if (left < 0)
        left = 0;
    if (top < 0)
        top = 0;
    if (to_left < 0)
        to_left = 0;
    if (to_top < 0)
        to_top = 0;
    if (right <= 0 || bottom <= 0)
        return;
    if (left > s.width || top > s.height)
        return;
    if (to_right <= 0 || to_bottom <= 0)
        return;
    if (to_left > d.width || to_top > d.height)
        return;
    if (right > s.width)
        right = s.width;
    if (bottom > s.height)
        bottom = s.height;
    if (to_right > d.width)
        to_right = d.width;
    if (to_bottom > d.height)
        to_bottom = d.height;
    if (left == right || top == bottom || to_left == to_right || to_top == to_bottom)
        return;
    from.left = left;
    from.right = right;
    from.top = top;
    from.bottom = bottom;
    to.left = to_left;
    to.right = to_right;
    to.top = to_top;
    to.bottom = to_bottom;
    if (to.right <= 0 || to.bottom <= 0 || from.right <= 0 || from.bottom <= 0)
        return;
    result = dest->lpVtbl->Blt(dest, &to, source, &from, how, 0);
    if (result)
        fatal_error(" %s(%d) : blt_surf_2_surf blitting error (%s).", CLIPBLIT, 1455, dd_error(result));
}

// Copies a part of one screen to a part of another; flag 8 leaves the transparent colour out.
// FUNCTION: SPEL 0x4689f0
void fn_4689f0(int source, int dest, int left, int top, int right, int bottom, int to_left, int to_top, int to_right, int to_bottom, unsigned char f)
{
    ClipRect to, from;
    long result;
    unsigned long flags = 0x1000000;
    if (f & 8)
        flags |= 0x8000;
    if (right < 0 || left > display_width || bottom < 0 || top > display_height)
        return;
    if (left < 0)
        left = 0;
    if (top < 0)
        top = 0;
    if (bottom > display_height)
        bottom = display_height;
    if (right > display_width)
        right = display_width;
    if (left >= right || top >= bottom)
        return;
    to.left = to_left;
    to.right = to_right;
    to.top = to_top;
    to.bottom = to_bottom;
    from.left = left;
    from.right = right;
    from.top = top;
    from.bottom = bottom;
    switch (dest) {
    default:
        fatal_error(" %s(%d) : unidentified focus error (%d).\n", CLIPBLIT, 408, source);
        break;
    case 2:
        restore_surface(third_surface);
        switch (source) {
        case 2:
            result = third_surface->lpVtbl->Blt(third_surface, &to, third_surface, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 370, dd_error(result));
            break;
        case 1:
            restore_surface(front_buffer);
            result = third_surface->lpVtbl->Blt(third_surface, &to, front_buffer, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 364, dd_error(result));
            break;
        case 0:
            restore_surface(back_buffer);
            result = third_surface->lpVtbl->Blt(third_surface, &to, back_buffer, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 355, dd_error(result));
            break;
        }
        break;
    case 1:
        restore_surface(front_buffer);
        switch (source) {
        case 2:
            restore_surface(third_surface);
            result = front_buffer->lpVtbl->Blt(front_buffer, &to, third_surface, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 402, dd_error(result));
            break;
        case 1:
            result = front_buffer->lpVtbl->Blt(front_buffer, &to, front_buffer, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 393, dd_error(result));
            break;
        case 0:
            restore_surface(back_buffer);
            result = front_buffer->lpVtbl->Blt(front_buffer, &to, back_buffer, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 387, dd_error(result));
            break;
        }
        break;
    case 0:
        restore_surface(back_buffer);
        switch (source) {
        case 2:
            restore_surface(third_surface);
            result = back_buffer->lpVtbl->Blt(back_buffer, &to, third_surface, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 338, dd_error(result));
            break;
        case 1:
            restore_surface(front_buffer);
            result = back_buffer->lpVtbl->Blt(back_buffer, &to, front_buffer, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 329, dd_error(result));
            break;
        case 0:
            result = back_buffer->lpVtbl->Blt(back_buffer, &to, back_buffer, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 320, dd_error(result));
            break;
        }
        break;
    }
}

// GLOBAL: SPEL 0x4a0cb8
extern int track_count;
// GLOBAL: SPEL 0x4eabb4
extern int back_pitch;
// GLOBAL: SPEL 0x4eabc8
extern int front_pitch;
// GLOBAL: SPEL 0x4eabd4
extern int third_pitch;
// FUNCTION: SPEL 0x4653b0
void *lock_surface(ClipSurface *surface);
// FUNCTION: SPEL 0x465620
void unlock_surface(ClipSurface *surface, void *data);
// The drawing of a picture in memory is gone from the game.
// FUNCTION: SPEL 0x415990
void sequence_none(void *screen, void *data, int x, int y, int w, int h, int skip, int pitch);

// Draws a picture within the limits. Mode 1: clip a picture in memory; 2: the place is of its corner
// and not of its middle; 4: with its transparent colour.
// FUNCTION: SPEL 0x468db0
void clip_blit(int focus, int index, int x, int y, int mode)
{
    ClipRect from, to;
    int w, h, u, v, pitch, skip;
    long result;
    void *screen;
    char *data;
    unsigned long flags = 0x1008000;
    if (index < 0 || index > track_count)
        fatal_error(" %s(%d) : illegal array index %d\n", CLIPBLIT, 690, index);
    if (!track_data[index].f1c)
        fatal_error(" %s(%d) : blt with unallocated mem image %d\n", CLIPBLIT, 693, index);
    if (track_data[index].kind == 4) {
        switch (focus) {
        default:
            fatal_error(" %s(%d) : unidentified focus error (%d).\n", CLIPBLIT, 712, focus);
            break;
        case 2:
            screen = lock_surface(third_surface);
            pitch = third_pitch;
            break;
        case 1:
            screen = lock_surface(front_buffer);
            pitch = front_pitch;
            break;
        case 0:
            screen = lock_surface(back_buffer);
            pitch = back_pitch;
            break;
        }
        w = track_data[index].width;
        h = track_data[index].height;
        if (!(mode & 2)) {
            x -= track_data[index].f10;
            y -= track_data[index].f14;
        }
        data = (char *)track_data[index].data;
        if (mode & 1) {
            skip = 0;
            if (!clip_set)
                fatal_error(" %s(%d) : no clipping limit set\n", CLIPBLIT, 733);
            if (x + w < clip_left || x > clip_right || y + h < clip_top || y > clip_bottom)
                return;
            if (y < clip_top) {
                data += (clip_top - y) * w;
                h -= clip_top - y;
                y = clip_top;
                if (h <= 0)
                    return;
            }
            if (y + h > clip_bottom) {
                h = clip_bottom - y;
                if (h <= 0)
                    return;
            }
            if (x < clip_left) {
                skip = clip_left - x;
                data += skip;
                w -= skip;
                x = clip_left;
                if (w <= 0)
                    return;
            }
            if (x + w > clip_right) {
                skip = w - clip_right + x;
                w = clip_right - x;
                if (w <= 0)
                    return;
            }
            sequence_none(screen, data, x, y, w, h, skip, pitch);
        } else
            sequence_none(screen, data, x, y, w, h, 0, pitch);
        switch (focus) {
        default:
            fatal_error(" %s(%d) : unidentified focus error (%d).\n", CLIPBLIT, 841, focus);
            break;
        case 2:
            unlock_surface(third_surface, screen);
            break;
        case 1:
            unlock_surface(front_buffer, screen);
            break;
        case 0:
            unlock_surface(back_buffer, screen);
            break;
        }
        return;
    }
    u = 0;
    v = 0;
    if (mode & 4)
        flags = 0x1000000;
    w = track_data[index].width;
    h = track_data[index].height;
    if (!(mode & 2)) {
        x -= track_data[index].f10;
        y -= track_data[index].f14;
    }
    if (!clip_set)
        fatal_error(" %s(%d) : no clipping limit set\n", CLIPBLIT, 866);
    if (x + w < clip_left || x > clip_right || y + h < clip_top || y > clip_bottom)
        return;
    if (y < clip_top) {
        v = clip_top - y;
        y = clip_top;
        h -= v;
        if (h <= 0)
            return;
    }
    if (y + h > clip_bottom) {
        h = clip_bottom - y;
        if (h <= 0)
            return;
    }
    if (x < clip_left) {
        u = clip_left - x;
        x = clip_left;
        w -= u;
        if (w <= 0)
            return;
    }
    if (x + w > clip_right) {
        w = clip_right - x;
        if (w <= 0)
            return;
    }
    to.left = x;
    to.right = x + w;
    to.top = y;
    to.bottom = y + h;
    from.left = u;
    from.right = u + w;
    from.top = v;
    from.bottom = v + h;
    if (track_data[index].surface->lpVtbl->IsLost(track_data[index].surface)) {
        trace(" %s(%d) : had to restore %d\n", CLIPBLIT, 925, index);
        track_data[index].surface->lpVtbl->Restore(track_data[index].surface);
    }
    switch (focus) {
    case 2:
        restore_surface(third_surface);
        result = third_surface->lpVtbl->Blt(third_surface, &to, track_data[index].surface, &from, flags, 0);
        if (result)
            fatal_error(" %s(%d) : set mem image (%d) to buffer screen blitting error (%d,%d) , (%d,%d) , (%d,%d) (%d,%d) (%s).", CLIPBLIT, 952, index, x, y, w, h, u, v, track_data[index].width, track_data[index].height, dd_error(result));
        break;
    case 1:
        restore_surface(front_buffer);
        result = front_buffer->lpVtbl->Blt(front_buffer, &to, track_data[index].surface, &from, flags, 0);
        if (result)
            fatal_error(" %s(%d) : set mem image (%d) to back screen blitting error (%d,%d) , (%d,%d) , (%d,%d) (%d,%d) (%s).", CLIPBLIT, 944, index, x, y, w, h, u, v, track_data[index].width, track_data[index].height, dd_error(result));
        break;
    case 0:
        restore_surface(back_buffer);
        result = back_buffer->lpVtbl->Blt(back_buffer, &to, track_data[index].surface, &from, flags, 0);
        if (result)
            fatal_error(" %s(%d) : set mem image (%d) to screen blitting error (%d,%d) , (%d,%d) , (%d,%d) (%d,%d) (%s).", CLIPBLIT, 936, index, x, y, w, h, u, v, track_data[index].width, track_data[index].height, dd_error(result));
        break;
    }
}
