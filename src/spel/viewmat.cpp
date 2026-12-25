// viewmat.cpp: the view matrices of the cameras, after ViewMatrix of the DirectX samples. In the game's
// D3DUTILS.CPP, as the messages say; the functions' names are ours.
// COMPILED WITH: /Ox /Ob2 /Gy
#include <math.h>
#include "lib3d.h"

#pragma auto_inline(off)

// The samples' helpers. That they are inline functions here, and not written out, shows in what the
// compiler still takes in after them; the names of the last two are ours.
inline int operator==(const D3DVECTOR &v1, const D3DVECTOR &v2)
{
    return v1.x == v2.x && v1.y == v2.y && v1.z == v2.z;
}
inline float &item(Matrix &m, int row, int column)
{
    return m.m[row][column];
}
inline Matrix unit_matrix()
{
    return identity;
}

// FUNCTION: SPEL 0x45e000
Matrix rotate_z(float angle);

// Not matching yet.
// FUNCTION: SPEL 0x45d910
Matrix view_matrix(const D3DVECTOR &from, const D3DVECTOR &at, const D3DVECTOR &world_up, float roll)
{
    Matrix view = unit_matrix();
    D3DVECTOR up, right, view_dir;
    if (at == from)
        fatal_error("%s[%d] : Divide by zero (at==from)\n", "D3DUTILS.CPP", 78);
    view_dir = Normalize(at - from);
    right = CrossProduct(world_up, view_dir);
    up = CrossProduct(view_dir, right);
    right = Normalize(right);
    up = Normalize(up);
    item(view, 0, 0) = right.x;
    item(view, 1, 0) = right.y;
    item(view, 2, 0) = right.z;
    item(view, 0, 1) = up.x;
    item(view, 1, 1) = up.y;
    item(view, 2, 1) = up.z;
    item(view, 0, 2) = view_dir.x;
    item(view, 1, 2) = view_dir.y;
    item(view, 2, 2) = view_dir.z;
    item(view, 3, 0) = -DotProduct(right, from);
    item(view, 3, 1) = -DotProduct(up, from);
    item(view, 3, 2) = -DotProduct(view_dir, from);
    if (roll != 0.0f)
        view = multiply(rotate_z(-roll), view);
    return view;
}

// The same made of two: the camera's place, and its directions with the up side down.
// FUNCTION: SPEL 0x45dc50
Matrix clipped_view_matrix(const D3DVECTOR &from, const D3DVECTOR &at, const D3DVECTOR &world_up)
{
    Matrix place = unit_matrix();
    D3DVECTOR up, right, view_dir;
    item(place, 3, 0) = -from.x;
    item(place, 3, 1) = -from.y;
    item(place, 3, 2) = -from.z;
    if (at == from)
        fatal_error("%s[%d] : Divide by zero (at==from)\n", "D3DUTILS.CPP", 125);
    view_dir = Normalize(at - from);
    right = CrossProduct(world_up, view_dir);
    up = CrossProduct(view_dir, right);
    right = Normalize(right);
    up = -Normalize(up);
    Matrix view = unit_matrix();
    item(view, 0, 0) = right.x;
    item(view, 1, 0) = right.y;
    item(view, 2, 0) = right.z;
    item(view, 0, 1) = up.x;
    item(view, 1, 1) = up.y;
    item(view, 2, 1) = up.z;
    item(view, 0, 2) = view_dir.x;
    item(view, 1, 2) = view_dir.y;
    item(view, 2, 2) = view_dir.z;
    return multiply(view, place);
}
