// d3derror.cpp: the texts of Direct3D's error codes. The file's name and the function's are ours.
// COMPILED WITH: /Ox /Ob2 /Gy

// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result);

// FUNCTION: SPEL 0x460520
const char *d3d_error(long result)
{
    switch (result) {
    case 0x887602bc:
        return "Bad major version";
    case 0x887602bd:
        return "Bad minor version";
    case 0x887602cd:
        return "clipped execute failed";
    case 0x887602c6:
        return "create execute failed";
    case 0x887602c7:
        return "destroy execute failed";
    case 0x887602cc:
        return "execute failed";
    case 0x887602c8:
        return "execute lock failed";
    case 0x887602ca:
        return "execute locked";
    case 0x887602cb:
        return "execute not locked";
    case 0x887602c9:
        return "execute unlock failed";
    case 0x887602ee:
        return "Light set failed";
    case 0x887602e4:
        return "Material create failed";
    case 0x887602e5:
        return "Material destroy failed";
    case 0x887602e7:
        return "Material get data failed";
    case 0x887602e6:
        return "Material set data failed";
    case 0x887602da:
        return "Matrix create failed";
    case 0x887602db:
        return "Matrix destroy failed";
    case 0x887602dd:
        return "Matrix get data failed";
    case 0x887602dc:
        return "Matrix set data failed";
    case 0x887602fa:
        return "Scene begin failed";
    case 0x887602fb:
        return "Scene end failed";
    case 0x887602f8:
        return "Scene in scene error";
    case 0x887602f9:
        return "Scene not in scene error";
    case 0x887602de:
        return "Set viewport failed";
    case 0x887602d1:
        return "Create texture failed";
    case 0x887602d2:
        return "Destroy texture failed";
    case 0x887602d9:
        return "Get texture surface failed";
    case 0x887602d5:
        return "Texture load failed";
    case 0x887602d3:
        return "Texture lock failed";
    case 0x887602d7:
        return "Texture locked";
    case 0x887602d0:
        return "No texture support";
    case 0x887602d8:
        return "Texture not locked";
    case 0x887602d6:
        return "Texture swap failed";
    case 0x887602d4:
        return "Texture unlock failed";
    case 0x887602c3:
        return "D3DERR_DEVICEAGGREGATED";
    case 0x887602c2:
        return "D3DERR_INITFAILED";
    case 0x88760302:
        return "D3DERR_INBEGIN";
    case 0x887602c1:
        return "D3DERR_INVALID_DEVICE";
    case 0x887602df:
        return "D3DERR_INVALIDCURRENTVIEWPORT";
    case 0x887602e8:
        return "D3DERR_INVALIDPALETTE";
    case 0x887602e0:
        return "D3DERR_INVALIDPRIMITIVETYPE";
    case 0x887602e1:
        return "D3DERR_INVALIDVERTEXTYPE";
    case 0x887602ef:
        return "D3DERR_LIGHTHASVIEWPORT";
    case 0x887602f0:
        return "D3DERR_LIGHTNOTINTHISVIEWPORT";
    case 0x88760303:
        return "D3DERR_NOTINBEGIN";
    case 0x88760304:
        return "D3DERR_NOVIEWPORTS";
    case 0x887602eb:
        return "D3DERR_SURFACENOTINVIDMEM";
    case 0x887602e2:
        return "D3DERR_TEXTURE_BADSIZE";
    case 0x88760305:
        return "D3DERR_VIEWPORTDATANOTSET";
    case 0x88760306:
        return "D3DERR_VIEWPORTHASNODEVICE";
    case 0x887602e9:
        return "D3DERR_ZBUFF_NEEDS_SYSTEMMEMORY";
    case 0x887602ea:
        return "D3DERR_ZBUFF_NEEDS_VIDEOMEMORY";
    default:
        return dd_error(result);
    }
}
