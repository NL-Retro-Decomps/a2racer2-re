// Fileio.cpp: closes files, and Mouse.cpp: draws the mouse. The files are named by their __FILE__; the
// functions' names are ours.
#include <stdio.h>
#include <stdlib.h>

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
extern FILE *resource_file;
struct ResourceEntry {
    char name[20];           // +0x00
    int start;               // +0x14
    int size;                // +0x18
};
// GLOBAL: SPEL 0x4f0040
extern int resource_count;
// GLOBAL: SPEL 0x4f0034
extern long resource_end;
// GLOBAL: SPEL 0x4f0048
extern long resource_start;
// FUNCTION: SPEL 0x47d4f0
int compare_names(const char *a, const char *b);
// GLOBAL: SPEL 0x4d8d50
extern char ini_default[];
// GLOBAL: SPEL 0x4f0054
extern char cdrom_letter[];
// GLOBAL: SPEL 0x4f0050
extern char *cdrom_folder;
// GLOBAL: SPEL 0x4f0044
extern ResourceEntry *resource_list;
// GLOBAL: SPEL 0x4fd330
extern void *(__stdcall *global_free)(void *data);

// Opens a file by itself, or finds it in the resource file when there is one.
// FUNCTION: SPEL 0x46d8e0
FILE *open_resource(const char *name)
{
    if (!resource_open) {
        FILE *f = fopen(name, "rb");
        if (!f) {
            trace(" %s(%d)  : file open failed [%s]\n", "C:\\work\\winlib\\Fileio.cpp", 245, name);
            return 0;
        }
        trace(" %s(%d)  : file open succeeded [%s]\n", "C:\\work\\winlib\\Fileio.cpp", 248, name);
        return f;
    }
    int i;
    for (i = 0; i < resource_count; i++)
        if (!compare_names(resource_list[i].name, name)) {
            resource_start = resource_list[i].start;
            resource_end = resource_list[i].size + resource_start;
            break;
        }
    int n = (short)resource_count;
    if (i == n) {
        FILE *f = fopen(name, "rb");
        if (!f) {
            trace(" %s(%d)  : file open failed [%s]\n", "C:\\work\\winlib\\Fileio.cpp", 287, name);
            return 0;
        }
        trace(" %s(%d)  : file open succeeded [%s]\n", "C:\\work\\winlib\\Fileio.cpp", 290, name);
        return f;
    }
    trace(" %s(%d)  : file open succeeded [%s] %d/%d pos %d %d %d\n", "C:\\work\\winlib\\Fileio.cpp", 296, name, i, n, resource_start, file_number(resource_file), fseek(resource_file, resource_start, 0));
    return resource_file;
}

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
void draw_mouse(int focus);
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

struct Sprite {
    int f00, f04;
    int width;               // +0x08
    int height;              // +0x0c
    int f10, f14, f18, f1c;
};
// GLOBAL: SPEL 0x4eff90
extern Sprite *track_data;
// GLOBAL: SPEL 0x49e72c
extern int display_width;
// GLOBAL: SPEL 0x49e730
extern int display_height;
struct MouseRect {
    long left, top, right, bottom;
};
struct BlitSurface;
struct BlitSurfaceMethods {
    void *slots[5];
    long (__stdcall *Blt)(BlitSurface *self, MouseRect *to, BlitSurface *from, MouseRect *part, unsigned long flags, void *effects); // +0x14
};
struct BlitSurface {
    BlitSurfaceMethods *lpVtbl;
};
// GLOBAL: SPEL 0x4eabd8
extern BlitSurface *back_buffer;
// GLOBAL: SPEL 0x4eabdc
extern BlitSurface *front_buffer;
// GLOBAL: SPEL 0x4eabc0
extern BlitSurface *third_surface;
// GLOBAL: SPEL 0x4f0084
extern BlitSurface *mouse_background;
// FUNCTION: SPEL 0x465670
void restore_surface(BlitSurface *surface);
// FUNCTION: SPEL 0x4650c0
const char *dd_error(long result);

// Puts back what was under the pointer ("restore_mouse_button" in its message).
// FUNCTION: SPEL 0x46e260
void draw_mouse(int focus)
{
    MouseRect from, to;
    long result;
    int image = anims[mouse_anim].frames[mouse_frame].index;
    int left = mouse_f_4a17ec;
    int top = mouse_f_4a17f0;
    int right = track_data[image].width + mouse_f_4a17ec;
    int bottom = track_data[image].height + mouse_f_4a17f0;
    if (right >= 0 && mouse_f_4a17ec <= display_width && bottom >= 0 && mouse_f_4a17f0 <= display_height) {
        if (mouse_f_4a17ec < 0)
            left = 0;
        if (mouse_f_4a17f0 < 0)
            top = 0;
        if (bottom > display_height)
            bottom = display_height;
        if (right > display_width)
            right = display_width;
        if (left < right && top < bottom) {
            from.left = 0;
            from.top = 0;
            from.right = right - left;
            from.bottom = bottom - top;
            to.left = left;
            to.top = top;
            to.right = right;
            to.bottom = bottom;
            switch (focus) {
            case 0:
                restore_surface(back_buffer);
                result = back_buffer->lpVtbl->Blt(back_buffer, &to, mouse_background, &from, 0x1000000, 0);
                if (result)
                    fatal_error(" %s(%d) : (restore_mouse_button) blitting error %s (source -> x: %d, y: %d, bx: %d, by: %d : dest -> x: %d, y: %d, bx: %d, by: %d)", "C:\\work\\winlib\\Mouse.cpp", 654, dd_error(result), from.left, from.top, from.right, from.bottom, to.left, to.top, to.right, to.bottom);
                break;
            case 1:
                restore_surface(front_buffer);
                result = front_buffer->lpVtbl->Blt(front_buffer, &to, mouse_background, &from, 0x1000000, 0);
                if (result)
                    fatal_error(" %s(%d) : (restore_mouse_button) blitting error %s (source -> x: %d, y: %d, bx: %d, by: %d : dest -> x: %d, y: %d, bx: %d, by: %d)", "C:\\work\\winlib\\Mouse.cpp", 664, dd_error(result), from.left, from.top, from.right, from.bottom, to.left, to.top, to.right, to.bottom);
                break;
            case 2:
                restore_surface(third_surface);
                result = third_surface->lpVtbl->Blt(third_surface, &to, mouse_background, &from, 0x1000000, 0);
                if (result)
                    fatal_error(" %s(%d) : (restore_mouse_button) blitting error %s (source -> x: %d, y: %d, bx: %d, by: %d : dest -> x: %d, y: %d, bx: %d, by: %d)", "C:\\work\\winlib\\Mouse.cpp", 674, dd_error(result), from.left, from.top, from.right, from.bottom, to.left, to.top, to.right, to.bottom);
                break;
            }
        }
    }
}

// GLOBAL: SPEL 0x4a17f4
extern int mouse_f_4a17f4;
// GLOBAL: SPEL 0x4a17f8
extern int mouse_f_4a17f8;

// Keeps what is under the pointer ("store_mouse_button" in its message).
// FUNCTION: SPEL 0x46dfe0
void save_under_mouse(int focus)
{
    MouseRect from, to;
    long result;
    int image = anims[mouse_anim].frames[mouse_frame].index;
    int left = mouse_x;
    int top = mouse_y;
    int right = track_data[image].width + mouse_x;
    int bottom = track_data[image].height + mouse_y;
    if (right >= 0 && mouse_x <= display_width && bottom >= 0 && mouse_y <= display_height) {
        if (mouse_x < 0)
            left = 0;
        if (mouse_y < 0)
            top = 0;
        if (bottom > display_height)
            bottom = display_height;
        if (right > display_width)
            right = display_width;
        if (left < right && top < bottom) {
            to.left = left;
            to.top = top;
            to.right = right;
            to.bottom = bottom;
            from.left = 0;
            from.top = 0;
            from.right = right - left;
            from.bottom = bottom - top;
            switch (focus) {
            case 0:
                restore_surface(back_buffer);
                result = mouse_background->lpVtbl->Blt(mouse_background, &from, back_buffer, &to, 0x1000000, 0);
                if (result)
                    fatal_error(" %s(%d) : (store_mouse_button) blitting error %s (source -> x: %d, y: %d, bx: %d, by: %d : dest -> x: %d, y: %d, bx: %d, by: %d)", "C:\\work\\winlib\\Mouse.cpp", 557, dd_error(result), to.left, to.top, to.right, to.bottom, from.left, from.top, from.right, from.bottom);
                break;
            case 1:
                restore_surface(front_buffer);
                result = mouse_background->lpVtbl->Blt(mouse_background, &from, front_buffer, &to, 0x1000000, 0);
                if (result)
                    fatal_error(" %s(%d) : (store_mouse_button) blitting error %s (source -> x: %d, y: %d, bx: %d, by: %d : dest -> x: %d, y: %d, bx: %d, by: %d)", "C:\\work\\winlib\\Mouse.cpp", 567, dd_error(result), to.left, to.top, to.right, to.bottom, from.left, from.top, from.right, from.bottom);
                break;
            case 2:
                restore_surface(third_surface);
                result = mouse_background->lpVtbl->Blt(mouse_background, &from, third_surface, &to, 0x1000000, 0);
                if (result)
                    fatal_error(" %s(%d) : (store_mouse_button) blitting error %s (source -> x: %d, y: %d, bx: %d, by: %d : dest -> x: %d, y: %d, bx: %d, by: %d)", "C:\\work\\winlib\\Mouse.cpp", 577, dd_error(result), to.left, to.top, to.right, to.bottom, from.left, from.top, from.right, from.bottom);
                break;
            }
            mouse_f_4a17f4 = mouse_f_4a17ec;
            mouse_f_4a17f8 = mouse_f_4a17f0;
            mouse_f_4a17ec = mouse_x;
            mouse_f_4a17f0 = mouse_y;
        }
    }
}


// fseek, inside the resource file when that is the file.
// FUNCTION: SPEL 0x46d780
int seek_resource(FILE *file, long offset, int from)
{
    if (!file)
        fatal_error("%s(%d) : null ptr assignment !", "C:\\work\\winlib\\Fileio.cpp", 143);
    if (!resource_open)
        return fseek(file, offset, from);
    int resource = file_number(resource_file);
    if (file_number(file) != resource)
        return fseek(file, offset, from);
    switch (from) {
    case SEEK_SET:
        if (offset + resource_start > resource_end || offset + resource_start < resource_start) {
            fatal_error("%s(%d) : fseeking past end or begin of file!", "C:\\work\\winlib\\Fileio.cpp", 165);
            return 1001;
        }
        return fseek(resource_file, offset + resource_start, SEEK_SET);
    case SEEK_CUR:
        return fseek(resource_file, resource_start + offset, SEEK_SET);
    case SEEK_END:
        if (offset + resource_end > resource_end) {
            fatal_error("%s(%d) : fseeking past end file! (%d,%d,%d)", "C:\\work\\winlib\\Fileio.cpp", 173, resource_start, resource_end, offset);
            return 1001;
        }
        return fseek(resource_file, offset + resource_end, SEEK_SET);
    default:
        fatal_error("%s(%d) : illegal fseek cmd.\n", "C:\\work\\winlib\\Fileio.cpp", 180);
        return 1001;
    }
}

// Leaves out a file's folder, and takes the one on the CD when the file is not here.
// FUNCTION: SPEL 0x46dc50
char *add_path(char *path, const char *file)
{
    char drive[4];
    char dir[256];
    char name[256];
    char extension[256];
    _splitpath(file, drive, dir, name, extension);
    _makepath(path, ini_default, ini_default, name, extension);
    trace("path=%s\n", path);
    FILE *f = fopen(path, "r");
    if (!f) {
        _makepath(path, cdrom_letter, cdrom_folder, name, extension);
        trace("failed goto path=%s\n", path);
        return path;
    }
    close_file(f);
    return path;
}
