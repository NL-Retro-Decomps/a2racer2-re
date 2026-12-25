// xvgainit.cpp: starts the 2D library: the window, DirectDraw and the three surfaces. In the game's
// Initlib.cpp, as its __FILE__ says; the names are ours.
#include <windows.h>
#include <stdlib.h>
#include <time.h>

#define INITLIB "C:\\work\\winlib\\Initlib.cpp"

// FUNCTION: SPEL 0x464ca0
void trace(const char *fmt, ...);
// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);
// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result);

struct ColourKey {
    unsigned long low, high;
};
struct SurfaceDescription {
    unsigned long size;      // +0x00
    unsigned long flags;     // +0x04
    unsigned long f08[3];
    int back_buffers;        // +0x14
    unsigned long f18[20];
    unsigned long caps;      // +0x68
};
struct IScreenSurface {
    virtual long __stdcall QueryInterface(const GUID &id, void **to) = 0;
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
    virtual long __stdcall GetAttachedSurface(unsigned long *caps, IScreenSurface **surface) = 0; // +0x30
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
    virtual long __stdcall SetColorKey(unsigned long flags, ColourKey *key) = 0; // +0x74
};
struct IScreenDraw {
    virtual long __stdcall QueryInterface(const GUID &id, void **to) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual long __stdcall CreateSurface(SurfaceDescription *description, IScreenSurface **surface, void *outer) = 0; // +0x18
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
    virtual long __stdcall SetCooperativeLevel(void *window, unsigned long flags) = 0; // +0x50
    virtual long __stdcall SetDisplayMode(int width, int height, int bits, int rate, int flags) = 0; // +0x54
};
// The same interface as C sees it: two of the calls only match in this form.
struct ScreenSurfaceC;
struct ScreenSurfaceMethodsC {
    long (__stdcall *QueryInterface)(ScreenSurfaceC *self, const GUID &id, void **to);
};
struct ScreenSurfaceC {
    ScreenSurfaceMethodsC *lpVtbl;
};
// GLOBAL: SPEL 0x4803e8
extern const GUID IID_IDirectDrawSurface2;
// GLOBAL: SPEL 0x4803f8
extern const GUID IID_IDirectDraw2;

// GLOBAL: SPEL 0x4eabbc
extern IScreenDraw *display_draw;
// GLOBAL: SPEL 0x4eabc4
extern IScreenDraw *direct_draw;
// GLOBAL: SPEL 0x4eabd8
extern IScreenSurface *back_buffer;
// GLOBAL: SPEL 0x4eabdc
extern IScreenSurface *front_buffer;
// GLOBAL: SPEL 0x4eabc0
extern IScreenSurface *third_surface;
// The newer interface of each.
// GLOBAL: SPEL 0x4eabb8
extern IScreenSurface *back_buffer2;
// GLOBAL: SPEL 0x4eabe0
extern IScreenSurface *front_buffer2;
// GLOBAL: SPEL 0x4eabcc
extern IScreenSurface *third_surface2;
// GLOBAL: SPEL 0x4eabb4
extern long back_pitch;
// GLOBAL: SPEL 0x4eabc8
extern long front_pitch;
// GLOBAL: SPEL 0x4eabd4
extern long third_pitch;
// GLOBAL: SPEL 0x4eabe4
extern int back_ready;
// GLOBAL: SPEL 0x4eabe8
extern int front_ready;
// GLOBAL: SPEL 0x4eabec
extern int third_ready;
// GLOBAL: SPEL 0x4eabf0
extern int window_made;
// GLOBAL: SPEL 0x4eabf4
extern int draw_made;
// GLOBAL: SPEL 0x4eabf8
extern int back_made;
// GLOBAL: SPEL 0x4eabfc
extern int front_made;
// GLOBAL: SPEL 0x4eac00
extern int third_made;
// GLOBAL: SPEL 0x4eac04
extern int level_set;
// GLOBAL: SPEL 0x4eac08
extern int no_draw;
// GLOBAL: SPEL 0x4eabd0
extern HWND di_window;
// GLOBAL: SPEL 0x49e728
extern int display_mode;
// GLOBAL: SPEL 0x49e72c
extern int display_width;
// GLOBAL: SPEL 0x49e730
extern int display_height;
// GLOBAL: SPEL 0x49e734
extern int display_bits;
// GLOBAL: SPEL 0x49e738
extern int init_flags;
// GLOBAL: SPEL 0x49e73c
extern int full_screen;
// GLOBAL: SPEL 0x49e740
extern int init_f_49e740;
// GLOBAL: SPEL 0x4eacbc
extern int f_4eacbc;
// GLOBAL: SPEL 0x4eac14
extern unsigned long f_4eac14;
// GLOBAL: SPEL 0x49e8b0
extern int key_colour;

// FUNCTION: SPEL 0x465840
int can_lock(int focus);
// FUNCTION: SPEL 0x465500
void *lock_surface_pitch(IScreenSurface *surface, long *pitch);
// FUNCTION: SPEL 0x465620
void unlock_surface(IScreenSurface *surface, void *data);
// FUNCTION: SPEL 0x465710
IScreenSurface *create_surface_caps(int width, int height, unsigned long caps);
// FUNCTION: SPEL 0x465b90
void fn_465b90(int focus, int colour);
// FUNCTION: SPEL 0x468700
void find_pixel_format();
// FUNCTION: SPEL 0x468380
unsigned long palette_color(unsigned long colour, int bits);
// FUNCTION: SPEL 0x469b20
int init_palette();
// FUNCTION: SPEL 0x464ef0
void flip();
// FUNCTION: SPEL 0x465970
void copy_third_to_back();

// Makes the surfaces that are not there yet: the screen, the back screen and the third one.
// FUNCTION: SPEL 0x465bc0
void make_surfaces()
{
    ColourKey key;
    unsigned long caps;
    long result;
    key.low = key.high = key_colour;
    if (!back_made) {
        SurfaceDescription d;
retry:
        memset(&d, 0, sizeof(d));
        d.size = sizeof(d);
        if (full_screen) {
            d.flags = 0x21;
            d.caps = 0x2218;
        } else {
            d.flags = 1;
            d.caps = 0x2200;
        }
        d.back_buffers = full_screen;
        trace("creating\n");
        result = display_draw->CreateSurface(&d, &back_buffer, 0);
        if (result)
            fatal_error(" %s(%d) : could not create primary surface (%s).", INITLIB, 875, dd_error(result));
        result = back_buffer->QueryInterface(IID_IDirectDrawSurface2, (void **)&back_buffer2);
        if (result)
            fatal_error(" %s(%d) : could not create dd2 surface for screen\n", INITLIB, 878, dd_error(result));
        trace("locking\n");
        if (can_lock(0)) {
            back_ready = 1;
            void *data = lock_surface_pitch(back_buffer, &back_pitch);
            trace("locking inter\n");
            unlock_surface(back_buffer, data);
            trace("locking done\n");
        } else if (full_screen && !no_draw) {
            back_buffer->Release();
            back_buffer2->Release();
            full_screen = 0;
            goto retry;
        }
        trace("getting pixel format\n");
        find_pixel_format();
        switch (f_4eacbc) {
        default:
            key.low = key.high = palette_color(key_colour, 8);
            break;
        case 4:
            key.low = key.high = palette_color(f_4eac14, 24);
            break;
        case 0:
            key.low = key.high = key_colour;
            break;
        }
        result = back_buffer->SetColorKey(8, &key);
        if (result)
            fatal_error(" %s(%d) : failed to set color key(%s)\n", INITLIB, 929, dd_error(result));
        back_made = 1;
    }
    if (!front_made) {
        if (full_screen) {
            trace("back screen\n");
            caps = 4;
            result = back_buffer->GetAttachedSurface(&caps, &front_buffer);
            if (result)
                fatal_error(" %s(%d) : unable to create attached surface (%s).", INITLIB, 942, dd_error(result));
            result = front_buffer->QueryInterface(IID_IDirectDrawSurface2, (void **)&front_buffer2);
            if (result)
                fatal_error(" %s(%d) : unable to create attached surface (%s).", INITLIB, 946, dd_error(result));
            trace("back screen locking\n");
            if (can_lock(1)) {
                front_ready = 1;
                unlock_surface(front_buffer, lock_surface_pitch(front_buffer, &front_pitch));
                trace("back screen locking done\n");
            }
        } else {
            trace("back screen\n");
            front_buffer = create_surface_caps(display_width, display_height, 0x2800);
            result = ((ScreenSurfaceC *)front_buffer)->lpVtbl->QueryInterface((ScreenSurfaceC *)front_buffer, IID_IDirectDrawSurface2, (void **)&front_buffer2);
            if (result)
                fatal_error(" %s(%d) : unable to create attached surface (%s).", INITLIB, 960, dd_error(result));
            if (can_lock(1)) {
                front_ready = 1;
                unlock_surface(front_buffer, lock_surface_pitch(front_buffer, &front_pitch));
                trace("back screen locking done\n");
            }
        }
        switch (f_4eacbc) {
        default:
            key.low = key.high = palette_color(key_colour, 8);
            break;
        case 4:
            key.low = key.high = palette_color(f_4eac14, 24);
            break;
        case 0:
            key.low = key.high = key_colour;
            break;
        }
        result = front_buffer->SetColorKey(8, &key);
        if (result)
            fatal_error(" %s(%d) : failed to set color key(%s)\n", INITLIB, 999, dd_error(result));
        front_made = 1;
    }
    if (!third_made) {
        third_surface = create_surface_caps(display_width, display_height, 0x2800);
        result = ((ScreenSurfaceC *)third_surface)->lpVtbl->QueryInterface((ScreenSurfaceC *)third_surface, IID_IDirectDrawSurface2, (void **)&third_surface2);
        if (result)
            fatal_error(" %s(%d) : query interface for surface 1 ptr (%s).", INITLIB, 1008, dd_error(result));
        if (can_lock(2)) {
            third_ready = 1;
            unlock_surface(third_surface, lock_surface_pitch(third_surface, &third_pitch));
        }
        switch (f_4eacbc) {
        default:
            key.low = key.high = palette_color(key_colour, 8);
            break;
        case 4:
            key.low = key.high = palette_color(f_4eac14, 24);
            break;
        case 0:
            key.low = key.high = key_colour;
            break;
        }
        result = third_surface->SetColorKey(8, &key);
        if (result)
            fatal_error(" %s(%d) : failed to set color key(%s)\n", INITLIB, 1045, dd_error(result));
        third_made = 1;
    }
    trace("init palette done\n");
    init_palette();
    fn_465b90(2, 0);
    fn_465b90(1, 0);
    flip();
}

struct DisplayCard;
// FUNCTION: SPEL 0x46d270
int find_display_cards();
// FUNCTION: SPEL 0x46d290
GUID *choose_display_card(int kind);
// FUNCTION: SPEL 0x46d3f0
int list_modes();
// FUNCTION: SPEL 0x46d450
int is_mode_available(int mode);
// FUNCTION: SPEL 0x468940
void set_clip(int left, int top, int right, int bottom);
// FUNCTION: SPEL 0x46cd30
int read_system_info();
// FUNCTION: SPEL 0x46f180
long __stdcall window_procedure(HWND window, unsigned int message, unsigned int wparam, long lparam);
// FUNCTION: SPEL 0x47d416
extern "C" long __stdcall DirectDrawCreate(GUID *id, IScreenDraw **draw, void *outer);

// FUNCTION: SPEL 0x466110
int init_xvga_lib(HINSTANCE instance, int show, const char *class_name, const char *title)
{
    long now;
    long result;
    time(&now);
    srand(now);
    if (!window_made) {
        WNDCLASSA c;
        c.style = 3;
        c.lpfnWndProc = window_procedure;
        c.cbClsExtra = 0;
        c.cbWndExtra = 0;
        c.hInstance = instance;
        c.hIcon = LoadIconA(instance, IDI_APPLICATION);
        c.hCursor = LoadCursorA(0, IDC_ARROW);
        c.hbrBackground = 0;
        c.lpszMenuName = 0;
        c.lpszClassName = class_name;
        RegisterClassA(&c);
        trace("*** init xvgalib ***\n");
        di_window = CreateWindowExA(0x40000, class_name, title, 0x80000000, 0, 0, GetSystemMetrics(0), GetSystemMetrics(1), 0, 0, instance, 0);
        if (!di_window) {
            trace("failure to make window\n");
            return 0;
        }
        trace("window defined\n");
        ShowWindow(di_window, show);
        UpdateWindow(di_window);
        window_made = 1;
    }
    trace("starting direct draw driver search\n");
    find_display_cards();
    trace("Finished search\n");
    if (!draw_made) {
        trace("create direct draw object\n");
        GUID *card = choose_display_card(init_f_49e740);
        result = DirectDrawCreate(card, &display_draw, 0);
        if (result)
            fatal_error(" %s(%d) : could not create dd object (%s).", INITLIB, 1188, dd_error(result));
        draw_made = 1;
    }
    if (!level_set) {
        trace("set cooperative level\n");
        result = display_draw->SetCooperativeLevel(di_window, init_flags);
        if (result)
            fatal_error(" %s(%d) : could not set cooperative level (%s).", INITLIB, 1198, dd_error(result));
        level_set = 1;
    }
    result = display_draw->QueryInterface(IID_IDirectDraw2, (void **)&direct_draw);
    if (result)
        fatal_error(" %s(%d) : could not query interface dd object (%s).", INITLIB, 1204, dd_error(result));
    list_modes();
    if (!is_mode_available(display_mode))
        trace("could not find mode\n");
    trace("set display mode %dx%dx%d\n", display_width, display_height, display_bits);
    result = direct_draw->SetDisplayMode(display_width, display_height, display_bits, 0, 0);
    if (result)
        fatal_error(" %s(%d) : could not set display mode (%s).", INITLIB, 1217, dd_error(result));
    set_clip(0, 0, display_width, display_height);
    make_surfaces();
    trace("screen update\n");
    copy_third_to_back();
    trace("init input\n");
    trace("system info\n");
    read_system_info();
    return 1;
}
