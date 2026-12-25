// di_force.cpp: a joystick with force feedback. The file's name and the names are ours.
#include "di_dev.h"

// Built without /Ob2.
#pragma auto_inline(off)

// GLOBAL: SPEL 0x43f540
extern const DIDATAFORMAT c_dfDIJoystick;
// GLOBAL: SPEL 0x4e47c8
extern T_ARRAY<DIEffect *> di_effects;
// FUNCTION: SPEL 0x4353f0
int new_constant_effect(int magnitude);
// FUNCTION: SPEL 0x435580
int new_periodic_effect();
// FUNCTION: SPEL 0x435710
int new_plain_effect();

// SYNTHETIC: SPEL 0x43c4a0
// ??0DIForceJoystick@@QAE@UGUID@@@Z
DIForceJoystick::DIForceJoystick(GUID id)
{
    type = 4;
    guid = id;
    format = c_dfDIJoystick;
    coop_flags = 5;
}

// Makes the effect of that name; gives its index in di_effects, -1 when the joystick does not know it.
// With an effect of another type the game uses an index that was never set.
// FUNCTION: SPEL 0x43c570
int DIForceJoystick::create_effect(const char *name)
{
    int e;
    check();
    int n = kinds.find(name);
    if (n == -1)
        return -1;
    GUID id = kinds.list[n].info.guid;
    switch (kinds.list[n].info.dwEffType) {
    case 1:
        trace("constant force\n");
        e = new_constant_effect(10000);
        break;
    case 3:
        trace("periodic force\n");
        e = new_periodic_effect();
        break;
    case 0xff:
        e = new_plain_effect();
        break;
    }
    di_effects[e]->create(device, id);
    return e;
}

// SYNTHETIC: SPEL 0x43c7f0
// ??1DIJoystick@@QAE@XZ
