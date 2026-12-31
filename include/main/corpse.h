#ifndef MAIN_CORPSE_H
#define MAIN_CORPSE_H

#pragma interface

#include "game.h"
#include "main/bullet.h"

/* Puff of smoke over a corpse */
struct SmokePuff
{
    TrailPoly polys[2];
    Vec3 corners[4];
    s16 age; /* frames, negative: it has not started yet */
    s16 unk82;
};

/* Body that stays on the floor, one kind of them smokes */
class Corpse : public Task
{
public:
    enum { eCount = 20, eSmoking = 0x670000 };

    s32 unk1C;
    u32 id;
    Resource model;
    Matrix matrix;
    s32 pri;
    SmokePuff smoke[eCount];
    s32 unkAA0;

    Corpse(MATRIX m, s32 newId); /* func_800A9B20 */
    virtual s32 Update();        /* func_800A9A64 */
    virtual ~Corpse();           /* func_800A9ABC */
    virtual void DrawModel();    /* func_800A99AC */
    void InitSmoke();            /* func_800A900C */
    void MoveSmoke();            /* func_800A92F8 */
    void DrawPuff(SmokePuff* puff);      /* func_800A95AC */
    void DrawSmoke();            /* func_800A998C */
};

#endif /* MAIN_CORPSE_H */
