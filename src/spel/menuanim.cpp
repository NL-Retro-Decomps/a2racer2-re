// Menuanim.cpp: loads and frees the animations of rc.img. The file is named by its __FILE__; the names
// but init_anims are ours.
#include <string.h>

// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);
// FUNCTION: SPEL 0x46ad60
int fn_46ad60(int *list);
// FUNCTION: SPEL 0x46dc50
char *add_path(char *path, const char *file);
// FUNCTION: SPEL 0x46c6b0
int fn_46c6b0(char *path, int n);
// FUNCTION: SPEL 0x46fb10
void clear_boxes();
// FUNCTION: SPEL 0x46c650
int each_listed(int *list);
// FUNCTION: SPEL 0x46fb90
void add_listed_boxes(int *boxes, int *list);
// FUNCTION: SPEL 0x46c1c0
int load_images(char *images, char *index, int *list);
// GLOBAL: SPEL 0x4961e8
extern int anim_boxes[];
// GLOBAL: SPEL 0x4dcb80
extern char image_path[];
// GLOBAL: SPEL 0x4dcab8
extern char index_path[];
// GLOBAL: SPEL 0x4a0cb8
extern int track_count;
// GLOBAL: SPEL 0x4dcc48
extern int anims_ready;
// GLOBAL: SPEL 0x4f03c0
extern int box_table[10000];
// GLOBAL: SPEL 0x496118
extern int anim_list_lores[];
// GLOBAL: SPEL 0x496150
extern int anim_list_hires[];
// GLOBAL: SPEL 0x496188
extern int texture_list_lores[];
// GLOBAL: SPEL 0x4961b8
extern int texture_list_hires[];

// FUNCTION: SPEL 0x431900
int init_anims(int n)
{
    if (fn_46ad60(anim_boxes))
        fatal_error("not enough memory for animations");
    if (fn_46c6b0(add_path(image_path, "rc.img"), n))
        fatal_error("not enough memory for animation data", track_count);
    clear_boxes();
    anims_ready = 1;
    return 0;
}

// FUNCTION: SPEL 0x431970
int load_anims_lores()
{
    if (!anims_ready)
        fatal_error(" %s(%d) : please call init_anims () first", "C:\\work\\A2racII\\Game\\Menuanim.cpp", 474);
    each_listed(box_table);
    clear_boxes();
    add_listed_boxes(anim_boxes, anim_list_lores);
    if (load_images(add_path(image_path, "rc.img"), add_path(index_path, "rc.ind"), box_table)) {
        each_listed(box_table);
        return 2000;
    }
    return 0;
}

// FUNCTION: SPEL 0x431a10
int free_anims_lores()
{
    if (!anims_ready)
        fatal_error(" %s(%d) : please call init_anims () first", "C:\\work\\A2racII\\Game\\Menuanim.cpp", 489);
    clear_boxes();
    add_listed_boxes(anim_boxes, anim_list_lores);
    each_listed(box_table);
    return 0;
}

// FUNCTION: SPEL 0x431a60
int load_anims_hires()
{
    if (!anims_ready)
        fatal_error(" %s(%d) : please call init_anims () first", "C:\\work\\A2racII\\Game\\Menuanim.cpp", 499);
    each_listed(box_table);
    clear_boxes();
    add_listed_boxes(anim_boxes, anim_list_hires);
    if (load_images(add_path(image_path, "rc.img"), add_path(index_path, "rc.ind"), box_table)) {
        each_listed(box_table);
        return 2000;
    }
    return 0;
}

// FUNCTION: SPEL 0x431b00
int free_anims_hires()
{
    if (!anims_ready)
        fatal_error(" %s(%d) : please call init_anims () first", "C:\\work\\A2racII\\Game\\Menuanim.cpp", 514);
    clear_boxes();
    add_listed_boxes(anim_boxes, anim_list_hires);
    each_listed(box_table);
    return 0;
}

// FUNCTION: SPEL 0x431b50
int load_texture_anims_lores()
{
    if (!anims_ready)
        fatal_error(" %s(%d) : please call init_anims () first", "C:\\work\\A2racII\\Game\\Menuanim.cpp", 524);
    each_listed(box_table);
    clear_boxes();
    add_listed_boxes(anim_boxes, texture_list_lores);
    if (load_images(add_path(image_path, "rc.img"), add_path(index_path, "rc.ind"), box_table)) {
        each_listed(box_table);
        return 2000;
    }
    return 0;
}

// FUNCTION: SPEL 0x431bf0
int menu_anim_lores()
{
    if (!anims_ready)
        fatal_error(" %s(%d) : please call init_anims () first", "C:\\work\\A2racII\\Game\\Menuanim.cpp", 539);
    clear_boxes();
    add_listed_boxes(anim_boxes, texture_list_lores);
    each_listed(box_table);
    return 0;
}

// FUNCTION: SPEL 0x431c40
int load_texture_anims_hires()
{
    if (!anims_ready)
        fatal_error(" %s(%d) : please call init_anims () first", "C:\\work\\A2racII\\Game\\Menuanim.cpp", 549);
    each_listed(box_table);
    clear_boxes();
    add_listed_boxes(anim_boxes, texture_list_hires);
    if (load_images(add_path(image_path, "rc.img"), add_path(index_path, "rc.ind"), box_table)) {
        each_listed(box_table);
        return 2000;
    }
    return 0;
}

// FUNCTION: SPEL 0x431ce0
int menu_anim_hires()
{
    if (!anims_ready)
        fatal_error(" %s(%d) : please call init_anims () first", "C:\\work\\A2racII\\Game\\Menuanim.cpp", 564);
    clear_boxes();
    add_listed_boxes(anim_boxes, texture_list_hires);
    each_listed(box_table);
    return 0;
}
