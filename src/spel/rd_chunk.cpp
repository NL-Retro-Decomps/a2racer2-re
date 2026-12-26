// rd_chunk.cpp: the list of road chunks and what is worked out for each. The file is named by its
// __FILE__; the array's name and its type's are in the strings of its constructor, the names of the
// functions are ours.
// COMPILED WITH: /Ox /Ob2 /Gy
#include "rceng.h"

// Built without /Ob2: the initialisers call their parts.
#pragma auto_inline(off)

// FUNCTION: SPEL 0x45e450
Matrix multiply(const Matrix &a, const Matrix &b);
// FUNCTION: SPEL 0x4517b0
void vec_subtract(D3DVECTOR *to, const D3DVECTOR *a, const D3DVECTOR *b);
// FUNCTION: SPEL 0x450550
D3DVECTOR *vec_normalize(D3DVECTOR *v);

// GLOBAL: SPEL 0x4e65e0
ChunkArray chunks("g_chunks", "c_chunk");

// SYNTHETIC: SPEL 0x4427c0
// $E16
// SYNTHETIC: SPEL 0x4427d0
// $E13
// SYNTHETIC: SPEL 0x4428b0
// $E15
// SYNTHETIC: SPEL 0x4428c0
// $E14

// SYNTHETIC: SPEL 0x4437d0
// ?init@?$T_ARRAY@UChunk@@@@QAEXH@Z

// FUNCTION: SPEL 0x442940
void init_chunks(int n)
{
    chunks.init(n);
    init_planes(152);
}

// FUNCTION: SPEL 0x442960
void exit_chunks()
{
    chunks.exit();
    exit_planes();
}

// FUNCTION: SPEL 0x4429e0
int load_chunk(FILE *draw, FILE *data)
{
    int i = chunks.get_new();
    trace("loading chunk: %d\n", i);
    chunks[i].load(draw);
    chunks[i].load_planes(data);
    return i;
}

// FUNCTION: SPEL 0x442ac0
void free_chunk(int chunk)
{
    chunks.used[chunk] = 0;
}

// FUNCTION: SPEL 0x442ad0
Chunk::Chunk()
{
    loaded = 0;
    n_waypoints[0] = 0;
    n_waypoints[1] = 0;
    fe0 = 0;
}

// FUNCTION: SPEL 0x442af0
Chunk::~Chunk()
{
}

// FUNCTION: SPEL 0x442b00
void Chunk::load(FILE *file)
{
    int i;
    int n = 0;
    int waypoint = 0;
    fread(&pos.x, 4, 1, file);
    fread(&pos.y, 4, 1, file);
    fread(&pos.z, 4, 1, file);
    for (i = 0; i < 2; i++)
        fread(&trigger[i], 4, 1, file);
    fread(&fe0, 4, 1, file);
    for (i = 0; i < fe0; i++) {
        fread(&n, 4, 1, file);
        numbers[i] = n;
    }
    fread(&n_waypoints[0], 4, 1, file);
    if (n_waypoints[0] > 12)
        fatal_error("%s(%d) - chunk waypoint left overflow\n", "rd_chunk.cpp", 114, n_waypoints[0], 12);
    for (i = 0; i < n_waypoints[0]; i++) {
        fread(&waypoint, 4, 1, file);
        waypoints[0][i] = waypoint;
    }
    fread(&n_waypoints[1], 4, 1, file);
    if (n_waypoints[1] > 12)
        fatal_error("%s(%d) - chunk waypoint left overflow\n", "rd_chunk.cpp", 130, n_waypoints[1], 12);
    for (i = 0; i < n_waypoints[1]; i++) {
        fread(&waypoint, 4, 1, file);
        waypoints[1][i] = waypoint;
    }
    loaded = 1;
}

// The axes, from the next chunk's position.
// FUNCTION: SPEL 0x442cb0
void Chunk::set_axes(const D3DVECTOR &next)
{
    up = D3DVECTOR(0, 1, 0);
    forward = next - pos;
    forward = Normalize(forward);
    right = CrossProduct(up, forward);
    right = Normalize(right);
    up = CrossProduct(forward, right);
    up = Normalize(up);
    Matrix m = identity;
    m.m[0][0] = right[0];
    m.m[0][1] = right[1];
    m.m[0][2] = right[2];
    m.m[1][0] = up[0];
    m.m[1][1] = up[1];
    m.m[1][2] = up[2];
    m.m[2][0] = forward[0];
    m.m[2][1] = forward[1];
    m.m[2][2] = forward[2];
    plane = up.x * pos.x + up.y * pos.y + up.z * pos.z;
    axes = m;
}

// The height of the ground plane.
// FUNCTION: SPEL 0x442f00
float Chunk::height(float x, float z)
{
    return (plane - up.x * x - up.z * z) / up.y;
}

// Three times one number in each row; what for is not known.
// FUNCTION: SPEL 0x442f20
void Chunk::set_matrix(const D3DVECTOR &next)
{
    D3DVECTOR d;
    D3DVECTOR side;
    vec_subtract(&d, &next, &pos);
    d.y = 0;
    side.x = d.z;
    side.y = 0;
    side.z = -d.x;
    vec_normalize(&side);
    vec_normalize(&d);
    Matrix m = identity;
    m.m[0][0] = right.x;
    m.m[0][1] = right.x;
    m.m[0][2] = right.x;
    m.m[1][0] = up.y;
    m.m[1][1] = up.y;
    m.m[1][2] = up.y;
    m.m[2][0] = forward.z;
    m.m[2][1] = forward.z;
    m.m[2][2] = forward.z;
    axes = m;
}

// The angles of the road's direction, and the matrix that tilts what stands on it.
// FUNCTION: SPEL 0x442fe0
void Chunk::set_angles()
{
    D3DVECTOR f = forward;
    float square = (f.x * f.x) + (f.z * f.z);
    float length = sqrt(square);
    f.x = (f.x / length);
    f.z /= length;
    heading = (int)(((atan2(f.z, f.x) - pi * 0.5f) * angle_units) / two_pi);
    float x = forward.x;
    float y = forward.y;
    float z = forward.z;
    float level = sqrt((x * x) + (z * z));
    float pitch = atan2(y, level);
    float yaw = atan2(f.x, f.z);
    slope = (int)((pitch * angle_units) / two_pi);
    Matrix back, there, tilt;
    back = rotate_y(-yaw);
    there = rotate_y(yaw);
    tilt = rotate_x(pitch);
    matrix = identity;
    matrix = multiply(matrix, back);
    matrix = multiply(matrix, tilt);
    matrix = multiply(matrix, there);
}

// FUNCTION: SPEL 0x4431b0
void Chunk::load_planes(FILE *file)
{
    int n_road, n_land, n_extra, n_rail;
    int road[16];
    int land[24];
    int extra[12];
    int rail[12];
    int i;
    fread(&n_road, 4, 1, file);
    if (n_road > 16)
        fatal_error("%s(%d) - Too many road-planes (%d) of max (%d).\n", "rd_chunk.cpp", 355, n_road, 16);
    for (i = 0; i < n_road; i++)
        road[i] = new_plane(file);
    fread(&n_land, 4, 1, file);
    if (n_land > 24)
        fatal_error("%s(%d) - Too many land-planes (%d) of max (%d).\n", "rd_chunk.cpp", 370, n_land, 24);
    for (i = 0; i < n_land; i++)
        land[i] = new_plane(file);
    fread(&n_extra, 4, 1, file);
    if (n_extra > 12)
        fatal_error("%s(%d) - Too many extra-planes (%d) of max (%d).\n", "rd_chunk.cpp", 385, n_extra, 12);
    for (i = 0; i < n_extra; i++)
        extra[i] = new_plane(file);
    fread(&n_rail, 4, 1, file);
    if (n_rail > 12)
        fatal_error("%s(%d) - Too many rail-planes (%d) of max (%d).\n", "rd_chunk.cpp", 401, n_rail, 12);
    for (i = 0; i < n_rail; i++)
        rail[i] = new_plane(file);
    add_planes(road, n_road, land, n_land, extra, n_extra, rail, n_rail);
    g_planes.free_all();
}

// FUNCTION: SPEL 0x4433d0
void Chunk::add_planes(int *road, int n_road, int *land, int n_land, int *extra, int n_extra, int *rail, int n_rail)
{
    int i, j;
    first_b = current_road->count_b();
    for (i = 0; i < n_road; i++) {
        int index[4];
        int plane = road[i];
        for (j = 0; j < 4; j++) {
            LVertex v = g_planes[plane].v[j];
            index[j] = current_road->add_vertex_b(&v);
        }
        for (j = 0; j < 2; j++)
            current_road->add_triangle_b(index[g_planes[plane].index[j][0]], index[g_planes[plane].index[j][1]], index[g_planes[plane].index[j][2]]);
    }
    end_b = current_road->count_b();
    first_c = current_road->count_c();
    for (i = 0; i < n_land; i++) {
        int index[4];
        int plane = land[i];
        for (j = 0; j < 4; j++) {
            LVertex v = g_planes[plane].v[j];
            index[j] = current_road->add_vertex_c(&v);
        }
        for (j = 0; j < 2; j++)
            current_road->add_triangle_c(index[g_planes[plane].index[j][0]], index[g_planes[plane].index[j][1]], index[g_planes[plane].index[j][2]]);
    }
    end_c = current_road->count_c();
    first_a = current_road->count_a();
    for (i = 0; i < n_rail; i++) {
        int index[4];
        int plane = rail[i];
        for (j = 0; j < 4; j++) {
            LVertex v = g_planes[plane].v[j];
            index[j] = current_road->add_vertex_a(&v);
        }
        for (j = 0; j < 2; j++)
            current_road->add_triangle_a(index[g_planes[plane].index[j][0]], index[g_planes[plane].index[j][1]], index[g_planes[plane].index[j][2]]);
    }
    end_a = current_road->count_a();
    first_d = current_road->count_d();
    for (i = 0; i < n_extra; i++) {
        int index[4];
        int plane = extra[i];
        for (j = 0; j < 4; j++) {
            LVertex v = g_planes[plane].v[j];
            index[j] = current_road->add_vertex_d(&v);
        }
        for (j = 0; j < 2; j++)
            current_road->add_triangle_d(index[g_planes[plane].index[j][0]], index[g_planes[plane].index[j][1]], index[g_planes[plane].index[j][2]]);
    }
    end_d = current_road->count_d();
}

// FUNCTION: SPEL 0x4437c0
void Chunk::fn_4437c0(int a)
{
}
