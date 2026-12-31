#include "gl_20/effects.h"

inline s32 RandomAngle() { return rand() % 4096; }

s32 EffectPoint::Explode(s32 count)
{
    switch (step)
    {
    case 0:
        if (count == 0)
        {
            func_80035E40(D_800C8000, 0x1A8, 0xB33, -1);
        }
        else
        {
            D_800CA2E4->func_80063F30(0x26A, area, &pos);
        }
        time = 10;
        step++;
        /* fall through */
    case 1:
        func_8009B7F4(parent, id, unk28, &pos, 0, 21, area);
        {
            Matrix m;

            *(Vec3*)m.t = pos;
            for (s32 i = 0; i < 3; i++)
            {
                func_80045694(&m, RandomAngle(), RandomAngle(), RandomAngle());
                func_800B3068(malloc3(0xAC), parent, id, unk28, &m, 7, area);
            }
        }
        if (--time == 0)
        {
            for (s32 i = 0; i < count; i++)
            {
                func_8009B7F4(parent, id, unk28, &pos, 0, (rand() & 1) * 20 + 5, area);
            }
            time = 10;
            step++;
        }
        break;
    case 2:
        func_8009B7F4(parent, id, unk28, &pos, 0, 22, area);
        if (--time == 0)
        {
            return 1;
        }
        break;
    }
    return 0;
}

s32 EffectPoint::Smoke()
{
    func_8009B7F4(parent, id, unk28, &pos, 0, 23, area);
    return 1;
}

s32 EffectPoint::SparkCable()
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
    {
        ShortVec3 places[1] = { { -100, -830, 2040 } };

        pos.x = places[no].x;
        pos.y = places[no].y;
        pos.z = places[no].z;
        step++;
        break;
    }
    case 1:
        if ((rand() & 0xFFFF) < 0x3000U)
        {
            p.x = pos.x + rand() % 200;
            p.y = pos.y;
            p.z = pos.z + rand() % 30;
            func_8009B974(parent, id, &p, 3, 3, area);
            p.y = pos.y - 200;
            p.z = pos.z - 300;
            func_8009B974(parent, id, &p, 3, 15, area);
        }
        break;
    }
    return 0;
}

s32 EffectPoint::SparkRoof()
{
    Vec3 p;

    if (flag != 0 && D_800C5640->func_8001CBD8(flag, 0))
    {
        step = 0;
        D_800CA2E4->func_80063E08(voice);
        return 0;
    }
    switch (step)
    {
    case 0:
    {
        ShortVec2 places[1];
        places[0].y = 190;
        places[0].z = -1460;

        pos.x = 0;
        pos.y = places[no].y;
        pos.z = places[no].z;
        D_800CA2E4->func_80063E4C(0x20B, voice, area, &pos, 0);
        step++;
        break;
    }
    case 1:
        if ((rand() & 0xFFFF) < 0x3000U)
        {
            p.x = pos.x + (rand() - 0x3FFF) % 200;
            p.y = pos.y;
            p.z = pos.z;
            func_8009B974(parent, id, &p, 3, 3, area);
            p.y = pos.y - 150;
            p.z = pos.z + 50;
            func_8009B974(parent, id, &p, 3, 15, area);
        }
        break;
    }
    return 0;
}

s32 EffectPoint::SparkCoupling()
{
    Vec3 p;
    Matrix m;

    if (flag != 0 && D_800C5640->func_8001CBD8(flag, 0))
    {
        step = 0;
        return 0;
    }
    switch (step)
    {
    case 0:
    {
        s16 places[7] = { 1410, -1980, -570, -570, 1410, -1980, -660 };

        pos.x = 0;
        pos.y = -880;
        pos.z = places[no];
        step++;
        break;
    }
    case 1:
    {
        s8 areas[7] = { 4, 4, 5, 9, 10, 10 };

        m.Copy(&(D_800CB61C->models + areas[no])[0]->local);
        GetCameraPos(&p);
        if (abs(m.t[2] - p.z) < 14000)
        {
            if ((rand() & 0xFFFF) < 0x800U)
            {
                s32 outside = areas[no] == 0;

                func_8009B974(parent, id, &pos, 3, outside * 2 + 12, areas[no]);
            }
        }
        break;
    }
    }
    return 0;
}
