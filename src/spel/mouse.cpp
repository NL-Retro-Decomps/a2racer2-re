// mouse.cpp: the mouse pointer.
// The file is named by its __FILE__, "C:\work\winlib\Mouse.cpp". Function names that a
// message gives are the game's own, the others are ours.
void fatal_error(const char *fmt, ...);

// Built like the input library, without /Ob2.
#pragma auto_inline(off)

// USER32's, through the import table.
extern "C" __declspec(dllimport) int __stdcall ShowCursor(int show);

// 1 the Windows pointer, 2 one the game draws (LIKELY, by what mouse_hide does).
// GLOBAL: SPEL 0x4a1810
extern int mouse_type;
// GLOBAL: SPEL 0x4f0060
extern int mouse_initialised;
// GLOBAL: SPEL 0x4f0064
extern int mouse_is_on;
// GLOBAL: SPEL 0x4f006c
extern int mouse_shown;

// FUNCTION: SPEL 0x46e260
void draw_mouse(int show);

// FUNCTION: SPEL 0x46dd20
int get_mouse_type()
{
    if (!mouse_initialised)
        fatal_error(" %s(%d) : (get_mouse_type) mouse not initialised", "C:\\work\\winlib\\Mouse.cpp", 64);
    return mouse_type;
}

// FUNCTION: SPEL 0x46dd50
void set_mouse_type(int type)
{
    if (mouse_initialised)
        fatal_error(" %s(%d) : (set_mouse_type) Can't change type if mouse is already initialised", "C:\\work\\winlib\\Mouse.cpp", 85);
    if (type > 0 && type <= 2)
        mouse_type = type;
    else
        fatal_error(" %s(%d) : (set_mouse_type) Unknow mouse type (%d)", "C:\\work\\winlib\\Mouse.cpp", 95, type);
}

// FUNCTION: SPEL 0x46dec0
void mouse_hide()
{
    if (mouse_shown && mouse_is_on) {
        switch (mouse_type) {
            case 1:
                ShowCursor(0);
                break;
            case 2:
                draw_mouse(0);
            default:
                ShowCursor(0);
        }
        mouse_shown = 0;
    }
}

// FUNCTION: SPEL 0x46df00
int mouse_visible()
{
    return mouse_is_on && mouse_shown;
}

// FUNCTION: SPEL 0x46df20
void mouse_off()
{
    if (!mouse_initialised)
        fatal_error(" %s(%d) : (mouse_off) Mouse is not initialised", "C:\\work\\winlib\\Mouse.cpp", 309);
    if (mouse_is_on) {
        mouse_hide();
        mouse_is_on = 0;
    }
}

extern "C" __declspec(dllimport) void *__stdcall LoadCursorA(void *instance, const char *name);
extern "C" __declspec(dllimport) void *__stdcall SetCursor(void *cursor);
// GLOBAL: SPEL 0x4a17ec
extern int mouse_f_4a17ec;
// GLOBAL: SPEL 0x4a17f0
extern int mouse_f_4a17f0;
// GLOBAL: SPEL 0x4a1808
extern int mouse_anim;
// GLOBAL: SPEL 0x4f0058
extern long mouse_x;
// GLOBAL: SPEL 0x4f005c
extern long mouse_y;
// GLOBAL: SPEL 0x4f0080
extern void *mouse_cursor;
// FUNCTION: SPEL 0x46df60
void get_mouse_pos(long *x, long *y, int *buttons);
// FUNCTION: SPEL 0x46e4b0
void redraw_mouse(int focus);
// FUNCTION: SPEL 0x46e540
void show_mouse(int focus);

// FUNCTION: SPEL 0x46e5f0
int handle_mouse()
{
    int buttons;
    if (!mouse_initialised)
        fatal_error(" %s(%d) : (handle_mouse) Mouse is not initialised", "C:\\work\\winlib\\Mouse.cpp", 751);
    get_mouse_pos(&mouse_x, &mouse_y, &buttons);
    if (mouse_is_on && mouse_shown) {
        switch (mouse_type) {
            case 1:
                SetCursor(mouse_cursor);
                break;
            case 2:
                if (mouse_f_4a17ec != mouse_x || mouse_f_4a17f0 != mouse_y) {
                    redraw_mouse(0);
                    show_mouse(0);
                }
                break;
        }
    }
    return 0;
}

struct ColorKey {
    unsigned long low, high;
};
struct MouseSurface;
struct MouseSurfaceMethods {
    void *slots[29];
    long (__stdcall *SetColorKey)(MouseSurface *self, unsigned long flags, ColorKey *key); // +0x74
};
struct MouseSurface {
    MouseSurfaceMethods *lpVtbl;
};
// What the pointer covers.
// GLOBAL: SPEL 0x4f0084
extern MouseSurface *mouse_background;
// GLOBAL: SPEL 0x49e8b0
extern unsigned long key_colour;
// GLOBAL: SPEL 0x4eacbc
extern int f_4eacbc;
// GLOBAL: SPEL 0x4eac14
extern unsigned long f_4eac14;
// FUNCTION: SPEL 0x465690
MouseSurface *create_surface(int width, int height);
// FUNCTION: SPEL 0x468380
unsigned long palette_color(unsigned long colour, int bits);
// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result);

// FUNCTION: SPEL 0x46dda0
int init_mouse()
{
    ColorKey key;
    unsigned long colour;
    key.high = key_colour;
    key.low = key_colour;
    switch (mouse_type) {
        case 1:
            mouse_cursor = LoadCursorA(0, (const char *)0x7f00);
            if (!mouse_cursor)
                fatal_error(" %s(%d) : (init_mouse) Unable to load default windows cursor", "C:\\work\\winlib\\Mouse.cpp", 122);
            break;
        case 2:
            if (mouse_anim == -1)
                fatal_error(" %s(%d) : (init_mouse) No mouse_anim initialised", "C:\\work\\winlib\\Mouse.cpp", 128);
            mouse_background = create_surface(64, 64);
            if (f_4eacbc) {
                if (f_4eacbc != 4)
                    colour = palette_color(key_colour, 8);
                else
                    colour = palette_color(f_4eac14, 24);
            } else
                colour = key_colour;
            key.high = colour;
            key.low = colour;
            long result = mouse_background->lpVtbl->SetColorKey(mouse_background, 8, &key);
            if (result)
                fatal_error(" %s(%d) : failed to set color key(%s)\n", "C:\\work\\winlib\\Mouse.cpp", 159, dd_error(result));
            break;
    }
    mouse_initialised = 1;
    return 1;
}
