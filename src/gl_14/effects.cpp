#include "gl_14/effects.h"

s32 EffectPoint::SmokeCorridor()
{
    if (D_800C5640->func_8001CBD8(flag, 0))
    {
        step = 0;
        return 0;
    }
    switch (step)
    {
    case 0:
        unk28 = 0;
        step++;
        break;
    case 1:
        if (D_800CA2E4->unk76 == 8 && (D_800CA2E4->frame & 7) == 7)
        {
            Vec3 p;
            s16 x[2];
            s32 i;

            do
            {
                x[0] = 470;
            } while (0);
            i = 0;
            x[1] = 145;
            p.y = -600;
            p.z = -3850;
            for (; i < 2; i++)
            {
                p.x = x[i];
                func_8009B7F4(parent, id, unk28, &p, 3, 0, 0);
            }
        }
        break;
    }
    return 0;
}

s32 EffectPoint::ExplodeColumn()
{
    for (s32 i = 0; i < 5; i++)
    {
        s32 kind = 1;
        if (i > 2)
        {
            kind = 11;
        }
        if (i > 3)
        {
            kind = 9;
        }
        func_8009B7F4(parent, id, unk28, &pos, 1, kind, 0);
        pos.y -= 60;
    }
    return 1;
}
