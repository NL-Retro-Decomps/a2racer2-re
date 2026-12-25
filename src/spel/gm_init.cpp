// gm_init.cpp: ends a race. The file's name is in the game's messages; that these stand in it is
// not known, and the names are ours.

#pragma auto_inline(off)

// GLOBAL: SPEL 0x4d9a80
extern int no_sky;
// FUNCTION: SPEL 0x422d30
void exit_race();
// FUNCTION: SPEL 0x448960
void exit_damages();
// FUNCTION: SPEL 0x4219a0
void release_anim_config();
// FUNCTION: SPEL 0x41bda0
int free_anims();
// FUNCTION: SPEL 0x42b0e0
void menu_anim();
// FUNCTION: SPEL 0x417810
void fn_417810();
// FUNCTION: SPEL 0x415990
void sequence_none();
// FUNCTION: SPEL 0x410bb0
void fn_410bb0();
// FUNCTION: SPEL 0x416590
void fn_416590();
// FUNCTION: SPEL 0x41e830
void free_sky();
// FUNCTION: SPEL 0x441ee0
void fn_441ee0();
// FUNCTION: SPEL 0x46a960
void open_ini(const char *name);
// FUNCTION: SPEL 0x46aa70
void write_ini_value_setting(const char *section, const char *name, int value);
// FUNCTION: SPEL 0x422ec0
void write_player_info();
// FUNCTION: SPEL 0x422d40
void save_racers();
// FUNCTION: SPEL 0x422c10
void save_records();

// FUNCTION: SPEL 0x464ca0
void trace(const char *fmt, ...);
// GLOBAL: SPEL 0x4d9aac
extern int f_4d9aac;
// GLOBAL: SPEL 0x4d9a74
extern int etappe;
// FUNCTION: SPEL 0x42b550
void release_set0();
// FUNCTION: SPEL 0x42b8f0
void release_set1();
// FUNCTION: SPEL 0x42bc90
void release_set2();
// FUNCTION: SPEL 0x42c030
void release_set3();
// FUNCTION: SPEL 0x42c3d0
void release_set4();
// FUNCTION: SPEL 0x42c770
void release_set5();
// FUNCTION: SPEL 0x42cb10
void release_set6();
// FUNCTION: SPEL 0x42ceb0
void release_set7();
// FUNCTION: SPEL 0x42d250
void release_set8();
// FUNCTION: SPEL 0x42d5f0
void release_set9();
// FUNCTION: SPEL 0x42d990
void release_set10();
// FUNCTION: SPEL 0x42dd30
void release_set11();
// FUNCTION: SPEL 0x42e0d0
void release_set12();
// FUNCTION: SPEL 0x42e470
void release_set13();
// FUNCTION: SPEL 0x42e810
void release_set14();
// FUNCTION: SPEL 0x42ebb0
void release_set15();
// FUNCTION: SPEL 0x42ef50
void release_set16();
// FUNCTION: SPEL 0x42f2f0
void release_set17();
// FUNCTION: SPEL 0x42f690
void release_set18();
// FUNCTION: SPEL 0x42fa30
void release_set19();
// FUNCTION: SPEL 0x42fdd0
void release_set20();
// FUNCTION: SPEL 0x430170
void release_set21();
// FUNCTION: SPEL 0x430510
void release_set22();
// FUNCTION: SPEL 0x4308b0
void release_set23();
// FUNCTION: SPEL 0x430c50
void release_set24();
// FUNCTION: SPEL 0x430ff0
void release_set25();
// FUNCTION: SPEL 0x431390
void release_set26();

// Frees the sets of animations that the stage uses.
// FUNCTION: SPEL 0x4219a0
void release_anim_config()
{
    trace("release_anim_config\n");
    if (!f_4d9aac) {
        release_set1();
        release_set2();
    } else
        release_set0();
    switch (etappe) {
    case 0:
    case 6:
        if (!f_4d9aac) {
            release_set10();
            release_set11();
            release_set7();
            release_set8();
        } else {
            release_set9();
            release_set6();
        }
        break;
    case 1:
        if (!f_4d9aac) {
            release_set13();
            release_set14();
            release_set4();
            release_set5();
        } else {
            release_set12();
            release_set3();
        }
        break;
    case 2:
        if (!f_4d9aac) {
            release_set16();
            release_set17();
            release_set7();
            release_set8();
        } else {
            release_set15();
            release_set6();
        }
        break;
    case 3:
        if (!f_4d9aac) {
            release_set19();
            release_set20();
            release_set4();
            release_set5();
        } else {
            release_set18();
            release_set3();
        }
        break;
    case 4:
        if (!f_4d9aac) {
            release_set22();
            release_set23();
            release_set7();
            release_set8();
        } else {
            release_set21();
            release_set6();
        }
        break;
    case 5:
        if (!f_4d9aac) {
            release_set25();
            release_set26();
            release_set4();
            release_set5();
        } else {
            release_set24();
            release_set3();
        }
        break;
    }
}

// FUNCTION: SPEL 0x421af0
void exit_game()
{
    exit_race();
    exit_damages();
    release_anim_config();
    free_anims();
    menu_anim();
    fn_417810();
    sequence_none();
    sequence_none();
    fn_410bb0();
    fn_416590();
    if (!no_sky)
        free_sky();
    fn_441ee0();
}

// FUNCTION: SPEL 0x421b40
void write_not_finished()
{
    open_ini("GAME.INI");
    write_ini_value_setting("PLAYER", "finished", 0);
}

// FUNCTION: SPEL 0x422d30
void exit_race()
{
    write_player_info();
    save_racers();
    save_records();
}

// The start of a race: the 3D library, and the models and pictures a stage needs.
#include <stdlib.h>
#include <string.h>
#define STR_FILE "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\str.h"
#define STR_LINE 34
#include "str.h"

struct D3DDEVICEDESC {
    unsigned long size;             // +0x00
    unsigned long d04[28];
    unsigned long source_blends;    // +0x74 of the triangles
    unsigned long dest_blends;      // +0x78
    unsigned long d7c[20];
};
struct IDeviceG {
    virtual long __stdcall m00() = 0;
    virtual long __stdcall m04() = 0;
    virtual long __stdcall m08() = 0;
    virtual long __stdcall GetCaps(D3DDEVICEDESC *hw, D3DDEVICEDESC *sw) = 0;
};
// GLOBAL: SPEL 0x4ea7fc
extern IDeviceG *d3_device_interface;
// GLOBAL: SPEL 0x4d9b04
extern int alpha_source_caps;
// GLOBAL: SPEL 0x4d9b08
extern int alpha_dest_caps;
// GLOBAL: SPEL 0x4d9b14
extern int gamma_on;
// GLOBAL: SPEL 0x4d9b18
extern int f_4d9b18;
// GLOBAL: SPEL 0x4d9a84
extern int f_4d9a84;
// GLOBAL: SPEL 0x48a790
extern int back_pictures[7];
// FUNCTION: SPEL 0x420750
int get_config_489635();
// FUNCTION: SPEL 0x4522a0
void init_meshes(int n);
// FUNCTION: SPEL 0x448780
void init_damages(int n);
// FUNCTION: SPEL 0x459d50
void set_texture_size(float n);
// FUNCTION: SPEL 0x45a020
void init_textures(int n);
// FUNCTION: SPEL 0x459db0
void fn_459db0(const char *name);
// FUNCTION: SPEL 0x468220
void set_4eacc0(int n);
// FUNCTION: SPEL 0x45ce90
void setbkg(int texture);
// FUNCTION: SPEL 0x459cf0
void set_texture_source(int type);
// FUNCTION: SPEL 0x464d30
void set_4eac14(int n);
// FUNCTION: SPEL 0x420900
void load_palette();
// FUNCTION: SPEL 0x459d30
void set_4eaba4(int on);
// FUNCTION: SPEL 0x457040
int init_objects3d(int n);
// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);

#pragma pack(push, 1)
struct BlendMode {
    int caps;
    char name[30];
};
#pragma pack(pop)

// Tells the log which ways of blending the card can do.
// FUNCTION: SPEL 0x423080
void list_blend_modes()
{
    BlendMode modes[13] = {
        {0x1000, "BOTHINVSRCALPHA"},
        {0x800, "BOTHSRCALPHA"},
        {0x40, "DESTALPHA"},
        {0x100, "DESTCOLOR"},
        {0x80, "INVDESTALPHA"},
        {0x200, "INVDESTCOLOR"},
        {0x20, "INVSRCALPHA"},
        {8, "INVSRCCOLOR"},
        {2, "ONE"},
        {0x10, "SRCALPHA"},
        {0x400, "SRCALPHASAT"},
        {4, "SRCCOLOR"},
        {1, "ZERO"},
    };
    if (get_config_489635()) {
        for (int i = 0; i < 13; i++) {
            if (modes[i].caps & alpha_source_caps)
                trace("%s source blend mode supported.\n", modes[i].name);
            else
                trace("%s source blend mode not supported.\n", modes[i].name);
            if (modes[i].caps & alpha_dest_caps)
                trace("%s destination blend mode supported.\n", modes[i].name);
            else
                trace("%s destination blend mode not supported.\n", modes[i].name);
        }
    }
}

// FUNCTION: SPEL 0x4234e0
void init_race_3d()
{
    init_meshes(1186);
    init_damages(1186);
    trace("Initing textures %d\n", 100);
    if (!f_4d9aac)
        set_texture_size(8.0f);
    init_textures(100);
    trace("loading background pic\n");
    if (!f_4d9aac)
        fn_459db0("init.pcx");
    if (f_4d9aac) {
        if (gamma_on)
            set_4eacc0(0);
        setbkg(back_pictures[rand() % 7]);
        if (gamma_on)
            set_4eacc0(1);
        set_texture_source(1);
        set_4eac14(0x7f00ff);
    }
    load_palette();
    if (f_4d9a84)
        set_4eaba4(1);
    trace("Initing objects %d\n", 2500);
    init_objects3d(2500);
    if (f_4d9aac) {
        trace("Checking alpha blending capabalities...\n");
        D3DDEVICEDESC hw;
        D3DDEVICEDESC sw;
        memset(&hw, 0, sizeof(hw));
        hw.size = sizeof(hw);
        memset(&sw, 0, sizeof(sw));
        sw.size = sizeof(sw);
        if (d3_device_interface->GetCaps(&hw, &sw)) {
            trace("Can't get alpha caps: alpha blending disabled.\n");
            f_4d9b18 = 0;
            return;
        }
        if (!hw.source_blends && !hw.dest_blends) {
            trace("No source or destination alpha blending supported.\n");
            f_4d9b18 = 0;
            return;
        }
        alpha_source_caps = hw.source_blends;
        alpha_dest_caps = hw.dest_blends;
        trace("Alpha blending supported.\n");
        list_blend_modes();
    }
}

// A mesh of lib3d.h, as far as it is used here.
struct NamedMesh {
    char pad00[0xa8];
    String name;             // +0xa8
    char padb4[8];
};
struct MeshList {
    NamedMesh *data;
    int f04;
    int count;               // +0x08
    NamedMesh &operator[](int i) { return data[i]; }
};
// GLOBAL: SPEL 0x4ea898
extern MeshList d3d_meshes;
// FUNCTION: SPEL 0x4489e0
void new_damage(int i, char *name);
// FUNCTION: SPEL 0x42b700
void load_set1();
// FUNCTION: SPEL 0x42baa0
void load_set2();
// FUNCTION: SPEL 0x42be40
void load_set3();
// FUNCTION: SPEL 0x42c1e0
void load_set4();
// FUNCTION: SPEL 0x42c580
void load_set5();
// FUNCTION: SPEL 0x42c920
void load_set6();
// FUNCTION: SPEL 0x42ccc0
void load_set7();
// FUNCTION: SPEL 0x42d060
void load_set8();
// FUNCTION: SPEL 0x42d400
void load_set9();
// FUNCTION: SPEL 0x42d7a0
void load_set10();
// FUNCTION: SPEL 0x42db40
void load_set11();
// FUNCTION: SPEL 0x42dee0
void load_set12();
// FUNCTION: SPEL 0x42e280
void load_set13();
// FUNCTION: SPEL 0x42e620
void load_set14();
// FUNCTION: SPEL 0x42e9c0
void load_set15();
// FUNCTION: SPEL 0x42ed60
void load_set16();
// FUNCTION: SPEL 0x42f100
void load_set17();
// FUNCTION: SPEL 0x42f4a0
void load_set18();
// FUNCTION: SPEL 0x42f840
void load_set19();
// FUNCTION: SPEL 0x42fbe0
void load_set20();
// FUNCTION: SPEL 0x42ff80
void load_set21();
// FUNCTION: SPEL 0x430320
void load_set22();
// FUNCTION: SPEL 0x4306c0
void load_set23();
// FUNCTION: SPEL 0x430a60
void load_set24();
// FUNCTION: SPEL 0x430e00
void load_set25();
// FUNCTION: SPEL 0x4311a0
void load_set26();
// FUNCTION: SPEL 0x42b360
void load_set0();

// Loads the models of the stage, a small set for the software renderer. The name is the game's own.
// FUNCTION: SPEL 0x4236d0
void load_anim_config()
{
    trace("load_anim_config\n");
    if (!f_4d9aac) {
        load_set1();
        load_set2();
    } else
        load_set0();
    switch (etappe) {
    case 0:
    case 6:
        trace("loading etappe 0 anims\n");
        if (!f_4d9aac) {
            load_set10();
            load_set11();
            load_set7();
            load_set8();
        } else {
            load_set9();
            load_set6();
        }
        break;
    case 1:
        trace("loading etappe 1 anims\n");
        if (!f_4d9aac) {
            load_set13();
            load_set14();
            load_set4();
            load_set5();
        } else {
            load_set12();
            load_set3();
        }
        break;
    case 2:
        trace("loading etappe 2 anims\n");
        if (!f_4d9aac) {
            load_set16();
            load_set17();
            load_set7();
            load_set8();
        } else {
            load_set15();
            load_set6();
        }
        break;
    case 3:
        trace("loading etappe 3 anims\n");
        if (!f_4d9aac) {
            load_set19();
            load_set20();
            load_set4();
            load_set5();
        } else {
            load_set18();
            load_set3();
        }
        break;
    case 4:
        trace("loading etappe 4 anims\n");
        if (!f_4d9aac) {
            load_set22();
            load_set23();
            load_set7();
            load_set8();
        } else {
            load_set21();
            load_set6();
        }
        break;
    case 5:
        trace("loading etappe 5 anims\n");
        if (!f_4d9aac) {
            load_set25();
            load_set26();
            load_set4();
            load_set5();
        } else {
            load_set24();
            load_set3();
        }
        break;
    default:
        fatal_error("(load_anim_config) %s(%d) : Invalid etappe %d, no anims defined use 0 or 2", "C:\\work\\A2racII\\Game\\gm_init.cpp", 400, etappe);
    }
    for (int i = 0; i < d3d_meshes.count; i++)
        new_damage(i, d3d_meshes[i].name.get());
}
