// di_info.cpp: the list of the DirectInput devices found. The file is named by its __FILE__.
// COMPILED AS: di_info.cpp
#include "di_dev.h"

// The parts of DIDEVICEINSTANCE's dwDevType. The name is ours.
// FUNCTION: SPEL 0x43a660
void c_di_dev_info::set_type(unsigned long device_type)
{
    used = 1;
    type = (unsigned char)device_type;
    subtype = (unsigned char)((unsigned short)device_type >> 8);
}

// FUNCTION: SPEL 0x43a690
const char *c_di_dev_info::type_name()
{
    if (type == 2) {
        switch (subtype) {
        case 1:
            return "mouse (unknown)";
        case 2:
            return "mouse (traditional)";
        case 3:
            return "mouse (fingerstick)";
        case 4:
            return "mouse (touchpad)";
        case 5:
            return "mouse (trackball)";
        }
    }
    if (type == 3) {
        switch (subtype) {
        case 0:
            return "keyboard (unknown)";
        case 1:
            return "keyboard (IBM PC/XT 83 keys)";
        case 2:
            return "keyboard (Olivetti 102 keys)";
        case 3:
            return "keyboard (IBM PC/AT 84 keys)";
        case 4:
            return "keyboard (IBM PC Enhanced 101/102 keys)";
        case 5:
            return "keyboard (Nokia 1050)";
        case 6:
            return "keyboard (Nokia 9140)";
        case 7:
            return "keyboard (Japanese NEC98)";
        case 8:
            return "keyboard (Japanese NEC98 Laptop)";
        case 9:
            return "keyboard (Japanese NEC98 106 keys)";
        case 10:
            return "keyboard (Japanese 106 keys)";
        case 11:
            return "keyboard (Japanese AX keyboard)";
        case 12:
            return "keyboard (Japanese 3100 keyboard)";
        }
    }
    if (type == 4) {
        switch (subtype) {
        case 1:
            return "Joystick (unknown)";
        case 2:
            return "Joystick (traditional)";
        case 3:
            return "Joystick (flightstick)";
        case 4:
            return "Joystick (game pad)";
        case 5:
            return "Joystick (rudder)";
        case 6:
            return "Joystick (steering wheel)";
        case 7:
            return "Joystick (head tracker)";
        }
    }
    if (type == 1)
        return "Miscellaneous device";
    return "Unknown (unlisted) device";
}

// FUNCTION: SPEL 0x43a7e0
int c_di_dev_info::is_mouse()
{
    if (!used)
        fatal_error(" %s(%d) : this info slot is not initialised\n", "di_info.cpp", 118);
    return type == 2;
}

// FUNCTION: SPEL 0x43a810
int c_di_dev_info::is_keyboard()
{
    if (!used)
        fatal_error(" %s(%d) : this info slot is not initialised\n", "di_info.cpp", 127);
    return type == 3;
}

// FUNCTION: SPEL 0x43a840
int c_di_dev_info::is_joystick()
{
    if (!used)
        fatal_error(" %s(%d) : this info slot is not initialised\n", "di_info.cpp", 137);
    return type == 4;
}
