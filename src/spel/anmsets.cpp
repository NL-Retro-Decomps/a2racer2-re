// anmsets.cpp: loads and frees the sets of animations a track needs. The file's name is not known; this
// one, the functions' and the tables' are ours but "add_lt_texture" and "add_lm_mesh", which are in the
// messages.
#include <string.h>
#include "lib3d.h"

struct LoadedItem {
    const char *name;        // +0x00
    int index;               // +0x04 -1 when it is not loaded
    int users;               // +0x08
};
// GLOBAL: SPEL 0x48e1a0
extern LoadedItem lt_textures[91];
// GLOBAL: SPEL 0x48d0e0
extern LoadedItem lm_meshes[357];
// GLOBAL: SPEL 0x4dcab0
extern int static_anims_set;
// GLOBAL: SPEL 0x48e5e8
extern frame3d_t static_frames[386];
// GLOBAL: SPEL 0x492050
extern anim3d_t static_anims[312];

// FUNCTION: SPEL 0x45d650
void static_init_frames3d(frame3d_t *data, int n);
// FUNCTION: SPEL 0x44d320
void static_init_anims3d(anim3d_t *data, int n);
// FUNCTION: SPEL 0x45a460
int load_single_texture(const char *name);
// FUNCTION: SPEL 0x45a810
int load_texture(const char *name);
// FUNCTION: SPEL 0x45a950
void free_texture(int texture);
// FUNCTION: SPEL 0x452660
int load_mesh(int type, const char *name);
// FUNCTION: SPEL 0x4537b0
void free_mesh(int mesh);

inline void init_static_anims()
{
    if (!static_anims_set) {
        static_init_frames3d(static_frames, 386);
        static_init_anims3d(static_anims, 312);
        static_anims_set = 1;
    }
}

// Both checks let an index through that is one too high.
inline int add_lt_texture(int i, int single)
{
    if (i < 0 || i > 91)
        fatal_error(" add_lt_texture : illegal texture index\n");
    int index = lt_textures[i].index;
    if (index == -1) {
        index = single ? load_single_texture(lt_textures[i].name) : load_texture(lt_textures[i].name);
        lt_textures[i].index = index;
    }
    lt_textures[i].users++;
    return index;
}

inline int add_lm_mesh(int i)
{
    if (i < 0 || i > 357)
        fatal_error(" add_lm_mesh : illegal mesh index\n");
    int index = lm_meshes[i].index;
    if (index == -1) {
        index = load_mesh(2, lm_meshes[i].name);
        lm_meshes[i].index = index;
    }
    lm_meshes[i].users++;
    return index;
}

inline void release_lt_texture(int i)
{
    if (i < 0 || i >= 91)
        fatal_error(" illegal lt_texture index\n");
    if (lt_textures[i].users <= 1) {
        if (lt_textures[i].index != -1) {
            free_texture(lt_textures[i].index);
            lt_textures[i].index = -1;
            lt_textures[i].users = 0;
        }
    } else
        lt_textures[i].users--;
}

inline void release_lm_mesh(int i)
{
    if (i < 0 || i >= 357)
        fatal_error(" illegal lt_mesh index\n");
    if (lm_meshes[i].users <= 1) {
        if (lm_meshes[i].index != -1) {
            free_mesh(lm_meshes[i].index);
            lm_meshes[i].index = -1;
            lm_meshes[i].users = 0;
        }
    } else
        lm_meshes[i].users--;
}

inline void load_anim(int anim, int single)
{
    for (int i = 0; i < anims3d_ptr[anim].count; i++) {
        int texture = frame3d_ptr[anims3d_ptr[anim].frames[i]].lt_texture;
        int mesh = frame3d_ptr[anims3d_ptr[anim].frames[i]].lm_mesh;
        frame3d_ptr[anims3d_ptr[anim].frames[i]].material = add_lt_texture(texture, single);
        frame3d_ptr[anims3d_ptr[anim].frames[i]].mesh = add_lm_mesh(mesh);
    }
}

inline void release_anim(int anim)
{
    for (int i = 0; i < anims3d_ptr[anim].count; i++) {
        int texture = frame3d_ptr[anims3d_ptr[anim].frames[i]].lt_texture;
        int mesh = frame3d_ptr[anims3d_ptr[anim].frames[i]].lm_mesh;
        release_lt_texture(texture);
        release_lm_mesh(mesh);
    }
}

// Both lists end with -1. The second one, textures without an animation, is empty in every set.
inline void load_set(int *anims, int *textures, int single)
{
    init_static_anims();
    int i;
    for (i = 0; anims[i] != -1; i++)
        load_anim(anims[i], single);
    for (i = 0; textures[i] != -1; i++)
        add_lt_texture(textures[i], single);
}

inline void release_set(int *anims, int *textures)
{
    int i;
    for (i = 0; anims[i] != -1; i++)
        release_anim(anims[i]);
    for (i = 0; textures[i] != -1; i++)
        release_lt_texture(textures[i]);
}

// GLOBAL: SPEL 0x490910
extern int set0_anims[];
// GLOBAL: SPEL 0x490970
extern int set0_textures[];
// GLOBAL: SPEL 0x4909d0
extern int set1_anims[];
// GLOBAL: SPEL 0x490a20
extern int set1_textures[];
// GLOBAL: SPEL 0x490a70
extern int set2_anims[];
// GLOBAL: SPEL 0x490a88
extern int set2_textures[];
// GLOBAL: SPEL 0x490aa0
extern int set3_anims[];
// GLOBAL: SPEL 0x490ba8
extern int set3_textures[];
// GLOBAL: SPEL 0x490cb0
extern int set4_anims[];
// GLOBAL: SPEL 0x490db8
extern int set4_textures[];
// GLOBAL: SPEL 0x490ec0
extern int set5_anims[];
// GLOBAL: SPEL 0x490ec8
extern int set5_textures[];
// GLOBAL: SPEL 0x490ed0
extern int set6_anims[];
// GLOBAL: SPEL 0x490fb8
extern int set6_textures[];
// GLOBAL: SPEL 0x4910a0
extern int set7_anims[];
// GLOBAL: SPEL 0x491180
extern int set7_textures[];
// GLOBAL: SPEL 0x491260
extern int set8_anims[];
// GLOBAL: SPEL 0x491270
extern int set8_textures[];
// GLOBAL: SPEL 0x491280
extern int set9_anims[];
// GLOBAL: SPEL 0x491350
extern int set9_textures[];
// GLOBAL: SPEL 0x491420
extern int set10_anims[];
// GLOBAL: SPEL 0x491428
extern int set10_textures[];
// GLOBAL: SPEL 0x491430
extern int set11_anims[];
// GLOBAL: SPEL 0x4914f8
extern int set11_textures[];
// GLOBAL: SPEL 0x4915c0
extern int set12_anims[];
// GLOBAL: SPEL 0x491618
extern int set12_textures[];
// GLOBAL: SPEL 0x491670
extern int set13_anims[];
// GLOBAL: SPEL 0x491678
extern int set13_textures[];
// GLOBAL: SPEL 0x491680
extern int set14_anims[];
// GLOBAL: SPEL 0x4916d0
extern int set14_textures[];
// GLOBAL: SPEL 0x491720
extern int set15_anims[];
// GLOBAL: SPEL 0x4917d0
extern int set15_textures[];
// GLOBAL: SPEL 0x491880
extern int set16_anims[];
// GLOBAL: SPEL 0x491888
extern int set16_textures[];
// GLOBAL: SPEL 0x491890
extern int set17_anims[];
// GLOBAL: SPEL 0x491938
extern int set17_textures[];
// GLOBAL: SPEL 0x4919e0
extern int set18_anims[];
// GLOBAL: SPEL 0x491a10
extern int set18_textures[];
// GLOBAL: SPEL 0x491a40
extern int set19_anims[];
// GLOBAL: SPEL 0x491a48
extern int set19_textures[];
// GLOBAL: SPEL 0x491a50
extern int set20_anims[];
// GLOBAL: SPEL 0x491a80
extern int set20_textures[];
// GLOBAL: SPEL 0x491ab0
extern int set21_anims[];
// GLOBAL: SPEL 0x491b48
extern int set21_textures[];
// GLOBAL: SPEL 0x491be0
extern int set22_anims[];
// GLOBAL: SPEL 0x491be8
extern int set22_textures[];
// GLOBAL: SPEL 0x491bf0
extern int set23_anims[];
// GLOBAL: SPEL 0x491c80
extern int set23_textures[];
// GLOBAL: SPEL 0x491d10
extern int set24_anims[];
// GLOBAL: SPEL 0x491d40
extern int set24_textures[];
// GLOBAL: SPEL 0x491d70
extern int set25_anims[];
// GLOBAL: SPEL 0x491d78
extern int set25_textures[];
// GLOBAL: SPEL 0x491d80
extern int set26_anims[];
// GLOBAL: SPEL 0x491da8
extern int set26_textures[];

// FUNCTION: SPEL 0x42b360
void load_set0()
{
    load_set(set0_anims, set0_textures, 1);
}

// FUNCTION: SPEL 0x42b550
void release_set0()
{
    release_set(set0_anims, set0_textures);
}

// FUNCTION: SPEL 0x42b700
void load_set1()
{
    load_set(set1_anims, set1_textures, 0);
}

// FUNCTION: SPEL 0x42b8f0
void release_set1()
{
    release_set(set1_anims, set1_textures);
}

// FUNCTION: SPEL 0x42baa0
void load_set2()
{
    load_set(set2_anims, set2_textures, 1);
}

// FUNCTION: SPEL 0x42bc90
void release_set2()
{
    release_set(set2_anims, set2_textures);
}

// FUNCTION: SPEL 0x42be40
void load_set3()
{
    load_set(set3_anims, set3_textures, 1);
}

// FUNCTION: SPEL 0x42c030
void release_set3()
{
    release_set(set3_anims, set3_textures);
}

// FUNCTION: SPEL 0x42c1e0
void load_set4()
{
    load_set(set4_anims, set4_textures, 0);
}

// FUNCTION: SPEL 0x42c3d0
void release_set4()
{
    release_set(set4_anims, set4_textures);
}

// FUNCTION: SPEL 0x42c580
void load_set5()
{
    load_set(set5_anims, set5_textures, 1);
}

// FUNCTION: SPEL 0x42c770
void release_set5()
{
    release_set(set5_anims, set5_textures);
}

// FUNCTION: SPEL 0x42c920
void load_set6()
{
    load_set(set6_anims, set6_textures, 1);
}

// FUNCTION: SPEL 0x42cb10
void release_set6()
{
    release_set(set6_anims, set6_textures);
}

// FUNCTION: SPEL 0x42ccc0
void load_set7()
{
    load_set(set7_anims, set7_textures, 0);
}

// FUNCTION: SPEL 0x42ceb0
void release_set7()
{
    release_set(set7_anims, set7_textures);
}

// FUNCTION: SPEL 0x42d060
void load_set8()
{
    load_set(set8_anims, set8_textures, 1);
}

// FUNCTION: SPEL 0x42d250
void release_set8()
{
    release_set(set8_anims, set8_textures);
}

// FUNCTION: SPEL 0x42d400
void load_set9()
{
    load_set(set9_anims, set9_textures, 1);
}

// FUNCTION: SPEL 0x42d5f0
void release_set9()
{
    release_set(set9_anims, set9_textures);
}

// FUNCTION: SPEL 0x42d7a0
void load_set10()
{
    load_set(set10_anims, set10_textures, 0);
}

// FUNCTION: SPEL 0x42d990
void release_set10()
{
    release_set(set10_anims, set10_textures);
}

// FUNCTION: SPEL 0x42db40
void load_set11()
{
    load_set(set11_anims, set11_textures, 1);
}

// FUNCTION: SPEL 0x42dd30
void release_set11()
{
    release_set(set11_anims, set11_textures);
}

// FUNCTION: SPEL 0x42dee0
void load_set12()
{
    load_set(set12_anims, set12_textures, 1);
}

// FUNCTION: SPEL 0x42e0d0
void release_set12()
{
    release_set(set12_anims, set12_textures);
}

// FUNCTION: SPEL 0x42e280
void load_set13()
{
    load_set(set13_anims, set13_textures, 0);
}

// FUNCTION: SPEL 0x42e470
void release_set13()
{
    release_set(set13_anims, set13_textures);
}

// FUNCTION: SPEL 0x42e620
void load_set14()
{
    load_set(set14_anims, set14_textures, 1);
}

// FUNCTION: SPEL 0x42e810
void release_set14()
{
    release_set(set14_anims, set14_textures);
}

// FUNCTION: SPEL 0x42e9c0
void load_set15()
{
    load_set(set15_anims, set15_textures, 1);
}

// FUNCTION: SPEL 0x42ebb0
void release_set15()
{
    release_set(set15_anims, set15_textures);
}

// FUNCTION: SPEL 0x42ed60
void load_set16()
{
    load_set(set16_anims, set16_textures, 0);
}

// FUNCTION: SPEL 0x42ef50
void release_set16()
{
    release_set(set16_anims, set16_textures);
}

// FUNCTION: SPEL 0x42f100
void load_set17()
{
    load_set(set17_anims, set17_textures, 1);
}

// FUNCTION: SPEL 0x42f2f0
void release_set17()
{
    release_set(set17_anims, set17_textures);
}

// FUNCTION: SPEL 0x42f4a0
void load_set18()
{
    load_set(set18_anims, set18_textures, 1);
}

// FUNCTION: SPEL 0x42f690
void release_set18()
{
    release_set(set18_anims, set18_textures);
}

// FUNCTION: SPEL 0x42f840
void load_set19()
{
    load_set(set19_anims, set19_textures, 0);
}

// FUNCTION: SPEL 0x42fa30
void release_set19()
{
    release_set(set19_anims, set19_textures);
}

// FUNCTION: SPEL 0x42fbe0
void load_set20()
{
    load_set(set20_anims, set20_textures, 1);
}

// FUNCTION: SPEL 0x42fdd0
void release_set20()
{
    release_set(set20_anims, set20_textures);
}

// FUNCTION: SPEL 0x42ff80
void load_set21()
{
    load_set(set21_anims, set21_textures, 1);
}

// FUNCTION: SPEL 0x430170
void release_set21()
{
    release_set(set21_anims, set21_textures);
}

// FUNCTION: SPEL 0x430320
void load_set22()
{
    load_set(set22_anims, set22_textures, 0);
}

// FUNCTION: SPEL 0x430510
void release_set22()
{
    release_set(set22_anims, set22_textures);
}

// FUNCTION: SPEL 0x4306c0
void load_set23()
{
    load_set(set23_anims, set23_textures, 1);
}

// FUNCTION: SPEL 0x4308b0
void release_set23()
{
    release_set(set23_anims, set23_textures);
}

// FUNCTION: SPEL 0x430a60
void load_set24()
{
    load_set(set24_anims, set24_textures, 1);
}

// FUNCTION: SPEL 0x430c50
void release_set24()
{
    release_set(set24_anims, set24_textures);
}

// FUNCTION: SPEL 0x430e00
void load_set25()
{
    load_set(set25_anims, set25_textures, 0);
}

// FUNCTION: SPEL 0x430ff0
void release_set25()
{
    release_set(set25_anims, set25_textures);
}

// FUNCTION: SPEL 0x4311a0
void load_set26()
{
    load_set(set26_anims, set26_textures, 1);
}

// FUNCTION: SPEL 0x431390
void release_set26()
{
    release_set(set26_anims, set26_textures);
}

// FUNCTION: SPEL 0x42b220
int get_texture(const char *name)
{
    char wanted[256];
    char have[256];
    strcpy(wanted, _strupr((char *)name));
    for (int i = 0; i < 91; i++) {
        strcpy(have, _strupr((char *)lt_textures[i].name));
        if (!strcmp(wanted, have))
            return lt_textures[i].index;
    }
    fatal_error("get_texture_index : texture <%s> not found.\n", name);
    return 0;
}
