// origin3d.cpp: four objects of the 3D library (two near math3d.cpp, two near
// d3dutils.cpp) whose constructors do nothing: what is left of them is
// their initialisers, an empty function and a jump to it. All names are ours.
// COMPILED WITH: /Ox /Ob2 /Gy
#pragma auto_inline(off)

struct EmptyVector {
    float x, y, z;
    EmptyVector() {}
};
EmptyVector empty_1;
EmptyVector empty_2;
EmptyVector empty_3;
EmptyVector empty_4;
// SYNTHETIC: SPEL 0x450170
// $E2
// SYNTHETIC: SPEL 0x450180
// $E1
// SYNTHETIC: SPEL 0x450190
// $E5
// SYNTHETIC: SPEL 0x4501a0
// $E4
// SYNTHETIC: SPEL 0x45d820
// $E8
// SYNTHETIC: SPEL 0x45d830
// $E7
// SYNTHETIC: SPEL 0x45d840
// $E11
// SYNTHETIC: SPEL 0x45d850
// $E10
