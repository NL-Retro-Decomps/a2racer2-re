// rd_main.cpp: the road engine's object: the road in four groups of triangles, its loading, drawing
// and lighting. The file is named by its __FILE__; "m_chunks" is the game's name, the others are ours.
// COMPILED WITH: /Ox /Ob2 /Gy
#include "rceng.h"
#include "d3dev.h"

#pragma auto_inline(off)

// GLOBAL: SPEL 0x4eab9c
extern float texel_u;
// GLOBAL: SPEL 0x4eaba0
extern float texel_v;
// FUNCTION: SPEL 0x443c40
void load_waypoints(const char *name);
// FUNCTION: SPEL 0x44c2f0
void load_rails(const char *name);
// FUNCTION: SPEL 0x464c80
void set_4eac10(int a, int b);
// FUNCTION: SPEL 0x43f770
int add_object(D3DVECTOR pos, D3DVECTOR rotation, int anim, int a, void *object, void *collision, int d, int e);
// FUNCTION: SPEL 0x43f8a0
void init_physics(int object, D3DVECTOR velocity, float yaw_rate, float mass, float e, float width, float length);
// FUNCTION: SPEL 0x40c920
void fn_40c920(int object);
// FUNCTION: SPEL 0x445cf0
int calc_start_and_end_chunk(int start, int n, int *from, int *to, int *from2, int *to2);
// FUNCTION: SPEL 0x445e10
void average_color(int *to, int color);
// FUNCTION: SPEL 0x42b310
int get_anim_name_index(const char *name);

// FUNCTION: SPEL 0x444550
RoadEngine::RoadEngine() : m_chunks("m_chunks", "int")
{
    texture_b = -1;
    texture_c = -1;
    texture_a = -1;
    texture_d = -1;
    f00 = 0;
    whole_textures = 0;
}

// FUNCTION: SPEL 0x444600
RoadEngine::~RoadEngine()
{
}

// FUNCTION: SPEL 0x4447a0
void RoadEngine::add_triangle_b(int i, int j, int k)
{
    b.add(i, j, k);
}

// FUNCTION: SPEL 0x444800
void RoadEngine::add_triangle_c(int i, int j, int k)
{
    c.add(i, j, k);
}

// FUNCTION: SPEL 0x444870
void RoadEngine::add_triangle_a(int i, int j, int k)
{
    a.add(i, j, k);
}

// FUNCTION: SPEL 0x4448d0
void RoadEngine::add_triangle_d(int i, int j, int k)
{
    d.add(i, j, k);
}

// FUNCTION: SPEL 0x444940
int RoadEngine::add_vertex_c(LVertex *v)
{
    if (!whole_textures) {
        float tu = d3d_texture_list[texture_c].u;
        v->u = fabs(v->u) * texel_u + tu;
        float tv = d3d_texture_list[texture_c].v;
        v->v = fabs(v->v) * texel_v + tv;
    }
    c.vertices[c.vertex_count] = *v;
    return c.vertex_count++;
}

// FUNCTION: SPEL 0x4449c0
int RoadEngine::add_vertex_b(LVertex *v)
{
    if (!whole_textures) {
        float tu = d3d_texture_list[texture_b].u;
        v->u = fabs(v->u) * texel_u + tu;
        float tv = d3d_texture_list[texture_b].v;
        v->v = fabs(v->v) * texel_v + tv;
    }
    b.vertices[b.vertex_count] = *v;
    return b.vertex_count++;
}

// FUNCTION: SPEL 0x444a30
int RoadEngine::add_vertex_a(LVertex *v)
{
    if (!whole_textures) {
        float tu = d3d_texture_list[texture_a].u;
        v->u = fabs(v->u) * texel_u + tu;
        float tv = d3d_texture_list[texture_a].v;
        v->v = fabs(v->v) * texel_v + tv;
    }
    a.vertices[a.vertex_count] = *v;
    return a.vertex_count++;
}

// FUNCTION: SPEL 0x444aa0
int RoadEngine::add_vertex_d(LVertex *v)
{
    if (!whole_textures) {
        float tu = d3d_texture_list[texture_d].u;
        v->u = fabs(v->u) * texel_u + tu;
        float tv = d3d_texture_list[texture_d].v;
        v->v = fabs(v->v) * texel_v + tv;
    }
    d.vertices[d.vertex_count] = *v;
    return d.vertex_count++;
}

// FUNCTION: SPEL 0x444650
void RoadEngine::alloc(int n_b, int n_c, int n_a, int n_d)
{
    a.vertices = new LVertex[n_a * 4];
    c.vertices = new LVertex[n_c * 4];
    b.vertices = new LVertex[n_b * 4];
    d.vertices = new LVertex[n_d * 4];
    a.indices = new short[n_a * 12];
    d.indices = new short[n_d * 6];
    c.indices = new short[n_c * 6];
    b.indices = new short[n_b * 6];
    d.vertex_count = 0;
    c.vertex_count = 0;
    a.vertex_count = 0;
    b.vertex_count = 0;
    d.index_count = 0;
    c.index_count = 0;
    a.index_count = 0;
    b.index_count = 0;
    current_road = this;
}

// FUNCTION: SPEL 0x444790
int RoadEngine::count_b()
{
    return b.index_count;
}

// FUNCTION: SPEL 0x4447f0
int RoadEngine::count_c()
{
    return c.index_count;
}

// FUNCTION: SPEL 0x444860
int RoadEngine::count_a()
{
    return a.index_count;
}

// FUNCTION: SPEL 0x4448c0
int RoadEngine::count_d()
{
    return d.index_count;
}

// FUNCTION: SPEL 0x444b20
void RoadEngine::free()
{
    if (f00 == 1) {
        delete[] a.vertices;
        delete[] d.vertices;
        delete[] c.vertices;
        delete[] b.vertices;
        delete[] a.indices;
        delete[] d.indices;
        delete[] b.indices;
        delete[] c.indices;
        d.vertex_count = 0;
        c.vertex_count = 0;
        a.vertex_count = 0;
        b.vertex_count = 0;
        f00 = 0;
    }
    m_chunks.exit();
}

// FUNCTION: SPEL 0x444bf0
void RoadEngine::load(const char *name)
{
    char path[256];
    char path2[256];
    sprintf(path, "%s.%s", name, "cmp");
    load_rails(path);
    progress_step();
    sprintf(path, "%s.%s", name, "dmp");
    load_waypoints(path);
    progress_step();
    sprintf(path, "%s.%s", name, "pmp");
    sprintf(path2, "%s.%s", name, "rmp");
    load_road(path, path2);
    progress_step();
    sprintf(path, "%s.%s", name, "omp");
    load_objects(path);
}

// FUNCTION: SPEL 0x444cd0
void RoadEngine::load_waypoints(const char *name)
{
    ::load_waypoints(name);
}

// FUNCTION: SPEL 0x444ce0
void RoadEngine::load_rails(const char *name)
{
    ::load_rails(name);
}

// FUNCTION: SPEL 0x444cf0
void RoadEngine::load_road(const char *draw_name, const char *data_name)
{
    int n_draw, n_data, version;
    int i;
    if (texture_b == -1 || texture_c == -1 || texture_a == -1)
        fatal_error("%s(%d) - Textures not set. Cannot load road.\n", "rd_main.cpp", 269);
    FILE *draw = open_resource(draw_name);
    FILE *data = open_resource(data_name);
    if (!draw)
        fatal_error("%s(%d) - File open failed for file %s.\n", "rd_main.cpp", 279, draw_name);
    if (!data)
        fatal_error("%s(%d) - %s::%s() - File open failed for file %s.\n", "rd_main.cpp", 284, data_name);
    fread(&version, 4, 1, data);
    fread(&n_data, 4, 1, data);
    fread(&n_draw, 4, 1, draw);
    if (n_data != n_draw)
        fatal_error("%s(%d) -\nData-chunk count does not match draw-chunk count %d (draw) !=%d (data).\n", "rd_main.cpp", 295, n_data, n_draw);
    trace("m_chunks alloc %d\n", n_draw);
    m_chunks.init(n_draw);
    alloc(n_draw * 16, n_draw * 24, n_draw * 12, n_draw * 12);
    init_chunks(n_draw);
    for (i = 0; i < n_draw; i++) {
        m_chunks.get_new();
        m_chunks[i] = load_chunk(draw, data);
    }
    progress_step();
    {
        D3DVECTOR next;
        for (i = 0; i < n_draw - 1; i++) {
            next = chunks[m_chunks[i + 1]].pos;
            chunks[m_chunks[i]].set_axes(next);
            chunks[m_chunks[i]].set_matrix(next);
            chunks[m_chunks[i]].set_angles();
        }
        next = chunks[m_chunks[0]].pos;
        chunks[m_chunks[i]].set_axes(next);
        chunks[m_chunks[i]].set_matrix(next);
        chunks[m_chunks[i]].set_angles();
    }
    chunks[m_chunks[i]].axes = chunks[m_chunks[i - 1]].axes;
    chunks[m_chunks[i]].plane = chunks[m_chunks[i - 1]].plane;
    chunks[m_chunks[i]].right = chunks[m_chunks[i - 1]].right;
    chunks[m_chunks[i]].up = chunks[m_chunks[i - 1]].up;
    chunks[m_chunks[i]].forward = chunks[m_chunks[i - 1]].forward;
    progress_step();
    close_resource(draw);
    close_resource(data);
}

// FUNCTION: SPEL 0x4451d0
void RoadEngine::load_objects(const char *name)
{
    int count;
    int chunk;
    int type;
    int side;
    D3DVECTOR pos;
    D3DVECTOR angles;
    D3DVECTOR still(0, 0, 0);
    char anim_name[32];
    FILE *file = open_resource(name);
    if (!file)
        fatal_error("%s(%d) - File open failed for file %s.\n", "rd_main.cpp", 380, name);
    fread(&count, 4, 1, file);
    for (int i = 0; i < count; i++) {
        trace("Loading static object %d\n", i);
        fread(&chunk, 4, 1, file);
        trace("chunk %d\n", chunk);
        fread(&type, 4, 1, file);
        trace("type %d\n", type);
        fread(&pos.x, 4, 1, file);
        fread(&pos.y, 4, 1, file);
        fread(&pos.z, 4, 1, file);
        trace("position (%f,%f,%f)\n", pos.x, pos.y, pos.z);
        fread(&angles.x, 4, 1, file);
        fread(&angles.y, 4, 1, file);
        fread(&angles.z, 4, 1, file);
        fread(anim_name, 1, 32, file);
        trace("animname %s\n", anim_name);
        fread(&side, 4, 1, file);
        int anim = get_anim_name_index(anim_name);
        trace("animindex %d\n", anim);
        angles.x = angles.x * (angle_units / 360.0f);
        angles.y = -angles.y * (angle_units / 360.0f);
        angles.z = angles.z * (angle_units / 360.0f);
        void *handler = rceng_get_static_object_handler(type);
        void *collision = rceng_get_static_collision_handler(type);
        int object = add_object(pos, angles, anim, 0, handler, collision, 0, side);
        vehicles[object].chunk = chunk;
        switch (type) {
        case 5:
            init_physics(object, still, 0, 0, 0.1f, 4, 1);
            add_to_physics_list(object);
            break;
        case 8:
            init_physics(object, still, 0, 13000, 0.2f, 4, 1);
            add_to_physics_list(object);
            break;
        case 9:
            fn_40c920(object);
            break;
        case 10:
            init_physics(object, still, 0, 1300, 0.2f, 4, 1);
            add_to_physics_list(object);
            break;
        }
    }
    close_resource(file);
}

// FUNCTION: SPEL 0x4454f0
void RoadEngine::draw(int chunk, int n)
{
    int from2, to2;
    int wraps = calc_start_and_end_chunk(chunk, n, &chunk, &n, &from2, &to2);
    draw_chunks(chunk, n);
    if (wraps)
        draw_chunks(from2, to2);
}

// FUNCTION: SPEL 0x445550
void RoadEngine::draw_chunks(int from, int to)
{
    int first, n;
    long result;
    first = chunks[from].first_b;
    n = chunks[to].end_b - first;
    if (n > 0) {
        Matrix m = identity;
        d3_device.set_world(m);
        if (whole_textures) {
            material_ptr[current_material]->set_texture_index(texture_b);
            d3_device.set_texture(texture_b);
        }
        result = d3_device.draw_triangles(b.vertices, b.vertex_count, &b.indices[first], n, 8);
        if (result) {
            fatal_error(" %s(%d) : D3DError DrawPrimitive : %s\n", "rd_main.cpp", 525, d3d_error(result));
        }
    }
    first = chunks[from].first_c;
    n = chunks[to].end_c - first;
    if (n > 0) {
        if (whole_textures) {
            material_ptr[current_material]->set_texture_index(texture_c);
            d3_device.set_texture(texture_c);
        }
        result = d3_device.draw_triangles(c.vertices, c.vertex_count, &c.indices[first], n, 8);
        if (result) {
            set_4eac10(0, 1);
            trace("start %d, end %d\n", from, to);
            set_4eac10(0, 0);
            fatal_error(" %s(%d) : D3DError DrawPrimitive : %s\n", "rd_main.cpp", 553, d3d_error(result));
        }
    }
    first = chunks[from].first_a;
    n = chunks[to].end_a - first;
    if (n > 0) {
        if (whole_textures) {
            material_ptr[current_material]->set_texture_index(texture_a);
            d3_device.set_texture(texture_a);
        }
        result = d3_device.draw_triangles(a.vertices, a.vertex_count, &a.indices[first], n, 8);
        if (result) {
            fatal_error(" %s(%d) : D3DError DrawPrimitive : %s\n", "rd_main.cpp", 579, d3d_error(result));
        }
    }
    first = chunks[from].first_d;
    n = chunks[to].end_d - first;
    if (n > 0) {
        if (whole_textures) {
            material_ptr[current_material]->set_texture_index(texture_d);
            d3_device.set_texture(texture_d);
        }
        result = d3_device.draw_triangles(d.vertices, d.vertex_count, &d.indices[first], n, 1);
        if (result) {
            fatal_error(" %s(%d) : D3DError DrawPrimitive : %s\n", "rd_main.cpp", 605, d3d_error(result));
        }
    }
}

// How far a position is to the right of a chunk's start. LIKELY a macro: an inline function gives
// other places on the stack.
#define RIGHT_OF(chunk) (p = chunks[chunk].pos, right = chunks[chunk].right, d = pos - p, d.x * right.z - d.z * right.x)

// The chunk a position is in; the search starts from the hint.
// FUNCTION: SPEL 0x445a10
int RoadEngine::find_chunk(int hint, D3DVECTOR pos)
{
    int count = m_chunks.count;
    D3DVECTOR p, right, d;
    if (hint < 0 || hint > count)
        fatal_error("%s[%d] : Illegal start chunk [%d]\n", "rd_main.cpp", 619, hint);
    int i;
    if (RIGHT_OF(m_chunks[hint]) > 0) {
        for (i = hint; i >= 0; i--)
            if (RIGHT_OF(m_chunks[i]) < 0)
                return i;
    } else {
        for (i = hint; i < count; i++)
            if (RIGHT_OF(m_chunks[i]) > 0) {
                if (i - 1 == -1)
                    return count - 1;
                return i - 1;
            }
    }
    if (i == 0) {
        for (i = count - 1; i >= 0; i--)
            if (RIGHT_OF(m_chunks[i]) < 0)
                return i;
    } else {
        for (i = 0; i < count; i++)
            if (RIGHT_OF(m_chunks[i]) > 0) {
                if (i - 1 == -1)
                    return count - 1;
                return i - 1;
            }
    }
    return i;
}

// FUNCTION: SPEL 0x445ea0
void RoadEngine::clear_light(int from, int to)
{
    int i, first, n;
    first = chunks[from].first_b;
    n = chunks[to].end_b - first;
    if (n > 0)
        for (i = 0; i < n; i += 3)
            b.vertices[b.indices[i]].colour = 0;
    first = chunks[from].first_c;
    n = chunks[to].end_c - first;
    if (n > 0)
        for (i = 0; i < n; i += 3)
            c.vertices[c.indices[i]].colour = 0;
    first = chunks[from].first_d;
    n = chunks[to].end_d - first;
    if (n > 0)
        for (i = 0; i < n; i += 3)
            d.vertices[d.indices[i]].colour = 0;
    first = chunks[from].first_a;
    n = chunks[to].end_a - first;
    if (n > 0)
        for (i = 0; i < n; i += 3)
            a.vertices[a.indices[i]].colour = 0;
}

// FUNCTION: SPEL 0x4465a0
void light_triangle(const D3DVECTOR *corners, D3DVECTOR pos, float strength, float ambient, float red, float green, float blue, int *colours);

// FUNCTION: SPEL 0x445fb0
void RoadEngine::add_light(D3DVECTOR pos, float strength, float ambient, float red, float green, float blue)
{
    int i, first, n;
    int from = 0, to = 20;
    D3DVECTOR corners[3];
    int colours[3];
    first = chunks[from].first_b;
    n = chunks[to].end_b - first;
    if (n > 0)
        for (i = 0; i < n; i += 3) {
            corners[0].x = b.vertices[b.indices[i]].x;
            corners[0].y = b.vertices[b.indices[i]].y;
            corners[0].z = b.vertices[b.indices[i]].z;
            corners[1].x = b.vertices[b.indices[i + 1]].x;
            corners[1].y = b.vertices[b.indices[i + 1]].y;
            corners[1].z = b.vertices[b.indices[i + 1]].z;
            corners[2].x = b.vertices[b.indices[i + 2]].x;
            corners[2].y = b.vertices[b.indices[i + 2]].y;
            corners[2].z = b.vertices[b.indices[i + 2]].z;
            light_triangle(corners, pos, strength, ambient, red, green, blue, colours);
            average_color((int *)&b.vertices[b.indices[i]].colour, colours[0]);
            average_color((int *)&b.vertices[b.indices[i + 1]].colour, colours[1]);
            average_color((int *)&b.vertices[b.indices[i + 2]].colour, colours[2]);
        }
    first = chunks[from].first_c;
    n = chunks[to].end_c - first;
    if (n > 0)
        for (i = 0; i < n; i += 3) {
            corners[0].x = c.vertices[c.indices[i]].x;
            corners[0].y = c.vertices[c.indices[i]].y;
            corners[0].z = c.vertices[c.indices[i]].z;
            corners[1].x = c.vertices[c.indices[i + 1]].x;
            corners[1].y = c.vertices[c.indices[i + 1]].y;
            corners[1].z = c.vertices[c.indices[i + 1]].z;
            corners[2].x = c.vertices[c.indices[i + 2]].x;
            corners[2].y = c.vertices[c.indices[i + 2]].y;
            corners[2].z = c.vertices[c.indices[i + 2]].z;
            light_triangle(corners, pos, strength, ambient, red, green, blue, colours);
            average_color((int *)&c.vertices[c.indices[i]].colour, colours[0]);
            average_color((int *)&c.vertices[c.indices[i + 1]].colour, colours[1]);
            average_color((int *)&c.vertices[c.indices[i + 2]].colour, colours[2]);
        }
    first = chunks[from].first_d;
    n = chunks[to].end_d - first;
    if (n > 0)
        for (i = 0; i < n; i += 3) {
            corners[0].x = d.vertices[d.indices[i]].x;
            corners[0].y = d.vertices[d.indices[i]].y;
            corners[0].z = d.vertices[d.indices[i]].z;
            corners[1].x = d.vertices[d.indices[i + 1]].x;
            corners[1].y = d.vertices[d.indices[i + 1]].y;
            corners[1].z = d.vertices[d.indices[i + 1]].z;
            corners[2].x = d.vertices[d.indices[i + 2]].x;
            corners[2].y = d.vertices[d.indices[i + 2]].y;
            corners[2].z = d.vertices[d.indices[i + 2]].z;
            light_triangle(corners, pos, strength, ambient, red, green, blue, colours);
            average_color((int *)&d.vertices[d.indices[i]].colour, colours[0]);
            average_color((int *)&d.vertices[d.indices[i + 1]].colour, colours[1]);
            average_color((int *)&d.vertices[d.indices[i + 2]].colour, colours[2]);
        }
    first = chunks[from].first_a;
    n = chunks[to].end_a - first;
    if (n > 0)
        for (i = 0; i < n; i += 3) {
            corners[0].x = a.vertices[a.indices[i]].x;
            corners[0].y = a.vertices[a.indices[i]].y;
            corners[0].z = a.vertices[a.indices[i]].z;
            corners[1].x = a.vertices[a.indices[i + 1]].x;
            corners[1].y = a.vertices[a.indices[i + 1]].y;
            corners[1].z = a.vertices[a.indices[i + 1]].z;
            corners[2].x = a.vertices[a.indices[i + 2]].x;
            corners[2].y = a.vertices[a.indices[i + 2]].y;
            corners[2].z = a.vertices[a.indices[i + 2]].z;
            light_triangle(corners, pos, strength, ambient, red, green, blue, colours);
            average_color((int *)&a.vertices[a.indices[i]].colour, colours[0]);
            average_color((int *)&a.vertices[a.indices[i + 1]].colour, colours[1]);
            average_color((int *)&a.vertices[a.indices[i + 2]].colour, colours[2]);
        }
}

// FUNCTION: SPEL 0x446800
void triangle_normal(const D3DVECTOR *corners, D3DVECTOR *normal)
{
    D3DVECTOR u = corners[1] - corners[0];
    D3DVECTOR v = corners[2] - corners[0];
    *normal = Normalize(CrossProduct(u, v));
}

// FUNCTION: SPEL 0x4465a0
void light_triangle(const D3DVECTOR *corners, D3DVECTOR pos, float strength, float ambient, float red, float green, float blue, int *colours)
{
    D3DVECTOR p, to, normal;
    triangle_normal(corners, &normal);
    for (int i = 0; i < 3; i++) {
        p = corners[i];
        to = pos - p;
        float distance = Magnitude(to);
        to.x /= distance;
        to.y /= distance;
        to.z /= distance;
        trace("normal (%f,%f,%f) lightvector = (%f,%f,%f) \n", normal.x, normal.y, normal.z, to.x, to.y, to.z);
        float falloff = strength / distance;
        trace("Distance = %f, falloff = %f\n", distance, falloff);
        float f = fabs(DotProduct(normal, to));
        float value = (f * falloff + ambient) * 255.0f;
        if (value > 255.0f)
            value = 255.0f;
        if (value < 0.0f)
            value = 0;
        trace("Intensity = %f , ival = %f , f = %f\n", f, value, falloff);
        D3DVECTOR colour = D3DVECTOR(red, green, blue) * value;
        int b = (int)colour.z;
        int g = (int)colour.y;
        int r = (int)colour.x;
        trace("%s[%d] : LIGHT (%d,%d,%d)\n", "rd_main.cpp", 1055, r, g, b);
        colours[i] = ((r << 8 | g) << 8) | b;
    }
}

// FUNCTION: SPEL 0x446920
void fn_446920();

// FUNCTION: SPEL 0x446910
void fn_446910()
{
    fn_446920();
}

// FUNCTION: SPEL 0x446920
void fn_446920()
{
}

// GLOBAL: SPEL 0x4e65e4
extern int chunks_used;
// GLOBAL: SPEL 0x4e5d30
extern int chunk_count;

inline int get_chunk_count()
{
    int count = chunk_count;
    return count;
}

// FUNCTION: SPEL 0x445cf0
int calc_start_and_end_chunk(int start, int n, int *from, int *to, int *from2, int *to2)
{
    int wraps = 0;
    int count = chunks_used;
    if (start < 0 || start > count)
        fatal_error("(calc_start_and_end_chunk) illegal start chunk: %d", start);
    int rest = count + 1;
    int a = start;
    if (a < 0)
        a = 0;
    if (a >= count)
        a = count - 1;
    int b = start + n;
    if (b < 0)
        b = 0;
    if (b >= count) {
        wraps = 1;
        rest = b - count;
        b = count - 1;
    }
    *from = a;
    *to = b;
    *from2 = 0;
    *to2 = rest;
    return wraps;
}

// FUNCTION: SPEL 0x445d70
int chunks_around(int chunk, int n, int *from, int *to, int *from2, int *to2)
{
    *from = chunk - n;
    *to = chunk + n;
    if (*from < 0) {
        *from2 = 0;
        *to2 = *to % get_chunk_count();
        *from += get_chunk_count() - 1;
        *to = get_chunk_count() - 1;
        return 1;
    }
    if (*to > get_chunk_count() - 1) {
        *from2 = 0;
        *to2 = *to % get_chunk_count();
        *to = get_chunk_count() - 1;
        return 1;
    }
    return 0;
}

// FUNCTION: SPEL 0x445e10
void average_color(int *to, int color)
{
    int r = (((*to >> 16) & 255) + ((color >> 16) & 255)) / 2;
    int g = (((*to >> 8) & 255) + ((color >> 8) & 255)) / 2;
    int b = ((*to & 255) + (color & 255)) / 2;
    if (r > 255)
        r = 255;
    if (g > 255)
        g = 255;
    if (b > 255)
        b = 255;
    *to = ((r << 8 | g) << 8) | b;
}

inline int object_mesh(int object)
{
    return frame3d_ptr[anims3d_ptr[d3d_objects[vehicles[object].d3d].anim].frames[d3d_objects[vehicles[object].d3d].f08]].mesh;
}

// FUNCTION: SPEL 0x446930
int objects_touch(int a, int b)
{
    D3DVECTOR d = d3d_objects[vehicles[a].d3d].pos - d3d_objects[vehicles[b].d3d].pos;
    float r = d3d_meshes[object_mesh(a)].radius;
    r += d3d_meshes[object_mesh(b)].radius;
    if (d.x * d.x + d.z * d.z < r * r)
        return 1;
    return 0;
}

// Can one vehicle reach another within half a second?
// FUNCTION: SPEL 0x446a10
int in_reach(int a, int b)
{
    D3DVECTOR p = d3d_objects[vehicles[a].d3d].pos;
    D3DVECTOR way;
    way.x = vehicles[b].lateral * 0.5f + d3d_objects[vehicles[b].d3d].pos.x;
    way.z = vehicles[b].speed * 0.5f + d3d_objects[vehicles[b].d3d].pos.z;
    float r = d3d_meshes[object_mesh(a)].radius * 1.25f + d3d_meshes[object_mesh(b)].radius * 1.25f
            + (vehicles[b].f70 + vehicles[b].lateral) * 0.5f;
    p.x -= way.x;
    p.z -= way.z;
    if (r * r > p.x * p.x + p.z * p.z)
        return 1;
    return 0;
}
