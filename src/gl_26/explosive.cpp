#include "gl_26/explosive.h"

s32 Explosive::Explode()
{
    Matrix m;

    m.Identity();
    for (s32 i = 0; i < 7; i++)
    {
        Vec3 p = pos;

        p.x += (rand() - 0x3FFF) % 150;
        p.z += (rand() - 0x3FFF) % 150;
        func_8009B7F4(parent, id, unk28, &p, 0, 2, area);
        *(Vec3*)m.t = p;
        new Burst(&m, area, (rand() & 1) + 1);
    }
    return 2;
}

void TurnLight::Turn()
{
    switch (step)
    {
    case 0:
        if (kind == 1)
        {
            r = 120;
            g = 120;
            b = 255;
        }
        angle = 0;
        step++;
        /* fall through */
    case 1:
        angle += 230;
        unk70 += 550;
        break;
    }
}

s32 Explosive::Smoke()
{
    s32 i = 26;

    do
    {
        Vec3 p = pos;

        p.x += (rand() - 0x3FFF) % 50;
        p.z += (rand() - 0x3FFF) % 50;
        func_8009B7F4(parent, id, unk28, &p, 0, i, area);
        i++;
    } while (i < 28);
    return 1;
}

s32 Burner::Burn()
{
    switch (step)
    {
    case 0:
        func_8009B7F4(parent, id, unk28, &pos, 0, 0, area);
        time = 4;
        step++;
        break;
    case 1:
        if (D_800CA2E4->frame % 4U == 3)
        {
            func_8009B7F4(parent, id, unk28, &pos, 0, 6, area);
        }
        if (--time == 0)
        {
            return 1;
        }
        break;
    }
    return 0;
}
