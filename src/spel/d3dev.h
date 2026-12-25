// d3dev.h: the Direct3D device's object and the materials, with their inline functions (d3dev.inl).
// d3dev.h and d3dev.inl are named by their __FILE__; the names are ours.
#ifndef D3DEV_H
#define D3DEV_H

#include "lib3d.h"
#include "com.h"

struct IDirect3DDevice_ : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0;
    virtual void __stdcall m1c() = 0;
    virtual void __stdcall m20() = 0;
    virtual void __stdcall m24() = 0;
    virtual void __stdcall m28() = 0;
    virtual void __stdcall m2c() = 0;
    virtual void __stdcall m30() = 0;
    virtual void __stdcall m34() = 0;
    virtual void __stdcall m38() = 0;
    virtual void __stdcall m3c() = 0;
    virtual void __stdcall m40() = 0;
    virtual void __stdcall m44() = 0;
    virtual void __stdcall m48() = 0;
    virtual void __stdcall m4c() = 0;
    virtual void __stdcall m50() = 0;
    virtual void __stdcall m54() = 0;
    virtual void __stdcall m58() = 0;
    virtual long __stdcall SetRenderState(int state, unsigned long value) = 0;   // +0x5c
    virtual void __stdcall m60() = 0;
    virtual void __stdcall m64() = 0;
    virtual long __stdcall SetTransform(int state, const Matrix *m) = 0;         // +0x68
    virtual void __stdcall m6c() = 0;
    virtual void __stdcall m70() = 0;
    virtual long __stdcall DrawPrimitive(int type, int vertex_type, void *vertices, unsigned long count, unsigned long flags) = 0; // +0x74
    virtual long __stdcall DrawIndexedPrimitive(int type, int vertex_type, void *vertices, unsigned long count, short *indices, unsigned long index_count, unsigned long flags) = 0; // +0x78
};

// A texture's record.
struct TextureInfo {
    unsigned long handle;    // +0x00
    int surface;             // +0x04
    char pad08[0x2c];
    float u, v;              // +0x34 where it is in its page
    char pad3c[12];
};
typedef T_ARRAY<TextureInfo> TextureArray;
// GLOBAL: SPEL 0x4eaa28
extern TextureArray d3d_texture_list;

#ifndef D3DEV_INL
#define D3DEV_INL "c:\\visual~1\\dplib\\d3dev.inl"
#endif

class D3Device {
public:
    // FUNCTION: SPEL 0x45f750
    D3Device();
    // FUNCTION: SPEL 0x45fa70
    ~D3Device();
    // FUNCTION: SPEL 0x4601e0
    void choose(void *surface);
    // FUNCTION: SPEL 0x460340
    void choose_type(void *surface, int type);
    // FUNCTION: SPEL 0x460450
    void release();
    // FUNCTION: SPEL 0x463b90
    void check(int a, int b);

    char pad00[0x21c];
    Matrix world;                // +0x21c
    IDirect3DDevice_ *device;    // +0x25c
    char pad260[0x14];
    int ready;                   // +0x274
    char pad278[0x1c];
    int texture;                 // +0x294 the texture that is set
    char pad298[0xc];
    int blending;                // +0x2a4
    char pad2a8[0x18];
    int shade_mode;              // +0x2c0

    // Triangles of lit vertices. The name is ours; that it is a method is LIKELY, by what draw_chunks
    // (0x445550) takes in after it.
    long draw_triangles(LVertex *v, unsigned long n, short *indices, unsigned long index_count, unsigned long flags)
    {
        return device->DrawIndexedPrimitive(4, 2, v, n, indices, index_count, flags);
    }
    void set_world(const Matrix &m)
    {
        world = m;
        long result = device->SetTransform(1, &world);
        if (result)
            fatal_error(" %s(%d) : *FOG* error setting transform state <%s>\n", D3DEV_INL, 20, d3d_error(result));
    }
    void set_texture(int index)
    {
        if (texture != index) {
            texture = index;
            long result = device->SetRenderState(1, d3d_texture_list[index].handle);
            if (result)
                fatal_error(" %s(%d) : *TEXTURE* error setting render state <%s>\n", D3DEV_INL, 290, d3d_error(result));
        }
    }
};
// GLOBAL: SPEL 0x4ea5a0
extern D3Device d3_device;

// A D3DMATERIAL and its interface.
class Material {
public:
    int size;                    // +0x00
    float diffuse[3];            // +0x04
    char pad10[0x38];
    unsigned long texture;       // +0x48
    char pad4c[8];
    IDirect3DMaterial_ *material; // +0x54
    int changed;                 // +0x58
    int live;                    // +0x5c
    int texture_index;           // +0x60

    // FUNCTION: SPEL 0x41b230
    long update()
    {
        if (changed) {
            changed = 0;
            return material->SetMaterial(this);
        }
        return 0;
    }
    // FUNCTION: SPEL 0x41e710
    void set_texture(const unsigned long &t)
    {
        texture = t;
        changed = 1;
        if (live == 1)
            update();
    }
    void set_texture_index(int index)
    {
        texture_index = index;
        set_texture(d3d_texture_list[index].handle);
    }
};
typedef T_ARRAY<Material *> MaterialArray;
// GLOBAL: SPEL 0x4ea980
extern MaterialArray material_ptr;
// The material in use.
// GLOBAL: SPEL 0x49b008
extern int current_material;

#endif
