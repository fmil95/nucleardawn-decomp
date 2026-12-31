#ifndef GL_28_TEST_H
#define GL_28_TEST_H

#include "game.h"
#include "gl_28/text.h"
#include "gl_28/camera.h"

/* One cut of the camera */
struct CameraCut
{
    s8 path; /* -1: end */
    s8 unk01;
    s16 start; /* times in frames */
    s16 length;
    s16 end;
};

class Fader
{
public:
    void func_8004EBD0(s32 from, s32 to, s32 time, s32, s32 frame, s32, s32);
};

struct WorldTimer : public World
{
    s32 func_80037130();
    Fader* GetFader() { return (Fader*)((u8*)this + 0x158); }
    void Fade(s32 from, s32 to, s32 time, s32 a)
    {
        s32 frame = func_80037130();
        GetFader()->func_8004EBD0(from, to, time, a, frame, 8, 2);
    }
};

extern "C"
{
void func_800DFBF4(void);
s32 func_8003AD88(void);
s32 func_800E27EC(void);
void func_800E3A90(void);
}

#define PRINT(args) if (D_800C8014 != NULL) D_800C8014->func_80038DF4 args
#define PRINTC(args) if (D_800C8014 != NULL) D_800C8014->func_80038BC8 args

#endif /* GL_28_TEST_H */
