// cam_main.cpp: the cameras. The file is named by its __FILE__. The m_ names are the game's own
// (its messages print them); the class, the other members and the methods are named by us.
// COMPILED WITH: /Ox /Ob2 /Gy
#include "spel.h"

// Built like the input library, without /Ob2.
#pragma auto_inline(off)

struct D3DMATRIX {
    float m[16];
    D3DMATRIX() {}
};

// 352 bytes each, at 0x4e66a0.
#pragma pack(push, 1)
class Camera {
public:
    Camera();
    ~Camera();
    void exit();
    // LIKELY inline: with these four written out in the constructor the compiler also takes in
    // T_ARRAY::exit, which the game calls.
    void clear_modes()
    {
        m_dampening = 0;
        m_position_lock = 0;
        m_target_lock = 0;
        m_follow = 0;
    }
    void set_position(D3DVECTOR p);
    void set_orientation(D3DMATRIX m);
    void enable_dampening(float factor);
    float get_dampening();
    void set_dampening(float factor);
    void disable_dampening();
    void lock_position(int object, D3DVECTOR offset);
    D3DVECTOR get_position_offset();
    void set_position_offset(D3DVECTOR offset);
    void unlock_position();
    void lock_target(int object, D3DVECTOR offset);
    D3DVECTOR get_target_offset();
    void set_target_offset(D3DVECTOR offset);
    void unlock_target();
    void follow(int object, D3DVECTOR offset);
    D3DVECTOR get_follow_offset();
    void set_follow_offset(D3DVECTOR offset);
    void unfollow();

    int f00;
    int f04;
    D3DVECTOR pos;                    // +0x08
    D3DMATRIX orientation;            // +0x14
    D3DVECTOR target;                 // +0x54
    D3DVECTOR up;                     // +0x60 LIKELY
    int m_dampening;                  // +0x6c
    int m_position_lock;              // +0x70
    int m_target_lock;                // +0x74
    int m_follow;                     // +0x78
    int f7c;
    int f80;
    float m_dampening_factor;         // +0x84 the name's end is ours
    D3DVECTOR last_pos;               // +0x88
    D3DVECTOR last_target;            // +0x94
    int position_object;              // +0xa0
    D3DVECTOR position_offset;        // +0xa4 in the object's frame
    int target_object;                // +0xb0
    D3DVECTOR target_offset;          // +0xb4
    int follow_object;                // +0xc0
    D3DVECTOR follow_offset;          // +0xc4
    int history;                      // +0xd0
    T_ARRAY<D3DVECTOR> positions;     // +0xd4 the followed object's last five
    T_ARRAY<D3DMATRIX> orientations;  // +0x11a
};
#pragma pack(pop)

// GLOBAL: SPEL 0x4e66e8
extern D3DVECTOR camera_log_pos;
// GLOBAL: SPEL 0x4e66f8
extern D3DVECTOR camera_origin;
// GLOBAL: SPEL 0x4e6708
extern D3DVECTOR camera_log_target;
// GLOBAL: SPEL 0x4e6714
extern int camera_log;

// GLOBAL: SPEL 0x4ea468
extern D3DMATRIX identity;

// FUNCTION: SPEL 0x446fa0
Camera::Camera() : positions("Follow positions", "D3DVECTOR"), orientations("Follow orientations", "D3DMATRIX")
{
    f00 = -1;
    f04 = -1;
    pos = camera_origin;
    orientation = identity;
    target = camera_origin;
    up = camera_origin;
    clear_modes();
    f7c = 1;
    f80 = 1;
    m_dampening_factor = 1.0f;
    last_pos = camera_origin;
    last_target = D3DVECTOR(0.0f, 0.0f, 1.0f);
    position_object = -1;
    position_offset = camera_origin;
    target_object = -1;
    target_offset = camera_origin;
    follow_object = -1;
    follow_offset = camera_origin;
    history = 0;
    positions.init(5);
    orientations.init(5);
    for (int i = 0; i < 5; i++) {
        positions.get_new();
        orientations.get_new();
    }
}

// FUNCTION: SPEL 0x447310
Camera::~Camera()
{
    exit();
}

// FUNCTION: SPEL 0x447430
void Camera::exit()
{
    positions.exit();
    orientations.exit();
}

// FUNCTION: SPEL 0x4474f0
void Camera::set_position(D3DVECTOR p)
{
    if (m_position_lock == 1 || m_follow == 1)
        fatal_error("%s(%d) : Cannot set position in current camera mode.\n\tMode flags:\n\t\tm_dampening      %d\n\t\tm_position_lock  %d\n\t\tm_target_lock    %d\n\t\tm_follow         %d\n", "cam_main.cpp", 170, m_dampening, m_position_lock, m_target_lock, m_follow);
    pos = p;
}

// FUNCTION: SPEL 0x447540
void Camera::set_orientation(D3DMATRIX m)
{
    if (m_position_lock == 1 || m_target_lock == 1 || m_follow == 1)
        fatal_error("%s(%d) : Cannot set orientation in current camera mode.\n\tMode flags:\n\t\tm_dampening      %d\n\t\tm_position_lock  %d\n\t\tm_target_lock    %d\n\t\tm_follow         %d\n", "cam_main.cpp", 199, m_dampening, m_position_lock, m_target_lock, m_follow);
    orientation = m;
}

// FUNCTION: SPEL 0x4475a0
void Camera::enable_dampening(float factor)
{
    m_dampening_factor = factor;
    if (camera_log == 1) {
        camera_log_pos = pos;
        camera_log_target = target;
    }
    last_pos = pos;
    last_target = target;
    m_dampening = 1;
    trace("CAMERA: This-pointer = %08X, Dampening enabled, factor = %f.\n", this, m_dampening_factor);
}

// FUNCTION: SPEL 0x447650
float Camera::get_dampening()
{
    if (!m_dampening)
        fatal_error("%s(%d) : Cannot get dampening factor in current camera mode.\n\tMode flags:\n\t\tm_dampening      %d\n\t\tm_position_lock  %d\n\t\tm_target_lock    %d\n\t\tm_follow         %d\n", "cam_main.cpp", 239, m_dampening, m_position_lock, m_target_lock, m_follow);
    return m_dampening_factor;
}

// FUNCTION: SPEL 0x447690
void Camera::set_dampening(float factor)
{
    if (!m_dampening)
        fatal_error("%s(%d) : Cannot set dampening factor in current camera mode.\n\tMode flags:\n\t\tm_dampening      %d\n\t\tm_position_lock  %d\n\t\tm_target_lock    %d\n\t\tm_follow         %d\n", "cam_main.cpp", 260, m_dampening, m_position_lock, m_target_lock, m_follow);
    m_dampening_factor = factor;
}

// FUNCTION: SPEL 0x4476d0
void Camera::disable_dampening()
{
    m_dampening = 0;
    m_dampening_factor = 1.0f;
}

// FUNCTION: SPEL 0x4476f0
void Camera::lock_position(int object, D3DVECTOR offset)
{
    position_object = object;
    position_offset = offset;
    m_position_lock = 1;
}

// FUNCTION: SPEL 0x447720
D3DVECTOR Camera::get_position_offset()
{
    if (!m_position_lock)
        fatal_error("%s(%d) : Cannot set position lock offset in current camera mode.\n\tMode flags:\n\t\tm_dampening      %d\n\t\tm_position_lock  %d\n\t\tm_target_lock    %d\n\t\tm_follow         %d\n", "cam_main.cpp", 294, m_dampening, m_position_lock, m_target_lock, m_follow);
    return position_offset;
}

// FUNCTION: SPEL 0x447770
void Camera::set_position_offset(D3DVECTOR offset)
{
    if (!m_position_lock)
        fatal_error("%s(%d) : Cannot set position lock offset in current camera mode.\n\tMode flags:\n\t\tm_dampening      %d\n\t\tm_position_lock  %d\n\t\tm_target_lock    %d\n\t\tm_follow         %d\n", "cam_main.cpp", 315, m_dampening, m_position_lock, m_target_lock, m_follow);
    position_offset = offset;
}

// FUNCTION: SPEL 0x4477c0
void Camera::unlock_position()
{
    m_position_lock = 0;
    position_object = -1;
    position_offset = camera_origin;
}

// FUNCTION: SPEL 0x4477f0
void Camera::lock_target(int object, D3DVECTOR offset)
{
    target_object = object;
    target_offset = offset;
    m_target_lock = 1;
}

// FUNCTION: SPEL 0x447820
D3DVECTOR Camera::get_target_offset()
{
    if (!m_target_lock)
        fatal_error("%s(%d) : Cannot get target lock offset in current camera mode.\n\tMode flags:\n\t\tm_dampening      %d\n\t\tm_position_lock  %d\n\t\tm_target_lock    %d\n\t\tm_follow         %d\n", "cam_main.cpp", 350, m_dampening, m_position_lock, m_target_lock, m_follow);
    return target_offset;
}

// FUNCTION: SPEL 0x447870
void Camera::set_target_offset(D3DVECTOR offset)
{
    if (!m_target_lock)
        fatal_error("%s(%d) : Cannot set target lock offset in current camera mode.\n\tMode flags:\n\t\tm_dampening      %d\n\t\tm_position_lock  %d\n\t\tm_target_lock    %d\n\t\tm_follow         %d\n", "cam_main.cpp", 371, m_dampening, m_position_lock, m_target_lock, m_follow);
    target_offset = offset;
}

// FUNCTION: SPEL 0x4478c0
void Camera::unlock_target()
{
    m_target_lock = 0;
    target_object = -1;
    target_offset = camera_origin;
}

// FUNCTION: SPEL 0x4478f0
void Camera::follow(int object, D3DVECTOR offset)
{
    if (m_position_lock == 1 || m_target_lock == 1)
        fatal_error("%s(%d) : Cannot set camera mode to follow in current camera mode.\n\tMode flags:\n\t\tm_dampening      %d\n\t\tm_position_lock  %d\n\t\tm_target_lock    %d\n\t\tm_follow         %d\n", "cam_main.cpp", 401, m_dampening, m_position_lock, m_target_lock, m_follow);
    follow_object = object;
    follow_offset = offset;
    history = 0;
    for (int i = 0; i < 5; i++) {
        positions[i] = d3d_objects[follow_object].pos;
        orientations[i] = *(D3DMATRIX *)d3d_objects[follow_object].matrix;
    }
    m_follow = 1;
}

// FUNCTION: SPEL 0x4479d0
D3DVECTOR Camera::get_follow_offset()
{
    if (!m_follow)
        fatal_error("%s(%d) : Cannot get follow offset in current camera mode.\n\tMode flags:\n\t\tm_dampening      %d\n\t\tm_position_lock  %d\n\t\tm_target_lock    %d\n\t\tm_follow         %d\n", "cam_main.cpp", 432, m_dampening, m_position_lock, m_target_lock, m_follow);
    return follow_offset;
}

// FUNCTION: SPEL 0x447a20
void Camera::set_follow_offset(D3DVECTOR offset)
{
    if (!m_follow)
        fatal_error("%s(%d) : Cannot set follow offset in current camera mode.\n\tMode flags:\n\t\tm_dampening      %d\n\t\tm_position_lock  %d\n\t\tm_target_lock    %d\n\t\tm_follow         %d\n", "cam_main.cpp", 453, m_dampening, m_position_lock, m_target_lock, m_follow);
    follow_offset = offset;
}

// FUNCTION: SPEL 0x447a70
void Camera::unfollow()
{
    m_follow = 0;
    follow_object = -1;
    follow_offset = camera_origin;
    history = 0;
}
