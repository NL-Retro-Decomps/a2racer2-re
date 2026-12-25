// Hwinfo.cpp: the drives, display cards and screen modes; and the state of a key. The file is named by
// its __FILE__; the functions' names are ours.
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "com.h"

#pragma auto_inline(off)

struct Drive {
    int letter;
    int kind;                // +0x04 3 is a CD-ROM drive by the message in find_cdrom
};
// GLOBAL: SPEL 0x4f0024
extern int drives_listed;
// GLOBAL: SPEL 0x4effd4
extern int drive_count;
// GLOBAL: SPEL 0x4effd0
extern Drive *drives;

// FUNCTION: SPEL 0x46cb50
int find_cdrom()
{
    if (!drives_listed)
        fatal_error(" s(%d) : error attempting to find cdrom before drive list was made\n", "C:\\work\\winlib\\Hwinfo.cpp", 40);
    for (int i = 0; i < drive_count; i++)
        if (drives[i].kind == 3)
            return i + 'A';
    return -1;
}

struct DisplayCard {
    GUID_ id;                // +0x00
    char description[100];   // +0x10
    char name[100];          // +0x74
};
// GLOBAL: SPEL 0x4f0000
extern DisplayCard *display_cards;
// GLOBAL: SPEL 0x4a0ed0
extern int last_display_card;
// FUNCTION: SPEL 0x46cfb0
int next_display_card();

// FUNCTION: SPEL 0x46cfd0
void add_display_card(const GUID_ *id, const char *description, const char *name)
{
    int i = next_display_card();
    if (i == -1)
        fatal_error("%s[%d] : Unable to allocate new DD-driver info struct\n", "C:\\work\\winlib\\Hwinfo.cpp", 260);
    if (id)
        display_cards[i].id = *id;
    strcpy(display_cards[i].description, description);
    strcpy(display_cards[i].name, name);
    last_display_card = i;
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
// FUNCTION: SPEL 0x46cf10
int find_display_mode(int width, int height, int bpp);
struct ModeDescription {
    unsigned long size, flags;
    int height;              // +0x08
    int width;               // +0x0c
    char pad10[0x44];
    int bpp;                 // +0x54
};

// FUNCTION: SPEL 0x46d3a0
int __stdcall found_mode(ModeDescription *d, void *context)
{
    int width = d->width;
    int height = d->height;
    int bpp = d->bpp;
    trace("mode %d,%d,%d\n", width, height, bpp);
    int i = find_display_mode(width, height, bpp);
    if (i == -1)
        return 1;
    display_modes[i].available = 1;
    return 1;
}

// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result);
// GLOBAL: SPEL 0x4eabbc
extern IDirectDraw_ *display_draw;

// FUNCTION: SPEL 0x46d3f0
int list_modes()
{
    trace("getting screen mode info\n");
    long result = display_draw->EnumDisplayModes(0, 0, 0, found_mode);
    if (result)
        fatal_error(" %s(%d) : could not get mode information (%s)\n", "C:\\work\\winlib\\Hwinfo.cpp", 435, dd_error(result));
    trace("done getting screen mode info\n");
    return 0;
}

extern "C" __declspec(dllimport) short __stdcall GetKeyState(int key);
// FUNCTION: SPEL 0x46efc0
int is_key_in_tables(int key);

// FUNCTION: SPEL 0x466910
int is_key_down(int key)
{
    if (key & 0x100) {
        if (GetKeyState(16) < 0)
            return GetKeyState(key) < 0 ? -1 : 0;
    } else {
        if (GetKeyState(16) >= 0)
            return GetKeyState(key) < 0 ? -1 : 0;
    }
    return 0;
}

// FUNCTION: SPEL 0x466960
int key_is_pressed(int key, int device)
{
    if (device < 0 || device > 3)
        fatal_error("(keyispressed) illegal device requested (%d)", device);
    if (device & 2)
        if (is_key_in_tables(key))
            return -1;
    if (device & 1) {
        if (key & 0x100) {
            if (GetKeyState(16) < 0 && GetKeyState(key) < 0)
                return -1;
        } else {
            if (GetKeyState(16) >= 0 && GetKeyState(key) < 0)
                return -1;
        }
    }
    return 0;
}

// GLOBAL: SPEL 0x4a0ecc
extern int card_3dfx;
// GLOBAL: SPEL 0x4a0ec8
extern int second_card;

// FUNCTION: SPEL 0x46d290
DisplayCard *choose_display_card(int kind)
{
    switch (kind) {
    case 3:
        if (card_3dfx != -1) {
            trace("using 3dfx driver %d\n", card_3dfx);
            return &display_cards[card_3dfx];
        }
        break;
    case 2:
        if (second_card != -1) {
            trace("using unknown secondary driver %d\n", second_card);
            return &display_cards[second_card];
        }
        break;
    case 1:
        if (card_3dfx != -1) {
            trace("using 3dfx driver %d\n", card_3dfx);
            return &display_cards[card_3dfx];
        }
        if (second_card != -1) {
            trace("using unknown secondary driver %d\n", second_card);
            return &display_cards[second_card];
        }
        break;
    case 4:
        if (last_display_card != -1) {
            trace("using user defined driver %d\n", last_display_card);
            return &display_cards[last_display_card];
        }
        break;
    }
    return 0;
}

// GLOBAL: SPEL 0x4f0050
extern const char *cdrom_folder;
// GLOBAL: SPEL 0x4f0054
extern char cdrom_letter;
// GLOBAL: SPEL 0x4a1630
extern const char install_error[];

// Looks for a file of the game on the CD; the variable NOCD gives another drive's letter.
// FUNCTION: SPEL 0x46db80
void check_cdrom(const char *folder, const char *name)
{
    char path[260];
    if (folder) {
        cdrom_folder = folder;
        sprintf(path, "x:%s\\%s", folder, name);
    } else {
        cdrom_folder = "\\";
        sprintf(path, "x:\\%s", name);
    }
    if (getenv("NOCD")) {
        cdrom_letter = *getenv("NOCD");
        return;
    }
    int letter = find_cdrom();
    if (letter == -1)
        fatal_error("fatal error : no program cdrom was found\n");
    cdrom_letter = letter;
    path[0] = letter;
    if (access(path, 0))
        fatal_error(install_error);
}

// GLOBAL: SPEL 0x4fd42c
extern void *(__stdcall *global_alloc)(int flags, int size);
extern "C" __declspec(dllimport) unsigned __stdcall GetDriveTypeA(const char *root);

// FUNCTION: SPEL 0x46cba0
int list_drives(int n)
{
    char root[100];
    if (drives_listed)
        return 0;
    drives = (Drive *)global_alloc(0x40, n * sizeof(Drive));
    if (!drives)
        fatal_error(" %s(%d) : error not enough memory to allocate a palette\n", "C:\\work\\winlib\\Hwinfo.cpp", 63);
    drive_count = n;
    for (int i = 0; i < n; i++) {
        sprintf(root, "%c:\\", i + 'A');
        drives[i].letter = i;
        switch (GetDriveTypeA(root)) {
        case 0:
            drives[i].kind = 0;
            trace("%s = UNAVAILABLE\n", root);
            break;
        case 1:
            drives[i].kind = 0;
            trace("%s = UNAVAILABLE\n", root);
            break;
        case 4:
            drives[i].kind = 4;
            trace("%s = NETWORK\n", root);
            break;
        case 5:
            drives[i].kind = 3;
            trace("%s = CDROM\n", root);
            break;
        case 3:
            drives[i].kind = 2;
            trace("%s = HDD\n", root);
            break;
        case 6:
            drives[i].kind = 5;
            trace("%s = RAM\n", root);
            break;
        case 2:
            drives[i].kind = 1;
            trace("%s = FLOPPY\n", root);
            break;
        }
    }
    drives_listed = 1;
    return 0;
}

struct MemoryStatus {
    unsigned long length;    // +0x00
    unsigned long load;      // +0x04
    unsigned long physical;  // +0x08
    unsigned long free;      // +0x0c
    unsigned long rest[4];
};
struct SystemInfo {
    char pad00[0x18];
    unsigned long processor; // +0x18
    char pad1c[8];
};
extern "C" {
__declspec(dllimport) int __stdcall GetComputerNameA(char *name, unsigned long *size);
__declspec(dllimport) int __stdcall GetUserNameA(char *name, unsigned long *size);
__declspec(dllimport) void __stdcall GlobalMemoryStatus(MemoryStatus *m);
__declspec(dllimport) void __stdcall GetSystemInfo(SystemInfo *i);
__declspec(dllimport) int __stdcall GetSystemMetrics(int index);
}
// GLOBAL: SPEL 0x4effa8
extern char computer_name[];
// GLOBAL: SPEL 0x4effd8
extern char user_name[];
// GLOBAL: SPEL 0x4f0004
extern int has_mouse;
// GLOBAL: SPEL 0x4f0008
extern int has_network;
// GLOBAL: SPEL 0x4f000c
extern int slow_machine;
// GLOBAL: SPEL 0x4f0010
extern int safe_mode;
// GLOBAL: SPEL 0x4f0014
extern int processor;
// GLOBAL: SPEL 0x4f0018
extern int physical_memory;
// GLOBAL: SPEL 0x4f001c
extern int free_memory;
// GLOBAL: SPEL 0x4f0020
extern int memory_load;

// Writes what computer this is in the log.
// FUNCTION: SPEL 0x46cd30
int read_system_info()
{
    unsigned long size;
    MemoryStatus memory;
    SystemInfo info;
    trace("Getting system information\n");
    size = 39;
    if (GetComputerNameA(computer_name, &size))
        trace("Computername = %s\n", computer_name);
    size = 39;
    if (GetUserNameA(user_name, &size))
        trace("Username = %s\n", user_name);
    list_drives(27);
    GlobalMemoryStatus(&memory);
    physical_memory = memory.physical;
    free_memory = memory.free;
    memory_load = memory.load;
    trace("Total Physical Memory     : %d Kb\n", physical_memory / 1024);
    trace("Available Physical Memory : %d Kb\n", free_memory / 1024);
    trace("Memory Load (of total)    : %d\n", memory_load);
    GetSystemInfo(&info);
    processor = info.processor;
    switch (processor) {
    case 386:
        trace("386 processor installed\n");
        break;
    case 486:
        trace("486 processor installed\n");
        break;
    case 586:
        trace("Pentium processor installed\n");
        break;
    default:
        trace("Unknown processor installed\n");
        break;
    }
    switch (GetSystemMetrics(67)) {
    case 0:
        safe_mode = 0;
        trace("Startup = Normal Boot\n");
        break;
    case 1:
        safe_mode = 1;
        trace("Startup = Safe Mode Boot\n");
        break;
    case 2:
        safe_mode = 1;
        trace("Startup = Safe Mode Boot With Network\n");
        break;
    }
    if (GetSystemMetrics(19)) {
        trace("Mouse is present\n");
        has_mouse = 1;
    }
    if (GetSystemMetrics(63)) {
        trace("Network is present\n");
        has_network = 1;
    }
    if (GetSystemMetrics(73)) {
        trace("Windows 95 thinks this is a slow machine\n");
        slow_machine = 1;
    }
    return 0;
}

// FUNCTION: SPEL 0x47d4f0
int compare_names(const char *a, const char *b);

// Puts a DirectDraw driver in the list and looks whether it is one the game knows.
// FUNCTION: SPEL 0x46d090
int __stdcall display_card_found(GUID_ *id, char *description, char *name, void *context)
{
    int i = next_display_card();
    if (i == -1)
        return 0;
    trace("%s, %s\n", description, name);
    strcpy(display_cards[i].description, description);
    strcpy(display_cards[i].name, name);
    if (strstr(strupr(name), "3DFX")) {
        trace("3dfx driver found %d\n", i);
        card_3dfx = i;
    }
    if (!strnicmp(name, "DD3Dfx", 6)) {
        trace("dd3ddfx driver found %d\n", i);
        card_3dfx = i;
    }
    if (!strnicmp(name, "R3D", 3)) {
        trace("Righteous dd3ddfx driver found %d\n", i);
        card_3dfx = i;
    }
    if (!strnicmp(name, "mnstr2", 6)) {
        trace("Monster 2 driver found %d\n", i);
        card_3dfx = i;
    }
    if (strnicmp(name, "display", 6) && !compare_names(name, ".VXD")) {
        trace("secondary driver found %d\n", i);
        second_card = i;
    }
    if (strrchr(name, '.') && !compare_names(name, ".VXD")) {
        trace("secondary driver found %d\n", i);
        second_card = i;
    }
    if (id)
        display_cards[i].id = *id;
    return 1;
}
