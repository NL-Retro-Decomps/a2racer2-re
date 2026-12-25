// di_input.cpp: the input library's DirectInput object: its devices and what they give. The file is
// named by its __FILE__; the names of the methods are ours.
// COMPILED AS: di_input.cpp
#include "di_list.h"

// Built without /Ob2, like di_dev.cpp.
#pragma auto_inline(off)

template class T_ARRAY<DIDevice *>;
// SYNTHETIC: SPEL 0x43a390
// ??A?$T_ARRAY@PAVDIDevice@@@@QAEAAPAVDIDevice@@H@Z

// Direct Input's DirectInputCreate, linked in from DINPUT.LIB.
// FUNCTION: SPEL 0x43e1c0
extern "C" long __stdcall DirectInputCreateA(void *instance, unsigned long version, IDirectInput **out, void *outer);

// FUNCTION: SPEL 0x4363e0
DIInput::DIInput() : devices("m_devices(di_object)", "di_dev_t")
{
    state = 0;
    keyboard = -1;
    mouse = -1;
    joystick1 = -1;
    joystick2 = -1;
    joystick3 = -1;
    joystick4 = -1;
}

// FUNCTION: SPEL 0x4364d0
DIInput::~DIInput()
{
    close();
}

// FUNCTION: SPEL 0x436570
void DIInput::init(void *instance)
{
    long result = DirectInputCreateA(instance, 0x500, &input, 0);
    if (result)
        fatal_error(" %s(%d) : direct input object not created (%s)", "di_input.cpp", 62, di_error(result));
    state = 1;
    list.find_devices();
    trace("******************************\n");
    trace("**** Direct Input Devices ****\n");
    trace("******************************\n");
    list.print();
    devices.init(50);
}

// FUNCTION: SPEL 0x4366a0
void DIInput::close()
{
    if (state == 1) {
        trace("exit direct input devices\n");
        for (int i = 0; i < devices.count; i++)
            if (devices.get_used(i))
                delete devices[i];
        devices.exit();
        trace("releasing direcinput object\n");
        input->Release();
        state = 0;
    }
}

// FUNCTION: SPEL 0x436810
int DIInput::new_device()
{
    return devices.get_new();
}

// FUNCTION: SPEL 0x4368a0
int DIInput::add_keyboard()
{
    if (state != 1)
        fatal_error(di_not_initialised, "di_input.cpp", 108);
    int i = list.keyboard;
    if (i == -1) {
        trace(" %s(%d) : keyboard device could not be found (is it attached?)\n", "di_input.cpp", 113);
        return -1;
    }
    if (!DEVICE(list.list, i).is_attached()) {
        trace(" %s(%d) : keyboard device is NOT attached\n", "di_input.cpp", 118);
        return -2;
    }
    GUID id = DEVICE(list.list, i).instance;
    keyboard = new_device();
    devices[keyboard] = new DIKeyboard(id);
    devices[keyboard]->init();
    trace("Device <%s> acquired.\n", DEVICE(list.list, i).get_name());
    return 0;
}

// FUNCTION: SPEL 0x436c90
int DIInput::is_key_pressed(int key)
{
    if (keyboard == -1)
        fatal_error(" %s(%d) : you need to ADD a keyboard device first\n", "di_input.cpp", 133);
    return ((DIKeyboard *)devices[keyboard])->is_pressed(key);
}

// FUNCTION: SPEL 0x436d50
int DIInput::add_mouse()
{
    if (state != 1)
        fatal_error(di_not_initialised, "di_input.cpp", 143);
    int i = list.mouse;
    if (i == -1) {
        trace(" %s(%d) : mouse could not be found (is it attached?)\n", "di_input.cpp", 148);
        return -1;
    }
    if (!DEVICE(list.list, i).is_attached()) {
        trace(" %s(%d) : mouse is NOT attached\n", "di_input.cpp", 153);
        return -2;
    }
    GUID id = DEVICE(list.list, i).instance;
    mouse = new_device();
    devices[mouse] = new DIMouse(id);
    devices[mouse]->init();
    trace("Device <%s> acquired.\n", DEVICE(list.list, i).get_name());
    return 0;
}

// SYNTHETIC: SPEL 0x437140
// ?get_mouse@DIInput@@QAEXPAH0@Z
void DIInput::get_mouse(int *x, int *y)
{
    if (mouse == -1)
        fatal_error(" %s(%d) : you need to ADD a mouse device first\n", "di_input.cpp", 169);
    ((DIMouse *)devices[mouse])->poll();
    *x = ((DIMouse *)devices[mouse])->x;
    *y = ((DIMouse *)devices[mouse])->y;
}

// SYNTHETIC: SPEL 0x437310
// ?get_mouse@DIInput@@QAEXPAH00@Z
void DIInput::get_mouse(int *x, int *y, int *z)
{
    if (mouse == -1)
        fatal_error(" %s(%d) : you need to ADD a mouse device first\n", "di_input.cpp", 182);
    ((DIMouse *)devices[mouse])->poll();
    *x = ((DIMouse *)devices[mouse])->x;
    *y = ((DIMouse *)devices[mouse])->y;
    *z = ((DIMouse *)devices[mouse])->z;
}

// FUNCTION: SPEL 0x437570
int DIInput::get_mouse_button(int button)
{
    if (mouse == -1)
        fatal_error(" %s(%d) : you need to ADD a mouse device first\n", "di_input.cpp", 196);
    if (button < 0 || button >= 32)
        fatal_error(" %s(%d) : illegal mouse button reference\n", "di_input.cpp", 199);
    return ((DIMouse *)devices[mouse])->buttons[button];
}

// FUNCTION: SPEL 0x437650
int DIInput::add_joystick1()
{
    if (state != 1)
        fatal_error(di_not_initialised, "di_input.cpp", 208);
    int i = list.joystick1;
    trace("joystick1 : %d\n", i);
    if (i == -1) {
        trace(" %s(%d) : joystick 1 could not be found (is it attached?)\n", "di_input.cpp", 214);
        return -1;
    }
    if (!DEVICE(list.list, i).is_attached()) {
        trace(" %s(%d) : joystick 1 is NOT attached\n", "di_input.cpp", 219);
        return -2;
    }
    GUID id = DEVICE(list.list, i).instance;
    joystick1 = new_device();
    if (DEVICE(list.list, i).has_force_feedback())
        devices[joystick1] = new DIForceJoystick(id);
    else
        devices[joystick1] = new DIJoystick(id);
    devices[joystick1]->init();
    trace("Device <%s> acquired.\n", DEVICE(list.list, i).get_name());
    return 0;
}

// FUNCTION: SPEL 0x437af0
int DIInput::add_joystick2()
{
    if (state != 1)
        fatal_error(di_not_initialised, "di_input.cpp", 236);
    int i = list.joystick2;
    trace("joystick2 : %d\n", i);
    if (i == -1) {
        trace(" %s(%d) : joystick 2 could not be found (is it attached?)\n", "di_input.cpp", 242);
        return -1;
    }
    if (!DEVICE(list.list, i).is_attached()) {
        trace(" %s(%d) : joystick 2 is NOT attached\n", "di_input.cpp", 247);
        return -2;
    }
    GUID id = DEVICE(list.list, i).instance;
    joystick2 = new_device();
    if (DEVICE(list.list, i).has_force_feedback())
        devices[joystick2] = new DIForceJoystick(id);
    else
        devices[joystick2] = new DIJoystick(id);
    devices[joystick2]->init();
    trace("Device <%s> acquired.\n", DEVICE(list.list, i).get_name());
    return 0;
}

// FUNCTION: SPEL 0x437f90
int DIInput::add_joystick3()
{
    if (state != 1)
        fatal_error(di_not_initialised, "di_input.cpp", 265);
    int i = list.joystick3;
    trace("joystick3 : %d\n", i);
    if (i == -1) {
        trace(" %s(%d) : joystick 3 could not be found (is it attached?)\n", "di_input.cpp", 271);
        return -1;
    }
    if (!DEVICE(list.list, i).is_attached()) {
        trace(" %s(%d) : joystick 3 is NOT attached\n", "di_input.cpp", 276);
        return -2;
    }
    GUID id = DEVICE(list.list, i).instance;
    joystick3 = new_device();
    if (DEVICE(list.list, i).has_force_feedback())
        devices[joystick3] = new DIForceJoystick(id);
    else
        devices[joystick3] = new DIJoystick(id);
    devices[joystick3]->init();
    trace("Device <%s> acquired.\n", DEVICE(list.list, i).get_name());
    return 0;
}

// FUNCTION: SPEL 0x438430
int DIInput::add_joystick4()
{
    if (state != 1)
        fatal_error(di_not_initialised, "di_input.cpp", 293);
    int i = list.joystick4;
    trace("joystick4 : %d\n", i);
    if (i == -1) {
        trace(" %s(%d) : joystick 3 could not be found (is it attached?)\n", "di_input.cpp", 299);
        return -1;
    }
    if (!DEVICE(list.list, i).is_attached()) {
        trace(" %s(%d) : joystick 3 is NOT attached\n", "di_input.cpp", 304);
        return -2;
    }
    GUID id = DEVICE(list.list, i).instance;
    joystick4 = new_device();
    if (DEVICE(list.list, i).has_force_feedback())
        devices[joystick4] = new DIForceJoystick(id);
    else
        devices[joystick4] = new DIJoystick(id);
    devices[joystick4]->init();
    trace("Device <%s> acquired.\n", DEVICE(list.list, i).get_name());
    return 0;
}

// SYNTHETIC: SPEL 0x4388d0
// ?get_joystick@DIInput@@QAEXHPAH0@Z
void DIInput::get_joystick(int joystick, int *x, int *y)
{
    if (joystick == -1)
        fatal_error(" %s(%d) : you need to ADD a joystick device first\n", "di_input.cpp", 323);
    ((DIJoystick *)devices[joystick])->poll();
    *x = ((DIJoystick *)devices[joystick])->axes[0];
    *y = ((DIJoystick *)devices[joystick])->axes[1];
}

// SYNTHETIC: SPEL 0x438aa0
// ?get_joystick_2@DIInput@@QAEXHPAH0@Z
void DIInput::get_joystick_2(int joystick, int *x, int *y)
{
    if (joystick == -1)
        fatal_error(" %s(%d) : you need to ADD a joystick device first\n", "di_input.cpp", 336);
    ((DIJoystick *)devices[joystick])->poll();
    *x = ((DIJoystick *)devices[joystick])->axes[0];
    *y = ((DIJoystick *)devices[joystick])->axes[1];
}

// SYNTHETIC: SPEL 0x438c70
// ?get_joystick@DIInput@@QAEXHPAH00@Z
void DIInput::get_joystick(int joystick, int *x, int *y, int *z)
{
    if (joystick == -1)
        fatal_error(" %s(%d) : you need to ADD a joystick device first\n", "di_input.cpp", 350);
    ((DIJoystick *)devices[joystick])->poll();
    *x = ((DIJoystick *)devices[joystick])->axes[0];
    *y = ((DIJoystick *)devices[joystick])->axes[1];
    *z = ((DIJoystick *)devices[joystick])->axes[2];
}

// SYNTHETIC: SPEL 0x438ed0
// ?get_joystick_2@DIInput@@QAEXHPAH00@Z
void DIInput::get_joystick_2(int joystick, int *x, int *y, int *z)
{
    if (joystick == -1)
        fatal_error(" %s(%d) : you need to ADD a joystick device first\n", "di_input.cpp", 364);
    ((DIJoystick *)devices[joystick])->poll();
    *x = ((DIJoystick *)devices[joystick])->axes[0];
    *y = ((DIJoystick *)devices[joystick])->axes[1];
    *z = ((DIJoystick *)devices[joystick])->axes[2];
}

// SYNTHETIC: SPEL 0x439130
// ?get_joystick_r@DIInput@@QAEXHPAH0@Z
void DIInput::get_joystick_r(int joystick, int *x, int *y)
{
    if (joystick == -1)
        fatal_error(" %s(%d) : you need to ADD a joystick device first\n", "di_input.cpp", 378);
    ((DIJoystick *)devices[joystick])->poll();
    *x = ((DIJoystick *)devices[joystick])->axes[3];
    *y = ((DIJoystick *)devices[joystick])->axes[4];
}

// SYNTHETIC: SPEL 0x439300
// ?get_joystick_r2@DIInput@@QAEXHPAH0@Z
void DIInput::get_joystick_r2(int joystick, int *x, int *y)
{
    if (joystick == -1)
        fatal_error(" %s(%d) : you need to ADD a joystick device first\n", "di_input.cpp", 391);
    ((DIJoystick *)devices[joystick])->poll();
    *x = ((DIJoystick *)devices[joystick])->axes[3];
    *y = ((DIJoystick *)devices[joystick])->axes[4];
}

// SYNTHETIC: SPEL 0x4394d0
// ?get_joystick_r@DIInput@@QAEXHPAH00@Z
void DIInput::get_joystick_r(int joystick, int *x, int *y, int *z)
{
    if (joystick == -1)
        fatal_error(" %s(%d) : you need to ADD a joystick device first\n", "di_input.cpp", 404);
    ((DIJoystick *)devices[joystick])->poll();
    *x = ((DIJoystick *)devices[joystick])->axes[3];
    *y = ((DIJoystick *)devices[joystick])->axes[4];
    *z = ((DIJoystick *)devices[joystick])->axes[5];
}

// SYNTHETIC: SPEL 0x439730
// ?get_joystick_r2@DIInput@@QAEXHPAH00@Z
void DIInput::get_joystick_r2(int joystick, int *x, int *y, int *z)
{
    if (joystick == -1)
        fatal_error(" %s(%d) : you need to ADD a joystick device first\n", "di_input.cpp", 418);
    ((DIJoystick *)devices[joystick])->poll();
    *x = ((DIJoystick *)devices[joystick])->axes[3];
    *y = ((DIJoystick *)devices[joystick])->axes[4];
    *z = ((DIJoystick *)devices[joystick])->axes[5];
}

// FUNCTION: SPEL 0x439990
int DIInput::get_joystick_button(int joystick, int button)
{
    if (joystick == -1)
        fatal_error(" %s(%d) : you need to ADD a joystick device first\n", "di_input.cpp", 432);
    if (button < 0 || button >= 32)
        fatal_error(" %s(%d) : illegal joystick button reference\n", "di_input.cpp", 435);
    return ((DIJoystick *)devices[joystick])->buttons[button];
}

// FUNCTION: SPEL 0x439a70
void DIInput::set_joystick_range(int joystick, int x_min, int x_max, int y_min, int y_max)
{
    if (joystick == -1)
        fatal_error(" %s(%d) : you need to ADD a joystick device first\n", "di_input.cpp", 445);
    ((DIJoystick *)devices[joystick])->set_axis_range(x_min, x_max, y_min, y_max);
}

// FUNCTION: SPEL 0x439b30
void DIInput::set_joystick_deadzone(int joystick, int value)
{
    if (joystick == -1)
        fatal_error(" %s(%d) : you need to ADD a joystick device first\n", "di_input.cpp", 455);
    ((DIJoystick *)devices[joystick])->set_deadzone(value);
}

// FUNCTION: SPEL 0x439bf0
void DIInput::set_joystick_autocenter(int joystick, int on)
{
    if (joystick == -1)
        fatal_error(" %s(%d) : you need to ADD a joystick device first\n", "di_input.cpp", 465);
    ((DIJoystick *)devices[joystick])->set_autocenter(on);
}

// FUNCTION: SPEL 0x439cb0
int DIInput::create_effect(int joystick, int kind)
{
    if (joystick == -1)
        fatal_error(" %s(%d) : you need to ADD a joystick device first\n", "di_input.cpp", 475);
    if (((DIJoystick *)devices[joystick])->has_force_feedback())
        return ((DIForceJoystick *)devices[joystick])->create_effect(kind);
    return -1;
}

// FUNCTION: SPEL 0x439e00
int DIInput::has_force_feedback(int joystick)
{
    if (joystick == -1)
        fatal_error(" %s(%d) : you need to ADD a joystick device first\n", "di_input.cpp", 488);
    return ((DIJoystick *)devices[joystick])->has_force_feedback();
}

// FUNCTION: SPEL 0x439eb0
int DIInput::is_joystick(int device)
{
    if (device == -1)
        return 0;
    if (device == joystick1)
        return 1;
    if (device == joystick2)
        return 1;
    if (device == joystick3)
        return 1;
    return device == joystick4;
}

// FUNCTION: SPEL 0x439f00
int DIInput::add_device(int kind)
{
    switch (kind) {
    case 1:
        return add_keyboard();
    case 2:
        return add_mouse();
    case 3:
        return add_joystick1();
    case 4:
        return add_joystick2();
    case 5:
        return add_joystick3();
    case 6:
        return add_joystick4();
    }
    fatal_error(" %s(%d) : unknown device specified\n", "di_input.cpp", 531);
    return -1;
}

// FUNCTION: SPEL 0x439f80
int DIInput::acquire_all()
{
    if (keyboard != -1)
        devices[keyboard]->acquire();
    if (mouse != -1)
        devices[mouse]->acquire();
    if (joystick1 != -1)
        devices[joystick1]->acquire();
    if (joystick2 != -1)
        devices[joystick2]->acquire();
    if (joystick3 != -1)
        devices[joystick3]->acquire();
    if (joystick4 != -1)
        devices[joystick4]->acquire();
    return 0;
}
