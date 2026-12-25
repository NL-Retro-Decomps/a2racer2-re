// inlgame.cpp: an inline function of the game's headers that it also holds out of line, because
// somewhere the compiler did not take it in. The file's name is ours; the pointer only makes the
// compiler write the function here.
#include "spel.h"

D3DVECTOR (*write_divide)(const D3DVECTOR &v, const float s) = operator/;
// SYNTHETIC: SPEL 0x4181d0
// ??K@YA?AUD3DVECTOR@@ABU0@M@Z
