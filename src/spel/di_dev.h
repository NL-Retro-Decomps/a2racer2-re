// di_dev.h: the input library's devices (inputlib, "c:\libraries\inputlib\vcprog\di_dev.h" by the
// __FILE__ of its check). LIKELY the original is built on DINPUT.H of DirectX 5: the layouts and
// the interface's methods below are the documented ones and the offsets fit. VC 5.0 ships no
// DINPUT.H, so what the code uses is written out here.
// Names of classes, members and methods are ours unless a message gives them.
#ifndef DI_DEV_H
#define DI_DEV_H

// FUNCTION: SPEL 0x464ca0
void trace(const char *fmt, ...);
// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);

// The text of a DirectInput error.
// FUNCTION: SPEL 0x43a420
const char *di_error(long result);

// " %s(%d) : direct input device was not initialised\n": one copy for the whole library, where the
// other messages are literals.
// GLOBAL: SPEL 0x497724
extern const char di_not_initialised[];

// DirectInput's structures (DINPUT.H).
struct GUID {
    unsigned long d[4];
};

struct DIDEVCAPS {
    unsigned long dwSize;              // +0x00 44
    unsigned long dwFlags;             // +0x04
    unsigned long dwDevType;           // +0x08
    unsigned long dwAxes;              // +0x0c
    unsigned long dwButtons;           // +0x10
    unsigned long dwPOVs;              // +0x14
    unsigned long dwFFSamplePeriod;    // +0x18
    unsigned long dwFFMinTimeResolution; // +0x1c
    unsigned long dwFirmwareRevision;  // +0x20
    unsigned long dwHardwareRevision;  // +0x24
    unsigned long dwFFDriverVersion;   // +0x28
};

struct DIDATAFORMAT {
    unsigned long d[6];
};

struct DIPROPHEADER {
    unsigned long dwSize;
    unsigned long dwHeaderSize;
    unsigned long dwObj;
    unsigned long dwHow;
};

struct DIPROPDWORD {
    DIPROPHEADER diph;
    unsigned long dwData;
};

struct DIPROPRANGE {
    DIPROPHEADER diph;
    long lMin;
    long lMax;
};

struct DIMOUSESTATE {
    long lX;
    long lY;
    long lZ;
    unsigned char rgbButtons[4];
};

#define DIPROP_BUFFERSIZE 1
#define DIPROP_RANGE 4
#define DIPROP_DEADZONE 5
#define DIPROP_AUTOCENTER 9
#define DIPH_DEVICE 0
#define DIPH_BYOFFSET 1
#define DIERR_INPUTLOST ((long)0x8007001e)

struct DIENVELOPE {
    unsigned long dwSize;              // +0x00 20
    unsigned long dwAttackLevel;       // +0x04
    unsigned long dwAttackTime;        // +0x08
    unsigned long dwFadeLevel;         // +0x0c
    unsigned long dwFadeTime;          // +0x10
};

struct DIEFFECT {
    unsigned long dwSize;              // +0x00 52
    unsigned long dwFlags;             // +0x04 DIEFF_*: 0x12 cartesian, offsets
    unsigned long dwDuration;          // +0x08 microseconds
    unsigned long dwSamplePeriod;      // +0x0c
    unsigned long dwGain;              // +0x10
    unsigned long dwTriggerButton;     // +0x14
    unsigned long dwTriggerRepeatInterval; // +0x18
    unsigned long cAxes;               // +0x1c
    unsigned long *rgdwAxes;           // +0x20
    long *rglDirection;                // +0x24
    DIENVELOPE *lpEnvelope;            // +0x28
    unsigned long cbTypeSpecificParams; // +0x2c
    void *lpvTypeSpecificParams;       // +0x30
};

struct IDirectInputEffect {
    virtual long __stdcall QueryInterface(const GUID &id, void **out) = 0;       // +0x00
    virtual unsigned long __stdcall AddRef() = 0;                               // +0x04
    virtual unsigned long __stdcall Release() = 0;                              // +0x08
    virtual long __stdcall Initialize(void *instance, unsigned long version, const GUID &id) = 0; // +0x0c
    virtual long __stdcall GetEffectGuid(GUID *id) = 0;                         // +0x10
    virtual long __stdcall GetParameters(DIEFFECT *effect, unsigned long flags) = 0; // +0x14
    virtual long __stdcall SetParameters(const DIEFFECT *effect, unsigned long flags) = 0; // +0x18
    virtual long __stdcall Start(unsigned long iterations, unsigned long flags) = 0; // +0x1c
    virtual long __stdcall Stop() = 0;                                          // +0x20
    virtual long __stdcall GetEffectStatus(unsigned long *flags) = 0;            // +0x24
    virtual long __stdcall Download() = 0;                                      // +0x28
    virtual long __stdcall Unload() = 0;                                        // +0x2c
};

// IDirectInputDevice2, by its place in the virtual table; its first half is IDirectInputDevice.
struct IDirectInputDevice2 {
    virtual long __stdcall QueryInterface(const GUID &id, void **out) = 0;       // +0x00
    virtual unsigned long __stdcall AddRef() = 0;                               // +0x04
    virtual unsigned long __stdcall Release() = 0;                              // +0x08
    virtual long __stdcall GetCapabilities(DIDEVCAPS *caps) = 0;                 // +0x0c
    virtual long __stdcall EnumObjects(void *callback, void *ref, unsigned long flags) = 0; // +0x10
    virtual long __stdcall GetProperty(const GUID *prop, DIPROPHEADER *header) = 0; // +0x14
    virtual long __stdcall SetProperty(const GUID *prop, const DIPROPHEADER *header) = 0; // +0x18
    virtual long __stdcall Acquire() = 0;                                       // +0x1c
    virtual long __stdcall Unacquire() = 0;                                     // +0x20
    virtual long __stdcall GetDeviceState(unsigned long size, void *data) = 0;   // +0x24
    virtual long __stdcall GetDeviceData(unsigned long size, void *data, unsigned long *count, unsigned long flags) = 0; // +0x28
    virtual long __stdcall SetDataFormat(const DIDATAFORMAT *format) = 0;        // +0x2c
    virtual long __stdcall SetEventNotification(void *event) = 0;                // +0x30
    virtual long __stdcall SetCooperativeLevel(void *window, unsigned long flags) = 0; // +0x34
    virtual long __stdcall GetObjectInfo(void *info, unsigned long object, unsigned long how) = 0; // +0x38
    virtual long __stdcall GetDeviceInfo(void *info) = 0;                        // +0x3c
    virtual long __stdcall RunControlPanel(void *window, unsigned long flags) = 0; // +0x40
    virtual long __stdcall Initialize(void *instance, unsigned long version, const GUID &id) = 0; // +0x44
    virtual long __stdcall CreateEffect(const GUID &id, const DIEFFECT *effect, IDirectInputEffect **out, void *outer) = 0; // +0x48
    virtual long __stdcall EnumEffects(void *callback, void *ref, unsigned long type) = 0; // +0x4c
    virtual long __stdcall GetEffectInfo(void *info, const GUID &id) = 0;        // +0x50
    virtual long __stdcall GetForceFeedbackState(unsigned long *state) = 0;      // +0x54
    virtual long __stdcall SendForceFeedbackCommand(unsigned long flags) = 0;    // +0x58
    virtual long __stdcall EnumCreatedEffectObjects(void *callback, void *ref, unsigned long flags) = 0; // +0x5c
    virtual long __stdcall Escape(void *escape) = 0;                             // +0x60
    virtual long __stdcall Poll() = 0;                                          // +0x64
};

struct IDirectInput {
    virtual long __stdcall QueryInterface(const GUID &id, void **out) = 0;       // +0x00
    virtual unsigned long __stdcall AddRef() = 0;                               // +0x04
    virtual unsigned long __stdcall Release() = 0;                              // +0x08
    virtual long __stdcall CreateDevice(const GUID &id, IDirectInputDevice2 **out, void *outer) = 0; // +0x0c
    virtual long __stdcall EnumDevices(unsigned long type, void *callback, void *ref, unsigned long flags) = 0; // +0x10
};

#include "di_obj.h"

#pragma pack(push, 1)
// A device. Its state: 0 not created, 1 created, 2 acquired.
class DIDevice {
public:
    DIDevice();
    // FUNCTION: SPEL 0x43b970
    ~DIDevice();
    virtual void init();                         // +0x00
    virtual void close();                        // +0x04
    virtual void create();                       // +0x08
    virtual void release();                      // +0x0c
    virtual void acquire();                      // +0x10
    virtual void unacquire();                    // +0x14
    virtual void set_data_format();              // +0x18
    virtual void set_coop_level();               // +0x1c
    virtual void set_range(int prop, int object, int how, int min, int max); // +0x20
    virtual void set_property(int prop, int object, int how, int value);     // +0x24

    void get_capabilities();
    int is_attached();
    int has_force_feedback();
    int is_polled();
    int hardware_revision();
    int ff_driver_version();
    int firmware_revision();
    int button_count();
    int axis_count();

    void check()
    {
#line 92 "c:\\libraries\\inputlib\\vcprog\\di_dev.h"
        if (!state) fatal_error(di_not_initialised, __FILE__, __LINE__);
    }

    IDirectInputDevice2 *first;  // +0x04 what CreateDevice gave, an IDirectInputDevice
    IDirectInputDevice2 *device; // +0x08
    DIDEVCAPS caps;              // +0x0c
    int type;                    // +0x38 1 keyboard, 2 mouse, 3 joystick, 6 mouse with an event
    int state;                   // +0x3c
    unsigned long coop_flags;    // +0x40 DISCL_*: 6 foreground, not exclusive; 5 exclusive
    DIDATAFORMAT format;         // +0x44
    GUID guid;                   // +0x5c
    DIObjects objects;           // +0x6c
};

class DIKeyboard : public DIDevice {
public:
    DIKeyboard();
    DIKeyboard(GUID id);
    int is_pressed(int key);

    unsigned char keys[256];     // +0xbe
};

class DIMouse : public DIDevice {
public:
    DIMouse();
    DIMouse(GUID id);
    void poll();

    int x;                       // +0xbe
    int y;                       // +0xc2
    int z;                       // +0xc6
    int buttons[32];             // +0xca
    int f14a;                    // +0x14a by the size that new gets (0x436d50)
};

// The mouse that signals an event when it moves. Its constructors call DIDevice's, not DIMouse's.
class DIEventMouse : public DIDevice {
public:
    DIEventMouse();
    DIEventMouse(GUID id);
    virtual void init();
    void create_event();

    int x;                       // +0xbe
    int y;                       // +0xc2
    int z;                       // +0xc6
    int buttons[32];             // +0xca
    void *event;                 // +0x14a
};

class DIJoystick : public DIDevice {
public:
    DIJoystick();
    DIJoystick(GUID id);
    virtual void init();
    void set_axis_range(int x_min, int x_max, int y_min, int y_max);
    void set_axis_range(int x_min, int x_max, int y_min, int y_max, int z_min, int z_max);
    void set_autocenter(int on);
    void set_deadzone(int value);
    void poll();

    // DIJOYSTATE, 0x50 bytes
    int axes[6];                 // +0xbe lX, lY, lZ, lRx, lRy, lRz
    int sliders[2];              // +0xd6
    unsigned long hats[4];       // +0xde
    unsigned char buttons[32];   // +0xee
};

// A joystick with force feedback. The name is ours.
class DIForceJoystick : public DIJoystick {
public:
    // SYNTHETIC: SPEL 0x43c4a0
    // ??0DIForceJoystick@@QAE@UGUID@@@Z
    DIForceJoystick(GUID id);
    // FUNCTION: SPEL 0x43c570
    int create_effect(const char *name);
    virtual void init();

    DIEffectKinds kinds;         // +0x10e
};

// A force feedback effect.
class DIEffect {
public:
    DIEffect();
    ~DIEffect();
    void set_axes(int axes);
    void set_direction(float x, float y, float z);
    void set_direction(int x, int y, int z);
    void set_direction(int a, int b, int c, int d, int e, int f);
    void create(IDirectInputDevice2 *on);
    void create(IDirectInputDevice2 *on, GUID id);
    void release();
    void start(int iterations, int flags);
    void start(int iterations);
    void start();
    void stop();
    void download();
    void set_no_download(int on);
    void set_parameters(unsigned long flags);
    void set_duration(int duration);
    void set_gain(int gain);
    void set_direction(int n);
    void set_all_parameters();

    int created;                 // +0x00
    int live;                    // +0x04 1: a change goes to the device at once; -1 becomes 1
    int kind;                    // +0x08 1 periodic, 2 constant, 6 without a magnitude
    GUID guid;                   // +0x0c
    IDirectInputEffect *effect;  // +0x1c
    DIEFFECT parameters;         // +0x20
    DIENVELOPE envelope;         // +0x54
    int axes_set;                // +0x68 one bit per axis
    unsigned long axes[32];      // +0x6c their offsets in the device's state
    long direction[32];          // +0xec
    int axis_count;              // +0x16c
    unsigned long flags;         // +0x170 added to SetParameters' flags
};

// A constant force: DICONSTANTFORCE behind the effect.
class DIConstantEffect : public DIEffect {
public:
    DIConstantEffect();
    DIConstantEffect(int n);
    DIConstantEffect(int n, int duration);
    void set_magnitude(int n);

    int magnitude;               // +0x174
};

// A periodic force: DIPERIODIC behind the effect.
class DIPeriodicEffect : public DIEffect {
public:
    DIPeriodicEffect();
    DIPeriodicEffect(int duration);
    void set_magnitude(int n);
    void set_period(int n);
    void set_phase(int n);
    void set_offset(int n);

    int magnitude;               // +0x174
    int offset;                  // +0x178
    int phase;                   // +0x17c
    int period;                  // +0x180
};

// An effect with nothing of its own; kind 6.
class DIPlainEffect : public DIEffect {
public:
    DIPlainEffect();
    DIPlainEffect(int duration);
};
#pragma pack(pop)

#endif
