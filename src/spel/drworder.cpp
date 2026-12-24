// drworder.cpp: the order in which the objects are drawn. The file is named by its __FILE__
// (DRWORDER.CPP, 0x463270).
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

struct draw_info_t {
    char pad00[12];
};

// GLOBAL: SPEL 0x4ea8e0
T_ARRAY<draw_info_t> draw_order("draw_order", "draw_info_t");

// SYNTHETIC: SPEL 0x462a90
// $E4
// SYNTHETIC: SPEL 0x462aa0
// $E1
// SYNTHETIC: SPEL 0x462b60
// $E3
// SYNTHETIC: SPEL 0x462b70
// $E2

// FUNCTION: SPEL 0x462bd0
void init_draw_order(int n)
{
    draw_order.init(n);
}

// FUNCTION: SPEL 0x462cd0
void exit_draw_order()
{
    draw_order.exit();
}

// FUNCTION: SPEL 0x462d30
void free_draw_order()
{
    draw_order.free_all();
}
