// cameras.cpp: the list of cameras (class Camera of cam_main.cpp).
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor. The file's name is not known; this one is ours.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
// The game leaves out the checks of [].
#define ARRAY_NO_CHECKS
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

class c_camera {
public:
    c_camera();
    ~c_camera();
    // FUNCTION: SPEL 0x447420
    void start();
    // FUNCTION: SPEL 0x447ab0
    void update();
    char pad00[0x160];
};

// GLOBAL: SPEL 0x4e6714
extern int camera_log;

// GLOBAL: SPEL 0x4e66a0
T_ARRAY<c_camera> cameras("cameras", "c_camera");

// SYNTHETIC: SPEL 0x446b70
// $E6
// SYNTHETIC: SPEL 0x446b80
// $E1
// SYNTHETIC: SPEL 0x446c60
// $E5
// SYNTHETIC: SPEL 0x446c70
// $E4

// SYNTHETIC: SPEL 0x4484e0
// ?init@?$T_ARRAY@Vc_camera@@@@QAEXH@Z

// FUNCTION: SPEL 0x446d80
void init_cameras(int n)
{
    trace("Initing T_ARRAY for cameras.\n");
    cameras.init(n);
    trace("CAMERA: %d cameras inited.\n", n);
}

// FUNCTION: SPEL 0x446db0
void exit_cameras()
{
    cameras.exit();
}

// FUNCTION: SPEL 0x446e30
int new_camera()
{
    int i = cameras.get_new();
    cameras[i].start();
    trace("Camera %d added. This-pointer = %08X.\n", i, &cameras[i]);
    return i;
}

// FUNCTION: SPEL 0x446f00
void free_camera(int i)
{
    cameras.used[i] = 0;
}

// FUNCTION: SPEL 0x446f10
void update_cameras()
{
    for (int i = 0; i < cameras.count; i++)
        if (cameras.get_used(i) == 1)
            cameras[i].update();
}

// FUNCTION: SPEL 0x446f80
void camera_log_on()
{
    camera_log = 1;
}

// FUNCTION: SPEL 0x446f90
void camera_log_off()
{
    camera_log = 0;
}

// FUNCTION: SPEL 0x447420
void c_camera::start()
{
}

struct ZeroVector {
    float x, y, z;
    ZeroVector() { x = 0; y = 0; z = 0; }
};
// SYNTHETIC: SPEL 0x446cf0
// $E9
// SYNTHETIC: SPEL 0x446d00
// $E8
// GLOBAL: SPEL 0x4e66e8
ZeroVector camera_log_pos;
// SYNTHETIC: SPEL 0x446d20
// $E12
// SYNTHETIC: SPEL 0x446d30
// $E11
// GLOBAL: SPEL 0x4e6708
ZeroVector camera_log_target;
// SYNTHETIC: SPEL 0x446d50
// $E15
// SYNTHETIC: SPEL 0x446d60
// $E14
// GLOBAL: SPEL 0x4e66f8
ZeroVector camera_origin;
