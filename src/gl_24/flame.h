#ifndef GL_24_FLAME_H
#define GL_24_FLAME_H

#include "game.h"

/* Picture of an animation */
struct AnimFrame {
    s32 texture;
    u8 w, h;
    s8 time; /* 0: last picture, -1: start again */
    u8 unk07;
};

extern AnimFrame* D_800D07E4[]; /* animations */

/* Flame thrower */
class Flame : public Task {
public:
    enum { COUNT = 100, FRAMES = 6 };

    s32 area;
    s8 state;
    s8 on;
    s8 result;
    s8 u0[2][FRAMES];
    s8 v0[2][FRAMES];
    s8 u1[2][FRAMES];
    s8 v1[2][FRAMES];
    s32 tpages[2][FRAMES];
    s32 cluts[2][FRAMES];
    s32 tpage[COUNT];
    s32 clut[COUNT];
    s8 left[COUNT];
    s8 top[COUNT];
    s8 right[COUNT];
    s8 bottom[COUNT];
    s8 speed[COUNT];
    Matrix* matrices;
    Vec3* pos;
    SVec shape[COUNT][4];
    s16 size[COUNT]; /* negative: smoke */
    s16 delay[COUNT];
    s16 age[COUNT];
    s8 kind[COUNT];
    s8 visible[COUNT];
    s8 frame[COUNT];
    s8 time[COUNT];
    s8 color[COUNT];
    AnimFrame* anim[COUNT];

    Flame();
    virtual s32 Update();
    virtual ~Flame();

    void Step(s32 pri);
    void Move();
    void Animate();
    void Draw(s32 pri);
    s32 IsHit(Vec3* target);
    void Reset(s32 no, s8 type);
    void SetMatrix(Matrix* m);
    void Start(s32 n, Matrix* m);
    s32 Run();
    void Stop();
    void SetOff();
    void SetOn();
};

#endif /* GL_24_FLAME_H */
