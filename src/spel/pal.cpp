// Pal.cpp: the palette's entries. The file is named by its __FILE__; the names are ours.
#include "com.h"

#pragma auto_inline(off)

struct IDirectDrawPalette_ : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual long __stdcall GetEntries(unsigned long flags, int from, int count, void *entries) = 0; // +0x10
    virtual void __stdcall m14() = 0;
    virtual long __stdcall SetEntries(unsigned long flags, int from, int count, void *entries) = 0; // +0x18
};
// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result);
// GLOBAL: SPEL 0x4eacdc
extern IDirectDrawPalette_ *palette;
// GLOBAL: SPEL 0x4eace4
extern int palette_ready;
// GLOBAL: SPEL 0x4eace8
extern int no_palette;

// FUNCTION: SPEL 0x469d10
int set_palette(void *entries, int from, int count)
{
    if (no_palette)
        return 0;
    if (!palette_ready)
        fatal_error(" %s(%d) : palette was not initialized\n", "C:\\work\\winlib\\Pal.cpp", 151);
    if (from < 0)
        fatal_error(" %s(%d) : illegal palette base entry (%d)\n", "C:\\work\\winlib\\Pal.cpp", 155, from);
    if (from + count < 0 || from + count > 256)
        fatal_error(" %s(%d) : trying to reference an illegal palette entry (%d)\n", "C:\\work\\winlib\\Pal.cpp", 158, from + count);
    long result = palette->SetEntries(0, from, count, entries);
    if (result)
        fatal_error(" %s(%d) : could set entries (%s)\n", "C:\\work\\winlib\\Pal.cpp", 162, dd_error(result));
    return 0;
}

// FUNCTION: SPEL 0x469dd0
int get_palette(void *entries, int from, int count)
{
    if (no_palette)
        return 0;
    if (!palette_ready)
        fatal_error(" %s(%d) : palette was not initialized\n", "C:\\work\\winlib\\Pal.cpp", 190);
    if (from < 0)
        fatal_error(" %s(%d) : illegal palette base entry (%d)\n", "C:\\work\\winlib\\Pal.cpp", 193, from);
    if (from + count < 0 || from + count > 256)
        fatal_error(" %s(%d) : trying to reference an illegal palette entry (%d)\n", "C:\\work\\winlib\\Pal.cpp", 196, from + count);
    long result = palette->GetEntries(0, from, count, entries);
    if (result)
        fatal_error(" %s(%d) : could set entries (%s)\n", "C:\\work\\winlib\\Pal.cpp", 200, dd_error(result));
    return 0;
}

// GLOBAL: SPEL 0x4eace0
extern unsigned char (*palette_entries)[4];
// GLOBAL: SPEL 0x49e734
extern int display_bits;
struct PaletteDraw_ : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual long __stdcall CreatePalette(unsigned long flags, void *entries, IDirectDrawPalette_ **palette, void *outer) = 0; // +0x14
};
// GLOBAL: SPEL 0x4eabbc
extern PaletteDraw_ *display_draw;
struct PaletteSurface_ : IUnknown_ {
    virtual void __stdcall m0c() = 0; virtual void __stdcall m10() = 0; virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0; virtual void __stdcall m1c() = 0; virtual void __stdcall m20() = 0;
    virtual void __stdcall m24() = 0; virtual void __stdcall m28() = 0; virtual void __stdcall m2c() = 0;
    virtual void __stdcall m30() = 0; virtual void __stdcall m34() = 0; virtual void __stdcall m38() = 0;
    virtual void __stdcall m3c() = 0; virtual void __stdcall m40() = 0; virtual void __stdcall m44() = 0;
    virtual void __stdcall m48() = 0; virtual void __stdcall m4c() = 0; virtual void __stdcall m50() = 0;
    virtual void __stdcall m54() = 0; virtual void __stdcall m58() = 0; virtual void __stdcall m5c() = 0;
    virtual void __stdcall m60() = 0; virtual void __stdcall m64() = 0; virtual void __stdcall m68() = 0;
    virtual void __stdcall m6c() = 0; virtual void __stdcall m70() = 0; virtual void __stdcall m74() = 0;
    virtual void __stdcall m78() = 0;
    virtual long __stdcall SetPalette(IDirectDrawPalette_ *palette) = 0;         // +0x7c
};
// GLOBAL: SPEL 0x4eabd8
extern PaletteSurface_ *back_buffer;
// GLOBAL: SPEL 0x4eabdc
extern PaletteSurface_ *front_buffer;
// GLOBAL: SPEL 0x4eabc0
extern PaletteSurface_ *third_surface;
// FUNCTION: SPEL 0x465670
void restore_surface(PaletteSurface_ *surface);
extern "C" __declspec(dllimport) void *__stdcall LocalAlloc(unsigned int flags, unsigned int size);

void attach_palette(int focus);

// FUNCTION: SPEL 0x469b20
int init_palette()
{
    if (!palette_ready) {
        palette_entries = (unsigned char (*)[4])LocalAlloc(0x40, 1024);
        if (!palette_entries)
            fatal_error(" %s(%d) : error not enough memory to allocate a palette\n", "C:\\work\\winlib\\Pal.cpp", 37);
        if (display_bits > 8) {
            trace(" %s(%d) : 16 bit screen mode -> ignore palette\n", "C:\\work\\winlib\\Pal.cpp", 42);
            no_palette = 1;
            return 0;
        }
        long result = display_draw->CreatePalette(0x44, palette_entries, &palette, 0);
        if (result)
            fatal_error(" %s(%d) : could not create a palette (%s)\n", "C:\\work\\winlib\\Pal.cpp", 49, dd_error(result));
        palette_ready = 1;
        attach_palette(0);
        attach_palette(1);
        attach_palette(2);
    }
    return 0;
}

// FUNCTION: SPEL 0x469bf0
void attach_palette(int focus)
{
    long result;
    if (no_palette)
        return;
    if (!palette_ready)
        fatal_error(" %s(%d) : palette was not initialized\n", "C:\\work\\winlib\\Pal.cpp", 91);
    switch (focus) {
    case 0:
        restore_surface(back_buffer);
        result = back_buffer->SetPalette(palette);
        if (result)
            fatal_error(" %s(%d) : could not set the palette (%s)\n", "C:\\work\\winlib\\Pal.cpp", 101, dd_error(result));
        break;
    case 1:
        restore_surface(front_buffer);
        result = front_buffer->SetPalette(palette);
        if (result)
            fatal_error(" %s(%d) : could not set the palette (%s)\n", "C:\\work\\winlib\\Pal.cpp", 110, dd_error(result));
        break;
    case 2:
        restore_surface(third_surface);
        result = third_surface->SetPalette(palette);
        if (result)
            fatal_error(" %s(%d) : could not set the palette (%s)\n", "C:\\work\\winlib\\Pal.cpp", 119, dd_error(result));
        break;
    default:
        fatal_error(" %s(%d) : unknown focus defined\n", "C:\\work\\winlib\\Pal.cpp", 123);
    }
}

// FUNCTION: SPEL 0x469e90
void set_palette_flags(unsigned char (*entries)[4], int from, int count, int flags, int set)
{
    if (no_palette)
        return;
    if (!palette_ready)
        fatal_error(" %s(%d) : palette was not initialized\n", "C:\\work\\winlib\\Pal.cpp", 238);
    if (from < 0)
        fatal_error(" %s(%d) : illegal palette base entry (%d)\n", "C:\\work\\winlib\\Pal.cpp", 241, from);
    if (from + count < 0 || from + count > 256)
        fatal_error(" %s(%d) : trying to reference an illegal palette entry (%d)\n", "C:\\work\\winlib\\Pal.cpp", 244, from + count);
    if (flags != 0 && flags != 0x40 && flags != 0x80)
        fatal_error(" %s(%d) : illegal flag value %d\n", "C:\\work\\winlib\\Pal.cpp", 250, flags);
    for (int i = from; i < from + count; i++)
        entries[i][3] = flags;
    if (set)
        set_palette(entries, from, count);
}
