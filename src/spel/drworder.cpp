// COMPILED AS: DRWORDER.CPP
// drworder.cpp: the order in which the objects are drawn. The file is named by its __FILE__
// (DRWORDER.CPP, 0x463270).
// The names of the functions are ours; the array's and its type's are in the strings of its
// constructor.
// COMPILED WITH: /Ox /Ob2 /Gy
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>
#include "lib3d.h"

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

struct draw_info_t {
    int mesh;                // +0x00
    int order;               // +0x04
    const Matrix *matrix;    // +0x08
};
// 1 or -1, for the direction of the sort.
// GLOBAL: SPEL 0x49b01c
extern int sort_sign;

// GLOBAL: SPEL 0x4ea8e0
T_ARRAY<draw_info_t> draw_order("draw_order", "draw_info_t");

// SYNTHETIC: SPEL 0x462a90
// $E14
// SYNTHETIC: SPEL 0x462aa0
// $E11
// SYNTHETIC: SPEL 0x462b60
// $E13
// SYNTHETIC: SPEL 0x462b70
// $E12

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

// FUNCTION: SPEL 0x462d90
int add_draw_order(int mesh, int order)
{
    int i = draw_order.get_new();
    draw_order[i].mesh = mesh;
    draw_order[i].order = order;
    draw_order[i].matrix = &identity;
    return i;
}

// FUNCTION: SPEL 0x463000
int add_draw_order_matrix(int mesh, int order, const Matrix *matrix)
{
    int i = draw_order.get_new();
    draw_order[i].mesh = mesh;
    draw_order[i].order = order;
    draw_order[i].matrix = matrix;
    return i;
}

int by_depth(const void *a, const void *b);
int by_order(const void *a, const void *b);

// FUNCTION: SPEL 0x463270
void sort_draw_order(int method)
{
    switch (method) {
    case 1:
    case 3:
        draw_order.sort(by_depth);
        break;
    case 2:
    case 4:
        draw_order.sort(by_order);
        break;
    default:
        fatal_error("%s[%d] : unknown sort method [%d]\n", "DRWORDER.CPP", 83, method);
    }
}

// FUNCTION: SPEL 0x463390
int by_depth(const void *a, const void *b)
{
    const draw_info_t *p = (const draw_info_t *)a;
    const draw_info_t *q = (const draw_info_t *)b;
    int m = p->mesh;
    int n = q->mesh;
    float d = d3d_meshes.get_data(m, "DRWORDER.CPP", 94).depth;
    float e = d3d_meshes.get_data(n, "DRWORDER.CPP", 95).depth;
    if (d < e)
        return sort_sign;
    if (d > e)
        return -sort_sign;
    if (p->order < q->order)
        return sort_sign;
    if (p->order > q->order)
        return -sort_sign;
    return 0;
}

// FUNCTION: SPEL 0x463530
int by_order(const void *a, const void *b)
{
    const draw_info_t *p = (const draw_info_t *)a;
    const draw_info_t *q = (const draw_info_t *)b;
    int m = p->mesh;
    int n = q->mesh;
    if (p->order < q->order)
        return sort_sign;
    if (p->order > q->order)
        return -sort_sign;
    float d = d3d_meshes.get_data(m, "DRWORDER.CPP", 129).depth;
    float e = d3d_meshes.get_data(n, "DRWORDER.CPP", 130).depth;
    if (d < e)
        return sort_sign;
    if (d > e)
        return -sort_sign;
    return 0;
}
