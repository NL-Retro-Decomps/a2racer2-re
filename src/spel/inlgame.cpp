// inlgame.cpp: inline functions of the game's headers that it also holds out of line, because
// somewhere the compiler did not take them in. The file's name is ours; the two pointers and
// make_vector only make the compiler write them here.
#include "spel.h"

#pragma inline_depth(0)

D3DVECTOR (*write_divide)(const D3DVECTOR &v, const float s) = operator/;
float (*write_square)(const D3DVECTOR &v) = SquareMagnitude;
// SYNTHETIC: SPEL 0x407590
// ??0D3DVECTOR@@QAE@MMM@Z
void make_vector(D3DVECTOR *v)
{
    *v = D3DVECTOR(1.0f, 2.0f, 3.0f);
}
