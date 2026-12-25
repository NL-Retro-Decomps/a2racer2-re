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
