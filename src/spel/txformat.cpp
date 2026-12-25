// txformat.cpp: the list of the card's texture formats. The file is named by its __FILE__
// (TXFORMAT.CPP, 0x49deec); the array's name and its type's are in the strings of its constructor.
// The other names are ours, but the four kinds' (TXF_4BPP_RAMP ..., by the messages of 0x4629f0).
// COMPILED WITH: /Ox /Ob2 /Gy
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#define ARRAY_LONG_INDEX
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

struct PixelFormat {
    unsigned long size;      // +0x00
    unsigned long flags;     // +0x04
    unsigned long fourcc;    // +0x08
    unsigned long bits;      // +0x0c
    unsigned long r, g, b;   // +0x10
    unsigned long a;         // +0x1c
};
// DDSURFACEDESC
struct SurfaceDescription {
    unsigned long v[18];
    PixelFormat format;      // +0x48
    unsigned long caps;      // +0x68
};

class TextureFormat {
public:
    TextureFormat();
    ~TextureFormat();
    SurfaceDescription description; // +0x00
    int kind;                    // +0x6c 1 ramp of 4 bits, 2 ramp of 8 bits, 3 RGB, 4 RGB with alpha
    int bits;                    // +0x70
    int r_shift, g_shift, b_shift, a_shift; // +0x74
    int r_pos, g_pos, b_pos, a_pos;         // +0x84
    int r_bits, g_bits, b_bits, a_bits;     // +0x94
    int next, previous, fac;     // +0xa4
};

#pragma pack(push, 1)
class TextureFormats : public T_ARRAY<TextureFormat> {
public:
    TextureFormats();
    TextureFormats(int n);
    void find();

    int ramp4;                   // +0x46
    int ramp8;                   // +0x4a
    int alpha16;                 // +0x4e
    int rgb16;                   // +0x52
    int current;                 // +0x56
    long last_found;             // +0x5a
    long first_found;            // +0x5e
};
#pragma pack(pop)

struct DeviceC;
struct DeviceMethods {
    void *slots[9];
    long (__stdcall *EnumTextureFormats)(DeviceC *self, long (__stdcall *found)(SurfaceDescription *, void *), void *context); // +0x24
};
struct DeviceC {
    DeviceMethods *lpVtbl;
};
// Its member at +0x25c.
// GLOBAL: SPEL 0x4ea7fc
extern DeviceC *d3_device_interface;
// FUNCTION: SPEL 0x460520
const char *d3d_error(long result);

// The screen's format (pformat.cpp).
// GLOBAL: SPEL 0x4eac8c
extern int r_bits;
// GLOBAL: SPEL 0x4eac90
extern int g_bits;
// GLOBAL: SPEL 0x4eac94
extern int b_bits;
// GLOBAL: SPEL 0x4eacb0
extern int r_pos;
// GLOBAL: SPEL 0x4eacb4
extern int g_pos;
// GLOBAL: SPEL 0x4eacb8
extern int b_pos;

// SYNTHETIC: SPEL 0x4619b0
// $E6
// SYNTHETIC: SPEL 0x4619c0
// $E3
// SYNTHETIC: SPEL 0x4619d0
// $E5
// SYNTHETIC: SPEL 0x4619e0
// $E4
// GLOBAL: SPEL 0x4eaaf0
TextureFormats texture_formats;

// FUNCTION: SPEL 0x4619f0
TextureFormat::TextureFormat()
{
    previous = 0;
    next = 0;
    fac = 0;
    kind = 0;
    bits = 0;
    r_shift = 0;
    g_shift = 0;
    b_shift = 0;
    r_pos = 0;
    g_pos = 0;
    b_pos = 0;
    r_bits = 0;
    g_bits = 0;
    b_bits = 0;
}

// FUNCTION: SPEL 0x464150
TextureFormat::~TextureFormat()
{
}

template class T_ARRAY<TextureFormat>;
// SYNTHETIC: SPEL 0x4640e0
// ?exit@?$T_ARRAY@VTextureFormat@@@@QAEXXZ

// SYNTHETIC: SPEL 0x461a40
// ??0TextureFormats@@QAE@XZ
TextureFormats::TextureFormats()
    : T_ARRAY<TextureFormat>("m_txf_drv_info", "c_txf_drv_info", 100)
{
    ramp4 = -1;
    ramp8 = -1;
    alpha16 = -1;
    rgb16 = -1;
    last_found = 0;
    first_found = 0;
}

#define COUNT_MASK(mask, pos, bits) \
    { \
        unsigned long m = mask; \
        int n = 0; \
        while (!(m & 1)) { m >>= 1; n++; } \
        pos = n; \
        n = 0; \
        while (m & 1) { m >>= 1; n++; } \
        bits = n; \
    }

// FUNCTION: SPEL 0x461c00
long __stdcall texture_format_found(SurfaceDescription *d, void *context)
{
    TextureFormats *list = (TextureFormats *)context;
    int rb, gb, bb, ab, chosen, total, rp, gp, bp, ap;
    long i = list->get_new();
    if (i == -1)
        return 0;
    long last = list->last_found;
    if (last) {
        (*list)[i].previous = last;
        (*list)[list->last_found].next = i;
    }
    (*list)[i].description = *d;
    if (d->format.flags & 0x20) {
        trace("  TXFORMAT : texture format %d, 8bit palettized\n", i);
        (*list)[i].kind = 2;
        (*list)[i].bits = 8;
        list->ramp8 = i;
    } else if (d->format.flags & 8) {
        trace(" TXFORMAT : texture format %d, 4bit palettized\n", i);
        (*list)[i].kind = 1;
        (*list)[i].bits = 4;
        list->ramp4 = i;
    } else {
        if (d->format.bits != 16)
            trace("THIS IS NOT A 16 bit RGB PIXELFORMAT = (%d) bits\n", d->format.bits);
        COUNT_MASK(d->format.r, rp, rb)
        COUNT_MASK(d->format.g, gp, gb)
        COUNT_MASK(d->format.b, bp, bb)
        (*list)[i].r_pos = rp;
        (*list)[i].g_pos = gp;
        (*list)[i].b_pos = bp;
        (*list)[i].r_bits = rb;
        (*list)[i].g_bits = gb;
        (*list)[i].b_bits = bb;
        (*list)[i].r_shift = 8 - rb;
        (*list)[i].g_shift = 8 - gb;
        (*list)[i].b_shift = 8 - bb;
        if (d->format.flags & 1) {
            COUNT_MASK(d->format.a, ap, ab)
            (*list)[i].a_pos = ap;
            (*list)[i].a_bits = ab;
            (*list)[i].a_shift = 8 - ab;
            trace(" TXFORMAT : ALPHA texture format %d, rgba %d:%d:%d:%d (%d,%d,%d,%d) screen = %d:%d:%d (%d,%d,%d)\n",
                  i, rb, gb, bb, ab, rp, gp, bp, ap, r_bits, g_bits, b_bits, r_pos, g_pos, b_pos);
            (*list)[i].kind = 4;
            (*list)[i].bits = 16;
            list->alpha16 = i;
            return 1;
        }
        trace(" TXFORMAT : texture format %d, rgb %d:%d:%d (%d,%d,%d) screen = %d:%d:%d (%d,%d,%d)\n",
              i, rb, gb, bb, rp, gp, bp, r_bits, g_bits, b_bits, r_pos, g_pos, b_pos);
        (*list)[i].kind = 3;
        (*list)[i].bits = 16;
        total = rb + gb + bb;
        chosen = list->rgb16;
        int screen = r_bits + g_bits + b_bits;
        if (chosen == -1) {
            if (total <= screen) {
                trace("TXFORMAT : using this texture format for rgb\n");
                list->rgb16 = i;
            }
        } else {
            int best = (*list)[chosen].r_bits + (*list)[chosen].g_bits + (*list)[chosen].b_bits;
            if (total <= screen && r_pos == rp && g_pos == gp && b_pos == bp && screen - total <= screen - best) {
                trace("TXFORMAT : using this texture format for rgb\n");
                list->rgb16 = i;
            }
        }
    }
    if (!list->first_found)
        list->first_found = i;
    list->last_found = i;
    return 1;
}

// FUNCTION: SPEL 0x461ba0
void TextureFormats::find()
{
    trace("TXFORMAT : STARTING ENUM TEXTURE FORMATS\n");
    long result = d3_device_interface->lpVtbl->EnumTextureFormats(d3_device_interface, texture_format_found, this);
    if (result)
        fatal_error(" %s(%d) : D3DError EnumDevice : %s\n", "TXFORMAT.CPP", 194, d3d_error(result));
    trace("TXFORMAT : END ENUM TEXTURE FORMATS\n");
}

// SYNTHETIC: SPEL 0x462700
// ??0TextureFormats@@QAE@H@Z
TextureFormats::TextureFormats(int n)
    : T_ARRAY<TextureFormat>("m_txf_drv_info", "c_txf_drv_info", n)
{
    ramp4 = -1;
    ramp8 = -1;
    alpha16 = -1;
    rgb16 = -1;
    last_found = 0;
    first_found = 0;
}

// FUNCTION: SPEL 0x4628a0
void find_texture_formats()
{
    texture_formats.find();
}

// FUNCTION: SPEL 0x4628b0
PixelFormat *current_texture_format()
{
    return &texture_formats[texture_formats.current].description.format;
}

// FUNCTION: SPEL 0x462950
int current_texture_kind()
{
    return texture_formats[texture_formats.current].kind;
}

// FUNCTION: SPEL 0x4629f0
void select_texture_format(int kind)
{
    switch (kind) {
    case 1:
        texture_formats.current = texture_formats.ramp4;
        trace("TXF_4BPP_RAMP selected = %d\n", texture_formats.current);
        break;
    case 2:
        texture_formats.current = texture_formats.ramp8;
        trace("TXF_8BPP_RAMP selected = %d\n", texture_formats.current);
        break;
    case 3:
        texture_formats.current = texture_formats.rgb16;
        trace("TXF_16BPP_RGB selected = %d\n", texture_formats.current);
        break;
    case 4:
        texture_formats.current = texture_formats.alpha16;
        trace("TXF_16BPP_ALPHA selected = %d\n", texture_formats.current);
        break;
    default:
        fatal_error("%s[%d] : Illegal texture format type\n");
    }
}
