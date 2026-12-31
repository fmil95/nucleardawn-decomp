#ifndef MAIN_THROWN_SHOT_H
#define MAIN_THROWN_SHOT_H

#include "game.h"
#include "main/bullet.h"

/* Object that the boss of the stage 15 throws at the player */
class ThrownShot : public Task
{
public:
    Collider* owner;
    Resource model;
    Trail* trail;
    Vec3 pos;
    Vec3 start;
    Vec3 oldPos;
    SVec rot;
    s32 pri;
    s16 unk5C;
    s16 distance; /* to its goal */
    s16 speed;
    s16 state;    /* -1: it hit something */
    s16 moved;
    s16 time;

    ThrownShot(Vec3* from, SVec* dir, Collider* self, s32 newDistance); /* func_800C0C3C */
    virtual s32 Update();
    virtual ~ThrownShot();

    void func_800C06E8(); /* draw */
    void func_800C07C8(); /* move */
    s32 func_800C0978();  /* look for a hit */
};

#endif /* MAIN_THROWN_SHOT_H */
