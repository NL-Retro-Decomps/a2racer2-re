// Pal.cpp: the palette's entries. The file is named by its __FILE__; the names are ours.
#include "com.h"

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
