#include "gl_09/effects.h"

inline s32 GetPart() { return D_800CA2E4->unk76; }
inline s32 IsNear() { return GetPart() == 2 || GetPart() == 3 || GetPart() == 4; }

s32 EffectPoint::LeakPipe()
{
    if (D_800C5640->func_8001CBD8(flag, 0))
    {
        D_800CA2E4->func_80063E08(voice);
        step = 0;
        return 0;
    }
    switch (step)
    {
    case 0:
        pos.x = -180;
        pos.y = -1240;
        pos.z = -1020;
        unk28 = 0;
        step++;
        break;
    case 1:
        if (IsNear())
        {
            if ((D_800CA2E4->frame & 7) == 7)
            {
                func_8009B7F4(parent, id, unk28, &pos, 3, 19, 0);
            }
        }
        break;
    }
    return 0;
}

s32 EffectPoint::LeakValve()
{
    if (flag != 0 && D_800C5640->func_8001CBD8(flag, 0))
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
        if (D_800CA2E4->unk76 == 6 && (D_800CA2E4->frame & 7) == 7)
        {
            Vec3 p;

            p.x = 982;
            p.y = -760;
            p.z = 3632;
            func_8009B7F4(parent, id, unk28, &p, 3, 6, 0);
        }
        break;
    }
    return 0;
}
