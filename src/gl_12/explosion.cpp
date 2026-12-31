#include "gl_12/explosion.h"

s32 EffectPoint::ExplodeWall()
{
    Vec3 p;

    if (D_800C5640->func_8001CBD8(flag, 0) == 0)
    {
        step = 0;
        return 0;
    }
    switch (step)
    {
    case 0:
        if (D_800C5640->func_8001CBD8(flag, 1))
        {
            step = 2;
        }
        else
        {
            D_800C8000->func_80035C20(0x138);
            p.x = -680;
            p.y = -640;
            p.z = -3600;
            unk28 = 0;
            time = 60;
            step++;
        }
        break;
    case 1:
        if (D_800CA2E4->frame & 1)
        {
            for (s32 i = 0; i < 8; i++)
            {
                p.x = -500;
                p.y = (rand() - 0x3FFF) % 300 - 640;
                p.z = (rand() - 0x3FFF) % 50 - 4000;
                func_8009B7F4(parent, id, unk28, &p, 3, 18, 0);
            }
        }
        if (--time == 0)
        {
            step++;
        }
        break;
    case 2:
        if ((D_800CDEA4 & 3) == 3)
        {
            p.x = -580;
            p.y = (rand() - 0x3FFF) % 50 - 620;
            p.z = (rand() - 0x3FFF) % 50 - 3840;
            func_8009B7F4(parent, id, unk28, &p, 3, 8, 0);
        }
        break;
    }
    return 0;
}
