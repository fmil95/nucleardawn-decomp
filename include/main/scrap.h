#ifndef MAIN_SCRAP_H
#define MAIN_SCRAP_H

#pragma interface

#include "game.h"
#include "flat_poly.h"

struct ScrapSize
{
    u8 width;
    u8 height;
    u8 widthRange;
    u8 heightRange;
};

struct ScrapAngles
{
    s16 x, y, z;
};

extern u8 D_800CEF4C[][3][3]; /* colors */
extern ScrapAngles D_800CEF68[];
extern ScrapSize D_800CEF7C[];

/* Scrap that is thrown, spins in the air, bounces once and blinks on the floor */
class Scrap : public Task
{
public:
    enum { eStart, eFly, eBounce, eDown };

    Vec3 pos;
    SVec turn;
    SVec corners[4];
    FlatPoly polys[2];
    s32 pri; /* -1: 0 */
    s16 state;
    s16 speedY;
    s16 gravity;
    s16 speedX;
    s16 speedZ;
    s16 turnX, turnY, turnZ;
    s16 phase;
    s16 time;
    s8 isDown;
    u8 bright;
    u8 r, g, b;
    s8 visible; /* -1: it is not */

    Scrap(Task* parent, u32 id, s32 newPri, Vec3 newPos, s32 kind); /* func_800B4684 */
    virtual s32 Update(); /* func_800B4E7C */

    void DrawPoly(); /* func_800B4850 */
    s32 Move();      /* func_800B4B14 */
    void CheckPri(); /* func_800B4EB4 */
};

#endif /* MAIN_SCRAP_H */
