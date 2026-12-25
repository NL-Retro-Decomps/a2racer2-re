// di_dev.cpp: the input library's DirectInput devices: keyboard, mouse and joystick. The file is
// named by its __FILE__.
// COMPILED AS: di_dev.cpp
// COMPILED WITH: /Ox /Ob2 /Gy
#include "di_list.h"

// The library calls its own small functions (0x43c190, 0x43bb70) where /Ob2 would take them in:
// LIKELY it was built without it.
#pragma auto_inline(off)

// KERNEL32's, through the import table.
extern "C" __declspec(dllimport) void *__stdcall CreateEventA(void *attributes, int manual, int state, const char *name);

// The window the devices belong to.
// GLOBAL: SPEL 0x4eabd0
extern void *di_window;

// DINPUT.LIB's: the system devices and the standard data formats.
// GLOBAL: SPEL 0x47fab0
extern const GUID GUID_SysKeyboard;
// GLOBAL: SPEL 0x47fac0
extern const GUID GUID_SysMouse;
// GLOBAL: SPEL 0x43f1d0
extern const DIDATAFORMAT c_dfDIKeyboard;
// GLOBAL: SPEL 0x43f260
extern const DIDATAFORMAT c_dfDIMouse;
// GLOBAL: SPEL 0x43f540
extern const DIDATAFORMAT c_dfDIJoystick;

// GLOBAL: SPEL 0x4e4810
extern DIInput di_input;
// GLOBAL: SPEL 0x47faa0
extern const GUID IID_IDirectInputDevice2A;

// FUNCTION: SPEL 0x43b940
DIDevice::DIDevice() : objects(256)
{
    state = 0;
}

// FUNCTION: SPEL 0x43b970
DIDevice::~DIDevice()
{
    close();
}

// FUNCTION: SPEL 0x43b9c0
void DIDevice::init()
{
    create();
    set_data_format();
    set_coop_level();
    acquire();
    get_capabilities();
}

// FUNCTION: SPEL 0x43b9f0
void DIDevice::close()
{
    unacquire();
    release();
}

// FUNCTION: SPEL 0x43ba10
void DIDevice::create()
{
    if (di_input.state != 1)
        fatal_error(di_not_initialised, "di_dev.cpp", 52);
    long result = di_input.input->CreateDevice(guid, &first, 0);
    if (result)
        fatal_error(" %s(%d) : error creating device <%s>\n", "di_dev.cpp", 53, di_error(result));
    result = first->QueryInterface(IID_IDirectInputDevice2A, (void **)&device);
    if (result)
        fatal_error(" %s(%d) : error creating device <%s>\n", "di_dev.cpp", 56, di_error(result));
    state = 1;
    objects.create(device);
    objects.print();
}

// FUNCTION: SPEL 0x43bac0
void DIDevice::set_data_format()
{
    check();
    long result = device->SetDataFormat(&format);
    if (result)
        fatal_error(" %s(%d) : error setting data format <%s>\n", "di_dev.cpp", 69, di_error(result));
}

// FUNCTION: SPEL 0x43bb10
void DIDevice::set_coop_level()
{
    check();
    long result = device->SetCooperativeLevel(di_window, coop_flags);
    if (result)
        fatal_error(" %s(%d) : error setting coop level <%s>\n", "di_dev.cpp", 79, di_error(result));
}

// FUNCTION: SPEL 0x43bb70
void DIDevice::get_capabilities()
{
    check();
    caps.dwSize = sizeof(caps);
    long result = device->GetCapabilities(&caps);
    if (result)
        fatal_error(" %s(%d) : error getting capabilities <%s>\n", "di_dev.cpp", 90, di_error(result));
}

// DIDC_ATTACHED.
// FUNCTION: SPEL 0x43bbd0
int DIDevice::is_attached()
{
    return caps.dwFlags & 1;
}

// DIDC_FORCEFEEDBACK.
// FUNCTION: SPEL 0x43bbe0
int DIDevice::has_force_feedback()
{
    return caps.dwFlags & 0x100;
}

// DIDC_POLLEDDEVICE or DIDC_POLLEDDATAFORMAT.
// FUNCTION: SPEL 0x43bbf0
int DIDevice::is_polled()
{
    if (caps.dwFlags & 2)
        return 1;
    if (caps.dwFlags & 8)
        return 1;
    return 0;
}

// FUNCTION: SPEL 0x43bc10
int DIDevice::hardware_revision()
{
    return caps.dwHardwareRevision;
}

// FUNCTION: SPEL 0x43bc20
int DIDevice::ff_driver_version()
{
    return caps.dwFFDriverVersion;
}

// FUNCTION: SPEL 0x43bc30
int DIDevice::firmware_revision()
{
    return caps.dwFirmwareRevision;
}

// FUNCTION: SPEL 0x43bc40
int DIDevice::button_count()
{
    return caps.dwButtons;
}

// FUNCTION: SPEL 0x43bc50
int DIDevice::axis_count()
{
    return caps.dwAxes;
}

// FUNCTION: SPEL 0x43bc60
void DIDevice::acquire()
{
    check();
    device->Acquire();
    state = 2;
}

// FUNCTION: SPEL 0x43bc90
void DIDevice::set_property(int prop, int object, int how, int value)
{
    check();
    DIPROPDWORD data;
    data.diph.dwSize = sizeof(data);
    data.diph.dwHeaderSize = sizeof(data.diph);
    data.diph.dwObj = object;
    data.diph.dwHow = how;
    data.dwData = value;
    long result = device->SetProperty((const GUID *)prop, &data.diph);
    if (result)
        trace(" %s(%d) : unable to set prop <%s>\n", "di_dev.cpp", 167, di_error(result));
}

// FUNCTION: SPEL 0x43bd20
void DIDevice::set_range(int prop, int object, int how, int min, int max)
{
    check();
    DIPROPRANGE data;
    data.diph.dwSize = sizeof(data);
    data.diph.dwHeaderSize = sizeof(data.diph);
    data.diph.dwObj = object;
    data.diph.dwHow = how;
    data.lMin = min;
    data.lMax = max;
    long result = device->SetProperty((const GUID *)prop, &data.diph);
    if (result)
        trace(" %s(%d) : unable to set prop <%s>\n", "di_dev.cpp", 189, di_error(result));
}

// FUNCTION: SPEL 0x43bdb0
void DIDevice::unacquire()
{
    if (state == 2) {
        device->Unacquire();
        state = 1;
    }
}

// FUNCTION: SPEL 0x43bdd0
void DIDevice::release()
{
    if (state == 1) {
        device->Release();
        state = 0;
    }
}

// SYNTHETIC: SPEL 0x43bdf0
// ??0DIKeyboard@@QAE@XZ
DIKeyboard::DIKeyboard()
{
    type = 1;
    guid = GUID_SysKeyboard;
    format = c_dfDIKeyboard;
    coop_flags = 6;
}

// SYNTHETIC: SPEL 0x43be50
// ??0DIKeyboard@@QAE@UGUID@@@Z
DIKeyboard::DIKeyboard(GUID id)
{
    type = 1;
    guid = id;
    format = c_dfDIKeyboard;
    coop_flags = 6;
}

// The key's byte: its high bit is set while it is down. When the device was lost it is acquired
// again and the old state is given.
// FUNCTION: SPEL 0x43beb0
int DIKeyboard::is_pressed(int key)
{
    if (key < 0 || key >= 256)
        fatal_error(" %s(%d) : illegal keypress index = %d\n", "di_dev.cpp", 237, key);
    check();
    long result = device->GetDeviceState(sizeof(keys), keys);
    if (result == DIERR_INPUTLOST)
        acquire();
    else if (result)
        fatal_error(" %s(%d) : error keyispressed <%s>\n", "di_dev.cpp", 248, di_error(result));
    return keys[key];
}

// SYNTHETIC: SPEL 0x43bf60
// ??0DIMouse@@QAE@XZ
DIMouse::DIMouse()
{
    type = 2;
    guid = GUID_SysMouse;
    format = c_dfDIMouse;
    coop_flags = 6;
}

// SYNTHETIC: SPEL 0x43bfc0
// ??0DIMouse@@QAE@UGUID@@@Z
DIMouse::DIMouse(GUID id)
{
    type = 2;
    guid = id;
    format = c_dfDIMouse;
    coop_flags = 6;
}

// Adds the movement since the last call. The loop reads 32 buttons where the state has 4: LIKELY
// a bug, the rest come from the stack behind it.
// FUNCTION: SPEL 0x43c020
void DIMouse::poll()
{
    DIMOUSESTATE mouse;
    check();
    long result = device->GetDeviceState(sizeof(mouse), &mouse);
    if (result == DIERR_INPUTLOST)
        acquire();
    else if (result)
        fatal_error(" %s(%d) : error polling mouse <%s>\n", "di_dev.cpp", 291, di_error(result));
    x += mouse.lX;
    y += mouse.lY;
    z += mouse.lZ;
    for (int i = 0; i < 32; i++)
        buttons[i] = mouse.rgbButtons[i] & 0x80;
}

// SYNTHETIC: SPEL 0x43c0e0
// ??0DIEventMouse@@QAE@XZ
DIEventMouse::DIEventMouse()
{
    type = 6;
    guid = GUID_SysMouse;
    format = c_dfDIMouse;
    coop_flags = 6;
}

// SYNTHETIC: SPEL 0x43c140
// ??0DIEventMouse@@QAE@UGUID@@@Z
DIEventMouse::DIEventMouse(GUID id)
{
    type = 6;
    guid = id;
    format = c_dfDIMouse;
    coop_flags = 6;
}

// FUNCTION: SPEL 0x43c190
void DIEventMouse::create_event()
{
    check();
    event = CreateEventA(0, 0, 0, 0);
    if (!event)
        fatal_error(" %s(%d) : unable to create mouse event handle\n", "di_dev.cpp", 330);
    long result = device->SetEventNotification(event);
    if (result)
        fatal_error(" %s(%d) : unable to set mouse event handle <%s>\n", "di_dev.cpp", 334, di_error(result));
}

// FUNCTION: SPEL 0x43c220
void DIEventMouse::init()
{
    create();
    set_data_format();
    set_coop_level();
    create_event();
    set_property(DIPROP_BUFFERSIZE, 0, DIPH_DEVICE, 16);
    acquire();
}

// SYNTHETIC: SPEL 0x43c250
// ??0DIJoystick@@QAE@XZ
DIJoystick::DIJoystick()
{
}

// SYNTHETIC: SPEL 0x43c270
// ??0DIJoystick@@QAE@UGUID@@@Z
DIJoystick::DIJoystick(GUID id)
{
    type = 3;
    guid = id;
    format = c_dfDIJoystick;
    coop_flags = 5;
}

// FUNCTION: SPEL 0x43c2d0
void DIJoystick::init()
{
    create();
    set_data_format();
    set_coop_level();
    acquire();
    get_capabilities();
}

// The offsets are DIJOYSTATE's: 0 lX, 4 lY, 8 lZ.
// SYNTHETIC: SPEL 0x43c300
// ?set_axis_range@DIJoystick@@QAEXHHHH@Z
void DIJoystick::set_axis_range(int x_min, int x_max, int y_min, int y_max)
{
    unacquire();
    set_range(DIPROP_RANGE, 0, DIPH_BYOFFSET, x_min, x_max);
    set_range(DIPROP_RANGE, 4, DIPH_BYOFFSET, y_min, y_max);
    acquire();
}

// SYNTHETIC: SPEL 0x43c340
// ?set_axis_range@DIJoystick@@QAEXHHHHHH@Z
void DIJoystick::set_axis_range(int x_min, int x_max, int y_min, int y_max, int z_min, int z_max)
{
    unacquire();
    set_range(DIPROP_RANGE, 0, DIPH_BYOFFSET, x_min, x_max);
    set_range(DIPROP_RANGE, 4, DIPH_BYOFFSET, y_min, y_max);
    set_range(DIPROP_RANGE, 8, DIPH_BYOFFSET, z_min, z_max);
    acquire();
}

// FUNCTION: SPEL 0x43c3a0
void DIJoystick::set_autocenter(int on)
{
    unacquire();
    if (on)
        set_property(DIPROP_AUTOCENTER, 0, DIPH_DEVICE, 1);
    else
        set_property(DIPROP_AUTOCENTER, 0, DIPH_DEVICE, 0);
    acquire();
}

// FUNCTION: SPEL 0x43c3d0
void DIJoystick::set_deadzone(int value)
{
    unacquire();
    set_property(DIPROP_DEADZONE, 0, DIPH_BYOFFSET, value);
    set_property(DIPROP_DEADZONE, 4, DIPH_BYOFFSET, value);
    acquire();
}

// FUNCTION: SPEL 0x43c410
void DIJoystick::poll()
{
    check();
    if (is_polled()) {
        if (device->Poll() == DIERR_INPUTLOST)
            acquire();
    }
    long result = device->GetDeviceState(0x50, axes);
    if (result == DIERR_INPUTLOST)
        acquire();
    else if (result)
        fatal_error(" %s(%d) : error polling joystick <%s>\n", "di_dev.cpp", 443, di_error(result));
}

// FUNCTION: SPEL 0x43c530
void DIForceJoystick::init()
{
    create();
    set_data_format();
    set_coop_level();
    acquire();
    get_capabilities();
    kinds.create(device);
    kinds.print();
}
