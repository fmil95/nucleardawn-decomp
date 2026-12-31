#include "gl_16/smoke.h"

inline s32 GetPart() { return D_800CA2E4->unk76; }
inline s32 IsNear() { return GetPart() == 5 || GetPart() == 10; }

s32 EffectPoint::SmokeBox()
{
    if (flag != 0 && D_800C5640->func_8001CBD8(flag, 0))
    {
        step = 0;
        return 0;
    }
    switch (step)
    {
    case 0:
        pos.x = -70;
        pos.y = -600;
        pos.z = -7000;
        unk28 = 0;
        step++;
        break;
    case 1:
        if (IsNear())
        {
            if ((D_800CA2E4->frame & 3) == 3)
            {
                Vec3 p;
                p.x = pos.x + rand() % 30;
                p.y = pos.y + rand() % 30;
                p.z = pos.z;
                func_8009B7F4(parent, id, unk28, &p, 3, 2, 0);
            }
        }
        break;
    }
    return 0;
}
