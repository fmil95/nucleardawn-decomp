#include "gl_12/smoke.h"
#include "gl_12/explosion.h"

/* The player is in the first three parts of the car */
inline s32 GetPart() { return D_800CA2E4->unk76; }

inline s32 IsNear() { return GetPart() == 0 || GetPart() == 1 || GetPart() == 2; }

s32 EffectPoint::SmokeHole()
{
    if (D_800C5640->func_8001CBD8(flag, 0) == 0)
    {
        D_800CA2E4->func_80063E08(voice);
        step = 0;
        return 0;
    }
    switch (step)
    {
    case 0:
    {
        ShortVec3 places[2] = { { -700, -1040, -4932 }, { -720, -1040, 380 } };

        pos.x = places[no].x;
        pos.y = places[no].y;
        pos.z = places[no].z;
        unk28 = 0;
        time = 150;
        step++;
        break;
    }
    case 1:
        if (--time == 0)
        {
            if (no == 0)
            {
                D_800CA2E4->func_80063E4C(0x137, voice, area, &pos, 0);
            }
            step++;
        }
        break;
    case 2:
        if (IsNear())
        {
            if ((D_800CDEA4 & 3) == 3)
            {
                func_8009B7F4(parent, id, unk28, &pos, 3, 5, 0);
            }
        }
        break;
    }
    return 0;
}
