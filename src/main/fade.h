#ifndef MAIN_FADE_H
#define MAIN_FADE_H

#include "game.h"
#include <libgte.h>
#include <libgpu.h>

/* Fills the screen with a color that changes with time. Only one at a time. */
class Fade : public Task {
public:
    u8 r, g, b;
    s32 buffer;
    TILE tiles[2];
    DR_TPAGE tpages[2];

    Fade(Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Fade();
    void func_800447B4(); /* draw */
    void func_80044A20(s32 newR, s32 newG, s32 newB);
    void func_80044A30(s32 newR, s32 newG, s32 newB); /* clear both buffers */
};

extern s32 D_800C8BD4;  /* frames in this state */
extern s32 D_800C8BD8;  /* state, -1: ended */
extern s32 D_800C8BDC;  /* 1: do not clear the screen at the end */
extern s32 D_800C8BE0;  /* frames with the last color */
extern s32 D_800C8BE4;  /* frames that it changes */
extern s32 D_800C8BE8;  /* frames to wait */
extern u8 D_800C8BEC[]; /* last color */
extern u8 D_800C8BF0[]; /* first color */
extern Fade* D_800C8BF4;
extern DR_ENV D_800D82D0[];
extern DR_ENV D_800D8350[];

extern "C" {
s32 func_80044960(void); /* ended */
s32 func_80044978(s32 from, s32 to, s32 delay, s32 time, s32 hold); /* start */
void func_8002DB28(RECT* rect, s32 r, s32 g, s32 b); /* clear a part of the video memory */
}

#endif /* MAIN_FADE_H */
