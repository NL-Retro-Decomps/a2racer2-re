// arrdi.cpp: the input library's lists of devices, of a device's objects and of its effects, and the
// members of its array.hpp that it holds out of line. The classes' names are ours but T_ARRAY.
#define ARRAY_FILE "c:\\libraries\\win3dlib\\vcprog\\array.hpp"
#include <array.hpp>
#define STRING_IN_CLASS
#include "str.h"

#pragma auto_inline(off)

// FUNCTION: SPEL 0x43a420
const char *di_error(long result);

struct Input4 { char data[4]; };
template class T_ARRAY<Input4>;

class DIDeviceInfo {
public:
    DIDeviceInfo();
    ~DIDeviceInfo();
    int f00;                 // +0x00
    char pad04[0x38];
    int f3c, f40;            // +0x3c
    String f44;              // +0x44
    int f50;
    String f54;              // +0x54
    int f60;
    int f64, f68, f6c;       // +0x64
};

// FUNCTION: SPEL 0x43a5a0
DIDeviceInfo::DIDeviceInfo()
{
    f6c = f64 = f68 = -1;
    f00 = 0;
    f3c = 0;
    f40 = 0;
}

// FUNCTION: SPEL 0x43a610
DIDeviceInfo::~DIDeviceInfo()
{
}

template class T_ARRAY<DIDeviceInfo>;
// SYNTHETIC: SPEL 0x43b8d0
// ?exit@?$T_ARRAY@VDIDeviceInfo@@@@QAEXXZ
// SYNTHETIC: SPEL 0x43a2f0
// ??A?$T_ARRAY@VDIDeviceInfo@@@@QBEABVDIDeviceInfo@@H@Z
// SYNTHETIC: SPEL 0x43a390
// ??A?$T_ARRAY@UInput4@@@@QAEAAUInput4@@H@Z

struct ObjectDevice;
struct ObjectDeviceMethods {
    void *slots[4];
    long (__stdcall *EnumObjects)(ObjectDevice *self, void *callback, void *context, unsigned long flags);
    void *slots2[14];
    long (__stdcall *EnumEffects)(ObjectDevice *self, void *callback, void *context, unsigned long type);
};
struct ObjectDevice {
    ObjectDeviceMethods *methods;
};

class DIObjectInfo {
public:
    DIObjectInfo();
    // FUNCTION: SPEL 0x43c820
    ~DIObjectInfo();
    char pad00[0x148];
};
#pragma pack(push, 1)
class DIObjects {
public:
    ~DIObjects();
    void close();
    void create(ObjectDevice *device);
    T_ARRAY<DIObjectInfo> list;  // +0x00
    int created;                 // +0x46
};
#pragma pack(pop)
// FUNCTION: SPEL 0x43cd90
int __stdcall found_object(const void *object, void *context);

// FUNCTION: SPEL 0x43cc90
DIObjects::~DIObjects()
{
    close();
}

// FUNCTION: SPEL 0x43cd40
void DIObjects::create(ObjectDevice *device)
{
    long result = device->methods->EnumObjects(device, found_object, this, 0);
    if (result)
        fatal_error(" %s(%d) : error during enum objects : %s\n", "di_obj.cpp", 126, di_error(result));
    created = 1;
}

// FUNCTION: SPEL 0x43d000
void DIObjects::close()
{
    list.exit();
}
template class T_ARRAY<DIObjectInfo>;
// SYNTHETIC: SPEL 0x43d350
// ?exit@?$T_ARRAY@VDIObjectInfo@@@@QAEXXZ

class DIEffectKind {
public:
    DIEffectKind();
    // FUNCTION: SPEL 0x43d3e0
    ~DIEffectKind();
    const char *type_name();
    int f00, f04, f08, f0c, f10;
    unsigned type;           // +0x14
    char pad18[0x118];
};
#pragma pack(push, 1)
class DIEffectKinds {
public:
    ~DIEffectKinds();
    void close();
    void set_device(ObjectDevice *device);
    T_ARRAY<DIEffectKind> list;  // +0x00
    int created;                 // +0x46
};
#pragma pack(pop)
// FUNCTION: SPEL 0x43d970
int __stdcall found_effect(const void *effect, void *context);

// FUNCTION: SPEL 0x43d3f0
const char *DIEffectKind::type_name()
{
    switch (type) {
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

// FUNCTION: SPEL 0x43d870
DIEffectKinds::~DIEffectKinds()
{
    close();
}

// FUNCTION: SPEL 0x43d920
void DIEffectKinds::set_device(ObjectDevice *device)
{
    long result = device->methods->EnumEffects(device, found_effect, this, 0);
    if (result)
        fatal_error(" %s(%d) : error during enum effects : %s\n", "di_eneff.cpp", 153, di_error(result));
    created = 1;
}

// FUNCTION: SPEL 0x43dbf0
void DIEffectKinds::close()
{
    list.exit();
}
template class T_ARRAY<DIEffectKind>;
// SYNTHETIC: SPEL 0x43e150
// ?exit@?$T_ARRAY@VDIEffectKind@@@@QAEXXZ
