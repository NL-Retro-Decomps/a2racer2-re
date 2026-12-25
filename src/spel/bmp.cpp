// bmp.cpp: a picture of the screen. The file is named by its __FILE__ (C:\work\winlib\Bmp.cpp,
// 0x4a2068) and save_bmp by its message.
#include <stdio.h>

void fatal_error(const char *fmt, ...);

#pragma pack(push, 1)
// BITMAPFILEHEADER and BITMAPINFOHEADER (WINGDI.H).
struct FileHeader {
    unsigned short type;     // +0x00
    unsigned long size;      // +0x02
    unsigned short reserved1, reserved2; // +0x06
    unsigned long bits;      // +0x0a
};
struct InfoHeader {
    unsigned long size;      // +0x00
    long width, height;      // +0x04
    unsigned short planes, bit_count; // +0x0c
    unsigned long compression, image_size; // +0x10
    long x_dots, y_dots;     // +0x18
    unsigned long used, important; // +0x20
};
#pragma pack(pop)
// GLOBAL: SPEL 0x4fa408
extern FileHeader bmp_file;
// GLOBAL: SPEL 0x4fa418
extern InfoHeader bmp_info;
// GLOBAL: SPEL 0x49e72c
extern int display_width;
// GLOBAL: SPEL 0x49e730
extern int display_height;
// GLOBAL: SPEL 0x4eabd8
extern void *back_buffer;
// GLOBAL: SPEL 0x4eac90
extern int g_bits;
// GLOBAL: SPEL 0x4eac94
extern int b_bits;
// GLOBAL: SPEL 0x4eac98
extern int r_mask;
// GLOBAL: SPEL 0x4eac9c
extern int g_mask;
// GLOBAL: SPEL 0x4eaca0
extern int b_mask;
// GLOBAL: SPEL 0x4eaca4
extern int r_shift;
// GLOBAL: SPEL 0x4eaca8
extern int g_shift;
// GLOBAL: SPEL 0x4eacac
extern int b_shift;
// FUNCTION: SPEL 0x468700
void find_pixel_format();
// FUNCTION: SPEL 0x465500
void *lock_surface_pitch(void *surface, int *pitch);
// FUNCTION: SPEL 0x465620
void unlock_surface(void *surface, void *data);

#pragma auto_inline(off)

// Only for 16 bit screens whose lines have no padding.
// FUNCTION: SPEL 0x46fbc0
void save_bmp(int focus, const char *name)
{
    FILE *file = fopen(name, "wb");
    if (!file)
        fatal_error(" %s(%d) : (save_bmp) can't create file %s.", "C:\\work\\winlib\\Bmp.cpp", 63, name);
    bmp_file.type = 0x4d42;
    bmp_file.size = (display_width * display_height + sizeof(bmp_file) + 4) * 3;
    bmp_file.reserved1 = 0;
    bmp_file.reserved2 = 0;
    bmp_file.bits = sizeof(bmp_file) + sizeof(bmp_info);
    bmp_info.size = sizeof(bmp_info);
    bmp_info.width = display_width;
    bmp_info.height = display_height;
    bmp_info.planes = 1;
    bmp_info.bit_count = 24;
    bmp_info.compression = 0;
    bmp_info.image_size = 0;
    bmp_info.x_dots = 0;
    bmp_info.y_dots = 0;
    bmp_info.used = 0;
    bmp_info.important = 0;
    fwrite(&bmp_file, 1, sizeof(bmp_file), file);
    fwrite(&bmp_info, 1, sizeof(bmp_info), file);
    find_pixel_format();
    int pitch;
    char *line = (char *)lock_surface_pitch(back_buffer, &pitch);
    line += (display_height - 1) * pitch;
    for (int y = 0; y < display_height; y++) {
        unsigned short *p = (unsigned short *)line;
        for (int x = 0; x < display_width; x++) {
            unsigned short c = *p;
            unsigned char r = (unsigned char)((c & r_mask) >> (g_bits + b_bits)) << r_shift;
            unsigned char g = (unsigned char)((c & g_mask) >> b_bits) << g_shift;
            unsigned char b = (unsigned char)(c & b_mask) << b_shift;
            fwrite(&b, 1, 1, file);
            fwrite(&g, 1, 1, file);
            fwrite(&r, 1, 1, file);
            p++;
        }
        line -= pitch;
    }
    unlock_surface(back_buffer, line);
    fclose(file);
}
