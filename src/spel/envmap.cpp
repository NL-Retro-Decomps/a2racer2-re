// envmap.cpp: the texture coordinates of a mesh that reflects its surroundings. The file's name is not
// known; this one and the function's name are ours.
// COMPILED WITH: /Ox /Ob2 /Gy
#include "lib3d.h"

// FUNCTION: SPEL 0x45e4e0
D3DVECTOR multiply_vector(const D3DVECTOR &v, const Matrix &m);
// FUNCTION: SPEL 0x45e550
D3DVECTOR transform_normal(const D3DVECTOR &v, const Matrix &m);

// A second pi in the game's constants; pi itself (lib3d.h) is the next one.
// GLOBAL: SPEL 0x47fc68
extern const float half_turn;

// The ray from the eye to each vertex is reflected in its normal; the height of the reflection gives v and
// its direction seen from above gives u.
// FUNCTION: SPEL 0x45e9c0
void reflect_surroundings(Vertex *vertices, unsigned int n, const D3DVECTOR &eye, const Matrix &world,
                          float u_scale, float v_scale)
{
    for (unsigned int i = 0; i < n; i++) {
        D3DVECTOR at(vertices[i].x, vertices[i].y, vertices[i].z);
        D3DVECTOR normal(vertices[i].nx, vertices[i].ny, vertices[i].nz);
        at = multiply_vector(at, world);
        normal = Normalize(transform_normal(normal, world));
        D3DVECTOR ray = Normalize(at - eye);
        D3DVECTOR away = ray - normal * (2.0f * DotProduct(ray, normal));
        float v = ((float)asin(away.y) / half_turn - -0.5f) * v_scale;
        v -= (float)floor(v);
        float length = (float)sqrt(away.x * away.x + away.z * away.z);
        D3DVECTOR flat = away / length;
        float u;
        if (flat.z > 0.0f)
            u = (float)acos(flat.x) / half_turn * 0.5f;
        else
            u = 1.0f - (float)acos(flat.x) / half_turn * 0.5f;
        u *= u_scale;
        u -= (float)floor(u);
        vertices[i].u = u;
        vertices[i].v = v;
    }
}
