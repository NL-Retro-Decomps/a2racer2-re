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
