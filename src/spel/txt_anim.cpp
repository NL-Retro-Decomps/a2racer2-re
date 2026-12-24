// txt_anim.cpp: loads the textures that change during a race. The file's name is not known; this one
// and the names are ours.
#include "spel.h"

struct SpecialTexture {
    char name[64];           // +0x00
    int where;               // +0x40 0 or 1 like Track::city, 2 everywhere
    int texture;             // +0x44
    char pad48[16];
};
// GLOBAL: SPEL 0x48c978
extern SpecialTexture special_textures[16];
// GLOBAL: SPEL 0x4d9a70
extern int lores;
// FUNCTION: SPEL 0x46fb10
void clear_boxes();
// FUNCTION: SPEL 0x431b50
int load_texture_anims_lores();
// FUNCTION: SPEL 0x431c40
int load_texture_anims_hires();
// FUNCTION: SPEL 0x42b220
int get_texture(const char *name);

// FUNCTION: SPEL 0x42b060
void load_special_textures()
{
    clear_boxes();
    if (lores) {
        trace("Loading texture anims for 8-bit mode\n");
        load_texture_anims_lores();
    } else {
        trace("Loading texture anims for 16-bit mode\n");
        load_texture_anims_hires();
    }
    int city = tracks[etappe].city;
    for (int i = 0; i < 16; i++)
        if (special_textures[i].where == city || special_textures[i].where == 2)
            special_textures[i].texture = get_texture(special_textures[i].name);
}

// GLOBAL: SPEL 0x490430
extern const char *anim_names[312];
// FUNCTION: SPEL 0x47d4f0
int compare_names(const char *a, const char *b);

// FUNCTION: SPEL 0x42b310
int get_anim_name_index(const char *name)
{
    for (int i = 0; i < 312; i++)
        if (!compare_names(name, anim_names[i]))
            return i;
    fatal_error("get_anim_name_index : anim <%s> not found.\n", name);
    return 0;
}
