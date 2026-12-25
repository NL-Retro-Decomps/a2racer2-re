// di_eneff.cpp: the list of the effects that a device knows. The file is named by its __FILE__;
// the names are ours but those that a string gives.
// COMPILED WITH: /Ox /Ob2 /Gy
#include "di_dev.h"

// Built without /Ob2.
#pragma auto_inline(off)

// FUNCTION: SPEL 0x43a420
const char *di_error(long result);
// FUNCTION: SPEL 0x47d4f0
int compare_names(const char *a, const char *b);

// The game goes through T_ARRAY's second operator[] here, also to write.
#define ELEMENT(list, i) ((c_di_effect_info &)((const T_ARRAY<c_di_effect_info> &)(list))[i])
// FUNCTION: SPEL 0x464c80
void set_4eac10(int a, int b);

// FUNCTION: SPEL 0x43d3c0
c_di_effect_info::c_di_effect_info()
{
    next = -1;
    prev = -1;
    f12c = -1;
}

// FUNCTION: SPEL 0x43d3e0
c_di_effect_info::~c_di_effect_info()
{
}

// FUNCTION: SPEL 0x43d3f0
const char *c_di_effect_info::type_name()
{
    switch (info.dwEffType) {
    case 1:
        return "constant force";
    case 2:
        return "ramp force";
    case 3:
        return "periodic force";
    case 4:
        return "condition force";
    case 5:
        return "custom force";
    case 0xff:
        return "hardware";
    case 0x200:
        return "ff attack";
    case 0x400:
        return "ff fade";
    case 0x800:
        return "saturation";
    case 0x1000:
        return "pos/neg coefficient";
    case 0x2000:
        return "pos/neg saturation";
    }
    return "unknown effect";
}

// FUNCTION: SPEL 0x43d490
void c_di_effect_info::print_flags(unsigned long flags)
{
    if (flags & 0x20)
        trace("Axes,");
    if (flags & 0x40)
        trace("Dir,");
    if (flags & 1)
        trace("Dur,");
    if (flags & 0x80)
        trace("Env,");
    if (flags & 4)
        trace("Gain,");
    if (flags & 2)
        trace("Period,");
    if (flags & 8)
        trace("Trigger,");
    if (flags & 0x10)
        trace("Interval,");
    if (flags & 0x100)
        trace("Type");
}

// SYNTHETIC: SPEL 0x43d540
// ??0DIEffectKinds@@QAE@XZ
DIEffectKinds::DIEffectKinds() : list("m_effect_list", "c_di_effect_info")
{
    first = -1;
    last = -1;
    created = 0;
    list.init(50);
}

// SYNTHETIC: SPEL 0x43d6c0
// ??0DIEffectKinds@@QAE@H@Z
DIEffectKinds::DIEffectKinds(int max) : list("m_effect_list", "c_di_effect_info")
{
    created = 0;
    first = -1;
    last = -1;
    list.init(max);
}

// FUNCTION: SPEL 0x43d870
DIEffectKinds::~DIEffectKinds()
{
    close();
}

// FUNCTION: SPEL 0x43d970
int __stdcall found_effect(const DIEFFECTINFO *o, void *context);

// FUNCTION: SPEL 0x43d920
void DIEffectKinds::create(IDirectInputDevice2 *device)
{
    long result = device->EnumEffects(found_effect, this, 0);
    if (result)
        fatal_error(" %s(%d) : error during enum effects : %s\n", "di_eneff.cpp", 153, di_error(result));
    created = 1;
}

// FUNCTION: SPEL 0x43d970
int __stdcall found_effect(const DIEFFECTINFO *o, void *context)
{
    DIEffectKinds *l = (DIEffectKinds *)context;
    int n = l->list.get_new();
    if (n == -1)
        return 0;
    int first = l->first;
    if (first != -1) {
        ELEMENT(l->list, n).next = first;
        ELEMENT(l->list, l->first).prev = n;
    }
    ELEMENT(l->list, n).info = *o;
    if (l->last == -1)
        l->last = n;
    l->first = n;
    return 1;
}

// FUNCTION: SPEL 0x43dbf0
void DIEffectKinds::close()
{
    list.exit();
}

// SYNTHETIC: SPEL 0x43dc60
// ?find@DIEffectKinds@@QAEHPBD@Z
int DIEffectKinds::find(const char *name)
{
    for (int i = 0; i < list.count; i++)
        if (!compare_names(list[i].info.tszName, name))
            return i;
    return -1;
}

// SYNTHETIC: SPEL 0x43dd40
// ?find@DIEffectKinds@@QAEHUGUID@@@Z
int DIEffectKinds::find(GUID id)
{
    for (int i = 0; i < list.count; i++)
        if (!memcmp(&list[i].info.guid, &id, sizeof(GUID)))
            return i;
    return -1;
}

// FUNCTION: SPEL 0x43de30
void DIEffectKinds::print()
{
    set_4eac10(0, 1);
    trace("%-24.24s %-24.24s\n", "Effect", "Type");
    trace("%-*.*s\n", 50, 50, "------------------------------------------------------------------------------------");
    for (int i = first; i != -1; i = ELEMENT(list, i).next) {
        trace("%-24.24s %-24.24s", ELEMENT(list, i).info.tszName, ELEMENT(list, i).type_name());
        ELEMENT(list, i).print_flags(ELEMENT(list, i).info.dwStaticParams);
        trace("\n");
    }
    trace("%-*.*s\n", 50, 50, "------------------------------------------------------------------------------------");
    set_4eac10(0, 0);
}

template class T_ARRAY<c_di_effect_info>;
// SYNTHETIC: SPEL 0x43e150
// ?exit@?$T_ARRAY@Vc_di_effect_info@@@@QAEXXZ
