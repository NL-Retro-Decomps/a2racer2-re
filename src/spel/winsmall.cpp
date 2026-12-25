// winsmall.cpp: small functions of C:\work\winlib: sound cards, fonts, display modes, joysticks and
// decals. Its files are named by their __FILE__ (Sound.cpp, Hwinfo.cpp, Filepath.cpp); which of the
// others these stand in is not known. This file's name and the functions' are ours.
#include <string.h>
#include "com.h"

#pragma auto_inline(off)

typedef int (__stdcall *enumerate_callback)();

// GLOBAL: SPEL 0x4eac4c
extern int sound_card_next;
// GLOBAL: SPEL 0x4eac48
extern int sound_card_count;
// GLOBAL: SPEL 0x4eac28
extern IDirectSound_ *direct_sound;
// GLOBAL: SPEL 0x4eac50
extern int sound_cards_allocated;
struct SoundCard {
    GUID_ id;                // +0x00
    char description[100];   // +0x10
    char module[100];        // +0x74
};
// GLOBAL: SPEL 0x4eac34
extern SoundCard *sound_cards;
// GLOBAL: SPEL 0x4fd42c
extern void *(__stdcall *global_alloc)(int flags, int size);

// The text for a DirectSound error.
// FUNCTION: SPEL 0x4669f0
const char *ds_error(long result)
{
    switch (result) {
    case (long)0x8878000a:
        return "request failed because resources (like priority level) were already allocated";
    case (long)0x88780064:
        return "specified format is not supported";
    case (long)0x88780032:
        return "this function is not valid for the current state of the object";
    case (long)0x88780078:
        return "no sound driver is installed/available";
    case (long)0x80040110:
        return "object doesn't support aggregation";
    case (long)0x8007000e:
        return "not enough memory free for the direct sound subsystem";
    case (long)0x80070057:
        return "invalid parameters passed to this function";
    case (long)0x80004001:
        return "this function is not supported at this time";
    case (long)0x88780046:
        return "caller doesn't have the priority level needed for this function";
    case (long)0x887800aa:
        return "unitialized error ; call the initialize function first";
    default:
        return "error unidentified";
    }
}

// FUNCTION: SPEL 0x466b40
int alloc_sound_cards(int n)
{
    if (!sound_cards_allocated) {
        sound_cards = (SoundCard *)global_alloc(0x40, n * sizeof(SoundCard));
        if (!sound_cards) {
            // LIKELY a bug: the file and the line are missing.
            fatal_error(" %s(%d) : not enough memory to retrieve driver info\n");
            return 2000;
        }
        sound_card_count = n;
        sound_card_next = 0;
        sound_cards_allocated = 1;
    }
    return 0;
}
int __stdcall sound_card_found(GUID_ *id, const char *description, const char *module, void *context);
// FUNCTION: SPEL 0x47d422
long __stdcall DirectSoundEnumerateA(enumerate_callback callback, void *context);

// FUNCTION: SPEL 0x466ba0
int next_sound_card()
{
    if (sound_card_next < sound_card_count)
        return sound_card_next++;
    return -1;
}

// FUNCTION: SPEL 0x466ce0
int find_sound_cards()
{
    int result = alloc_sound_cards(20);
    if (result)
        return result;
    DirectSoundEnumerateA((enumerate_callback)sound_card_found, 0);
    return 0;
}

// FUNCTION: SPEL 0x467010
IDirectSoundBuffer_ *duplicate_buffer(IDirectSoundBuffer_ *buffer)
{
    IDirectSoundBuffer_ *copy;
    long result = direct_sound->DuplicateSoundBuffer(buffer, &copy);
    if (result)
        fatal_error(" %s(%d) : error duplicating sound buffer (%s)\n", "C:\\work\\winlib\\Sound.cpp", 340, ds_error(result));
    return copy;
}

// GLOBAL: SPEL 0x4eacbc
extern int f_4eacbc;
// GLOBAL: SPEL 0x4eacc0
extern int f_4eacc0;
// GLOBAL: SPEL 0x4a0268
extern int f_4a0268;

// FUNCTION: SPEL 0x468210
void set_4eacbc(int n)
{
    f_4eacbc = n;
}

// FUNCTION: SPEL 0x468220
void set_4eacc0(int n)
{
    f_4eacc0 = n;
}

// FUNCTION: SPEL 0x468930
void set_4a0268(int n)
{
    f_4a0268 = n;
}

struct Font {
    char pad00[0x88];
    int f88;
    int f8c;
};
// GLOBAL: SPEL 0x4ead08
extern Font *current_font;
// GLOBAL: SPEL 0x4ead00
extern int font_f88;
// GLOBAL: SPEL 0x4eacfc
extern int font_f8c;

// FUNCTION: SPEL 0x469f70
void set_font_values(int a, int b)
{
    current_font->f88 = a;
    font_f88 = a;
    current_font->f8c = b;
    font_f8c = b;
}

// FUNCTION: SPEL 0x469fa0
Font *get_font()
{
    return current_font;
}

// GLOBAL: SPEL 0x4eff9c
extern int tracks_ready;
// GLOBAL: SPEL 0x4a0cb8
extern int track_count;
// FUNCTION: SPEL 0x46c040
int free_mem_image(int i);

// FUNCTION: SPEL 0x46c650
int each_listed(const int *list)
{
    if (!tracks_ready)
        return 0;
    for (; *list >= 0; list++)
        free_mem_image(*list);
    return 0;
}

// FUNCTION: SPEL 0x46c680
int each_track()
{
    if (!tracks_ready)
        return 0;
    for (int i = 0; i < track_count; i++)
        free_mem_image(i);
    return 0;
}

struct DisplayMode {
    int width;
    int height;
    int bpp;
    int lores;
    int available;
};
// GLOBAL: SPEL 0x49e748
extern DisplayMode display_modes[18];
// GLOBAL: SPEL 0x4f002c
extern int display_card_next;
// GLOBAL: SPEL 0x4f0028
extern int display_card_count;
// GLOBAL: SPEL 0x4f0030
extern int display_cards_allocated;
// GLOBAL: SPEL 0x4f0000
extern void *display_cards;

// FUNCTION: SPEL 0x46cf50
int alloc_display_cards(int n)
{
    if (!display_cards_allocated) {
        display_cards = global_alloc(0x40, n * 216);
        if (!display_cards) {
            // LIKELY a bug: the file and the line are missing.
            fatal_error(" %s(%d) : not enough memory to retrieve driver info\n");
            return 2000;
        }
        display_card_count = n;
        display_card_next = 0;
        display_cards_allocated = 1;
    }
    return 0;
}
// FUNCTION: SPEL 0x46d090
int __stdcall display_card_found();
// FUNCTION: SPEL 0x47d41c
long __stdcall DirectDrawEnumerateA(enumerate_callback callback, void *context);

// FUNCTION: SPEL 0x46cf10
int find_display_mode(int width, int height, int bpp)
{
    for (int i = 0; i < 18; i++)
        if (display_modes[i].width == width && display_modes[i].height == height && display_modes[i].bpp == bpp)
            return i;
    return -1;
}

// FUNCTION: SPEL 0x46cfb0
int next_display_card()
{
    if (display_card_next < display_card_count)
        return display_card_next++;
    return -1;
}

// FUNCTION: SPEL 0x46d270
int find_display_cards()
{
    int result = alloc_display_cards(20);
    if (result)
        return result;
    DirectDrawEnumerateA(display_card_found, 0);
    return 0;
}

// FUNCTION: SPEL 0x46d450
int is_mode_available(int mode)
{
    if (mode < 0 || mode >= 18)
        fatal_error(" %s(%d) : illegal mode index, undefined internal mode\n", "C:\\work\\winlib\\Hwinfo.cpp", 446);
    return display_modes[mode].available;
}

// GLOBAL: SPEL 0x4a1630
extern char install_error[256];

// FUNCTION: SPEL 0x46db40
void set_install_error(const char *text)
{
    if (!text)
        fatal_error("%s[%d]: Null string as error string not allowed\n", "C:\\work\\winlib\\Filepath.cpp", 32);
    strncpy(install_error, text, 255);
}

struct Key {
    int key;
    int down;
};
struct KeyTable {
    Key keys[8];
    char pad40[0x1c];
};
// GLOBAL: SPEL 0x4f0120
extern KeyTable key_tables[2];

// FUNCTION: SPEL 0x46efc0
int is_key_in_tables(int key)
{
    for (int i = 0; i < 8; i++) {
        if (key_tables[0].keys[i].key == key && key_tables[0].keys[i].down)
            return 1;
        if (key_tables[1].keys[i].key == key && key_tables[1].keys[i].down)
            return 1;
    }
    return 0;
}

struct BoxItem {
    int a, id;
};
struct Box {
    int count, b;
    BoxItem *items;          // +0x08
};
// GLOBAL: SPEL 0x4f03c0
extern int box_table[10000];
// GLOBAL: SPEL 0x4fa000
extern int box_count;
// GLOBAL: SPEL 0x4fa004
extern char box_ready;
// GLOBAL: SPEL 0x4fa56c
extern IUnknown_ *object_4fa56c;
// FUNCTION: SPEL 0x46fb40
void add_box(Box *box);

// FUNCTION: SPEL 0x46fb10
void clear_boxes()
{
    memset(box_table, -1, sizeof(box_table));
    box_count = 0;
    box_ready = 1;
}

// FUNCTION: SPEL 0x46fb90
void add_listed_boxes(Box *boxes, const int *list)
{
    for (; *list != -1; list++)
        add_box(&boxes[*list]);
}

// FUNCTION: SPEL 0x46ffa0
void release_4fa56c()
{
    if (object_4fa56c) {
        object_4fa56c->Release();
        object_4fa56c = 0;
    }
}

// GLOBAL: SPEL 0x4fa560
extern int input_objects_ready;
struct InputDevice_ : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0;
    virtual void __stdcall m1c() = 0;
    virtual long __stdcall Unacquire() = 0;                                      // +0x20
};
// GLOBAL: SPEL 0x4fa558
extern InputDevice_ *input_device_1;
// GLOBAL: SPEL 0x4fa450
extern InputDevice_ *input_device_2;
// GLOBAL: SPEL 0x4fa564
extern int input_device_1_ready;
// GLOBAL: SPEL 0x4fa568
extern int input_device_2_ready;
// GLOBAL: SPEL 0x4fa55c
extern IUnknown_ *direct_input;

// FUNCTION: SPEL 0x46ff20
void release_input_devices()
{
    if (input_objects_ready) {
        if (input_device_1_ready) {
            input_device_1_ready = 0;
            input_device_1->Unacquire();
            input_device_1->Release();
        }
        if (input_device_2_ready) {
            input_device_2_ready = 0;
            input_device_2->Unacquire();
            input_device_2->Release();
        }
        direct_input->Release();
        input_objects_ready = 0;
    }
}

// FUNCTION: SPEL 0x46fb40
void add_box(Box *box)
{
    for (int i = 0; i < box->count; i++) {
        int id = box->items[i].id;
        for (int j = 0; j < box_count; j++)
            if (box_table[j] == id)
                goto next;
        box_table[box_count] = id;
        box_count++;
    next:;
    }
}

// GLOBAL: SPEL 0x49f828
extern int sb16_card;
// GLOBAL: SPEL 0x49f82c
extern int second_sound_card;
// FUNCTION: SPEL 0x47d4f0
int compare_names(const char *a, const char *b);

// What DirectSoundEnumerate calls for each card.
// FUNCTION: SPEL 0x466bc0
int __stdcall sound_card_found(GUID_ *id, const char *description, const char *module, void *context)
{
    int i = next_sound_card();
    if (i == -1)
        return 0;
    trace("%s, %s\n", description, module);
    strcpy(sound_cards[i].description, description);
    strcpy(sound_cards[i].module, module);
    if (!compare_names(module, "SB16.VXD")) {
        trace("sb16 driver found %d\n", i);
        sb16_card = i;
    }
    char *extension = strrchr(module, '.');
    if (extension && !compare_names(extension, ".VXD")) {
        trace("secondary driver found %d\n", i);
        second_sound_card = i;
    }
    if (id)
        sound_cards[i].id = *id;
    return 1;
}
