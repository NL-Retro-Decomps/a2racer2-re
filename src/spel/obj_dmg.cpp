// obj_dmg.cpp: a mesh's damage, read from a file. The file is named by its __FILE__; the names are ours.
#include <stdio.h>

// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);
struct DamageItem {
    int f[4];
};
class MeshDamage {
public:
    MeshDamage();
    virtual ~MeshDamage();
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

// FUNCTION: SPEL 0x448d70
MeshDamage::MeshDamage()
{
    count = 0;
    items = 0;
}

// FUNCTION: SPEL 0x448d90
MeshDamage::~MeshDamage()
{
    if (items)
        delete[] items;
}
// SYNTHETIC: SPEL 0x448db0
// ??_EMeshDamage@@UAEPAXI@Z
