// di_obj.cpp: the list of a device's objects. The file is named by its __FILE__; the names are
// ours but those that a string gives.
// COMPILED WITH: /Ox /Ob2 /Gy
#include "di_dev.h"

// Built without /Ob2.
#pragma auto_inline(off)

// FUNCTION: SPEL 0x43a420
const char *di_error(long result);
// FUNCTION: SPEL 0x47d4f0
int compare_names(const char *a, const char *b);

// The game goes through T_ARRAY's second operator[] here, also to write.
#define ELEMENT(list, i) ((c_di_object_info &)((const T_ARRAY<c_di_object_info> &)(list))[i])

// dxguid.lib's.
// GLOBAL: SPEL 0x47fb70
extern "C" const GUID GUID_XAxis;
// GLOBAL: SPEL 0x47fb60
extern "C" const GUID GUID_YAxis;
// GLOBAL: SPEL 0x47fb50
extern "C" const GUID GUID_ZAxis;
// GLOBAL: SPEL 0x47fb40
extern "C" const GUID GUID_RxAxis;
// GLOBAL: SPEL 0x47fb30
extern "C" const GUID GUID_RyAxis;
// GLOBAL: SPEL 0x47fb20
extern "C" const GUID GUID_RzAxis;
// GLOBAL: SPEL 0x47fb10
extern "C" const GUID GUID_Slider;
// GLOBAL: SPEL 0x47fb00
extern "C" const GUID GUID_Button;
// GLOBAL: SPEL 0x47faf0
extern "C" const GUID GUID_Key;
// GLOBAL: SPEL 0x47fae0
extern "C" const GUID GUID_POV;
// GLOBAL: SPEL 0x47fad0
extern "C" const GUID GUID_Unknown;

// FUNCTION: SPEL 0x43c800
c_di_object_info::c_di_object_info()
{
    next = -1;
    prev = -1;
    f144 = -1;
}

// FUNCTION: SPEL 0x43c820
c_di_object_info::~c_di_object_info()
{
}

// FUNCTION: SPEL 0x43c830
const char *c_di_object_info::type_name()
{
    if (!memcmp(&info.guidType, &GUID_XAxis, sizeof(GUID)))
        return "The horizontal axis. For example, it may represent the left-right motion of a mouse.";
    if (!memcmp(&info.guidType, &GUID_YAxis, sizeof(GUID)))
        return "The vertical axis. For example, it may represent the forward-backward motion of a mouse.";
    if (!memcmp(&info.guidType, &GUID_ZAxis, sizeof(GUID)))
        return "The z-axis. For example, it may represent rotation of the wheel on a mouse, or movement of a throttle control on a joystick.";
    if (!memcmp(&info.guidType, &GUID_RxAxis, sizeof(GUID)))
        return "The rx-axis.";
    if (!memcmp(&info.guidType, &GUID_RyAxis, sizeof(GUID)))
        return "The ry-axis.";
    if (!memcmp(&info.guidType, &GUID_RzAxis, sizeof(GUID)))
        return "The rz-axis.";
    if (!memcmp(&info.guidType, &GUID_Slider, sizeof(GUID)))
        return "A slider axis.";
    if (!memcmp(&info.guidType, &GUID_Button, sizeof(GUID)))
        return "A button on a mouse.";
    if (!memcmp(&info.guidType, &GUID_Key, sizeof(GUID)))
        return "A key on a keyboard. ";
    if (!memcmp(&info.guidType, &GUID_POV, sizeof(GUID)))
        return "The point-of-view hat.";
    if (!memcmp(&info.guidType, &GUID_Unknown, sizeof(GUID)))
        return "Unknown.";
    return "unknown object";
}

// SYNTHETIC: SPEL 0x43c960
// ??0DIObjects@@QAE@XZ
DIObjects::DIObjects() : list("m_object_list", "c_di_object_info")
{
    first = -1;
    last = -1;
    created = 0;
    list.init(50);
}

// SYNTHETIC: SPEL 0x43cae0
// ??0DIObjects@@QAE@H@Z
DIObjects::DIObjects(int max) : list("m_object_list", "c_di_object_info")
{
    created = 0;
    first = -1;
    last = -1;
    list.init(max);
}

// FUNCTION: SPEL 0x43cc90
DIObjects::~DIObjects()
{
    close();
}

// FUNCTION: SPEL 0x43cd90
int __stdcall found_object(const DIDEVICEOBJECTINSTANCE *o, void *context);

// FUNCTION: SPEL 0x43cd40
void DIObjects::create(IDirectInputDevice2 *device)
{
    long result = device->EnumObjects(found_object, this, 0);
    if (result)
        fatal_error(" %s(%d) : error during enum objects : %s\n", "di_obj.cpp", 126, di_error(result));
    created = 1;
}

// FUNCTION: SPEL 0x43cd90
int __stdcall found_object(const DIDEVICEOBJECTINSTANCE *o, void *context)
{
    DIObjects *l = (DIObjects *)context;
    int n = l->list.get_new();
    if (n == -1)
        return 0;
    int first = l->first;
    if (first != -1) {
        ELEMENT(l->list, n).next = first;
        ELEMENT(l->list, l->first).prev = n;
    }
    ELEMENT(l->list, n).info = *o;
    if (l->last == -1)
        l->last = n;
    l->first = n;
    return 1;
}

// FUNCTION: SPEL 0x43d000
void DIObjects::close()
{
    list.exit();
}

// SYNTHETIC: SPEL 0x43d070
// ?find@DIObjects@@QAEHPBD@Z
int DIObjects::find(const char *name)
{
    for (int i = 0; i < list.count; i++)
        if (!compare_names(list[i].info.tszName, name))
            return i;
    return -1;
}

// FUNCTION: SPEL 0x43d150
void DIObjects::print()
{
    trace("%-24.24s %s\n", "Object", "Type");
    trace("%-*.*s\n", 50, 50, "------------------------------------------------------------------------------------");
    for (int i = first; i != -1; i = ELEMENT(list, i).next)
        trace("%-24.24s %s\n", ELEMENT(list, i).info.tszName, ELEMENT(list, i).type_name());
    trace("%-*.*s\n", 50, 50, "------------------------------------------------------------------------------------");
}

template class T_ARRAY<c_di_object_info>;
// SYNTHETIC: SPEL 0x43d350
// ?exit@?$T_ARRAY@Vc_di_object_info@@@@QAEXXZ
