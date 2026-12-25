// obj_dmg.cpp: a mesh's damage, read from a file. The file is named by its __FILE__; the names are ours.
// COMPILED WITH: /Ox /Ob2 /Gy
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#define ARRAY_NO_CHECKS
#include <stdio.h>
#include <string.h>
#include <array.hpp>

#pragma auto_inline(off)

// FUNCTION: SPEL 0x46d8e0
FILE *open_resource(const char *name);
struct DamageItem {
    int f[4];
};
class MeshDamage {
public:
    // FUNCTION: SPEL 0x448d70
    MeshDamage()
    {
        count = 0;
        items = 0;
    }
    // FUNCTION: SPEL 0x448d90
    virtual ~MeshDamage()
    {
        if (items)
            delete[] items;
    }
    void read(FILE *f);
    int count;               // +0x04
    DamageItem *items;       // +0x08
};

// FUNCTION: SPEL 0x448b10
void MeshDamage::read(FILE *f)
{
    if (fread(&count, 4, 1, f) != 1)
        fatal_error("%s(%d): Error reading mesh damage: item count does not match.", "obj_dmg.cpp", 105);
    if (!count)
        fatal_error("%s(%d): No damages found.", "obj_dmg.cpp", 110);
    items = new DamageItem[count];
    if (fread(items, 16, count, f) != count)
        fatal_error("%s(%d): Error reading mesh damage: item count does not match.", "obj_dmg.cpp", 121);
}

// SYNTHETIC: SPEL 0x448db0
// ??_EMeshDamage@@UAEPAXI@Z

// The damages of a mesh: 8 regions for every level.
class c_damage {
public:
    c_damage()
    {
        m_levels = 0;
        changes = 0;
    }
    // SYNTHETIC: SPEL 0x448d40
    // ??_Gc_damage@@UAEPAXI@Z
    virtual ~c_damage()
    {
        if (changes)
            delete changes;
    }
    // FUNCTION: SPEL 0x448ba0
    bool load(char *name);
    int m_levels;            // +0x04
    MeshDamage **changes;    // +0x08
};
// GLOBAL: SPEL 0x4e6718
extern T_ARRAY<c_damage *> g_damages;

// FUNCTION: SPEL 0x448780
void init_damages(int n)
{
    trace("Initing %d damage objects.\n", n);
    g_damages.init(n);
    trace("Initialising...\n");
    for (int i = 0; i < n; i++) {
        g_damages.get_new();
        g_damages[i] = 0;
    }
    trace("Done.\n");
}

// FUNCTION: SPEL 0x4489e0
void new_damage(int i, char *name)
{
    trace("Adding new damage object at index %d, filename = %s.\n", i, name);
    if (g_damages[i])
        fatal_error("%s(%d): Double-indexed damage entry %d for file '%s'.", "obj_dmg.cpp", 59, i, name);
    trace("Allocating memory.\n");
    g_damages[i] = new c_damage;
    trace("new returned = %08X.\n", g_damages[i]);
    if (!g_damages[i])
        fatal_error("%s(%d): Out of damage memory, entry %d, file '%s'.", "obj_dmg.cpp", 71, i, name);
    bool ok = g_damages[i]->load(name);
    if (!ok) {
        trace("Damage file does not exist.\n");
        delete g_damages[i];
        trace("Pointer deleted.\n");
        g_damages[i] = 0;
        trace("Returning\n");
    } else
        trace("Damage file locked and loaded.\n");
}

// FUNCTION: SPEL 0x448ba0
bool c_damage::load(char *name)
{
    name[strlen(name) - 3] = 'D';
    name[strlen(name) - 2] = 'M';
    name[strlen(name) - 1] = 'G';
    FILE *f = open_resource(name);
    if (!f)
        return false;
    if (fread(&m_levels, 4, 1, f) != 1)
        fatal_error("%s(%d): Error reading file '%s': item count does not match.", "obj_dmg.cpp", 154, name);
    changes = new MeshDamage *[m_levels];
    if (!changes)
        fatal_error("%s(%d): Insufficient memory for damages.", "obj_dmg.cpp", 163);
    for (int i = 0; i < m_levels; i++) {
        int level;
        if (fread(&level, 4, 1, f) != 1)
            fatal_error("%s(%d): Error reading file '%s': item count does not match.", "obj_dmg.cpp", 174, name);
        changes[i] = new MeshDamage[8];
        for (int j = 0; j < 8; j++)
            changes[i][j].read(f);
    }
    return true;
}

