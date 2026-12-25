// forms.cpp: windows with controls. The file is named by its __FILE__ (C:\work\winlib\Forms.cpp,
// 0x4a214c); dispatch_form_message and get_control_index are the game's own names, by the messages.
void fatal_error(const char *fmt, ...);

#pragma auto_inline(off)

struct Control {
    int f00, f04;
    int type;                // +0x08 -1 behind the last one
    int f0c, f10, f14;
    void *window;            // +0x18
};
// GLOBAL: SPEL 0x4fa5a8
extern Control *controls;
#pragma pack(push, 1)
struct ControlType {
    char used;               // +0x00
    char pad01[0x14];
    int (__stdcall *message)(void *window, unsigned int message, unsigned int wparam, long lparam); // +0x15
};
#pragma pack(pop)
// GLOBAL: SPEL 0x4fa5b0
extern ControlType control_types[];

int get_control_index(void *window);

// FUNCTION: SPEL 0x46ffc0
int dispatch_form_message(void *window, unsigned int message, unsigned int wparam, long lparam)
{
    int type = controls[get_control_index(window)].type;
    if (type != -1 && control_types[type].used) {
        if (control_types[type].message)
            return control_types[type].message(window, message, wparam, lparam);
    } else
        fatal_error(" %s(%d) : (dispatch_form_message) Unused control type found (%d) ", "C:\\work\\winlib\\Forms.cpp", 58, type);
    return 0;
}

// FUNCTION: SPEL 0x470030
int get_control_index(void *window)
{
    for (int i = 0; controls[i].type != -1; i++)
        if (controls[i].window == window)
            return i;
    fatal_error(" %s(%d) : (get_control_index) window isn't a control (%d) ", "C:\\work\\winlib\\Forms.cpp", 709, window);
    return -1;
}
