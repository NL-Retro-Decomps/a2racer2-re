// errors.cpp: the texts of DirectDraw's error codes. The file's name and the function's are ours; it is
// LIKELY part of Initlib.cpp.

// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result)
{
    switch (result) {
    case 0x80004001:
        return "operation is not supported";
    case 0x80004005:
        return "undefined error condition";
    case 0x8007000e:
        return "application out of free memory";
    case 0x80070057:
        return "one or more invalid parameters";
    case 0x8876005f:
        return "primary surface creation request is incompatible with existing primary surface";
    case 0x88760064:
        return "one or more of the capability bits are incorrect";
    case 0x88760078:
        return "screen mode not supported";
    case 0x88760082:
        return "pointer is not a dd object";
    case 0x88760091:
        return "pixel format is invalid";
    case 0x887600a0:
        return "one or more surfaces of the dd object are locked";
    case 0x887600b4:
        return "hardware does not support alpha acceleration";
    case 0x887600d4:
        return "the setcooperativelevel must be called before attempting to create anything";
    case 0x887600e1:
        return "exclusive mode necessary for this operation";
    case 0x887600e6:
        return "(hardware) flipping of visible surfaces is not supported";
    case 0x88760140:
        return "surface does not use an 8 bit palette, while the requested operation does";
    case 0x88760154:
        return "(hardware) no hardware support for zbuffering is present";
    case 0x88760232:
        return "direct draw object already created";
    case 0x88760245:
        return "exclusive mode was already set";
    case 0x8876023b:
        return "cooperative level for HWND already set. It cannot be reset while the process has surfaces or palettes created";
    case 0x8876023a:
        return "dd is prevented from restoring state because of subclassing the HWND dd cooperative level";
    case 0x8876024c:
        return "this surface was implicitly created, therefore restore is impossible";
    case 0x88760231:
        return "direct draw invalid gui id";
    case 0x88760250:
        return "surface type incompatible with operation";
    case 0x88760233:
        return "hardware only dd objects not allowed; driver does not support any hardware";
    case 0x88760235:
        return "there is no software emulation for the requested function";
    case 0x8876024f:
        return "(hardware) no mipmap texture mapping hardware is present";
    case 0x8876023c:
        return "there was no palette attached to the surface";
    case 0x8876023d:
        return "there is no hardware support for 16- or 256 color palettes";
    case 0x8876024d:
        return "the surface being used is not a palette based surface";
    case 0x88760168:
        return "hardware needed for this operation has already been allocated";
    case 0x8876017c:
        return "application out of video memory";
    case 0x88760234:
        return "application already created a primary surface";
    case 0x887601ae:
        return "access to surface denied by other thread";
    case 0x887601c2:
        return "access to surface denied because memory is gone";
    case 0x8876024e:
        return "display is currently in an unsuppported mode";
    case 0x8876021c:
        return "previous blit is still in progress";
    case 0x8876024b:
        return "surface was created in different mode";
    default:
        return "unidentified error";
    }
}
