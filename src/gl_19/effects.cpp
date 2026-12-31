#include "gl_19/effects.h"

#define RANDOM(range) ((rand() - 0x3FFF) % (range))

/* Column of fire, then smoke */
s32 EffectPoint::BurnColumn()
{
    switch (step)
    {
    case 0:
    {
        Vec3 p = pos;

        for (s32 i = 0; i < 12; i++)
        {
            for (s32 j = 0; j < 4; j++)
            {
                p.x = pos.x + RANDOM(240);
                p.z = pos.z + RANDOM(240);
                func_8009B7F4(parent, id, unk28, &p, 1, 23, 0);
            }
            p.y -= 26;
        }
        time = 10;
        pos.y -= 240;
        step++;
        break;
    }
    case 1:
        if ((D_800CA2E4->frame & 3) == 3)
        {
            func_8009B7F4(parent, id, unk28, &pos, 1, 18, 0);
        }
        if (--time == 0)
        {
            return 1;
        }
        break;
    }
    return 0;
}

/* Splinters of a wall, then smoke */
s32 EffectPoint::BreakWall()
{
    switch (step)
    {
    case 0:
    {
        Vec3 p = pos;

        for (s32 i = 0; i < 8; i++)
        {
            for (s32 j = 0; j < 4; j++)
            {
                p.x = pos.x + RANDOM(600);
                p.z = pos.z + RANDOM(60);
                new Splinter(parent, id, unk28, p, 2);
            }
            p.y -= 60;
        }
        time = 10;
        pos.y -= 240;
        step++;
        break;
    }
    case 1:
        if ((D_800CA2E4->frame & 3) == 3)
        {
            func_8009B7F4(parent, id, unk28, &pos, 1, 18, 0);
        }
        if (--time == 0)
        {
            return 1;
        }
        break;
    }
    return 0;
}
