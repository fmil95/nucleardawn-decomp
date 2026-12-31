#include "gl_27/effects.h"

inline s32 RandomAngle() { return rand() % 4096; }

/* A burst and then smoke */
s32 EffectPoint::Burst()
{
    Matrix m;

    switch (step)
    {
    case 0:
        D_800CA2E4->func_80063F30(0x1A7, area, &pos);
        func_800B3470(malloc3(0x30), this, id, area, 4, 0, &pos);
        *(Vec3*)m.t = pos;
        for (s32 i = 0; i < 10; i++)
        {
            func_80045694(&m, RandomAngle(), RandomAngle(), RandomAngle());
            func_800B3068(malloc3(0xAC), parent, id, unk28, &m, 5, area);
        }
        time = 10;
        step++;
        break;
    case 1:
        if ((D_800CA2E4->frame & 3) == 3)
        {
            Vec3 p;

            p = pos;
            p.x += (rand() & 0xFFFF) % 100 - 100;
            p.z += (rand() & 0xFFFF) % 100 - 100;
            func_8009B7F4(parent, id, unk28, &p, 0, 13, area);
            p = pos;
            p.x += (rand() & 0xFFFF) % 100 - 100;
            p.z += (rand() & 0xFFFF) % 100 - 100;
            func_8009B7F4(parent, id, unk28, &p, 0, 14, area);
        }
        if (--time == 0)
        {
            return 1;
        }
        break;
    }
    return 0;
}

s32 EffectPoint::Flicker()
{
    s32 kind;

    if (rand() & 1)
    {
        kind = 29;
    }
    else
    {
        kind = (rand() & 1) + 18;
    }
    func_8009B7F4(parent, id, unk28, &pos, 0, kind, area);
    return 1;
}
