// gm_flash.cpp: the white screen of a speed camera's flash in 8-bit mode. LIKELY, by its colour; the
// file's name and the functions' are ours.
struct PaletteEntry {
    unsigned char r, g, b, flags;
};
// GLOBAL: SPEL 0x4d9a70
extern int lores;
// GLOBAL: SPEL 0x4a70f0
extern PaletteEntry saved_palette[256];
// GLOBAL: SPEL 0x4a74f0
extern int flash_frames;
// FUNCTION: SPEL 0x469dd0
int get_palette(void *entries, int from, int count);
// FUNCTION: SPEL 0x469d10
int set_palette(void *entries, int from, int count);
// FUNCTION: SPEL 0x469e90
void set_palette_flags(void *entries, int from, int count, int flags, int set);
// FUNCTION: SPEL 0x468380
unsigned long palette_color(unsigned long colour, int bits);
// FUNCTION: SPEL 0x420760
int get_config_489629();
// FUNCTION: SPEL 0x465b90
void fn_465b90(int a, int b);

#pragma auto_inline(off)

// FUNCTION: SPEL 0x4156d0
void flash_begin()
{
    if (lores) {
        get_palette(saved_palette, 0, 255);
        set_palette_flags(saved_palette, 0, 255, 0x40, 1);
        flash_frames = 0;
    }
}

// FUNCTION: SPEL 0x415710
void flash_end()
{
    if (lores) {
        set_palette_flags(saved_palette, 0, 255, 0x40, 1);
        set_palette(saved_palette, 0, 255);
    }
}

// 1 when it has lasted long enough.
// FUNCTION: SPEL 0x415750
int flash_tick()
{
    if (lores) {
        PaletteEntry white;
        PaletteEntry entries[256];
        white.r = 235;
        white.g = 235;
        white.b = 235;
        white.flags = 0;
        for (int i = 0; i < 256; i++)
            entries[i] = white;
        set_palette(entries, 0, 255);
        flash_frames++;
        return flash_frames >= 2;
    }
    fn_465b90(get_config_489629(), palette_color(15, 8));
    return 1;
}
