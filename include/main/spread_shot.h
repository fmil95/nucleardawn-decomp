#ifndef MAIN_SPREAD_SHOT_H
#define MAIN_SPREAD_SHOT_H

#include "main/bullet.h"

/* Shots of an enemy that fly in a fixed direction */
class SpreadShot : public Bullet
{
public:
    s16 heard; /* it made its sound */
    s16 unk76;
    s32 kind;
    s32 unk7C;
    s16 extraSpeed; /* because of the difficulty */
    Trail* trail;
    s32 unk88[4];
    Texture texture;
    TrailPoly polys[2]; /* the flash */
    s16 frame;
    s16 frameTime;
    s16 unkF0;
    s32 tpage;
    s32 clut;
    u8 bright;
    u8 unkFD;
    u8 left;
    u8 top;
    u8 right;
    u8 bottom;

    SpreadShot(Matrix* m, s16 area, s16 weapon, Collider* self, s16 newAngle, s16 newKind); /* func_800C0DA0 */
    virtual s32 Update();
    virtual ~SpreadShot();
    virtual void Move();
    virtual void Reset();
    virtual void DrawTrail();
    virtual s32 CheckHit();

    void func_800C18B4(); /* prepare the flash */
    void func_800C19D4(); /* its next texture */
    void func_800C1B18(); /* draw it */
    void func_800C1E70(); /* update it */
};

#endif /* MAIN_SPREAD_SHOT_H */
