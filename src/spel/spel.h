// spel.h: the types, globals and functions of spel.dat that src/spel/*.cpp share.
// Each address annotation names where the thing is in spel.dat:
//   // FUNCTION: SPEL 0xADDR   before a function (its definition is compared byte for byte;
//                              a prototype only tells the check where the function is)
//   // GLOBAL: SPEL 0xADDR     before a global variable
// The evidence for names and layouts is in docs/research/discoveries.md.
// The game was built with the checks of the arrays' [] left out, unlike the 3D and input libraries.
#define ARRAY_NO_CHECKS
#include <math.h>
#include <stdio.h>
#include <array.hpp>
#ifndef SPEL_H
#define SPEL_H

// The driving controls of a computer car: the second half of its AIRecord (+0x30). The
// method at 0x401200 is called with this = record + 0x30 (0x4093c3, 0x409428).
struct AIControl {
    int car_type;            // +0x00 (record +0x30) car type at spawn
    float steer;             // +0x04 (+0x34) -100..100
    float throttle;          // +0x08 (+0x38) 0..100
    float brake;             // +0x0c (+0x3c) 0..100
    int coast;               // +0x10 (+0x40) engine off
    int gear;                // +0x14 (+0x44)
    float drift_timer;       // +0x18 (+0x48)
    float drift_sum;         // +0x1c (+0x4c)
    float drift_start;       // +0x20 (+0x50)
    float f24;               // +0x24 (+0x54)
    int stopped;             // +0x28 (+0x58)
    int f2c;                 // +0x2c (+0x5c)

    // Everything back to 0 but the car type. The name is ours.
    // FUNCTION: SPEL 0x401200
    void reset();
};

// One computer-driven car's record: 15 of them at 0x4a55a0, 96 bytes each
// (discoveries.md "The record (15 x 96 bytes at 0x4a55a0)").
struct AIRecord {
    int object;              // +0x00 object index, -1 = free
    int state;               // +0x04
    int target;              // +0x08
    int laps;                // +0x0c
    float timer;             // +0x10
    float chunk_time;        // +0x14
    float reverse_timer;     // +0x18
    int waypoint;            // +0x1c
    int chunk;               // +0x20
    int prev_chunk;          // +0x24
    int finish_flags;        // +0x28
    float cop_speed_limit;   // +0x2c
    AIControl control;       // +0x30

    // A fresh state: no target, timers and laps cleared (called at 0x4093cf). The name is
    // ours.
    // FUNCTION: SPEL 0x403320
    void set_state(int s);

    // Frees the record (inline in ai_free_cop 0x4035b0). The name is ours.
    void clear()
    {
        object = -1;
        state = -1;
        target = -1;
        timer = 0;
        chunk_time = 0;
        laps = 0;
    }
};

// GLOBAL: SPEL 0x4a55a0
extern AIRecord ai_records[15];

// The three racers' slots, 88 bytes each (discoveries "results": +0 car, +4 time,
// +8 position, +0xc vehicle object, +0x10 finished).
struct RacerSlot {
    int car;                 // +0x00
    int time;                // +0x04
    int position;            // +0x08 0 = leading
    int object;              // +0x0c
    int finished;            // +0x10
    int f14;                 // +0x14 turned over at the marker of chunk 0 (0x42ae20)
    float values[8];         // +0x18 how worn each part is; GAME.INI writes them as VAL%d
    int parts[8];            // +0x38 the upgrades on its car, -1 for none (0x424e30)
};

// GLOBAL: SPEL 0x485b20
extern RacerSlot racer_slots[3];

// The AI instance records, 108 bytes each (discoveries "The AI instance records"): "AI_States"
// of type "t_ai_state", by its T_ARRAY's strings.
struct t_ai_state {
    int waypoint;            // +0x00 the waypoint it drives from (W0)
    int next_waypoint;       // +0x04 the one it drives to (W1)
    int state;               // +0x08 "ai_state" (0x408074): 1 after a stop trigger
    int f0c;                 // +0x0c 0 after a lane switch
    int f10;                 // +0x10 10 at first
    int lane;                // +0x14 the lane it drives in (cop_pursuit moves it down by one)
    float max_speed;         // +0x18 ai_max_speed_allowed
    float chosen_speed;      // +0x1c ai_chosen_speed
    int f20;                 // +0x20 15 at first
    int behaviour;           // +0x24 index into ai_behaviours
    char pad28[4];
    int f2c;                 // +0x2c 0: "No collision" (the ADAC handler's log)
    float f30;               // +0x30 how long f2c has been 1; cleared after 0.5 s
    int racer_state;         // +0x34 0 on its own, 1 follows the player, 2 has finished
    int wish;                // +0x38 passed to change_lane; 7 stands still
    int lanes;               // +0x3c the road's lanes by the last sign, 1..4 ("2-baans")
    int finish_armed;        // +0x40
    int cop;                 // +0x44 a police car's index into cop_states
    int old_sample;          // +0x48 before the siren
    int sample_loop;         // +0x4c passed to sndfx_play_object_sample
    float stuck_time;        // +0x50
    int f54;                 // +0x54
    int collisions;          // +0x58 -1: free again after 5 seconds
    float skill;             // +0x5c times the top speed, about 0.9 to 1.1 (0x406ae5)
    int progress;            // +0x60 chunks travelled
    int chunk;               // +0x64 the chunk it was on in the last frame
    int laps;                // +0x68
};

// GLOBAL: SPEL 0x4a5b40
extern T_ARRAY<t_ai_state> ai_instances;

// "AI Behaviors[16]", 44 bytes each, built by init_ai_states 0x405bc0 (discoveries "The
// behaviour table, by emulation").
struct t_ai_behavior {
    int look_ahead;          // +0x00 the target waypoint is this many further on
    float range;             // +0x04 the arrival test's factor (0x406e10)
    float brake_speed;       // +0x08 bh_brake_speed
    float turn;              // +0x0c the yaw rate's gain (0x406fd0)
    float acceleration;      // +0x10
    float preferred_speed;   // +0x14 bh_preferred_speed
    float deceleration;      // +0x18
    float f1c;               // +0x1c race_lane: the room a car behind must leave
    float f20;               // +0x20 adjust_speed: closer than this to the car ahead, brake
    float f24;               // +0x24 race_lane: the room a car ahead must leave
    float f28;               // +0x28 2 for all
};

// GLOBAL: SPEL 0x4a5b88
extern T_ARRAY<t_ai_behavior> ai_behaviours;

// The rubber band's parameters by difficulty and stage, the row repeated for each of the
// three racers (port/src/ai_car.c RUBBER).
struct RubberRow {
    float upper;             // lead above which the racer is slowed
    float lower;             // lead below which it is sped up
    float gain;
};

// GLOBAL: SPEL 0x482258
extern RubberRow rubber_band[2][7][3];

// [OPTIONS] difficulty (discoveries, 0x421e32).
// GLOBAL: SPEL 0x4d9ab0
extern int difficulty;

// The stage number (etappe).
// GLOBAL: SPEL 0x4d9a74
extern int etappe;

// The player's progress, chunks driven since the start.
// GLOBAL: SPEL 0x4d9e70
extern int player_progress;

// The debug trace: printf-style, to debug.txt when Raser.ini DEBUGON=1.
// FUNCTION: SPEL 0x464ca0
void trace(const char *fmt, ...);

// A cop's state (discoveries "the active cops live in a T_ARRAY").
struct t_cop {
    int state;               // +0x00
    int suspect;             // +0x04
    int target_lane;         // +0x08 the suspect's lane, written while ahead of it
    float f0c;               // +0x0c
    float timer;             // +0x10 pursuit timer
    float max_speed;         // +0x14 the limit it enforces
    float max_lanes;         // +0x18
    int object;              // +0x1c the police car, given to new_cop
};

// GLOBAL: SPEL 0x4a5238
extern T_ARRAY<t_cop> cop_states;

// Direct3D's vector with the DirectX 5 SDK's D3D_OVERLOADS helpers (D3DTYPES.H, D3DVEC.INL),
// written out here because VC 5.0 ships the DirectX 3 headers, which have no overloads. Only
// the members the matched code uses. LIKELY the game's: Magnitude(a - b), with operator-
// building its result through the three-float constructor, gives find_obstacle's (0x404600)
// code where plain float arithmetic does not.
struct D3DVECTOR {
    float x, y, z;
    D3DVECTOR() {}
    D3DVECTOR(float f) { x = y = z = f; }
    // FUNCTION: SPEL 0x407590
    D3DVECTOR(float _x, float _y, float _z)
    {
        x = _x;
        y = _y;
        z = _z;
    }
    const float &operator[](int i) const { return (&x)[i]; }
    float &operator[](int i) { return (&x)[i]; }
};

inline D3DVECTOR operator-(const D3DVECTOR &v1, const D3DVECTOR &v2)
{
    return D3DVECTOR(v1.x - v2.x, v1.y - v2.y, v1.z - v2.z);
}

inline D3DVECTOR operator-(const D3DVECTOR &v)
{
    return D3DVECTOR(-v.x, -v.y, -v.z);
}

inline D3DVECTOR operator+(const D3DVECTOR &v1, const D3DVECTOR &v2)
{
    return D3DVECTOR(v1.x + v2.x, v1.y + v2.y, v1.z + v2.z);
}

inline D3DVECTOR &operator+=(D3DVECTOR &v1, const D3DVECTOR &v2)
{
    v1.x += v2.x;
    v1.y += v2.y;
    v1.z += v2.z;
    return v1;
}

inline D3DVECTOR operator*(const D3DVECTOR &v, const float s)
{
    return D3DVECTOR(v.x * s, v.y * s, v.z * s);
}

// FUNCTION: SPEL 0x4181d0
inline D3DVECTOR operator/(const D3DVECTOR &v, const float s)
{
    return D3DVECTOR(v.x / s, v.y / s, v.z / s);
}

// FUNCTION: SPEL 0x4075b0
inline float SquareMagnitude(const D3DVECTOR &v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

inline float DotProduct(const D3DVECTOR &v1, const D3DVECTOR &v2)
{
    return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

inline D3DVECTOR CrossProduct(const D3DVECTOR &v1, const D3DVECTOR &v2)
{
    D3DVECTOR result;
    result[0] = v1[1] * v2[2] - v1[2] * v2[1];
    result[1] = v1[2] * v2[0] - v1[0] * v2[2];
    result[2] = v1[0] * v2[1] - v1[1] * v2[0];
    return result;
}

inline float Magnitude(const D3DVECTOR &v)
{
    return (float)sqrt(SquareMagnitude(v));
}

struct Matrix {
    Matrix() {}
    float m[4][4];
};

// The engine's runtime road chunk, 388 bytes (discoveries, the trigger dispatcher).
struct Chunk {
    int first_b;             // +0x00 its triangles in the road engine's four groups, from first to end
    int end_b;               // +0x04
    int first_c;             // +0x08
    int end_c;               // +0x0c
    int first_a;             // +0x10
    int end_a;               // +0x14
    int first_d;             // +0x18
    int end_d;               // +0x1c
    int loaded;              // +0x20
    D3DVECTOR pos;           // +0x24
    D3DVECTOR right;         // +0x30 the road's axes here
    D3DVECTOR up;            // +0x3c
    D3DVECTOR forward;       // +0x48
    int slope;               // +0x54 the angles of the last one, 0..4096
    int heading;             // +0x58
    Matrix axes;             // +0x5c the three axes as a matrix
    Matrix matrix;           // +0x9c turns what stands on a level road onto this one
    float plane;             // +0xdc up * a point = this
    int fe0;                 // +0xe0 the numbers at +0xf4
    int n_waypoints[2];      // +0xe4 waypoints on each carriageway
    int trigger[2];          // +0xec the .pmp trigger slots
    int numbers[12];         // +0xf4 not known what of
    int waypoints[2][12];    // +0x124 their numbers

    // FUNCTION: SPEL 0x442ad0
    Chunk();
    // FUNCTION: SPEL 0x442af0
    ~Chunk();
    // FUNCTION: SPEL 0x442b00
    void load(FILE *file);
    // FUNCTION: SPEL 0x442cb0
    void set_axes(const D3DVECTOR &next);
    // FUNCTION: SPEL 0x442f00
    float height(float x, float z);
    // FUNCTION: SPEL 0x442f20
    void set_matrix(const D3DVECTOR &next);
    // FUNCTION: SPEL 0x442fe0
    void set_angles();
    // FUNCTION: SPEL 0x4431b0
    void load_planes(FILE *file);
    // FUNCTION: SPEL 0x4433d0
    void add_planes(int *road, int n_road, int *land, int n_land, int *rail, int n_rail, int *extra, int n_extra);
    // FUNCTION: SPEL 0x4437c0
    void fn_4437c0(int a);
};

// g_chunks, by the strings of its constructor (0x4427d0).
typedef T_ARRAY<Chunk> ChunkArray;

// GLOBAL: SPEL 0x4e65e0
extern ChunkArray chunks;

// The last speed and lane signs behind the vehicle (discoveries "BACKTRACK_SPEED_TRIGGER").
// FUNCTION: SPEL 0x408080
void backtrack_speed_trigger(int object, int *speed, int *lane);

// Game.ini [OPTIONS] ai_model: 1 the old (Autobahn Raser I) AI, 0 the new; shipped 0
// (discoveries "Two AI models").
// GLOBAL: SPEL 0x4d9b10
extern int ai_model;

// The cop states' lookout and pursuit (discoveries, HANDLE_COP_AI). The names are ours.
// FUNCTION: SPEL 0x402a10
int cop_lookout(int object, int cop);
// FUNCTION: SPEL 0x402b40
int cop_pursuit(int object, int cop);

// The offence check: does the suspect break the cop's rules (side, lanes, speed)?
// 1 when it does (discoveries "the offence check 0x403130"). The name is ours.
// FUNCTION: SPEL 0x403130
int cop_offence(int object, int cop, int suspect);

// Moves the AI car's waypoint to the next lane on the left; 1 when it did (discoveries,
// "The switch retargets the waypoint"). The name is ours.
// FUNCTION: SPEL 0x406d90
int lane_left(int ai);

// Sets the game mode and starts its sequence (discoveries, 0x424d20). The name is ours.
// FUNCTION: SPEL 0x424d20
void set_game_mode(int mode);

// After a catch: gives the player's car an AI driver (discoveries, "a catch pulls the player
// over"). The name is ours.
// FUNCTION: SPEL 0x4258f0
void pull_over_player();

// change_lane (discoveries "Traffic lane choice and following").
// FUNCTION: SPEL 0x403660
void change_lane(int object, int lanes, int x);

// Gives the player's car back after a catch (discoveries, "a catch pulls the player over").
// FUNCTION: SPEL 0x425980
void release_player();

// Flashes the police light on the dashboard while a siren is on (discoveries, 0x40c860).
// FUNCTION: SPEL 0x40c860
void police_light_update();

// The old model's cop: called by HANDLE_COP_AI when ai_model is 0; not known yet.
// FUNCTION: SPEL 0x409060
void fn_409060(int object);
// FUNCTION: SPEL 0x40fba0
void fn_40fba0(int object);

// A row of the track table (Game.ini's track list, 137 bytes each; discoveries "the array
// base is 0x4D8E9C").
#pragma pack(push, 1)
struct Track {
    int city;                // +0x00 1 on the city stages
    char map[14];            // +0x04 LIKELY
    char pictures[4][14];    // +0x12
    char sky_small[14];      // +0x4a the sky's picture, 320 dots wide
    char sky[14];            // +0x58 and 640
    char pad66[31];
    int seconds;             // +0x85 LIKELY: the timer of the stage
};
#pragma pack(pop)

// GLOBAL: SPEL 0x4d8e9c
extern Track tracks[20];

// The player's car type, 0..6 (discoveries).
// GLOBAL: SPEL 0x4d9e2c
extern int player_car;

// The objects of the cops whose siren is on, -1 for a free entry; the radar shows them
// (discoveries, "the siren list 0x4a5ce0").
// GLOBAL: SPEL 0x4a5ce0
extern int siren_list[20];

// The police radio's "achter" line, as a pursuit starts (discoveries, session 12).
// FUNCTION: SPEL 0x4150f0
void radio_pursuit(int target);

// Is the object one of the AI records'? (ai_fsm.cpp)
// FUNCTION: SPEL 0x403630
int is_ai_object(int object);

// One step of a record's state machine (ai_fsm.cpp).
// FUNCTION: SPEL 0x403380
void ai_fsm_step(int idx);

// A runtime waypoint, 80 bytes (discoveries "the runtime waypoint"): its .dmp links.
struct Waypoint {
    int chunk;               // +0x00
    int trigger;             // +0x04 a trigger, like the chunk's (0x40803f)
    D3DVECTOR pos;           // +0x08
    int next;                // +0x14 L0: the same lane, next chunk
    int lane_up;             // +0x18 L2: lane + 1
    int lane_down;           // +0x1c L1: lane - 1
    int prev;                // +0x20 L3: the previous chunk
    int obstacle_count;      // +0x24 the objects on this waypoint
    int obstacles[10];       // +0x28
    // Bounds-checked read of obstacles[i] (rd_drmap.cpp: "obstacle (%d) waypoint overflow
    // (max %d)"). The name is ours.
    // FUNCTION: SPEL 0x444260
    int obstacle(int i);
    // FUNCTION: SPEL 0x4442a0
    void add_obstacle(int object);
    // FUNCTION: SPEL 0x4442d0
    void remove_obstacle(int object);
    // FUNCTION: SPEL 0x444210
    Waypoint();
    // FUNCTION: SPEL 0x444250
    ~Waypoint();
    // FUNCTION: SPEL 0x4443a0
    void set(int chunk_, int trigger_, D3DVECTOR p, int next_, int prev_, int lane_down_, int lane_up_);
};

// g_driver_map of c_waypoint, by the strings of its constructor.
typedef T_ARRAY<Waypoint> WaypointArray;

// GLOBAL: SPEL 0x4e6628
extern WaypointArray waypoints;

// What change_lane learns about one lane; the field names are the game's own (its trace at
// 0x403a84, discoveries "cop_lane").
struct t_lane_info {
    int m_dead_end;          // +0x00
    int m_dead_range;        // +0x04
    int m_front_obstacle;    // +0x08 vehicle, -1 none
    float m_front_range;     // +0x0c
    int m_front_status;      // +0x10
    int m_rear_obstacle;     // +0x14
    float m_rear_range;      // +0x18
    int m_rear_status;       // +0x1c
};

// The game mode, set by 0x424d20 (discoveries): 0 racing, 8 the police sequence, ...
// GLOBAL: SPEL 0x4d9a7c
extern int game_mode;

// The player's race position (0x408c00, discoveries "results").
// GLOBAL: SPEL 0x4d9e60
extern int player_position;

// Twice this is a cop's limit before the first speed sign; LIKELY the player car's top
// speed (discoveries "What trigger 8's \"2x default\" is").
// GLOBAL: SPEL 0x4d9e68
extern float player_top_speed;

// The player's object index.
// GLOBAL: SPEL 0x4d9e28
extern int player_object;

// A live vehicle: 160 bytes each in the array at 0x4e48e0 (discoveries "CARS.DAT A[29]").
struct Vehicle {
    int type;                // +0x00 "Object chunk = %d, type = %d" (0x442520)
    int f04;                 // +0x04 not 0: its waypoint is looked for on both carriageways
    int d3d;                 // +0x08 index into d3d_objects
    int ai;                  // +0x0c index into ai_instances
    int f10;                 // +0x10 the state of a static object (0x428d30)
    int sample;              // +0x14 the sample it plays, 0 for none
    int chunk;               // +0x18 the road chunk it is on
    int prev_chunk;          // +0x1c the chunk before the last move (0x442020)
    int waypoint;            // +0x20 its waypoint this frame (port/src/racers.c)
    int shadow;              // +0x24 the object that draws its shadow
    int side;                // +0x28 its carriageway, 1 or 0 (RESET_COP, discoveries)
    int visible;             // +0x2c "Car is invisible" (0x407802)
    char pad30[4];
    int on;                  // +0x34 "Car is off" (0x4077cc)
    int f38;                 // +0x38 set again 0.5 s after AIInstance f2c (cop_pursuit)
    int f3c;                 // +0x3c 1 sets AIInstance f2c (cop_pursuit)
    int always;              // +0x40 moves also when it is out of sight
    void (*tick)(int object);      // +0x44 called every frame
    void (*collision)(int object); // +0x48 called when it hits something
    int sub_objects[4];      // +0x4c the 3D objects that move with it
    int sub_object_count;    // +0x5c
    float inverse_mass;      // +0x60
    float inverse_inertia;   // +0x64
    float restitution;       // +0x68 0..1
    float lateral;           // +0x6c sideways velocity (the cop rules: |v_fwd| + |v_lat|)
    float f70;               // +0x70 vertical velocity
    float speed;             // +0x74 forward velocity
    float pitch_w;           // +0x78 the body's pitch rate (0x40ece0)
    float yaw_rate;          // +0x7c
    float roll_w;            // +0x80 the body's roll rate (0x40ebd0)
    D3DVECTOR force;         // +0x84
    float torque;            // +0x90
    int damage_frame;        // +0x94 the frame it was last damaged in
    int damage;              // +0x98 the mesh that is damaged
    int damage_mesh;         // +0x9c its own copy of it

    // Puts an upgrade on the car: the changes of a level and region of its mesh's damages.
    // FUNCTION: SPEL 0x43fc40
    void set_part(int region, int level);
    void init(int object, D3DVECTOR pos, D3DVECTOR angles, int anim, int frame, void (*on_tick)(int),
              void (*on_collision)(int), int f10_, int sample_);
    void draw();
    // FUNCTION: SPEL 0x43fbe0
    void set_sub_object(int i, int object);
    // FUNCTION: SPEL 0x43fbb0
    int sub_object(int i);
    void init_physics(D3DVECTOR velocity, float yaw_rate_, float mass, float e, float width, float length);
    void integrate(float dt, float t, int hit, int moved, const D3DVECTOR *v);
};

// dplib's T_ARRAY (c:\visual~1\dplib\array.hpp): the element pointer comes first.
// The rest of the layout is not known yet.
typedef T_ARRAY<Vehicle> VehicleArray;

// GLOBAL: SPEL 0x4e48e0
extern VehicleArray vehicles;

inline D3DVECTOR Normalize(const D3DVECTOR &v)
{
    return v / Magnitude(v);
}

// Row 2 of a 4x4 matrix (+0x20), returned by value: the forward vector of C3dObject::matrix.
// FUNCTION: SPEL 0x45e230
D3DVECTOR matrix_row2(const float *m);

// dplib's c_3dobject, 153 bytes each (the T_ARRAY "_d3d_objects" at 0x4ea9e0; its constructor
// names the type, discoveries "CARS.DAT A[29]"). 153 is not a multiple of 4: packed.
#pragma pack(push, 1)
#pragma pack(push, 1)
struct C3dObject {
    int type;                // +0x00 1 a mesh, 2 a frame of an animation
    int anim;                // +0x04
    int f08;                 // +0x08 the frame
    int effect;              // +0x0c a letter's index into letters (gfx_3dft.cpp)
    float matrix[16];        // +0x10 its orientation; row 2 (+0x30) is the forward vector
    D3DVECTOR pos;           // +0x50
    D3DVECTOR velocity;      // +0x5c
    D3DVECTOR spin;          // +0x68
    float pitch;             // +0x74 the body's pitch (0x40ece0)
    float yaw;               // +0x78 0..4096 = one turn
    float roll;              // +0x7c the body's roll (0x40ebd0)
    int pad80;
    char visible;            // +0x84
    char pad85[8];
    int mesh;                // +0x8d
    int (*tick)(int object); // +0x91 called every frame
    int f95;                 // +0x95 2 for the lights of objects

    // FUNCTION: SPEL 0x459360
    void update_lod();
    // FUNCTION: SPEL 0x459460
    void draw();
    void set_kind(int n) { f95 = n; }
};
#pragma pack(pop)
#pragma pack(pop)

typedef T_ARRAY<C3dObject> C3dObjectArray;

// GLOBAL: SPEL 0x4ea9e0
extern C3dObjectArray d3d_objects;

// The game's timer (tmg_main.cpp). The field at +0x0c is the last frame's time.
struct Timer {
    int hires;               // +0x00 QueryPerformanceFrequency's result
    float frequency;         // +0x04 ticks per second, 1000 without the high resolution timer
    float time;              // +0x08 seconds
    float frame_time;        // +0x0c the smoothed time of the last frame

    Timer();
    ~Timer();
    void init();
    void update();
    void reset();
    float get_time();
    // The frame time for the game's movement: 0.1 s when it is 0 or above a limit.
    // FUNCTION: SPEL 0x441cd0
    float get_dt();
};

// GLOBAL: SPEL 0x4e4970
extern Timer game_timer;

// LIKELY a fatal error: formats its arguments (vsprintf), logs "[%d] %s\n", shows a
// message box and stops the game.
// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);

// The angle from an object to a point, -2048..2048 (port/src/ai_car.h a2_ai_rel_angle).
// FUNCTION: SPEL 0x40fe90
int rel_angle(int object, const float *point);

// The ADAC (roadside assistance) car's state: 1 once it has stopped by the player.
// GLOBAL: SPEL 0x4a5cc8
extern int adac_state;

// The ADAC car's object index (discoveries, init at 0x40c4f0: vehicle 8, kind 5, handler
// 0x401000). The name is ours.
// GLOBAL: SPEL 0x4a5ccc
extern int adac_object;

// Removes the object from its waypoint's obstacle list (named by its own fatal-error string
// "(rceng_remove_object_in_waypoint_obstacle_list) illegal waypoint (%d) for object"; called
// by turn_off_adac 0x40c603). The name is the game's own.
// FUNCTION: SPEL 0x442520
void rceng_remove_object_in_waypoint_obstacle_list(int object);


// The ADAC car's AI handler, named by its own trace "Handling Adac AI." and handed to
// add_car by init_adac (0x40c4f0). Defined in unplaced.cpp. The name is the game's own.
// FUNCTION: SPEL 0x401000
int handle_adac_ai(int object);

// The mesh-damage collision handler, named by its own trace "\nEntering ->
// mesh_damage_collision_func(%d).\n"; handed to add_car by init_adac and the traffic
// spawners. The name is the game's own.
// FUNCTION: SPEL 0x427ad0
int mesh_damage_collision_func(int object);

// Brings a chunk index back onto the track (the chunk count is 0x4e65e4): takes one count
// off if it is too large and reflects it if it is negative. The name is ours.
// FUNCTION: SPEL 0x4426e0
int wrap_chunk(int chunk);

// The waypoint number of the `lane`-th entry of `chunk`'s `side` list, clamped to the last
// (discoveries, "0x442150(chunk, lane, side)"). The name is ours.
// FUNCTION: SPEL 0x442150
int waypoint_at(int chunk, int lane, int side);

// Gives object an AI driver with a behaviour, starting it at a waypoint (discoveries, "it
// creates its AI with 0x406800"); the last parameter is passed by every caller but never
// read. The name is ours.
// FUNCTION: SPEL 0x406800
void add_ai(int object, int behavior, int waypoint, int lane);

// The vehicle constructor, named by its own error "(add_car) tryimg to add an invalid car
// type (%d) max. (%d)\n". It builds a car of `cartype` on chunk/lane/side/dir with an AI
// handler and a collision handler and returns the new object index. The name is the game's
// own.
// FUNCTION: SPEL 0x410bc0
int add_car(int cartype, int chunk, int lane, int side, int dir,
            int (*handler)(int), int (*collision)(int), int kind);

// Set to 1 by the race's game state 0 and cleared by state 4 (discoveries, 0x424d68 /
// 0x424da6): LIKELY "the race is running".
// GLOBAL: SPEL 0x4d9a9c
extern int race_running;

// Cleared with race_running by state 4 (0x424da6); not known yet.
// GLOBAL: SPEL 0x4d9a78
extern int flag_4d9a78;

// HANDLE_TRAFFIC_AI, named by its own trace lines (discoveries).
// FUNCTION: SPEL 0x40b770
int handle_traffic_ai(int object);

// handle_basic_ai, named by the trace line before its calls.
// FUNCTION: SPEL 0x4076b0
int handle_basic_ai(int object);

// sndfx_play_object_sample(obj, loop), named by the trace line before its calls.
// FUNCTION: SPEL 0x428bc0
int sndfx_play_object_sample(int object, int loop);

// The clock the game's timers and flashers read; its IAT slot is 0x4fd408 (discoveries,
// "The game timers, and the HUD in modes 3, 6 and 8"). The declaration is ours.
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);

// Stamps an animation frame into one of the 16 texture slots (discoveries, "0x42ae90 is
// blit_anim_frame_to_texture(slot, frame)"); does nothing without Game.ini texturecopy.
// FUNCTION: SPEL 0x42ae90
void blit_anim_frame_to_texture(int slot, int frame);

// Slot 15's flasher's three globals (discoveries, "Slots 14 and 15 are GetTickCount
// flashers", slot 15 LIKELY the ADAC light): the enable, which nothing in the game writes,
// the frame it alternates and the tick of the last blit. The names are ours.
// GLOBAL: SPEL 0x4a5cd0
extern int adac_light_enable;
// GLOBAL: SPEL 0x4a5cd4
extern int adac_light_frame;
// GLOBAL: SPEL 0x4a5cd8
extern int adac_light_last;

// Slot 15's GetTickCount flasher (discoveries: 0x40c860 and 0x40c4a0).
// FUNCTION: SPEL 0x40c4a0
void fn_40c4a0();

// Called first by the ADAC handler; not known yet.
// FUNCTION: SPEL 0x4084b0
void check_collision(int object);

// Returns a float the ADAC handler stores as the car's height (c_3dobject +0x54).
// FUNCTION: SPEL 0x40ede0
float fn_40ede0(int object);

// A police car's light on or off; it also swaps its sample to psirene1.wav (discoveries).
// FUNCTION: SPEL 0x40c640
void siren(int object, int on);

// "Faces along the road" (discoveries, the cop rules): 0 when the object does not.
// FUNCTION: SPEL 0x410a10
int faces_road(int object);

// The lane of the object's waypoint it drives with, -1 when it drives against it
// (discoveries, the cop rules).
// FUNCTION: SPEL 0x40a100
int waypoint_lane(int object, int waypoint);

// The distance from one chunk to another, signed (discoveries, 0x409540).
// FUNCTION: SPEL 0x442700
int chunk_distance(int from, int to);

// A lane of `side` (0 or 1) in chunk's road, clamped to the lanes there; the name is the
// game's own (its error message "(rceng_get_valid_lane) illegal side: %d").
// FUNCTION: SPEL 0x442730
int rceng_get_valid_lane(int chunk, int side, int lane);

// FUNCTION: SPEL 0x402520
void waypoint_side(int chunk, int waypoint, int *side, int *index);

// The police radio's "opgev" (give up) line (discoveries, session 12).
// FUNCTION: SPEL 0x415170
void radio_give_up(int object);

// Called by ai_drive for the record or the object; not known yet.
// FUNCTION: SPEL 0x40ff90
void fn_40ff90(int idx);
// FUNCTION: SPEL 0x410280
void fn_410280(int idx);
// FUNCTION: SPEL 0x40ebd0
void fn_40ebd0(int object);
// FUNCTION: SPEL 0x40ece0
void fn_40ece0(int object);
// FUNCTION: SPEL 0x40ee80
void fn_40ee80(int object);

// The chunks of the road.
// GLOBAL: SPEL 0x4e5d30
extern int chunk_count;

// Finds the closest waypoint to an object on a given side (discoveries, "finds the nearest
// waypoint and lane"). Returns the waypoint index. The name is ours.
// FUNCTION: SPEL 0x443da0
int find_closest_waypoint(int object, int side);

// Reads a trigger for an AI: its speed or its lanes (discoveries "the AI trigger routine
// 0x407ba0"). The name is ours.
// FUNCTION: SPEL 0x407ba0
void ai_trigger(int ai, int side, int trigger);

// 0: a stop trigger stops the traffic (0x407c15). The name is ours.
// GLOBAL: SPEL 0x48c484
extern int ignore_stop;

// Chosen for the search's direction in BACKTRACK_SPEED_TRIGGER (0x4080e6): LIKELY the stage is
// driven the other way.
// GLOBAL: SPEL 0x4d9ac4
extern int reversed;

// "FRAME: %06d."
// GLOBAL: SPEL 0x4d9ab8
extern int frame;

// The bearing of a point from an object, 0..4096 (0 = dead ahead, 2048 = behind). The x
// distance is kept 0.1 away from 0 so the division cannot blow up. The name is ours
// (port/src/ai_car.c a2_ai_bearing).
// FUNCTION: SPEL 0x401690
int bearing(int object, const float *point);

// Copies the three numbers at +0x08..+0x0f of a runtime waypoint to out and returns 1;
// the name is ours.
// FUNCTION: SPEL 0x40c350
int get_waypoint_pos(int waypoint, float *out);

// State 0/1/3 handler: drive the road (ai_path.cpp; discoveries, the state table). The
// name is ours.
// FUNCTION: SPEL 0x409d10
void ai_state_drive(int rec_idx);

// State 9 handler: engine off and steering eased out. The name is ours.
// FUNCTION: SPEL 0x409ed0
void ai_state_9(int rec_idx);

// Copies the waypoint's obstacle list to out (ending it with -1) and returns its count.
// The name is ours.
// FUNCTION: SPEL 0x40c3a0
int waypoint_obstacles(int waypoint, int *out);

// The obstacle list 0x409c10 copies a waypoint's list to (discoveries, the runtime scan);
// 12 ints end where the mapper table starts at 0x4a5c08. The name and the size are ours.
// GLOBAL: SPEL 0x4a5bd8
extern int obstacle_list[12];

// A world mapper slot, 0x18 bytes: 8 of them at 0x4a5c08, ending where adac_state starts
// (discoveries, "the world mapper protocol": init_world_mapper 0x40be70 registers the
// object and its chunk in a free slot, release_mapper 0x40bf20 clears it). The names are
// ours.
struct MapperSlot {
    int object;              // +0x00 the object registered in the slot, -1 when free
    int chunk;               // +0x04 the object's chunk at registration
    int waypoint;            // +0x08 the waypoint the mapper follows (what ScanPath starts from)
    int f0c;                 // +0x0c -1 after release_mapper, not written by init_world_mapper
    int f10;                 // +0x10 1 after init_world_mapper, 0 after release_mapper
    int f14;                 // +0x14 1 after init_world_mapper, 0 after release_mapper
};

// GLOBAL: SPEL 0x4a5c08
extern MapperSlot mapper_slots[8];

// The position parts of an object's d3d object; each call reads vehicles[object].d3d
// again, as the game's code does. The names are ours.
inline float pos_x(int object) { return d3d_objects[vehicles[object].d3d].pos.x; }
inline float pos_y(int object) { return d3d_objects[vehicles[object].d3d].pos.y; }
inline float pos_z(int object) { return d3d_objects[vehicles[object].d3d].pos.z; }
// The road-driving states' parts, defined in unplaced.cpp.
// FUNCTION: SPEL 0x401230
void CalculateStearing(int idx, const float *point);
// FUNCTION: SPEL 0x4012c0
void ai_speed_control(int idx, const float *point);
// FUNCTION: SPEL 0x4013c0
void ai_drive(int idx, const float *point);

// Registers an object in the world mapper (ai_wmap.cpp) and returns its slot (0..7): -2 when it
// already has one, -1 when none is free. Only the object is used; the callers also pass a
// waypoint (-1 in the driving states) and 1, 5, 3. The name is ours.
// FUNCTION: SPEL 0x40be70
int init_world_mapper(int object, int p1, int waypoint, int p2, int p3);

// The waypoint the mapper slot follows (what ScanPath starts from). The name is ours.
// FUNCTION: SPEL 0x40bf70
int mapper_waypoint(int mapper);

// Clears a mapper slot and returns 1 (0 when the index is out of range; the callers ignore
// it). The name is ours.
// FUNCTION: SPEL 0x40bf20
int release_mapper(int mapper);


// A waypoint's index in its chunk's lists, -1 when it is not there (ai_wmap.cpp). The name is
// ours.
// FUNCTION: SPEL 0x40c440
int chunk_waypoint_index(int chunk, int waypoint);

// The number of waypoints on each carriageway of a chunk record (ai_wmap.cpp). The name is
// ours.
// FUNCTION: SPEL 0x40c400
int chunk_waypoint_counts(int chunk, int *side0, int *side1);

// A link of the waypoint in the mapper's road: direction 0 = lane + 1, 1 = straight on, 2 =
// lane - 1, 3 = back; negative when there is none (discoveries, "ScanPath"). The name is ours.
// FUNCTION: SPEL 0x40bf90
int mapper_link(int mapper, int waypoint, int direction);

// The road's chunks in driving order: the number of the chunk record of each. The name is ours.
// GLOBAL: SPEL 0x4e5d2c
extern int *chunk_map;

// The depth-first path search (discoveries, "ScanPath": five waypoints deep, returning the
// first waypoint of the path, near = the second and far = the fourth). The name is the
// game's own (its error message "Illegal waypoint %d. Function ScanPath: %d").
// FUNCTION: SPEL 0x409670
int ScanPath(int rec, int mapper, int depth, int waypoint, float *near_pt, float *far_pt);

// Is chunk a ahead of chunk b, the short way round (ai_main.cpp)? The name is ours.
// FUNCTION: SPEL 0x407660
int chunk_after(int a, int b);

// Frees a record and its place in the siren list (ai_fsm.cpp). The name is ours.
// FUNCTION: SPEL 0x4035b0
void ai_free_cop(int idx);

// State 2 handler: cut in front of the player (discoveries, the state table). The name is
// ours.
// FUNCTION: SPEL 0x409e00
void ai_state_cut_in(int rec_idx);
// State 10 handler: unstick, reverse for a second (discoveries, the state table). The name
// is ours.
// FUNCTION: SPEL 0x40a190
void ai_state_unstick(int rec_idx);
// State 11 handler: far ahead of the player, the speed pinned to 16.666 (discoveries, the
// state table). The name is ours.
// FUNCTION: SPEL 0x40a290
void ai_state_pinned(int rec_idx);

// State 4 handler: the cop is ahead of its target (discoveries, the state table). The name
// is ours.
// FUNCTION: SPEL 0x409f60
void ai_state_cop_ahead(int rec_idx);

// State 5 handler: the arrested car ("caught", discoveries, the state table). The name is
// ours.
// FUNCTION: SPEL 0x40a390
void ai_state_caught(int rec_idx);

// State 6 handler: stand still, the velocities zeroed (discoveries, the state table).
// The name is ours.
// FUNCTION: SPEL 0x40a480
void ai_state_6(int rec_idx);

// State 7 handler: stand still, the velocities and the throttle/brake zeroed (discoveries,
// the state table). The name is ours.
// FUNCTION: SPEL 0x40a610
void ai_state_7(int rec_idx);

// State 8 handler: coast down (discoveries, the state table). The name is ours.
// FUNCTION: SPEL 0x40a4f0
void ai_state_coast_down(int rec_idx);

// State 14 handler: the path-follow variant that brakes when it is ahead of the target's
// chunk and faster (discoveries, the state table). The name is ours.
// FUNCTION: SPEL 0x40aab0
void ai_state_14(int rec_idx);

// State 15 handler: the chase gives up: engine off, drives the road (discoveries, the state
// table). The name is ours.
// FUNCTION: SPEL 0x40a9d0
void ai_state_15(int rec_idx);

// State 16 handler: state 14's variant whose chunk clock restarts only while the target
// stands still or reverses. The name is ours.
// FUNCTION: SPEL 0x40a6a0
void ai_state_16(int rec_idx);

// State 17 handler: the target behind: drives at 10 for 3 s then stops (discoveries, the
// state table). The name is ours.
// FUNCTION: SPEL 0x40a8a0
void ai_state_17(int rec_idx);

// One record of the 16 x 238-byte vehicle table at 0x484b18 (discoveries, "AI vehicle
// table"): the anim name and the anim id the game fills in at load. The name is ours.
#pragma pack(push, 1)
struct CarRecord {
    char name[14];            // +0x00 the anim name, e.g. "RACER_1_ANIM"
    int anim;                 // +0x0e the anim id, filled by init_game_cars 0x410b60
    float field[55];          // the rest of the handling record
};
#pragma pack(pop)

// GLOBAL: SPEL 0x484b18
extern CarRecord car_table[16];

// The in-memory CARS.DAT table: each car's tuning data as 31 floats (124 bytes), the
// "31-float block A" of the discoveries ("CARS.DAT fully decoded"). A[12..17] are the stock
// per-gear ceilings in m/s and A[18..23] the upgraded ones; fn_410b00 reads A[16] (the stock
// 5th) or A[23] (the upgraded 6th). The field indexing and the name are ours; the layout is
// the game's (4 bytes per field, 124-byte stride).
struct CarTweak {
    float field[31];          // A[0..30], +0x00..+0x78
};

// GLOBAL: SPEL 0x4a5ee0
extern CarTweak car_tweaks[16];

// CARS.DAT's block B, the suspension, 24 bytes per car, right before the block above. The fields'
// names are the game's own, from the strings of its menu; the struct's is ours.
struct SuspensionTweak {
    float roll_damping;      // +0x00 "Rolhoek demping"
    float roll_factor;       // +0x04 "Rolhoek factor"
    float pitch_damping;     // +0x08 "Pitchhoek demping"
    float pitch_factor;      // +0x0c "Pitchhoek factor"
    float height_damping;    // +0x10 "Hoogte demping"
    float height_factor;     // +0x14 "Hoogte factor"
};
// GLOBAL: SPEL 0x4a5df0
extern SuspensionTweak suspension_tweaks[10];

// The player's bought upgrades (Game.ini [PLAYER], discoveries "The upgrade shop"): motor and
// gearbox (versnellingsbak). The names are ours.
// GLOBAL: SPEL 0x4d9ec0
extern int motor_upgrade;
// GLOBAL: SPEL 0x4d9ed0
extern int gearbox_upgrade;

// The anim name table's lookup, named by its own fatal-error string. The name is the game's
// own.
// FUNCTION: SPEL 0x42b310
int get_anim_name_index(const char *name);

// The player's car init, named by its own fatal-error string. The name is the game's own.
// FUNCTION: SPEL 0x4256a0
void init_player_car();

// The remaining inits init_game_cars calls; not known yet. The names are ours.
// FUNCTION: SPEL 0x40ca70
void fn_40ca70();
// FUNCTION: SPEL 0x411170
void fn_411170();
// FUNCTION: SPEL 0x4093b0
void fn_4093b0();
// FUNCTION: SPEL 0x40c8b0
void fn_40c8b0();
// FUNCTION: SPEL 0x40c4f0
void fn_40c4f0();

#endif
