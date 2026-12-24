// arr3d.cpp: the members of T_ARRAY that the 3D library holds out of line. The functions belong to
// its headers; this file only makes the compiler write them. The element types' names are ours
// where no string gives them; what is certain is their size.
#define ARRAY_FILE "c:\\visual~1\\dplib\\array.hpp"
#include <array.hpp>

struct Elem4 { char data[4]; };
struct Elem9 { char data[9]; };
struct Elem12 { char data[12]; };
struct Elem32 { char data[32]; };
struct Elem72 { char data[72]; };
struct Elem153 { char data[153]; };
struct Elem176 { char data[176]; };
struct Elem188 { char data[188]; };

template class T_ARRAY<Elem4>;
template class T_ARRAY<Elem9>;
template class T_ARRAY<Elem12>;
template class T_ARRAY<Elem32>;
template class T_ARRAY<Elem72>;
template class T_ARRAY<Elem153>;
template class T_ARRAY<Elem176>;
template class T_ARRAY<Elem188>;

// SYNTHETIC: SPEL 0x464350
// ?get_data@?$T_ARRAY@UElem9@@@@QAEAAUElem9@@HPBDH@Z
// SYNTHETIC: SPEL 0x4642c0
// ?get_data@?$T_ARRAY@UElem153@@@@QAEAAUElem153@@HPBDH@Z
// SYNTHETIC: SPEL 0x4646a0
// ?get_data@?$T_ARRAY@UElem72@@@@QAEAAUElem72@@HPBDH@Z
// SYNTHETIC: SPEL 0x464890
// ?get_data@?$T_ARRAY@UElem188@@@@QAEAAUElem188@@HPBDH@Z
// SYNTHETIC: SPEL 0x464920
// ?get_data@?$T_ARRAY@UElem4@@@@QAEAAUElem4@@HPBDH@Z
// SYNTHETIC: SPEL 0x4644c0
// ??A?$T_ARRAY@UElem32@@@@QAEAAUElem32@@H@Z
// SYNTHETIC: SPEL 0x464ab0
// ??A?$T_ARRAY@UElem176@@@@QBEABUElem176@@H@Z
// SYNTHETIC: SPEL 0x464b50
// ??A?$T_ARRAY@UElem176@@@@QAEAAUElem176@@H@Z
// SYNTHETIC: SPEL 0x464bf0
// ??A?$T_ARRAY@UElem12@@@@QAEAAUElem12@@H@Z
// LIKELY this one: the vectors of the camera's "Follow positions" have 12 bytes.
// SYNTHETIC: SPEL 0x448450
// ?get_new@?$T_ARRAY@UElem12@@@@QAEHXZ
// SYNTHETIC: SPEL 0x463e40
// ?get_used@?$T_ARRAY@UElem12@@@@QAEHH@Z
