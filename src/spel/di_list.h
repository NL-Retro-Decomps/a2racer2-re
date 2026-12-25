// di_list.h: the input library's list of the devices found and its DirectInput object. The file's
// name is not known; this one is ours, like the names but those that a string gives.
#ifndef DI_LIST_H
#define DI_LIST_H

#include "di_dev.h"
#ifndef ARRAY_FILE
#define ARRAY_FILE "c:\\libraries\\win3dlib\\vcprog\\array.hpp"
#endif
#include <array.hpp>
#define STRING_IN_CLASS
#define STR_FILE "c:\\libraries\\win3dlib\\vcprog\\str.h"
#define STR_LINE 34
#include "str.h"

// DIDEVICEINSTANCE of DirectX 5.
struct DIDEVICEINSTANCE {
    unsigned long dwSize;        // +0x000
    GUID guidInstance;           // +0x004
    GUID guidProduct;            // +0x014
    unsigned long dwDevType;     // +0x024
    char tszInstanceName[260];   // +0x028
    char tszProductName[260];    // +0x12c
    GUID guidFFDriver;           // +0x230
};

// A device in the list of those found ("c_di_dev_info", the type in its T_ARRAY's strings),
// 112 bytes.
class c_di_dev_info {
public:
    // FUNCTION: SPEL 0x43a5a0
    c_di_dev_info();
    // FUNCTION: SPEL 0x43a610
    ~c_di_dev_info();
    const char *type_name();
    int is_mouse();
    int is_keyboard();
    int is_joystick();
    void set_type(unsigned long device_type);

    int is_attached() const { return attached; }
    int has_force_feedback() const { return force_feedback; }
    const char *get_name() { return name.get(); }
    const char *get_product_name() { return product_name.get(); }
    int get_next() const { return next; }
    void set_next(int n) { next = n; }
    void set_prev(int n) { prev = n; }
    void set_name(const char *s) { name = s; }
    void set_product_name(const char *s) { product_name = s; }
    void set_instance(GUID id) { instance = id; }
    void set_product(GUID id) { product = id; }
    void set_driver(GUID id) { driver = id; }

    int used;                    // +0x00
    GUID instance;               // +0x04
    GUID product;                // +0x14
    GUID driver;                 // +0x24
    int subtype;                 // +0x34 DIDEVTYPE*_
    int type;                    // +0x38 DIDEVTYPE_: 1 device, 2 mouse, 3 keyboard, 4 joystick
    int attached;                // +0x3c
    int force_feedback;          // +0x40
    String name;                 // +0x44
    int f50;                     // +0x50
    String product_name;         // +0x54
    int f60;                     // +0x60
    int prev;                    // +0x64
    int next;                    // +0x68 -1 for the last
    int f6c;                     // +0x6c
};

// The game goes through T_ARRAY's second operator[] here, also to write. A macro, because a function
// more would change what the compiler still takes in.
#define DEVICE(list, i) ((c_di_dev_info &)((const T_ARRAY<c_di_dev_info> &)(list))[i])

#pragma pack(push, 1)
// The list of the devices found, newest first.
class DIDeviceList {
public:
    DIDeviceList();
    DIDeviceList(int n);
    ~DIDeviceList();
    void find_devices();
    void print();
    int find(GUID id);

    T_ARRAY<c_di_dev_info> list; // +0x00 "m_device_list"
    int first;                   // +0x46
    int last;                    // +0x4a
    int keyboard;                // +0x4e
    int mouse;                   // +0x52
    int joystick1;               // +0x56
    int joystick2;               // +0x5a
    int joystick3;               // +0x5e
    int joystick4;               // +0x62
};

// The library's DirectInput object at 0x4e4810.
struct DIInput {
    DIInput();
    ~DIInput();
    void init(void *window);
    void close();
    int new_device();
    int add_keyboard();
    int add_mouse();
    int add_joystick1();
    int add_joystick2();
    int add_joystick3();
    int add_joystick4();
    int is_key_pressed(int key);
    void get_mouse(int *x, int *y);
    void get_mouse(int *x, int *y, int *z);
    int get_mouse_button(int button);
    void get_joystick(int joystick, int *x, int *y);
    void get_joystick_2(int joystick, int *x, int *y);
    void get_joystick(int joystick, int *x, int *y, int *z);
    void get_joystick_2(int joystick, int *x, int *y, int *z);
    void get_joystick_r(int joystick, int *x, int *y);
    void get_joystick_r2(int joystick, int *x, int *y);
    void get_joystick_r(int joystick, int *x, int *y, int *z);
    void get_joystick_r2(int joystick, int *x, int *y, int *z);
    int get_joystick_button(int joystick, int button);
    void set_joystick_range(int joystick, int x_min, int x_max, int y_min, int y_max);
    void set_joystick_deadzone(int joystick, int value);
    void set_joystick_autocenter(int joystick, int on);
    int create_effect(int joystick, const char *name);
    int has_force_feedback(int joystick);
    int is_joystick(int device);
    int add_device(int kind);
    int acquire_all();
    // The object once it is made; the check gives the file that asks.
    IDirectInput *get(const char *file, int line)
    {
        if (state != 1)
            fatal_error(di_not_initialised, file, line);
        return input;
    }

    // The check alone.
    void check(const char *file, int line)
    {
        if (state != 1)
            fatal_error(di_not_initialised, file, line);
    }

    IDirectInput *input;         // +0x00
    T_ARRAY<DIDevice *> devices; // +0x04 "m_devices(di_object)"
    int state;                   // +0x4a 1 once it is created
    int keyboard;                // +0x4e indices into devices, -1 for none
    int mouse;                   // +0x52
    int joystick1;               // +0x56
    int joystick2;               // +0x5a
    int joystick3;               // +0x5e
    int joystick4;               // +0x62
    DIDeviceList list;           // +0x66
};
#pragma pack(pop)

#endif
