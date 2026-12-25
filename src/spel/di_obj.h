// di_obj.h: the input library's lists of a device's objects and of the effects it knows. The file's
// name is ours, like the names but those that a string gives.
#ifndef DI_OBJ_H
#define DI_OBJ_H

#ifndef ARRAY_FILE
#define ARRAY_FILE "c:\\libraries\\win3dlib\\vcprog\\array.hpp"
#endif
#include <array.hpp>

struct IDirectInputDevice2;

// DIDEVICEOBJECTINSTANCE of DirectX 5.
struct DIDEVICEOBJECTINSTANCE {
    unsigned long dwSize;        // +0x000
    GUID guidType;               // +0x004
    unsigned long dwOfs;         // +0x014
    unsigned long dwType;        // +0x018
    unsigned long dwFlags;       // +0x01c
    char tszName[260];           // +0x020
    unsigned long dwFFMaxForce;  // +0x124
    unsigned long dwFFForceResolution; // +0x128
    unsigned short wCollectionNumber;  // +0x12c
    unsigned short wDesignatorIndex;   // +0x12e
    unsigned short wUsagePage;   // +0x130
    unsigned short wUsage;       // +0x132
    unsigned long dwDimension;   // +0x134
    unsigned short wExponent;    // +0x138
    unsigned short wReserved;    // +0x13a
};

// DIEFFECTINFO of DirectX 5.
struct DIEFFECTINFO {
    unsigned long dwSize;        // +0x000
    GUID guid;                   // +0x004
    unsigned long dwEffType;     // +0x014
    unsigned long dwStaticParams;  // +0x018
    unsigned long dwDynamicParams; // +0x01c
    char tszName[260];           // +0x020
};

// An object of a device ("c_di_object_info" in its T_ARRAY's strings), 328 bytes.
class c_di_object_info {
public:
    // FUNCTION: SPEL 0x43c800
    c_di_object_info();
    // FUNCTION: SPEL 0x43c820
    ~c_di_object_info();
    const char *type_name();

    DIDEVICEOBJECTINSTANCE info; // +0x000
    int prev;                    // +0x13c
    int next;                    // +0x140 -1 for the last
    int f144;                    // +0x144
};

// An effect that a device knows ("c_di_effect_info"), 304 bytes.
class c_di_effect_info {
public:
    // FUNCTION: SPEL 0x43d3c0
    c_di_effect_info();
    // FUNCTION: SPEL 0x43d3e0
    ~c_di_effect_info();
    const char *type_name();
    void print_flags(unsigned long flags);

    DIEFFECTINFO info;           // +0x000
    int prev;                    // +0x124
    int next;                    // +0x128 -1 for the last
    int f12c;                    // +0x12c
};

#pragma pack(push, 1)
// The objects of a device, newest first.
class DIObjects {
public:
    DIObjects();
    DIObjects(int max);
    // FUNCTION: SPEL 0x43cc90
    ~DIObjects();
    // FUNCTION: SPEL 0x43cd40
    void create(IDirectInputDevice2 *device);
    void close();
    int find(const char *name);
    // FUNCTION: SPEL 0x43d150
    void print();

    T_ARRAY<c_di_object_info> list; // +0x00 "m_object_list"
    int created;                 // +0x46
    int first;                   // +0x4a
    int last;                    // +0x4e
};

// The effects that a device knows, newest first.
class DIEffectKinds {
public:
    DIEffectKinds();
    DIEffectKinds(int max);
    ~DIEffectKinds();
    // FUNCTION: SPEL 0x43d920
    void create(IDirectInputDevice2 *device);
    void close();
    int find(const char *name);
    int find(GUID id);
    // FUNCTION: SPEL 0x43de30
    void print();

    T_ARRAY<c_di_effect_info> list; // +0x00 "m_effect_list"
    int created;                 // +0x46
    int first;                   // +0x4a
    int last;                    // +0x4e
};
#pragma pack(pop)

#endif
