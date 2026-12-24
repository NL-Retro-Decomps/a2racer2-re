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
