// obj_list.cpp: the list of vehicles and other moving objects.
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor. The file's name is not known; this one is ours.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
// The game leaves out the checks of [].
#define ARRAY_NO_CHECKS
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

class c_obj_main {
public:
    c_obj_main();
    ~c_obj_main();
    char pad00[8];
    int d3d;                 // +0x08 index into the 3D objects
    char pad0c[0x94];
};

#pragma pack(push, 1)
struct Object3D {
    char pad00[0x84];
    char visible;            // +0x84
    char pad85[0x14];
};
#pragma pack(pop)
typedef T_ARRAY<Object3D> Object3DArray;
// GLOBAL: SPEL 0x4ea9e0
extern Object3DArray d3d_objects;
// FUNCTION: SPEL 0x457060
void free_object3d(int i);

// GLOBAL: SPEL 0x4e48e0
T_ARRAY<c_obj_main> main_objects("main_objects", "c_obj_main");

// SYNTHETIC: SPEL 0x43f560
// $E6
// SYNTHETIC: SPEL 0x43f570
// $E1
// SYNTHETIC: SPEL 0x43f650
// $E5
// SYNTHETIC: SPEL 0x43f660
// $E4

// SYNTHETIC: SPEL 0x441780
// ?init@?$T_ARRAY@Vc_obj_main@@@@QAEXH@Z

// FUNCTION: SPEL 0x43f6e0
void init_main_objects(int n)
{
    main_objects.init(n);
}

// FUNCTION: SPEL 0x43f6f0
void exit_main_objects()
{
    main_objects.exit();
}

// FUNCTION: SPEL 0x43f950
void free_object(int i)
{
    int d3d = main_objects[i].d3d;
    main_objects.used[i] = 0;
    d3d_objects[d3d].visible = 0;
    free_object3d(d3d);
}
