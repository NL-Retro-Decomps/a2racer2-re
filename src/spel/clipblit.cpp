// Clipblit.cpp: the drawing limits. The file is named by its __FILE__; the names are ours.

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
