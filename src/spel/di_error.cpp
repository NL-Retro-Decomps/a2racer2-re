// di_error.cpp: the texts of DirectInput's errors. The file's name is not known; this one and the
// function's name are ours.

// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result);

// FUNCTION: SPEL 0x43a420
const char *di_error(long result)
{
    switch (result) {
    case 0x800700aa:
        return "the operation can not be performed while the device is ACQUIRED";
    case 0x800704df:
        return "the (direct input) object was already initialized";
    case 0x80070077:
        return "incompatible driver version -> could not create direct input object";
    case 0x80070481:
        return "this application is written for an unsupported prerelease version of Direct Input";
    case 0x80040201:
        return "the device is full";
    case 0x80040154:
        return "the device or device instance is not registered";
    case 0x80040208:
        return "the parameters were updated in memory, but not downloaded to the device (it doesn't support updating while playing)";
    case 0x80040204:
        return "the device can't be reinited while there are still effects attached";
    case 0x80004005:
        return "An undetermined error occurred inside direct input subsystem";
    case 0x80070005:
        return "the device already has an event handle associated";
    case 0x80040206:
        return "the effect could not be downloaded because essted";
    case 0x8007001e:
        return "Access to the input device has been lost. It must be reacquired";
    case 0x80070057:
        return "An invalid parameter was passed to the returning function, or the object was not in a state that permitted the function to be called. This value is equal to the E_INVALIDARG standard COM return value";
    case 0x80040202:
        return "Not all the requested information fit into the buffe";
    case 0x80040110:
        return "This object does not support aggregation";
    case 0x80004002:
        return "The specified interface is not supported by the object. This value is equal to the E_NOINTERFACE standard COM return value";
    case 0x8007000c:
        return "The operation cannot be performed unless the device is acquired";
    case 0x80040207:
        return "The device is not buffered. Set the DIPROP_BUFFERSIZE property to enable bufferin";
    case 0x80040203:
        return "The effect is not downloade";
    case 0x80040205:
        return "The operation cannot be performed unless the device is acquired in DISCL_EXCLUSIVE mode";
    case 0x80070015:
        return "This object has not been initialized";
    case 0x80070002:
        return "The requested object does not exist";
    case 0x8007047e:
        return "The application requires a newer version of DirectInput";
    case 0x8007000e:
        return "The DirectInput subsystem couldn't allocate sufficient memory to complete the call. This value is equal to the E_OUTOFMEMORY standard COM return value";
    case 0x80004001:
        return "The function called is not supported at this time. This value is equal to the E_NOTIMPL standard COM return value";
    case 0x8000000a:
        return "Data is not yet availabl";
    default:
        return dd_error(result);
    }
}
