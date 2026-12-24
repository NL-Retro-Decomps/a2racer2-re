// rd_drmap.cpp: the list of waypoints.
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor. The file's name is not known; this one is ours.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

struct Vector {
    float x, y, z;
};
class c_waypoint {
public:
    int f00;                 // +0x00
    int trigger;             // +0x04
    Vector pos;              // +0x08
    int f14, f18, f1c, f20;  // +0x14
    int obstacle_count;      // +0x24
    int obstacles[10];       // +0x28
    c_waypoint();
    ~c_waypoint();
    int obstacle(int i);
    void add_obstacle(int object);
    void set(int a00, int trig, Vector p, int a14, int a20, int a1c, int a18);
};

// GLOBAL: SPEL 0x4e6628
T_ARRAY<c_waypoint> g_driver_map("g_driver_map", "c_waypoint");

// SYNTHETIC: SPEL 0x443930
// $E6
// SYNTHETIC: SPEL 0x443940
// $E1
// SYNTHETIC: SPEL 0x443a20
// $E5
// SYNTHETIC: SPEL 0x443a30
// $E4

// SYNTHETIC: SPEL 0x444400
// ?init@?$T_ARRAY@Vc_waypoint@@@@QAEXH@Z

// FUNCTION: SPEL 0x443ab0
void init_waypoints(int n)
{
    g_driver_map.init(n);
}

// FUNCTION: SPEL 0x443ac0
void exit_waypoints()
{
    g_driver_map.exit();
}

// FUNCTION: SPEL 0x443b40
int new_waypoint(int f0, int trigger, Vector pos, int f14, int f20, int f18, int f1c)
{
    int i = g_driver_map.get_new();
    g_driver_map.data[i].set(f0, trigger, pos, f14, f20, f1c, f18);
    return i;
}

// FUNCTION: SPEL 0x443c30
void free_waypoint(int i)
{
    g_driver_map.used[i] = 0;
}

// FUNCTION: SPEL 0x444210
c_waypoint::c_waypoint()
{
    f00 = -1;
    trigger = -1;
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    for (int i = 0; i < 10; i++)
        obstacles[i] = -1;
    obstacle_count = 0;
    f14 = -1;
    f18 = -1;
    f1c = -1;
    f20 = -1;
}

// FUNCTION: SPEL 0x444250
c_waypoint::~c_waypoint()
{
}

// FUNCTION: SPEL 0x444260
int c_waypoint::obstacle(int i)
{
    if (i < 0 || i > 10)
        fatal_error("%s(%d) - obstacle (%d) waypoint overflow (max %d)\n", "rd_drmap.cpp", 236, i, 10);
    return obstacles[i];
}

// FUNCTION: SPEL 0x4442a0
void c_waypoint::add_obstacle(int object)
{
    if (obstacle_count != 10) {
        trace("adding object: %d to list.\n", object);
        obstacles[obstacle_count] = object;
        obstacle_count++;
    }
}

// FUNCTION: SPEL 0x4443a0
void c_waypoint::set(int a00, int trig, Vector p, int a14, int a20, int a1c, int a18)
{
    pos = p;
    f00 = a00;
    trigger = trig;
    f18 = a18;
    f1c = a1c;
    f20 = a20;
    f14 = a14;
}
