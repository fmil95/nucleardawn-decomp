#include "gl_05/effects.h"

s32 EffectPoint::Leak()
{
    if (D_800C5640->func_8001CBD8(flag, 0))
    {
        step = 0;
        return 1;
    }
    Vec3 center;

    switch (step)
    {
    case 0:
    {
        ShortVec3 places[6] = {
            { -520, -544, 1360 }, { -520, -544, -208 }, { -520, -544, -1760 },
            { 520, -544, 1360 },  { 520, -544, -208 },  { 520, -544, -1760 },
        };

        pos.x = places[no].x;
        pos.y = places[no].y;
        pos.z = places[no].z;
        center.x = 0;
        center.y = places[no].y;
        center.z = places[no].z;
        unk28 = 0;
        step++;
        break;
    }
    case 1:
    {
        s32 far = 0;

        if (rand() > 256 || D_800CA2E4->unk76 == 0 || D_800CA2E4->unk76 == 4 || D_800CA2E4->unk76 == 5)
        {
            far = 1;
        }
        if (!far)
        {
            s16 sounds[2] = { 216, 217 };

            D_800CA2E4->func_80063F30(sounds[rand() & 1], 0, &pos);
            time = 15;
            step++;
        }
        break;
    }
    case 2:
        if ((D_800CA2E4->frame & 7) == 7)
        {
            center.x = pos.x;
            center.y = pos.y;
            center.z = pos.z;
            s8 kinds[6] = { 13, 13, 13, 0, 0, 0 };
            new Cloud(parent, id, unk28, &center, 3, kinds[no] + 9, 0);
        }
        if (--time == 0)
        {
            step = 1;
        }
        break;
    }
    return 0;
}

s32 Debris::Drift()
{
    switch (step)
    {
    case 0:
        r = D_800CE444[D_800CE5C4[kind].color].r;
        g = D_800CE444[D_800CE5C4[kind].color].g;
        b = D_800CE444[D_800CE5C4[kind].color].b;
        scale = D_800CE5C4[kind].scale;
        speedY = D_800CE5C4[kind].speedY;
        gravity = D_800CE5C4[kind].gravity;
        maxSpeedY = D_800CE5C4[kind].maxSpeedY;
        speed.x = D_800CE5C4[kind].speedX;
        speed.z = D_800CE5C4[kind].speedZ + rand() % D_800CE5C4[kind].randomZ;
        if (speed.x < 0)
        {
            angle = 1;
        }
        else
        {
            angle = 0;
        }
        step++;
        break;
    case 1:
        speed.x += D_800CE5C4[kind].accelX;
        if (angle)
        {
            if (speed.x > 0)
            {
                speed.x = -1;
            }
        }
        else
        {
            if (speed.x < 0)
            {
                speed.x = 1;
            }
        }
        pos.x += speed.x;
        pos.z += speed.z;
        speedY += gravity;
        if (speedY > maxSpeedY)
        {
            speedY = maxSpeedY;
        }
        pos.y += speedY;
        color -= D_800CE5C4[kind].fade;
        if (color < 0)
        {
            return 1;
        }
        scale += D_800CE5C4[kind].growth;
        if (scale > D_800CE5C4[kind].maxScale)
        {
            scale = D_800CE5C4[kind].maxScale;
        }
        break;
    }
    return 0;
}

/* Not matching yet: registers of the copy of the places */
INCLUDE_ASM("../asm/gl_05/nonmatchings/gl_05/effects", Leak__11EffectPoint);
