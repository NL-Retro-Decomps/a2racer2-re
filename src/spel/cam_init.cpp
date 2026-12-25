// cam_init.cpp: sets up the cameras of the race. The file's name is not known; this one and the
// functions' names are ours.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include "spel.h"

#pragma auto_inline(off)

// The camera of cam_main.cpp and cameras.cpp, as far as it is used here.
class c_camera {
public:
    // FUNCTION: SPEL 0x4474f0
    void set_position(D3DVECTOR p);
    // FUNCTION: SPEL 0x4476f0
    void lock_position(int object, D3DVECTOR offset);
    // FUNCTION: SPEL 0x4477c0
    void unlock_position();
    // FUNCTION: SPEL 0x4477f0
    void lock_target(int object, D3DVECTOR offset);
    // FUNCTION: SPEL 0x447820
    D3DVECTOR get_target_offset();
    // FUNCTION: SPEL 0x447ab0
    void update();
    char pad00[0x70];
    int position_locked;     // +0x70
    char pad74[0xec];
};
// GLOBAL: SPEL 0x4e66a0
extern T_ARRAY<c_camera> cameras;
// GLOBAL: SPEL 0x4a7078
extern int camera_ids[10];
// FUNCTION: SPEL 0x4142b0
void change_active_camera(int camera);
// FUNCTION: SPEL 0x414b70
void set_view(int view);
// FUNCTION: SPEL 0x4286a0
int sndfx_play(int n);
// GLOBAL: SPEL 0x486640
extern int current_view;
// GLOBAL: SPEL 0x4a5c00
extern int temp_camera_object;
// FUNCTION: SPEL 0x446e30
int new_camera();

// FUNCTION: SPEL 0x414040
void init_temp_camera(int camera)
{
    if (camera < 0 || camera > 10)
        fatal_error("(init_temp_camera) illegal camera index(%d) max. (%d)\n", camera, 10);
    camera_ids[camera] = new_camera();
    cameras.data[camera_ids[camera]].lock_position(vehicles.data[temp_camera_object].d3d, D3DVECTOR(0.0f, 30.0f, -90.0f));
    cameras.data[camera_ids[camera]].lock_target(vehicles.data[temp_camera_object].d3d, D3DVECTOR(0.0f, 0.0f, 0.0f));
}

// FUNCTION: SPEL 0x414b60
int get_view()
{
    return current_view;
}
