// d3dinfo.cpp: the list of the Direct3D devices found. The file is named by its __FILE__; the functions'
// names are ours. Built like the input library's list, di_info.cpp.
// COMPILED WITH: /Ox /Ob2 /Gy
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>
#define STRING_IN_CLASS
#include "str.h"
#include "com.h"

#pragma auto_inline(off)

struct D3DDEVICEDESC;
class DeviceDescription {
public:
    // FUNCTION: SPEL 0x461100
    DeviceDescription();
    // FUNCTION: SPEL 0x461130
    ~DeviceDescription();
    // FUNCTION: SPEL 0x461140
    void set(D3DDEVICEDESC *h, D3DDEVICEDESC *s);
    // FUNCTION: SPEL 0x461790
    void print();
    char pad00[0x19c];
};
// A device in the list of those found ("c_d3d_drv_info", the type in its T_ARRAY's strings).
class DeviceEntry : public DeviceDescription {
public:
    // FUNCTION: SPEL 0x4607b0
    DeviceEntry();
    // FUNCTION: SPEL 0x460820
    ~DeviceEntry();
    void set_next(int n) { next = n; }
    void set_prev(int n) { prev = n; }
    void set_name(const char *s) { name = s; }
    void set_text(const char *s) { text = s; }
    void set_id(const GUID_ &g) { id = g; }

    GUID_ id;                // +0x19c
    String name;             // +0x1ac
    int f1b8;
    String text;             // +0x1bc
    int f1c8;
    int next;                // +0x1cc 0 for the last
    int prev;                // +0x1d0
    int f1d4;
};
// SYNTHETIC: SPEL 0x464a10
// ??A?$T_ARRAY@VDeviceEntry@@@@QBEABVDeviceEntry@@H@Z
// SYNTHETIC: SPEL 0x4649a0
// ?exit@?$T_ARRAY@VDeviceEntry@@@@QAEXXZ
// As in di_list.h: the game goes through T_ARRAY's second operator[], also to write.
#define DEVICE(list, i) ((DeviceEntry &)((const T_ARRAY<DeviceEntry> &)(list))[i])

#pragma pack(push, 1)
// The list of the devices found, newest first.
class DeviceList {
public:
    DeviceList();
    DeviceList(int n);

    T_ARRAY<DeviceEntry> list;   // +0x00 "m_d3d_drv_info"
    int first;                   // +0x46
    int last;                    // +0x4a
};
#pragma pack(pop)

struct IDirect3DInfo_ : IUnknown_ {
    virtual long __stdcall EnumDevices(void *callback, void *context) = 0;   // +0x0c
};
// GLOBAL: SPEL 0x4ea9cc
extern IDirect3DInfo_ *direct_3d;
// FUNCTION: SPEL 0x460520
const char *d3d_error(long result);
int __stdcall found_d3d_device(GUID_ *id, const char *text, const char *name, D3DDEVICEDESC *h, D3DDEVICEDESC *s, void *context);

// SYNTHETIC: SPEL 0x460880
// ??0DeviceList@@QAE@XZ
DeviceList::DeviceList() : list("m_d3d_drv_info", "c_d3d_drv_info")
{
    list.init(100);
    first = 0;
    last = 0;
    long result = direct_3d->EnumDevices(found_d3d_device, this);
    if (result)
        fatal_error(" %s(%d) : D3DError EnumDevice : %s\n", "D3DINFO.CPP", 80, d3d_error(result));
}

// FUNCTION: SPEL 0x460a30
int __stdcall found_d3d_device(GUID_ *id, const char *text, const char *name, D3DDEVICEDESC *h, D3DDEVICEDESC *s, void *context)
{
    trace("D3DDevice Name : <%s>\n", name);
    trace("D3DDevice Desc : <%s>\n", text);
    trace("D3DDevice GUID : %d\n", *id);
    DeviceList *l = (DeviceList *)context;
    int n = l->list.get_new();
    if (n == -1)
        return 0;
    int first = l->first;
    if (first) {
        DEVICE(l->list, n).set_prev(first);
        DEVICE(l->list, l->first).set_next(n);
    }
    DEVICE(l->list, n).set_name(name);
    DEVICE(l->list, n).set_text(text);
    DEVICE(l->list, n).set_id(*id);
    DEVICE(l->list, n).set(h, s);
    DEVICE(l->list, n).print();
    if (!l->last)
        l->last = n;
    l->first = n;
    return 1;
}

// SYNTHETIC: SPEL 0x460de0
// ??0DeviceList@@QAE@H@Z
DeviceList::DeviceList(int n) : list("m_d3d_drv_info", "c_d3d_drv_info")
{
    list.init(n);
    first = 0;
    last = 0;
    trace("***** Enumerating Devices START *****\n");
    long result = direct_3d->EnumDevices(found_d3d_device, this);
    if (result)
        fatal_error(" %s(%d) : D3DError EnumDevice : %s\n", "D3DINFO.CPP", 96, d3d_error(result));
    trace("***** Enumerating Devices EINDE *****\n");
}
