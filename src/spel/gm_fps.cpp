// gm_fps.cpp: counts the frames. The file's name is not known; this one and the names are ours.

// FUNCTION: SPEL 0x464ca0
void trace(const char *fmt, ...);
// FUNCTION: SPEL 0x470b10
long clock();
// GLOBAL: SPEL 0x4d9b30
extern int fps_start;
// GLOBAL: SPEL 0x4d9b34
extern int fps_last;
// GLOBAL: SPEL 0x4d9b38
extern int fps_frames;

// FUNCTION: SPEL 0x425450
void fps_begin()
{
    fps_last = fps_start = clock();
    fps_frames = 0;
}

// FUNCTION: SPEL 0x425470
void fps_frame()
{
    fps_frames++;
}

// FUNCTION: SPEL 0x425480
int fps_end()
{
    double seconds = (clock() - fps_start) * 0.001;
    trace("(%d) frames (%f) sec\n", fps_frames, seconds);
    double fps = fps_frames / seconds;
    trace("fps = %f\n", fps);
    return (int)fps;
}
