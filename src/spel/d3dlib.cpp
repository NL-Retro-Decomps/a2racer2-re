// d3dlib.cpp: the Direct3D object and the display's surface. The file is named by its __FILE__;
// the names are ours.
// COMPILED WITH: /Ox /Ob2 /Gy
#include "com.h"

#pragma auto_inline(off)

// GLOBAL: SPEL 0x4eab78
extern int d3dlib_4eab78;
// GLOBAL: SPEL 0x4eabc4
extern IUnknown_ *direct_draw;
// GLOBAL: SPEL 0x4ea9cc
extern IUnknown_ *direct_3d;
// GLOBAL: SPEL 0x480398
extern const GUID_ IID_IDirect3D2_;
// GLOBAL: SPEL 0x4eab74
extern int has_zbuffer;
// GLOBAL: SPEL 0x4ea54c
extern IDirectDrawSurface_ *zbuffer;

// FUNCTION: SPEL 0x44c750
void set_4eab78(int n)
{
    d3dlib_4eab78 = n;
}

// FUNCTION: SPEL 0x44c760
void create_d3d()
{
    long result = direct_draw->QueryInterface(IID_IDirect3D2_, (void **)&direct_3d);
    if (result)
        fatal_error(" %s(%d) : D3DError : %s\n", "D3DLIB.CPP", 34, d3d_error(result));
}

// FUNCTION: SPEL 0x44c7a0
void release_d3d()
{
    direct_3d->Release();
}

// FUNCTION: SPEL 0x44cc30
void release_zbuffer()
{
    if (has_zbuffer) {
        zbuffer->Release();
        has_zbuffer = 0;
    }
}

// FUNCTION: SPEL 0x44cc50
void restore_zbuffer()
{
    if (has_zbuffer && zbuffer->IsLost())
        zbuffer->Restore();
}
