#include "gl_29/explosion.h"

s32 Explosive::Explode()
{
    new Fireball(parent, id, unk28, &pos, 0, 17, (s8)area);
    Matrix m;

    *(Vec3*)m.t = pos;
    for (s32 i = 0; i < 23; i++)
    {
        func_80045694(&m, rand() % 0x1000, rand() % 0x1000, rand() % 0x1000);
        new Fragment(parent, id, unk28, &m, 6, area);
    }
    return 1;
}

s32 Explosive::Burn()
{
    new Fireball(parent, id, unk28, &pos, 0, rand() % 3 + 17, (s8)area);
    return 1;
}

s32 Explosive::Flash()
{
    new Fireball(parent, id, unk28, &pos, 0, 20, (s8)area);
    return 1;
}

s32 Explosive::Smoke()
{
    new SmokeColumn(parent, id, area, &pos, 2, 0);
    return 1;
}
