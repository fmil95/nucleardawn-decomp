#include "gl_08/burst.h"
#include "gl_08/model_effect.h"
#include "gl_29/explosion.h"

extern "C" void func_800932FC(Task* parent, s32 id, u32 color, s32, s32, s32); /* flash */

void Spark::Fade()
{
    switch (step)
    {
    case 0:
        scale = rand() % 3000 + 2000;
        start.x = pos.x + (rand() - 0x3FFF) % 150;
        start.z = pos.z + (rand() - 0x3FFF) % 150;
        step++;
        break;
    case 1:
        alpha -= 10;
        if (alpha < 0)
        {
            alpha = 0;
        }
        pos.x = start.x + (rand() - 0x3FFF) % 20;
        pos.z = start.z + (rand() - 0x3FFF) % 20;
        angle += 550;
        break;
    }
}

void EffectPoint::Blaze() { func_8009B7F4(parent, 8, unk28, &pos, 3, 13, 0); }

void Spark::Grow()
{
    switch (step)
    {
    case 0:
        scale = 1000;
        start = pos;
        step++;
        break;
    case 1:
        scale += 200;
        angle += 550;
        pos.x = start.x + (rand() - 0x3FFF) % 20;
        pos.z = start.z + (rand() - 0x3FFF) % 20;
        break;
    }
}

s32 EffectPoint::BurnWall()
{
    Vec3 p;

    if (D_800C5640->func_8001CBD8(flag, 0) == 0)
    {
        step = 0;
        D_800CA2E4->func_80063E08(voice);
        return 0;
    }
    switch (step)
    {
    case 0:
    {
        ShortVec3 places[4] = { { -400, 0, 5200 }, { 400, 0, 5200 }, { -400, 0, 4400 }, { 400, 0, 4400 } };

        pos.x = places[no].x;
        pos.y = places[no].y;
        pos.z = places[no].z;
        unk28 = 0;
        D_800CA2E4->func_80063E4C(0x105, voice, area, &pos, 0);
        time = 60;
        step++;
        break;
    }
    case 1:
        if ((D_800CA2E4->frame & 3) == 3)
        {
            p.x = pos.x + (rand() - 0x3FFF) % 30;
            p.y = pos.y + (rand() - 0x3FFF) % 50;
            p.z = pos.z + (rand() - 0x3FFF) % 50;
            func_8009B7F4(parent, id, unk28, &p, 3, 25, 0);
        }
        break;
    }
    return 0;
}

s32 EffectPoint::BurnFloor()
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
        pos.x = 0;
        pos.y = -1360;
        pos.z = -2000;
        unk28 = 0;
        D_800CA2E4->func_80063E4C(0x104, voice, area, &pos, 0);
        step++;
        break;
    case 1:
        if ((D_800CA2E4->frame & 7) == 7)
        {
            func_8009B7F4(parent, id, unk28, &pos, 3, 21, 0);
        }
        break;
    }
    return 0;
}

s32 EffectPoint::BurstDoor()
{
    Vec3 p;
    Matrix m;

    if (D_800C5640->func_8001CD64(flag) == 0)
    {
        return 0;
    }
    switch (step)
    {
    case 0:
        if (D_800C5640->func_8001CBD8(flag, 0))
        {
            step++;
        }
        else if (rand() < 0x1000)
        {
            p.x = (rand() - 0x3FFF) % 130 - 180;
            p.y = -600;
            p.z = 630;
            func_80045694(&m, 0, 0, 990);
            m.SetTrans(&p);
            new ModelEffect(parent, id, &m, 0, 0, 0);
        }
        break;
    case 1:
    {

        pos.x = -60;
        pos.y = -500;
        pos.z = 630;
        D_800C8000->func_80035C20(0x106);
        new SmokePillar(parent, id, 0, &pos, 0);
        func_8009B7F4(parent, id, 0, &pos, 3, 26, 0);
        func_800932FC(D_800CA2E4->GetObjects(), 8, 0xFFFF3300, 0, 0, 0);
        time = 4;
        step++;
        break;
    }
    case 2:
        for (s32 i = 0; i < 300 - (4 - time) * 6; i++)
        {
            if ((u16)rand() < 0x1800)
            {
                p.x = pos.x + (rand() - 0x3FFF) % 100;
                p.y = pos.y + (rand() - 0x3FFF) % 100;
                p.z = pos.z;
                m.SetTrans(&p);
                func_80045694(&m, -990, 0, 0);
                func_8004607C(&m, (rand() % 40 + 125) * 11);
                func_80045FDC(&m, (rand() % 50 + 340) * 11);
                new Fragment(parent, id, 0, &m, 0, area);
            }
        }
        p.x = pos.x + (rand() - 0x3FFF) % 100;
        p.y = pos.y + (rand() - 0x3FFF) % 100;
        p.z = pos.z;
        func_8009B7F4(parent, id, 0, &p, 3, 17, 0);
        if (--time == 0)
        {
            time = 100;
            step++;
        }
        break;
    case 3:
        if (--time == 0)
        {
            D_800C5640->func_8001CE18(flag, 2);
            step = 0;
        }
        break;
    }
    return 0;
}
