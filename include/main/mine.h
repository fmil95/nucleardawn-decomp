#ifndef MAIN_MINE_H
#define MAIN_MINE_H

#include "main/bullet.h"

/* Mine with a lamp: it explodes when the player comes near */
class Mine : public Task
{
public:
    enum State { OFF, TRIGGERED, ARMED };

    Trail* trail;
    s32 unk20;
    s32 state;
    s32 unk28;
    Resource model;
    s16 unk34;
    s16 area;
    s16 unk38;
    s16 wait; /* until it is armed */
    Vec3 pos;
    s32 pri;
    s32 order;
    s16 unk50;
    s16 unk52;
    s16 unk54;
    s16 unk56;
    s16 timer; /* until it explodes */
    s16 unk5A;
    s32 distance; /* to the player */
    s32 unk60;
    Voice* voice;
    Platform platform;
    s32 no;
    TrailPoly polys[2]; /* the light */
    Vec3 corners[4];
    s16 glow;

    Mine(Vec3* newPos, s16 param, s16 newNo); /* func_800C38CC */
    virtual s32 Update();                     /* func_800C3A8C */
    virtual ~Mine();                          /* func_800C4470 */

    s32 func_800C3CA0();  /* is it triggered? */
    void func_800C3DB0(); /* prepare the light */
    void func_800C4010(); /* draw the light */
    void func_800C42C4(); /* update the light */
    void func_800C439C();
    void func_800C43A4(); /* draw the model */
};

extern "C" void func_800C4550(Vec3* pos, s16 param, s16 no); /* put a mine */

#endif /* MAIN_MINE_H */
