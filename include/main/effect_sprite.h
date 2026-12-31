#ifndef MAIN_EFFECT_SPRITE_H
#define MAIN_EFFECT_SPRITE_H

#pragma interface

#include "main/anim_sprite.h"

/* Smoke, sparks, blood...: sprite that moves on its own. The most used ones live in a pool. */
class EffectSprite : public AnimSprite
{
public:
    enum { MAX = 64 };
    enum { NORMAL, NO_AREA, NEAR, BACK }; /* mode */

    s8 slot;       /* in the pool; -1: not there */
    s8 mode;
    u8 unk46;
    u8 step;
    s16 blend;
    s16 timer;
    s16 speed;     /* it falls */
    s16 accel;
    s16 limit;
    s16 scale;
    s32 dx, dy, dz;
    s32 unk60;     /* -2: always check the area */
    s8 kind;
    s8 no;
    s8 area;
    s8 type;       /* of movement */
    s8 param;      /* of the movement */
    s8 brightness;
    u8 r, g, b;
    s8 visible;
    s16 time;
    s16 angle;
    Vec3 pos;
    QuadPoly polys[2];

    EffectSprite(Task* parent, s32 id, s32 newUnk60, Vec3* pos, s32 kind, s32 no, s8 area);
    virtual s32 Update();
    virtual ~EffectSprite();
    s32 Draw3D();
    void Init(Vec3* pos, s32 kind, s32 no, s32 area);
    s32 Move();
    void CheckArea();
};

extern "C"
{
EffectSprite* func_8009B7F4(Task* parent, s32 id, s32 unk60, Vec3* pos, s32 kind, s32 no, s8 area);
EffectSprite* func_8009B974(Task* parent, s32 id, Vec3* pos, s32 kind, s32 no, s8 area);
void func_8009BAF8(s32 slot);
void func_8009BB2C();
void func_8009BB78(s32 count);

/* Movements of the overlays */
s32 func_800E006C(EffectSprite* sprite);
s32 func_800E023C(EffectSprite* sprite);
s32 func_800E15B8(EffectSprite* sprite);
s32 func_800E21BC(EffectSprite* sprite);
s32 func_800E2328(EffectSprite* sprite);
s32 func_800E2540(EffectSprite* sprite);
s32 func_800E4AEC(EffectSprite* sprite);
s32 func_800E6D8C(EffectSprite* sprite);
}

#endif /* MAIN_EFFECT_SPRITE_H */
