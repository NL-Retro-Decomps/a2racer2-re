// holders.cpp: constructors and destructors of the 3D library's classes that hold a String or an array:
// a Direct3D device's entry, a texture, a mesh. Their files are D3DEV.CPP, TEXT.CPP and MESH.CPP;
// "c_mesh" and "c_texture" are the game's names, the others are ours.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>
#define STRING_IN_CLASS
#include "str.h"
#include "com.h"

#pragma auto_inline(off)

class DeviceDescription {
public:
    // FUNCTION: SPEL 0x461100
    DeviceDescription();
    // FUNCTION: SPEL 0x461130
    ~DeviceDescription();
    char pad00[0x1ac];
};
class DeviceEntry {
public:
    DeviceEntry();
    ~DeviceEntry();
    DeviceDescription description;   // +0x000
    String name;                     // +0x1ac
    int f1b8;
    String text;                     // +0x1bc
    int f1c8;
    int f1cc, f1d0, f1d4;            // +0x1cc
};

// FUNCTION: SPEL 0x4607b0
DeviceEntry::DeviceEntry()
{
    f1d0 = 0;
    f1cc = 0;
    f1d4 = 0;
}

// FUNCTION: SPEL 0x460820
DeviceEntry::~DeviceEntry()
{
}

template class T_ARRAY<DeviceEntry>;
// SYNTHETIC: SPEL 0x464a10
// ??A?$T_ARRAY@VDeviceEntry@@@@QBEABVDeviceEntry@@H@Z
// SYNTHETIC: SPEL 0x4649a0
// ?exit@?$T_ARRAY@VDeviceEntry@@@@QAEXXZ

class TextureFormat {
public:
    TextureFormat();
    ~TextureFormat();
    char pad00[0x6c];
    int f6c, f70, f74, f78, f7c; // +0x6c
    int f80;
    int f84, f88, f8c;           // +0x84
    int f90;
    int f94, f98, f9c;           // +0x94
    int fa0;
    int fa4, fa8, fac;           // +0xa4
};

// FUNCTION: SPEL 0x4619f0
TextureFormat::TextureFormat()
{
    fa8 = 0;
    fa4 = 0;
    fac = 0;
    f6c = 0;
    f70 = 0;
    f74 = 0;
    f78 = 0;
    f7c = 0;
    f84 = 0;
    f88 = 0;
    f8c = 0;
    f94 = 0;
    f98 = 0;
    f9c = 0;
}

// FUNCTION: SPEL 0x464150
TextureFormat::~TextureFormat()
{
}

template class T_ARRAY<TextureFormat>;
// SYNTHETIC: SPEL 0x4640e0
// ?exit@?$T_ARRAY@VTextureFormat@@@@QAEXXZ

class c_texture {
public:
    ~c_texture();
    void release();
    int f00;
    IUnknown_ *surfaces[4];  // +0x04
    String name;             // +0x14
    int f20;
    int f24, f28, f2c, f30;  // +0x24
    char pad34[0x14];
};

// FUNCTION: SPEL 0x45adb0
c_texture::~c_texture()
{
    release();
}

// FUNCTION: SPEL 0x45b840
void c_texture::release()
{
    if (surfaces[0]) {
        surfaces[0]->Release();
        surfaces[0] = 0;
    }
    if (surfaces[1]) {
        surfaces[1]->Release();
        surfaces[1] = 0;
    }
    if (surfaces[2]) {
        surfaces[2]->Release();
        surfaces[2] = 0;
    }
    if (surfaces[3]) {
        surfaces[3]->Release();
        surfaces[3] = 0;
    }
    f24 = 0;
    f28 = 0;
    f2c = 0;
    f30 = 0;
}

class MeshPart {
public:
    // FUNCTION: SPEL 0x455f00
    MeshPart();
    // FUNCTION: SPEL 0x455f10
    ~MeshPart();
    // FUNCTION: SPEL 0x455f20
    void find_bounds(void *vertices, int count);
    // FUNCTION: SPEL 0x456110
    void find_lit_bounds(void *vertices, int count);
    char pad00[0x6c];
};
class c_mesh {
public:
    c_mesh();
    ~c_mesh();
    void find_bounds();
    // FUNCTION: SPEL 0x454500
    void release_vertices();
    // FUNCTION: SPEL 0x454580
    void release_triangles();
    int type;                // +0x00
    int f04, f08;
    MeshPart part;           // +0x0c
    void *f78;               // +0x78
    int f7c;
    void *f80;               // +0x80
    int f84, f88, f8c;
    int f90, f94;
    int f98, f9c, fa0, fa4;  // +0x98
    String name;             // +0xa8
    int fb4;
    int fb8;                 // +0xb8
};

// FUNCTION: SPEL 0x454260
c_mesh::c_mesh()
{
    type = 0;
    f04 = 0;
    f08 = 0;
    f78 = 0;
    f7c = 0;
    f80 = 0;
    f84 = 0;
    f88 = 0;
    f8c = 0;
    f98 = 0;
    f9c = 0;
    fa0 = 0;
    fa4 = 0;
    fb8 = -1;
}

// FUNCTION: SPEL 0x454300
c_mesh::~c_mesh()
{
    release_vertices();
    release_triangles();
}

// FUNCTION: SPEL 0x455ea0
void c_mesh::find_bounds()
{
    if (type == 0)
        fatal_error(" %s(%d) : error unknown mesh type init\n", "MESH.CPP", 846);
    switch (type) {
    case 1:
        part.find_bounds(f78, f7c);
        break;
    case 2:
        part.find_lit_bounds(f80, f84);
        break;
    }
}
