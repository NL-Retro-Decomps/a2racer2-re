// gfx_flag.cpp: draws the finish flag. The file is named by its __FILE__; the functions' names are ours.
// Its other functions are in gfx_anim.cpp.
#define D3DEV_INL "n:\\libraries\\a2racerii\\win3ddp\\versie_1\\include\\d3dev.inl"
#include "d3dev.h"

struct FlagVertex {
    D3DVECTOR pos;           // +0x00
    int reserved;            // +0x0c
    unsigned color;          // +0x10
    unsigned specular;       // +0x14
    float tu, tv;            // +0x18
};
// The camera of cam_main.cpp, as far as it is used here.
struct FlagMatrix {
    float m[3][4];
    D3DVECTOR pos;           // +0x30
    float w;
};
struct FlagCamera {
    char pad00[8];
    D3DVECTOR pos;           // +0x08
    FlagMatrix orientation;  // +0x14
    char pad54[0x10c];
};
// GLOBAL: SPEL 0x4e66a0
extern T_ARRAY<FlagCamera> cameras;
// GLOBAL: SPEL 0x4a7078
extern int camera_ids[10];
// GLOBAL: SPEL 0x4a70c8
extern int active_camera;
// GLOBAL: SPEL 0x4aa850
extern int anim_frames;
// GLOBAL: SPEL 0x4aa854
extern int anim_frame;
// GLOBAL: SPEL 0x4aa858
extern int anim_texture;
// GLOBAL: SPEL 0x4a7d88
extern int sfx_texture;
// GLOBAL: SPEL 0x4a7dd0
extern FlagVertex anim_vertices[10][34];
// The flag hangs before the camera.
// GLOBAL: SPEL 0x4a7d90
extern FlagMatrix flag_matrix;
// GLOBAL: SPEL 0x4d9ae4
extern int finish_flag_on;
// GLOBAL: SPEL 0x4d9a70
extern int lores;
// GLOBAL: SPEL 0x4d9adc
extern int texture_filter;
// GLOBAL: SPEL 0x4d9aac
extern int f_4d9aac;
// FUNCTION: SPEL 0x41ac00
void wave_flag();

class DeviceStates {
public:
    // FUNCTION: SPEL 0x41b250
    void set_filtering(int linear);
};

inline void use_material(int texture)
{
    material_ptr[current_material]->set_texture_index(texture);
}
inline void sharp_filter()
{
    int &filtering = *(int *)&d3_device.pad2a8[0xc];
    if (filtering != 0) {
        filtering = 0;
        long result = d3_device.device->SetRenderState(17, 1);
        if (result)
            fatal_error(" %s(%d) : *FILTERING* error setting light state <%s>\n", D3DEV_INL, 354, d3d_error(result));
        result = d3_device.device->SetRenderState(18, 1);
        if (result)
            fatal_error(" %s(%d) : *FILTERING* error setting light state <%s>\n", D3DEV_INL, 357, d3d_error(result));
    }
}
inline void set_zbuffer(int on)
{
    int &zbuffer = *(int *)&d3_device.pad298[4];
    if (zbuffer != on) {
        zbuffer = on;
        long result = d3_device.device->SetRenderState(7, on);
        if (result)
            fatal_error(" %s(%d) : *ZBUFFER* error setting render state <%s>\n", D3DEV_INL, 336, d3d_error(result));
    }
}

// Not matching yet.
// FUNCTION: SPEL 0x41aee0
void draw_finish_flag()
{
    if (finish_flag_on && anim_texture) {
        use_material(sfx_texture);
        d3_device.set_texture(sfx_texture);
        if (!lores) {
            d3_device.device->SetRenderState(27, 1);
            d3_device.device->SetRenderState(19, 5);
            d3_device.device->SetRenderState(20, 6);
        }
        if (texture_filter == 2 && f_4d9aac)
            sharp_filter();
        set_zbuffer(0);
        flag_matrix = cameras[camera_ids[active_camera]].orientation;
        D3DVECTOR pos = cameras[camera_ids[active_camera]].pos;
        flag_matrix.pos.x = pos.x;
        flag_matrix.pos.y = pos.y;
        flag_matrix.pos.z = pos.z;
        wave_flag();
        bool at_end = ++anim_frame >= anim_frames;
        if (at_end)
            anim_frame = 0;
        Matrix m = *(Matrix *)&flag_matrix;
        d3_device.set_world(m);
        for (int r = 0; r < 10; r++)
            if (d3_device.device->DrawPrimitive(5, 2, anim_vertices[r], 34, 1))
                fatal_error("%s (%d) DramPrimitive error\n", "C:\\work\\A2racII\\Game\\gfx_flag.cpp", 361);
        if (!lores)
            d3_device.device->SetRenderState(27, 0);
        if (texture_filter == 2 && f_4d9aac)
            ((DeviceStates *)&d3_device)->set_filtering(2);
        set_zbuffer(1);
    }
}
