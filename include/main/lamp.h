#ifndef MAIN_LAMP_H
#define MAIN_LAMP_H

#pragma interface

#include "prim.h"
#include "flat_poly.h"
#include "main/bullet.h"

struct LampPlace
{
    s16 x, y, z;
};

/* Lamp that swings: two moving walls of light and a cone of four parts */
class Lamp : public Task
{
public:
    enum { eCone = 1, eWalls = 2 }; /* types that show one thing only */

    s32 area; /* -1: not known yet */
    s16 angle;
    s16 speed;
    s16 x;
    s16 scroll;
    s8 type;
    s8 hidden; /* -1: out of view */
    Vec3 pos;
    SVec rot;
    GradPoly cone[4][2];
    TrailPoly walls[2][2];
    ModePrim modes[4][2];

    Lamp(Task* parent, u32 id, Vec3* newPos, s8 newType); /* func_800AA250 */
    virtual s32 Update();                                 /* func_800AA5B4 */
    void DrawLight(s32);                                  /* func_800A9CA4 */

    /* The lamps are all in the first area */
    void FindArea()
    {
        if (D_800CA2E4->unk74 != 0 || area == -1)
        {
            Vec3 light = pos;

            light.x += 200;
            area = 0;
        }
    }
};

/* Makes a lamp in one of the known places */
extern "C" Lamp* func_800AA62C(Task* parent, u32 id, u16 no, s32 type);

#endif /* MAIN_LAMP_H */
