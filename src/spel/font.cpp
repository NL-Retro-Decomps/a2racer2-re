// font.cpp: text on a surface with Windows' own fonts. The file is named by its __FILE__; the names
// are ours.
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include "com.h"

struct IFontSurface : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0;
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
    virtual long __stdcall GetDC(HDC *dc) = 0;                                   // +0x44
    virtual void __stdcall m48() = 0;
    virtual void __stdcall m4c() = 0;
    virtual void __stdcall m50() = 0;
    virtual void __stdcall m54() = 0;
    virtual void __stdcall m58() = 0;
    virtual void __stdcall m5c() = 0;
    virtual void __stdcall m60() = 0;
    virtual void __stdcall m64() = 0;
    virtual long __stdcall ReleaseDC(HDC dc) = 0;                                // +0x68
};
struct FontSetting {
    HGDIOBJ font;
    int back_mode;
    unsigned long back_colour;
    unsigned long colour;
};
// GLOBAL: SPEL 0x49f5b0
extern int font_index;
// GLOBAL: SPEL 0x49f5b8
extern FontSetting font_settings[];
// LIKELY that a font was loaded.
// GLOBAL: SPEL 0x4eac1c
extern int fonts_ready;
// GLOBAL: SPEL 0x4eabd8
extern IFontSurface *back_buffer;
// GLOBAL: SPEL 0x4eabdc
extern IFontSurface *front_buffer;
// GLOBAL: SPEL 0x4eabc0
extern IFontSurface *third_surface;
// GLOBAL: SPEL 0x4eabf8
extern int back_made;
// GLOBAL: SPEL 0x4eabfc
extern int front_made;
// GLOBAL: SPEL 0x4eac00
extern int third_made;
// FUNCTION: SPEL 0x465670
void restore_surface(IFontSurface *surface);

// FUNCTION: SPEL 0x466420
int draw_font_text(int focus, int x, int y, const char *fmt, ...)
{
    HDC dc;
    SIZE size;
    RECT rect;
    char text[400];
    va_list args;
    va_start(args, fmt);
    vsprintf(text, fmt, args);
    va_end(args);
    switch (focus) {
    default:
        fatal_error(" %s(%d) : unidentified focus error.\n", "C:\\work\\winlib\\Font.cpp", 244);
        return 0;
    case 2:
        if (!third_made)
            return 10001;
        restore_surface(third_surface);
        if (third_surface->GetDC(&dc))
            return 0;
        if (fonts_ready) {
            SelectObject(dc, font_settings[font_index].font);
            SetTextColor(dc, font_settings[font_index].colour);
            SetBkColor(dc, font_settings[font_index].back_colour);
            SetBkMode(dc, font_settings[font_index].back_mode);
            GetTextExtentPoint32A(dc, text, lstrlenA(text), &size);
            SetRect(&rect, x, y, x + size.cx, y + size.cy);
            ExtTextOutA(dc, x, y, 0, &rect, text, lstrlenA(text), 0);
        } else {
            SetBkColor(dc, 0xff0000);
            SetTextColor(dc, 0xffff);
            TextOutA(dc, x, y, text, lstrlenA(text));
        }
        third_surface->ReleaseDC(dc);
        break;
    case 1:
        if (!front_made)
            return 10001;
        restore_surface(front_buffer);
        if (front_buffer->GetDC(&dc))
            return 0;
        if (fonts_ready) {
            SelectObject(dc, font_settings[font_index].font);
            SetTextColor(dc, font_settings[font_index].colour);
            SetBkColor(dc, font_settings[font_index].back_colour);
            SetBkMode(dc, font_settings[font_index].back_mode);
            GetTextExtentPoint32A(dc, text, lstrlenA(text), &size);
            SetRect(&rect, x, y, x + size.cx, y + size.cy);
            ExtTextOutA(dc, x, y, 0, &rect, text, lstrlenA(text), 0);
        } else {
            SetBkColor(dc, 0xff0000);
            SetTextColor(dc, 0xffff);
            TextOutA(dc, x, y, text, lstrlenA(text));
        }
        front_buffer->ReleaseDC(dc);
        break;
    case 0:
        if (!back_made)
            return 10001;
        restore_surface(back_buffer);
        if (back_buffer->GetDC(&dc))
            return 0;
        if (fonts_ready) {
            SelectObject(dc, font_settings[font_index].font);
            SetTextColor(dc, font_settings[font_index].colour);
            SetBkColor(dc, font_settings[font_index].back_colour);
            SetBkMode(dc, font_settings[font_index].back_mode);
            GetTextExtentPoint32A(dc, text, lstrlenA(text), &size);
            SetRect(&rect, x, y, x + size.cx, y + size.cy);
            ExtTextOutA(dc, x, y, 0, &rect, text, lstrlenA(text), 0);
        } else {
            SetBkColor(dc, 0xff0000);
            SetTextColor(dc, 0xffff);
            TextOutA(dc, x, y, text, lstrlenA(text));
        }
        back_buffer->ReleaseDC(dc);
        break;
    }
    return 0;
}
