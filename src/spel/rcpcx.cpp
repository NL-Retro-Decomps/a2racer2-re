// rcpcx.cpp: PCX pictures, from the resource file. The file is named by its __FILE__
// (C:\work\winlib\Rcpcx.cpp, 0x4a0c04); the names are ours.
#include <stdio.h>

void fatal_error(const char *fmt, ...);

// FUNCTION: SPEL 0x46d8e0
FILE *open_resource(const char *name);
// FUNCTION: SPEL 0x46da50
void close_resource(FILE *file);
// FUNCTION: SPEL 0x46d780
int seek_resource(FILE *file, long offset, int from);
// GLOBAL: SPEL 0x4eace0
extern unsigned char *palette_entries;
// FUNCTION: SPEL 0x469d10
void set_palette(unsigned char *entries, int from, int count);

#pragma auto_inline(off)

// The palette is the file's last 768 bytes. 1000 without the file.
// FUNCTION: SPEL 0x46ae60
int load_pcx_palette(const char *name, int set)
{
    unsigned char data[768];
    FILE *file = open_resource(name);
    if (!file)
        return 1000;
    seek_resource(file, -768, SEEK_END);
    fread(data, sizeof(data), 1, file);
    if (ferror(file))
        fatal_error(" %s(%d) : error reading\n", "C:\\work\\winlib\\Rcpcx.cpp", 265);
    for (int i = 0; i < 256; i++) {
        palette_entries[i * 4] = data[i * 3];
        palette_entries[i * 4 + 1] = data[i * 3 + 1];
        palette_entries[i * 4 + 2] = data[i * 3 + 2];
    }
    if (set)
        set_palette(palette_entries, 0, 256);
    close_resource(file);
    return 0;
}

// GLOBAL: SPEL 0x4a0be0
extern int transparent_index;
// GLOBAL: SPEL 0x4a0be4
extern int keep_transparent;
// GLOBAL: SPEL 0x4eff70
extern int transparent_r;
// GLOBAL: SPEL 0x4eff74
extern int transparent_g;
// GLOBAL: SPEL 0x4eff78
extern int transparent_b;

// Reads the palette at the end of a PCX file. The transparent colour gets a value of its own; another
// one that looks the same becomes a little redder.
// FUNCTION: SPEL 0x46af40
int read_pcx_palette(FILE *file, unsigned char *data)
{
    int r, g, b;
    int i;
    seek_resource(file, -768, SEEK_END);
    fread(data, 768, 1, file);
    if (ferror(file))
        fatal_error(" %s(%d) : error reading\n", "C:\\work\\winlib\\Rcpcx.cpp", 292);
    for (i = 0; i < 256; i++) {
        palette_entries[i * 4] = data[i * 3];
        palette_entries[i * 4 + 1] = data[i * 3 + 1];
        palette_entries[i * 4 + 2] = data[i * 3 + 2];
        if (i == transparent_index) {
            data[i * 3] = transparent_r;
            palette_entries[i * 4] = transparent_r;
            data[i * 3 + 1] = transparent_g;
            palette_entries[i * 4 + 1] = transparent_g;
            data[i * 3 + 2] = transparent_b;
            palette_entries[i * 4 + 2] = transparent_b;
            r = palette_entries[i * 4];
            g = palette_entries[i * 4 + 1];
            b = palette_entries[i * 4 + 2];
        }
    }
    if (keep_transparent) {
        for (i = 0; i < 256; i++) {
            if (i != transparent_index && r == palette_entries[i * 4] && g == palette_entries[i * 4 + 1] && b == palette_entries[i * 4 + 2]) {
                palette_entries[i * 4] = transparent_r + 1;
                data[i * 3] = transparent_r + 1;
            }
        }
    }
    return 0;
}

// GLOBAL: SPEL 0x4eacbc
extern int f_4eacbc;
// FUNCTION: SPEL 0x464ca0
void trace(const char *fmt, ...);
extern "C" void *memset(void *to, int value, unsigned int n);
#pragma intrinsic(memset)
// FUNCTION: SPEL 0x468380
unsigned long palette_color(unsigned long colour, int bits);
// FUNCTION: SPEL 0x46d8e0
FILE *open_resource(const char *name);
// FUNCTION: SPEL 0x46da50
void close_resource(FILE *file);
struct PixelFormat {
    unsigned long v[8];
};
// FUNCTION: SPEL 0x468850
void set_pixel_format(PixelFormat format);
// FUNCTION: SPEL 0x468700
void find_pixel_format();
struct SurfaceC;
// FUNCTION: SPEL 0x465690
SurfaceC *create_surface(int width, int height);
// FUNCTION: SPEL 0x4657a0
SurfaceC *create_surface_format(int width, int height, unsigned long caps, const PixelFormat *format);
// FUNCTION: SPEL 0x465670
void restore_surface(SurfaceC *surface);
// FUNCTION: SPEL 0x465500
void *lock_surface_pitch(SurfaceC *surface, long *pitch);
// FUNCTION: SPEL 0x465620
void unlock_surface(SurfaceC *surface, void *data);

struct PcxHeader {
    char maker;              // +0x00 10
    char version;            // +0x01 5
    char encoding;           // +0x02
    char bits;               // +0x03
    short left, top;         // +0x04
    short right, bottom;     // +0x08
    char pad0c[0x36];
    short bytes_per_line;    // +0x42
    char pad44[0x3c];
};
// A dot of three bytes.
struct Dot24 {
    unsigned char b, g, r;
};
#define RCPCX "C:\\work\\winlib\\Rcpcx.cpp"

// Loads a PCX picture on a new surface.
// FUNCTION: SPEL 0x46b500
SurfaceC *load_picture_surface(const char *name, int *width, int *height)
{
    PcxHeader header;
    unsigned char colours[768];
    SurfaceC *surface;
    unsigned char *row;
    unsigned char c;
    long pitch;
    int x, y, i, n, rows, bytes;
    FILE *file = open_resource(name);
    if (!file)
        return 0;
    if (f_4eacbc)
        read_pcx_palette(file, colours);
    seek_resource(file, 0, 0);
    fread(&header, 128, 1, file);
    trace(" %s(%d)  : header read]\n", RCPCX, 609);
    if (ferror(file)) {
        close_resource(file);
        return 0;
    }
    trace(" %s(%d)  : no error header read]\n", RCPCX, 615);
    if (header.maker == 10 && header.version == 5) {
        *width = header.right - header.left + 1;
        *height = header.bottom - header.top + 1;
        trace("creating surface %d,%d\n", *width, *height);
        surface = create_surface(*width, *height);
        trace("creation succesfull\n");
        rows = *height;
        bytes = header.bytes_per_line;
        restore_surface(surface);
        switch (f_4eacbc) {
        case 2:
            row = (unsigned char *)lock_surface_pitch(surface, &pitch);
            for (y = 0; y < rows; y++) {
                x = 0;
                do {
                    c = fgetc(file);
                    if ((c & 0xc0) == 0xc0) {
                        n = c & 0x3f;
                        c = fgetc(file);
                        unsigned long colour = palette_color(c, 8);
                        for (i = 0; i < n; i++)
                            ((Dot24 *)row)[x++] = *(Dot24 *)&colour;
                    } else {
                        unsigned long colour = palette_color(c, 8);
                        ((Dot24 *)row)[x++] = *(Dot24 *)&colour;
                    }
                } while (x < bytes);
                row += pitch;
            }
            unlock_surface(surface, row);
            break;
        case 1:
            row = (unsigned char *)lock_surface_pitch(surface, &pitch);
            for (y = 0; y < rows; y++) {
                x = 0;
                do {
                    c = fgetc(file);
                    if ((c & 0xc0) == 0xc0) {
                        n = c & 0x3f;
                        c = fgetc(file);
                        unsigned short dot = palette_color(c, 8);
                        for (i = 0; i < n; i++)
                            ((unsigned short *)row)[x++] = dot;
                    } else {
                        ((unsigned short *)row)[x++] = palette_color(c, 8);
                    }
                } while (x < bytes);
                row += pitch;
            }
            unlock_surface(surface, row);
            break;
        case 0:
            row = (unsigned char *)lock_surface_pitch(surface, &pitch);
            for (y = 0; y < rows; y++) {
                x = 0;
                do {
                    c = fgetc(file);
                    if ((c & 0xc0) == 0xc0) {
                        n = c & 0x3f;
                        c = fgetc(file);
                        memset(row + x, c, n);
                        x += n;
                    } else {
                        row[x++] = c;
                    }
                } while (x < bytes);
                row += pitch;
            }
            unlock_surface(surface, row);
            break;
        }
    }
    trace(" %s(%d)  : closing\n", RCPCX, 626, *width, *height);
    close_resource(file);
    return surface;
}

// The same on a surface of a kind and format that are given.
// FUNCTION: SPEL 0x46b930
SurfaceC *load_pcx(const char *name, int *width, int *height, unsigned long caps, const PixelFormat *format)
{
    PcxHeader header;
    unsigned char colours[768];
    int x, y, i, n, rows, bytes;
    SurfaceC *surface;
    unsigned char *row;
    unsigned char c;
    long pitch;
    set_pixel_format(*format);
    FILE *file = open_resource(name);
    if (!file)
        return 0;
    if (f_4eacbc)
        read_pcx_palette(file, colours);
    seek_resource(file, 0, 0);
    fread(&header, 128, 1, file);
    trace(" %s(%d)  : header read]\n", RCPCX, 691);
    if (ferror(file)) {
        close_resource(file);
        return 0;
    }
    trace(" %s(%d)  : no error header read]\n", RCPCX, 697);
    if (header.maker == 10 && header.version == 5) {
        *width = header.right - header.left + 1;
        *height = header.bottom - header.top + 1;
        trace("creating surface %d,%d\n", *width, *height);
        surface = create_surface_format(*width, *height, caps, format);
        trace("creation succesfull\n");
        rows = *height;
        bytes = header.bytes_per_line;
        restore_surface(surface);
        switch (f_4eacbc) {
        case 2:
            row = (unsigned char *)lock_surface_pitch(surface, &pitch);
            for (y = 0; y < rows; y++) {
                x = 0;
                do {
                    c = fgetc(file);
                    if ((c & 0xc0) == 0xc0) {
                        n = c & 0x3f;
                        c = fgetc(file);
                        unsigned long colour = palette_color(c, 8);
                        for (i = 0; i < n; i++)
                            ((Dot24 *)row)[x++] = *(Dot24 *)&colour;
                    } else {
                        unsigned long colour = palette_color(c, 8);
                        ((Dot24 *)row)[x++] = *(Dot24 *)&colour;
                    }
                } while (x < bytes);
                row += pitch;
            }
            unlock_surface(surface, row);
            break;
        case 1:
            row = (unsigned char *)lock_surface_pitch(surface, &pitch);
            for (y = 0; y < rows; y++) {
                x = 0;
                do {
                    c = fgetc(file);
                    if ((c & 0xc0) == 0xc0) {
                        n = c & 0x3f;
                        c = fgetc(file);
                        unsigned short dot = palette_color(c, 8);
                        for (i = 0; i < n; i++)
                            ((unsigned short *)row)[x++] = dot;
                    } else {
                        ((unsigned short *)row)[x++] = palette_color(c, 8);
                    }
                } while (x < bytes);
                row += pitch;
            }
            unlock_surface(surface, row);
            break;
        case 0:
            row = (unsigned char *)lock_surface_pitch(surface, &pitch);
            for (y = 0; y < rows; y++) {
                x = 0;
                do {
                    c = fgetc(file);
                    if ((c & 0xc0) == 0xc0) {
                        n = c & 0x3f;
                        c = fgetc(file);
                        memset(row + x, c, n);
                        x += n;
                    } else {
                        row[x++] = c;
                    }
                } while (x < bytes);
                row += pitch;
            }
            unlock_surface(surface, row);
            break;
        }
    }
    trace(" %s(%d)  : closing\n", RCPCX, 708);
    close_resource(file);
    find_pixel_format();
    return surface;
}

// GLOBAL: SPEL 0x49e730
extern int display_height;
// GLOBAL: SPEL 0x4eabd8
extern SurfaceC *back_buffer;
// GLOBAL: SPEL 0x4eabdc
extern SurfaceC *front_buffer;
// GLOBAL: SPEL 0x4eabc0
extern SurfaceC *third_surface;
// GLOBAL: SPEL 0x4eabb4
extern int back_pitch;
// GLOBAL: SPEL 0x4eabc8
extern int front_pitch;
// GLOBAL: SPEL 0x4eabd4
extern int third_pitch;
// FUNCTION: SPEL 0x465420
void *lock_focus(int focus);
// FUNCTION: SPEL 0x465580
void unlock_focus(int focus, void *data);

// Shows a PCX picture: flag 1 the picture, 2 its palette, 4 (with 2) sets the palette of the screen.
// FUNCTION: SPEL 0x46b0b0
int load_pcx_screen(int focus, const char *name, int flags)
{
    PcxHeader header;
    unsigned char colours[768];
    SurfaceC *surface;
    unsigned char *row;
    int height;
    unsigned long colour;
    int pitch;
    int x, y, i, n, rows, bytes, width;
    FILE *file = open_resource(name);
    if (!file)
        return 1000;
    if (flags & 2)
        read_pcx_palette(file, colours);
    seek_resource(file, 0, 0);
    fread(&header, 128, 1, file);
    if (ferror(file)) {
        fclose(file);
        return 1001;
    }
    if ((flags & 1) && header.maker == 10 && header.version == 5) {
        height = header.bottom - header.top + 1;
        width = header.right - header.left + 1;
        if (height > display_height)
            height = display_height;
        trace("bpl %d, width %d\n", header.bytes_per_line, width);
        bytes = header.bytes_per_line;
        rows = height;
        if (rows >= display_height)
            rows = display_height;
        switch (focus) {
        default:
            fatal_error(" %s(%d) : unidentified focus error (%d).\n", RCPCX, 167, focus);
            break;
        case 2:
            pitch = third_pitch;
            surface = third_surface;
            break;
        case 1:
            pitch = front_pitch;
            surface = front_buffer;
            break;
        case 0:
            pitch = back_pitch;
            surface = back_buffer;
            break;
        }
        restore_surface(surface);
        switch (f_4eacbc) {
        case 2:
            row = (unsigned char *)lock_focus(focus);
            for (y = 0; y < rows; y++) {
                x = 0;
                do {
                    unsigned char c = fgetc(file);
                    if ((c & 0xc0) == 0xc0) {
                        n = c & 0x3f;
                        c = fgetc(file);
                        colour = palette_color(c, 8);
                        for (i = 0; i < n; i++)
                            ((Dot24 *)row)[x++] = *(Dot24 *)&colour;
                    } else {
                        colour = palette_color(c, 8);
                        ((Dot24 *)row)[x++] = *(Dot24 *)&colour;
                    }
                } while (x < bytes);
                row += pitch;
            }
            unlock_focus(focus, row);
            break;
        case 1:
            row = (unsigned char *)lock_focus(focus);
            for (y = 0; y < rows; y++) {
                x = 0;
                do {
                    unsigned char c = fgetc(file);
                    if ((c & 0xc0) == 0xc0) {
                        n = c & 0x3f;
                        c = fgetc(file);
                        unsigned short dot = palette_color(c, 8);
                        for (i = 0; i < n; i++)
                            ((unsigned short *)row)[x++] = dot;
                    } else {
                        int dot = palette_color(c, 8);
                        ((unsigned short *)row)[x++] = dot;
                    }
                } while (x < bytes);
                row += pitch;
            }
            unlock_focus(focus, row);
            break;
        case 0:
            row = (unsigned char *)lock_focus(focus);
            for (y = 0; y < rows; y++) {
                x = 0;
                do {
                    unsigned char c = fgetc(file);
                    if ((c & 0xc0) == 0xc0) {
                        n = c & 0x3f;
                        c = fgetc(file);
                        memset(row + x, c, n);
                        x += n;
                    } else {
                        row[x++] = c;
                    }
                } while (x < bytes);
                row += pitch;
            }
            unlock_focus(focus, row);
            break;
        }
    }
    if ((flags & 6) == 6)
        set_palette(palette_entries, 0, 256);
    close_resource(file);
    return 0;
}
