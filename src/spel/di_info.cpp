// di_info.cpp: the list of the DirectInput devices found. The file is named by its __FILE__.
// COMPILED AS: di_info.cpp
// COMPILED WITH: /Ox /Ob2 /Gy
#include "di_list.h"

// Built without /Ob2, like di_dev.cpp.
#pragma auto_inline(off)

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


// The devices found.
// GLOBAL: SPEL 0x4e4810
extern DIInput di_input;
int __stdcall found_device(const DIDEVICEINSTANCE *d, void *context);
int __stdcall found_attached(const DIDEVICEINSTANCE *d, void *context);
int __stdcall found_force_feedback(const DIDEVICEINSTANCE *d, void *context);

// SYNTHETIC: SPEL 0x43a870
// ??0DIDeviceList@@QAE@XZ
DIDeviceList::DIDeviceList() : list("m_device_list", "c_di_dev_info")
{
    first = -1;
    last = -1;
    keyboard = -1;
    mouse = -1;
    joystick1 = -1;
    joystick2 = -1;
    joystick3 = -1;
    joystick4 = -1;
    list.init(50);
}

// SYNTHETIC: SPEL 0x43aa00
// ??0DIDeviceList@@QAE@H@Z
DIDeviceList::DIDeviceList(int n) : list("m_device_list", "c_di_dev_info")
{
    first = -1;
    last = -1;
    keyboard = -1;
    mouse = -1;
    joystick1 = -1;
    joystick2 = -1;
    joystick3 = -1;
    joystick4 = -1;
    list.init(n);
}

// FUNCTION: SPEL 0x43abc0
DIDeviceList::~DIDeviceList()
{
    list.exit();
}

// FUNCTION: SPEL 0x43acc0
void DIDeviceList::print()
{
    trace("%-14.14s %-24.24s %-24.24s %-10.10s %s\n", "Device", "Description", "Type", "Attached", "Force Feedback");
    trace("%-*.*s\n", 80, 80, "------------------------------------------------------------------------------------");
    for (int i = first; i != -1; i = DEVICE(list, i).get_next()) {
        const char *force_feedback = DEVICE(list, i).has_force_feedback() ? "Yes" : "No";
        const char *attached = DEVICE(list, i).is_attached() ? "Yes" : "No";
        trace("%-14.14s %-24.24s %-24.24s %-10.10s %s\n", DEVICE(list, i).name.get(), DEVICE(list, i).product_name.get(), DEVICE(list, i).type_name(), attached, force_feedback);
    }
    trace("%-*.*s\n", 80, 80, "------------------------------------------------------------------------------------");
}

// FUNCTION: SPEL 0x43b050
int DIDeviceList::find(GUID id)
{
    for (int i = first; i != -1; i = DEVICE(list, i).get_next())
        if (!memcmp(&DEVICE(list, i).instance, &id, sizeof(GUID)))
            return i;
    return -1;
}

// EnumDevices three times: all (0), the attached ones (1), those with force feedback (0x100).
// FUNCTION: SPEL 0x43b1c0
void DIDeviceList::find_devices()
{
    long result = di_input.get("di_info.cpp", 313)->EnumDevices(0, found_device, this, 0);
    if (result)
        fatal_error(" %s(%d) : error enumerating direct input devices : %s\n", "di_info.cpp", 314, di_error(result));
    result = di_input.get("di_info.cpp", 317)->EnumDevices(0, found_attached, this, 1);
    if (result)
        fatal_error(" %s(%d) : error enumerating direct input devices : %s\n", "di_info.cpp", 318, di_error(result));
    result = di_input.get("di_info.cpp", 321)->EnumDevices(0, found_force_feedback, this, 0x100);
    if (result)
        fatal_error(" %s(%d) : error enumerating direct input devices : %s\n", "di_info.cpp", 322, di_error(result));
}

// FUNCTION: SPEL 0x43b2e0
int __stdcall found_device(const DIDEVICEINSTANCE *d, void *context)
{
    DIDeviceList *l = (DIDeviceList *)context;
    int n = l->list.get_new();
    if (n == -1)
        return 0;
    int first = l->first;
    if (first != -1) {
        DEVICE(l->list, n).set_next(first);
        DEVICE(l->list, l->first).set_prev(n);
    }
    DEVICE(l->list, n).set_name(d->tszInstanceName);
    DEVICE(l->list, n).set_product_name(d->tszProductName);
    DEVICE(l->list, n).set_type(d->dwDevType);
    DEVICE(l->list, n).set_instance(d->guidInstance);
    DEVICE(l->list, n).set_product(d->guidProduct);
    DEVICE(l->list, n).set_driver(d->guidFFDriver);
    if (DEVICE(l->list, n).is_mouse())
        l->mouse = n;
    if (DEVICE(l->list, n).is_keyboard())
        l->keyboard = n;
    if (DEVICE(l->list, n).is_joystick()) {
        if (l->joystick1 == -1)
            l->joystick1 = n;
        else if (l->joystick2 == -1)
            l->joystick2 = n;
        else if (l->joystick3 == -1)
            l->joystick3 = n;
        else
            l->joystick4 = n;
    }
    if (l->last == -1)
        l->last = n;
    l->first = n;
    return 1;
}

// FUNCTION: SPEL 0x43b720
int __stdcall found_attached(const DIDEVICEINSTANCE *d, void *context)
{
    DIDeviceList *l = (DIDeviceList *)context;
    int n = l->find(d->guidInstance);
    if (n == -1)
        return 0;
    DEVICE(l->list, n).attached = 1;
    return 1;
}

// FUNCTION: SPEL 0x43b7f0
int __stdcall found_force_feedback(const DIDEVICEINSTANCE *d, void *context)
{
    DIDeviceList *l = (DIDeviceList *)context;
    int n = l->find(d->guidInstance);
    if (n == -1)
        return 0;
    DEVICE(l->list, n).force_feedback = 1;
    return 1;
}

// Nothing calls it.
// FUNCTION: SPEL 0x43b8c0
void fn_43b8c0()
{
}
