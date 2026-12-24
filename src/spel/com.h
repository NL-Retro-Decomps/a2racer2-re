// com.h: the DirectX interfaces the small files call, by their place in the virtual tables. VC 5.0
// ships the DirectX 3 headers; only the methods used have their names here.
#ifndef COM_H
#define COM_H

typedef unsigned long DWORD_;
struct GUID_ {
    unsigned long a;
    unsigned short b, c;
    unsigned char d[8];
};

struct IUnknown_ {
    virtual long __stdcall QueryInterface(const GUID_ &id, void **out) = 0;      // +0x00
    virtual unsigned long __stdcall AddRef() = 0;                                // +0x04
    virtual unsigned long __stdcall Release() = 0;                               // +0x08
};

struct IDirectDrawSurface_ : IUnknown_ {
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
    virtual void __stdcall m5c() = 0;
    virtual long __stdcall IsLost() = 0;                                         // +0x60
    virtual void __stdcall m64() = 0;
    virtual void __stdcall m68() = 0;
    virtual long __stdcall Restore() = 0;                                        // +0x6c
};

struct IDirect3DViewport_ : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0;
    virtual void __stdcall m1c() = 0;
    virtual long __stdcall SetBackground(unsigned long material) = 0;            // +0x20
};

struct IDirect3DMaterial_ : IUnknown_ {
    virtual long __stdcall SetMaterial(void *material) = 0;                      // +0x0c
};

struct IDirectSoundBuffer_;
struct IDirectSound_ : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual long __stdcall DuplicateSoundBuffer(IDirectSoundBuffer_ *from, IDirectSoundBuffer_ **to) = 0; // +0x14
};

// The texts of a Direct3D and of a DirectSound error.
// FUNCTION: SPEL 0x460520
const char *d3d_error(long result);
// FUNCTION: SPEL 0x4669f0
const char *ds_error(long result);
// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);
// FUNCTION: SPEL 0x464ca0
void trace(const char *fmt, ...);

#endif
