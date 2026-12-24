// gfx_lght.cpp: the objects' lights. The file is named by its __FILE__; the names are ours.

// FUNCTION: SPEL 0x464e50
void fatal_error(const char *fmt, ...);
struct ObjectLight {
    int on;
    char pad04[12];
};
// GLOBAL: SPEL 0x4aa864
extern ObjectLight object_lights[20];

// FUNCTION: SPEL 0x41b560
void set_object_light(int index, int on)
{
    if (index < 0 || index >= 20)
        fatal_error("%s (%d) Illegal index for object light!\nindex: %d, on_off:%d", "C:\\work\\A2racII\\Game\\gfx_lght.cpp", 214, index, on);
    object_lights[index].on = on;
}
