// gm_body.cpp: the end of the race program, and four settings. The file is named by its __FILE__;
// the names are ours.
#include "com.h"

// GLOBAL: SPEL 0x4895b0
extern int config_4895b0;
// GLOBAL: SPEL 0x489631
extern int config_489631;
// GLOBAL: SPEL 0x489635
extern int config_489635;
// GLOBAL: SPEL 0x489629
extern int config_489629;
// GLOBAL: SPEL 0x4895f9
extern int sound_on;
// GLOBAL: SPEL 0x4d9a80
extern int no_sky;
// GLOBAL: SPEL 0x4eabd8
extern IDirectDrawSurface_ *back_buffer;

// FUNCTION: SPEL 0x467200
void stop_all_sounds();
// FUNCTION: SPEL 0x465b90
void fn_465b90(int a, int b);
// FUNCTION: SPEL 0x464ef0
void flip();
// FUNCTION: SPEL 0x46daf0
void exit_fileio();
// FUNCTION: SPEL 0x467480
void exit_sound();
// FUNCTION: SPEL 0x464d40
void exit_xvga();

// FUNCTION: SPEL 0x420730
int get_config_4895b0()
{
    return config_4895b0;
}

// FUNCTION: SPEL 0x420740
int get_config_489631()
{
    return config_489631;
}

// FUNCTION: SPEL 0x420750
int get_config_489635()
{
    return config_489635;
}

// FUNCTION: SPEL 0x420760
int get_config_489629()
{
    return config_489629;
}

// FUNCTION: SPEL 0x4211c0
void exit_2d()
{
    if (sound_on) {
        trace("Stopping all sounds\n");
        stop_all_sounds();
    }
    trace("Clear screen on exit\n");
    if (!back_buffer->IsLost()) {
        fn_465b90(config_489629, 0);
        flip();
        fn_465b90(config_489629, 0);
        flip();
    }
    trace("Exit fileio\n");
    exit_fileio();
    trace("Exit sound lib\n");
    exit_sound();
    trace("Exit xvga lib\n");
    exit_xvga();
}

// GLOBAL: SPEL 0x489601
extern char palette_low[16];
// GLOBAL: SPEL 0x489611
extern char palette_high[16];
// GLOBAL: SPEL 0x4eace0
extern unsigned char *palette_entries;
// FUNCTION: SPEL 0x46ae60
int load_pcx_palette(const char *name, int set);
// FUNCTION: SPEL 0x469d10
void set_palette(unsigned char *entries, int from, int count);
// FUNCTION: SPEL 0x469e90
void set_palette_flags(unsigned char *entries, int from, int count, int flags, int set);

// The second message names the first picture too.
// FUNCTION: SPEL 0x420900
void load_palette()
{
    switch (config_4895b0) {
    case 0:
    case 1:
    case 2:
    case 5:
        load_pcx_palette(palette_low, 1);
        trace("loading lowres pallet %s\n", palette_low);
        break;
    case 3:
    case 4:
        load_pcx_palette(palette_high, 1);
        trace("loading hires pallet %s\n", palette_low);
        break;
    }
    trace("Locking Pallette\n");
    set_palette(palette_entries, 0, 255);
    set_palette_flags(palette_entries, 0, 255, 0x40, 1);
}

// GLOBAL: SPEL 0x489639
extern int list_cards;
// GLOBAL: SPEL 0x48963d
extern GUID_ voodoo_id;
// GLOBAL: SPEL 0x48964d
extern char voodoo_name[];
// GLOBAL: SPEL 0x4d8d50
extern char ini_default[];
// FUNCTION: SPEL 0x464ff0
int set_init_variable(int variable, int value, int add);
// FUNCTION: SPEL 0x44c750
void set_4eab78(int n);
// FUNCTION: SPEL 0x46cf50
int alloc_display_cards(int n);
// FUNCTION: SPEL 0x46cfd0
void add_display_card(const GUID_ *id, const char *description, const char *name);

// Sets the screen mode that goes with the resolution; gives 1 for a mode of more than 256 colours. The
// name is the game's own (Dutch: "set resolution").
// FUNCTION: SPEL 0x420770
int skelet_set_resolutie()
{
    int hicolour = 0;
    trace("set xvga vars allowmodex\n");
    set_init_variable(1, 0x40, 1);
    trace("set xvga vars RESOLUTION\n");
    switch (config_4895b0) {
    case 0:
        set_init_variable(2, 0, 0);
        set_init_variable(0, 0, 0);
        break;
    case 1:
        set_init_variable(2, 0, 0);
        set_init_variable(0, 3, 0);
        break;
    case 2:
        set_init_variable(2, 0, 0);
        set_init_variable(0, 9, 0);
        hicolour = 1;
        break;
    case 5:
        set_init_variable(2, 0, 0);
        set_init_variable(0, 6, 0);
        set_4eab78(1);
        hicolour = 1;
        break;
    case 3:
        set_init_variable(2, 1, 0);
        set_init_variable(0, 9, 0);
        hicolour = 1;
        config_489629 = 1;
        if (list_cards) {
            set_init_variable(2, 4, 0);
            alloc_display_cards(100);
            add_display_card(&voodoo_id, voodoo_name, ini_default);
        }
        break;
    case 4:
        set_init_variable(2, 1, 0);
        set_init_variable(0, 10, 0);
        hicolour = 1;
        config_489629 = 1;
        if (list_cards) {
            set_init_variable(2, 4, 0);
            alloc_display_cards(100);
            add_display_card(&voodoo_id, voodoo_name, ini_default);
        }
        break;
    default:
        fatal_error("%s(%d) - Function: %s - Illegal resolution %d.\n", "C:\\work\\A2racII\\Game\\gm_body.cpp", 437, "skelet_set_resolutie", config_4895b0);
    }
    return hicolour;
}
