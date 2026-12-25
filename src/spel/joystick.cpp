// joystick.cpp: the two joysticks, by WINMM. The functions' names are ours, but for
// set_joystick_key(s) and read_joystick ("get_joystick_position"), which the messages give.
void fatal_error(const char *fmt, ...);
void trace(const char *fmt, ...);

// JOYINFOEX and JOYCAPS (MMSYSTEM.H).
struct JoyInfo {
    unsigned long size;      // +0x00
    unsigned long flags;     // +0x04
    unsigned long x, y;      // +0x08
    unsigned long z, r, u, v;
    unsigned long buttons;   // +0x20
    unsigned long number, pov, f2c, f30;
};
struct JoyCaps {
    unsigned short wMid, wPid;
    char name[32];
    unsigned int x_min, x_max, y_min, y_max; // +0x24
    char pad34[0x160];
};
extern "C" __declspec(dllimport) unsigned int __stdcall joyGetPosEx(unsigned int id, JoyInfo *info);
extern "C" __declspec(dllimport) unsigned int __stdcall joyGetDevCapsA(unsigned int id, JoyCaps *caps, unsigned int size);

struct JoyKey {
    int key, down;
};
// 92 bytes.
struct Joystick {
    int found;               // +0x00
    JoyKey keys[8];          // +0x04 left, right, up, down, four buttons
    int x_base, y_base;      // +0x44
    int x_max, x_min;        // +0x4c
    int y_max, y_min;        // +0x54
};
// GLOBAL: SPEL 0x4f0088
extern JoyInfo joy_info;
// From 1 on.
// GLOBAL: SPEL 0x4f00c0
extern Joystick joysticks[3];

// How far from the middle counts. CONFIRMED (bytes): it is read again for each use, so volatile.
// GLOBAL: SPEL 0x4a1ba8
volatile double joy_margin = 0.1;

#pragma auto_inline(off)

// FUNCTION: SPEL 0x46e690
void find_joysticks()
{
    JoyCaps caps;
    joy_info.size = sizeof(joy_info);
    joy_info.flags = 0x83;
    switch (joyGetPosEx(0, &joy_info)) {
    case 11:
        fatal_error("Joystick invalid params\n");
        break;
    case 2:
    case 6:
    case 166:
    case 167:
        joysticks[1].found = 0;
        break;
    case 0:
        trace("Joystick One Found\n");
        joysticks[1].found = 1;
        joysticks[1].x_base = joy_info.x;
        joysticks[1].y_base = joy_info.y;
        trace("(1)Xbase : %d\n", joy_info.x);
        trace("(1)Ybase : %d\n", joy_info.y);
        break;
    }
    if (joyGetDevCapsA(0, &caps, sizeof(caps)) == 0) {
        joysticks[1].x_max = caps.x_max;
        joysticks[1].x_min = caps.x_min;
        joysticks[1].y_min = caps.y_min;
        joysticks[1].y_max = caps.y_max;
        trace("(1)Xmin : %d\n", caps.x_min);
        trace("(1)Xmax : %d\n", caps.x_max);
        trace("(1)Ymin : %d\n", caps.y_min);
        trace("(1)Ymax : %d\n", caps.y_max);
    }
    joy_info.size = sizeof(joy_info);
    joy_info.flags = 0x83;
    switch (joyGetPosEx(1, &joy_info)) {
    case 11:
        fatal_error("Joystick invalid param\n");
        break;
    case 2:
    case 6:
    case 166:
    case 167:
        joysticks[2].found = 0;
        break;
    case 0:
        trace("Joystick Two Found\n");
        joysticks[2].found = 1;
        joysticks[2].x_base = joy_info.x;
        joysticks[2].y_base = joy_info.y;
        trace("(2)Xbase : %d\n", joy_info.x);
        trace("(2)Ybase : %d\n", joy_info.y);
        break;
    }
    if (joyGetDevCapsA(1, &caps, sizeof(caps)) == 0) {
        joysticks[2].x_max = caps.x_max;
        joysticks[2].x_min = caps.x_min;
        joysticks[2].y_min = caps.y_min;
        joysticks[2].y_max = caps.y_max;
        trace("(2)Xmin : %d\n", caps.x_min);
        trace("(2)Xmax : %d\n", caps.x_max);
        trace("(2)Ymin : %d\n", caps.y_min);
        trace("(2)Ymax : %d\n", caps.y_max);
    }
}

// FUNCTION: SPEL 0x46ea70
void clear_joystick(int n)
{
    joysticks[n].keys[1].down = 0;
    joysticks[n].keys[0].down = 0;
    joysticks[n].keys[2].down = 0;
    joysticks[n].keys[3].down = 0;
    joysticks[n].keys[4].down = 0;
    joysticks[n].keys[5].down = 0;
    joysticks[n].keys[6].down = 0;
    joysticks[n].keys[7].down = 0;
}

// FUNCTION: SPEL 0x46eac0
void set_joystick(int n, int x, int y, int buttons)
{
    clear_joystick(n);
    if (x > joysticks[n].x_base + (joysticks[n].x_base * joy_margin))
        joysticks[n].keys[1].down = 1;
    if (x < joysticks[n].x_base - (joysticks[n].x_base * joy_margin))
        joysticks[n].keys[0].down = 1;
    if (y > joysticks[n].y_base + (joysticks[n].y_base * joy_margin))
        joysticks[n].keys[3].down = 1;
    if (y < joysticks[n].y_base - (joysticks[n].y_base * joy_margin))
        joysticks[n].keys[2].down = 1;
    if (buttons & 1)
        joysticks[n].keys[4].down = 1;
    if (buttons & 2)
        joysticks[n].keys[5].down = 1;
    if (buttons & 4)
        joysticks[n].keys[6].down = 1;
    if (buttons & 8)
        joysticks[n].keys[7].down = 1;
}

// FUNCTION: SPEL 0x46ebc0
void poll_joysticks()
{
    if (joysticks[1].found) {
        joy_info.size = sizeof(joy_info);
        joy_info.flags = 0x83;
        if (joyGetPosEx(0, &joy_info))
            clear_joystick(1);
        else
            set_joystick(1, joy_info.x, joy_info.y, joy_info.buttons);
    }
    if (joysticks[2].found) {
        joy_info.size = sizeof(joy_info);
        joy_info.flags = 0x83;
        if (joyGetPosEx(1, &joy_info))
            clear_joystick(2);
        else
            set_joystick(2, joy_info.x, joy_info.y, joy_info.buttons);
    }
}

// FUNCTION: SPEL 0x46ec80
void set_joystick_key(int joystick, int slot, int key)
{
    if (joystick <= 0 || joystick > 2)
        fatal_error("(set_joystick_keys) invalid joystick number (%d)\n", joystick);
    switch (slot) {
    case 0:
        joysticks[joystick].keys[0].key = key;
        break;
    case 1:
        joysticks[joystick].keys[1].key = key;
        break;
    case 2:
        joysticks[joystick].keys[2].key = key;
        break;
    case 3:
        joysticks[joystick].keys[3].key = key;
        break;
    case 4:
        joysticks[joystick].keys[4].key = key;
        break;
    case 5:
        joysticks[joystick].keys[5].key = key;
        break;
    case 6:
        joysticks[joystick].keys[6].key = key;
        break;
    case 7:
        joysticks[joystick].keys[7].key = key;
        break;
    default:
        fatal_error("(set_joystick_keys) invalid joystick key type. (%d)\n", slot);
    }
}

// FUNCTION: SPEL 0x46ed90
int read_joystick(int joystick, int width, int height, int *x, int *y, int *buttons)
{
    int half_x = width / 2;
    int half_y = height / 2;
    int id;
    switch (joystick) {
    case 1:
        id = 0;
        break;
    case 2:
        id = 1;
        break;
    default:
        fatal_error("(get_joystick_position) invalid joystick number (%d)\n", joystick);
    }
    if (joysticks[joystick].found) {
        *buttons = 0;
        joy_info.size = sizeof(joy_info);
        joy_info.flags = 0x83;
        if (joyGetPosEx(id, &joy_info) == 0) {
            double x_pos = joysticks[joystick].x_base;
            double x_margin = x_pos * joy_margin;
            if (joy_info.x > x_pos + x_margin) {
                *x = joy_info.x / ((joysticks[joystick].x_max - joysticks[joystick].x_base) / half_x);
                *buttons |= 8;
            } else if (joy_info.x < x_pos - x_margin) {
                *x = joy_info.x / ((joysticks[joystick].x_base - joysticks[joystick].x_min) / half_x);
                *buttons |= 4;
            } else
            *x = half_x;
            double y_pos = joysticks[joystick].y_base;
            double y_margin = y_pos * joy_margin;
            if (joy_info.y > y_pos + y_margin) {
                *y = half_y * 2 - joy_info.y / ((joysticks[joystick].y_max - joysticks[joystick].y_base) / half_y);
                *buttons |= 2;
            } else if (joy_info.y < y_pos - y_margin) {
                *y = half_y * 2 - joy_info.y / ((joysticks[joystick].y_base - joysticks[joystick].y_min) / half_y);
                *buttons |= 1;
            } else
            *y = half_y;
            if (joy_info.buttons & 1)
                *buttons |= 0x10;
            if (joy_info.buttons & 2)
                *buttons |= 0x20;
            if (joy_info.buttons & 4)
                *buttons |= 0x40;
            if (joy_info.buttons & 8)
                *buttons |= 0x80;
            return 1;
        }
    }
    return 0;
}
