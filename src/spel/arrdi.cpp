// arrdi.cpp: the input library's lists of devices, of a device's objects and of its effects, and the
// members of its array.hpp that it holds out of line. The classes' names are ours but T_ARRAY.
#define ARRAY_FILE "c:\\libraries\\win3dlib\\vcprog\\array.hpp"
#include <array.hpp>
#define STRING_IN_CLASS
#include "str.h"

#pragma auto_inline(off)

// FUNCTION: SPEL 0x43a420
const char *di_error(long result);

class c_di_dev_info {
public:
    c_di_dev_info();
    ~c_di_dev_info();
    int f00;                 // +0x00
    char pad04[0x38];
    int f3c, f40;            // +0x3c
    String f44;              // +0x44
    int f50;
    String f54;              // +0x54
    int f60;
    int f64, f68, f6c;       // +0x64
};

// FUNCTION: SPEL 0x43a5a0
c_di_dev_info::c_di_dev_info()
{
    f6c = f64 = f68 = -1;
    f00 = 0;
    f3c = 0;
    f40 = 0;
}

// FUNCTION: SPEL 0x43a610
c_di_dev_info::~c_di_dev_info()
{
}

template class T_ARRAY<c_di_dev_info>;
// SYNTHETIC: SPEL 0x43b8d0
// ?exit@?$T_ARRAY@Vc_di_dev_info@@@@QAEXXZ
// SYNTHETIC: SPEL 0x43a2f0
// ??A?$T_ARRAY@Vc_di_dev_info@@@@QBEABVc_di_dev_info@@H@Z
