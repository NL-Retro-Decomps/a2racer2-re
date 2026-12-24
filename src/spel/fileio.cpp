// Fileio.cpp: closes files, and Mouse.cpp: draws the mouse. The files are named by their __FILE__; the
// functions' names are ours.
// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);
// FUNCTION: SPEL 0x464ca0
void trace(const char *fmt, ...);
// FUNCTION: SPEL 0x470420
int close_file(void *file);
// FUNCTION: SPEL 0x47d900
int file_number(void *file);
// GLOBAL: SPEL 0x4f004c
extern int resource_open;
// GLOBAL: SPEL 0x4f003c
extern void *resource_file;
// GLOBAL: SPEL 0x4f0044
extern void *resource_list;
// GLOBAL: SPEL 0x4fd330
extern void *(__stdcall *global_free)(void *data);

// FUNCTION: SPEL 0x46da50
void close_resource(void *file)
{
    if (!file) {
        fatal_error("%s(%d) : null ptr assignment !", "C:\\work\\winlib\\Fileio.cpp", 312);
        return;
    }
    if (!resource_open) {
        trace(" %s(%d)  : file close\n", "C:\\work\\winlib\\Fileio.cpp", 318);
        close_file(file);
        return;
    }
    int resource = file_number(resource_file);
    if (file_number(file) == resource) {
        if (!resource_open)
            fatal_error(" %s(%d) : unopened resource file access!", "C:\\work\\winlib\\Fileio.cpp", 325);
    } else
        close_file(file);
}

// FUNCTION: SPEL 0x46daf0
void exit_fileio()
{
    if (resource_open) {
        if (global_free(resource_list)) {
            fatal_error(" %s(%d) : failure to free file list\n", "C:\\work\\winlib\\Fileio.cpp", 347);
            return;
        }
        close_file(resource_file);
        resource_open = 0;
    }
}

struct Point {
    long x, y;
};
struct AnimFrame {
    int f00;
    int index;               // +0x04
};
struct Anim {
    char pad00[8];
    AnimFrame *frames;       // +0x08
};
// GLOBAL: SPEL 0x4efc64
extern Anim *anims;
// GLOBAL: SPEL 0x4f0060
extern int mouse_initialised;
// GLOBAL: SPEL 0x4a1810
extern int mouse_type;
// GLOBAL: SPEL 0x4f0068
extern int mouse_anim_set;
// GLOBAL: SPEL 0x4a17ec
extern int mouse_f_4a17ec;
// GLOBAL: SPEL 0x4a17f0
extern int mouse_f_4a17f0;
// GLOBAL: SPEL 0x4a1808
extern int mouse_anim;
// GLOBAL: SPEL 0x4a180c
extern int mouse_frame;
// GLOBAL: SPEL 0x4f0058
extern int mouse_x;
// GLOBAL: SPEL 0x4f005c
extern int mouse_y;
// GLOBAL: SPEL 0x4fd480
extern int (__stdcall *get_cursor_pos)(Point *p);
// FUNCTION: SPEL 0x466910
int is_key_down(int key);
// FUNCTION: SPEL 0x46e260
void draw_mouse(int focus);
// FUNCTION: SPEL 0x46dfe0
void save_under_mouse(int focus);
// FUNCTION: SPEL 0x468db0
void clip_blit(int focus, int image, int x, int y, int mode);

// FUNCTION: SPEL 0x46df60
void get_mouse_pos(long *x, long *y, int *buttons)
{
    Point p;
    if (!mouse_initialised)
        fatal_error(" %s(%d) : (get_mouse_pos) Mouse is not initialised", "C:\\work\\winlib\\Mouse.cpp", 450);
    get_cursor_pos(&p);
    *x = p.x;
    *y = p.y;
    *buttons = 0;
    if (is_key_down(1))
        *buttons = 1;
    if (is_key_down(2))
        *buttons += 2;
}

// FUNCTION: SPEL 0x46e4b0
void redraw_mouse(int focus)
{
    if (!mouse_initialised)
        fatal_error(" %s(%d) : (draw_mouse) Mouse is not initialised", "C:\\work\\winlib\\Mouse.cpp", 685);
    if (mouse_type == 1)
        fatal_error(" %s(%d) : (draw_mouse) You can't change the windows default mouse", "C:\\work\\winlib\\Mouse.cpp", 690);
    if (mouse_type == 2 && !mouse_anim_set)
        fatal_error(" %s(%d) : (draw_mouse) No mouse animation is set", "C:\\work\\winlib\\Mouse.cpp", 695);
    if (mouse_f_4a17ec != -1 && mouse_f_4a17f0 != -1)
        draw_mouse(focus);
}

// FUNCTION: SPEL 0x46e540
void show_mouse(int focus)
{
    if (!mouse_initialised)
        fatal_error(" %s(%d) : (draw_mouse) Mouse is not initialised", "C:\\work\\winlib\\Mouse.cpp", 713);
    if (mouse_type == 1)
        fatal_error(" %s(%d) : (draw_mouse) You can't change the windows default mouse", "C:\\work\\winlib\\Mouse.cpp", 718);
    if (mouse_type == 2 && !mouse_anim_set)
        fatal_error(" %s(%d) : (draw_mouse) No mouse animation is set", "C:\\work\\winlib\\Mouse.cpp", 723);
    int image = anims[mouse_anim].frames[mouse_frame].index;
    save_under_mouse(focus);
    clip_blit(focus, image, mouse_x, mouse_y, 3);
}
