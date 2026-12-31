#pragma implementation "effect.h"
#include "main/effect.h"
#include "main/blast.h"
#include "main/debris.h"
#include "main/effect_sprite.h"
#include "main/ray.h"
#include "main/scrap.h"
#include "main/shock_wave.h"


/* In the overlays */
class Spark : public Task
{
public:
    u8 unk1C[0x88];

    Spark(Task* parent, u32 id); /* func_800DC340 */
};

class Spark2 : public Task
{
public:
    u8 unk1C[0x88];

    Spark2(Task* parent, u32 id); /* func_800DECEC */
};

/* Degrees to the units of the angles */
#define ANGLE(degrees) ((degrees) * 11)

s32 D_800CDEA4 = 0; /* frame counter */

s32 Effect::Update()
{
    s32 i;
    s32 j;
    s32 count;
    Matrix m;
    Vec3 p;

    switch (kind)
    {
    case 0:
        if (func_800E2FA4())
        {
            return 1;
        }
        break;
    case 1:
        if (func_800E121C())
        {
            return 1;
        }
        break;
    case 2:
        if (func_800DE7F8())
        {
            return 1;
        }
        break;
    case 3:
        if (func_800DF1E4())
        {
            return 1;
        }
        break;
    case 4:
        if (func_800E44E0())
        {
            return 1;
        }
        break;
    case 5:
        if (func_800E28E8())
        {
            return 1;
        }
        break;
    case 12:
        if (func_800E43B8())
        {
            return 1;
        }
        break;
    case 6:
        if (func_800E29FC())
        {
            return 1;
        }
        break;
    case 7:
        if (func_800E125C())
        {
            return 1;
        }
        break;
    case 8:
        if (func_800DE5F8())
        {
            return 1;
        }
        break;
    case 9:
        if (func_800DE9E4())
        {
            return 1;
        }
        break;
    case 10:
        if (func_800DEA20())
        {
            return 1;
        }
        break;
    case 11:
        if (func_800E2648())
        {
            return 1;
        }
        break;
    case 13:
        func_800E30D0();
        return 1;
    case 19:
    case 46:
    case 57:
        return 1;
    case 15:
        switch (step)
        {
        case 0:
            {
                p = pos;

                for (i = 0; i < 8; i++)
                {
                    for (j = 0; j < 4; j++)
                    {
                        p.x = pos.x + (rand() - 0x3FFF) % 240;
                        p.z = pos.z + (rand() - 0x3FFF) % 240;
                        new Scrap(parent, id, pri, p, 0);
                    }
                    p.y -= 60;
                }
                time = 10;
                pos.y -= 240;
                step++;
                break;
            }
        case 1:
            if ((D_800CA2E4->frame & 3) == 3)
            {
                func_8009B7F4(parent, id, pri, &pos, 1, 18, 0);
            }
            if (--time == 0)
            {
                return 1;
            }
            break;
        }
        break;
    case 39:
        switch (step)
        {
        case 0:
            time = 20;
            step++;
        case 1:
            func_8009B7F4(parent, id, pri, &pos, 0, 10, area);
            if (--time == 0)
            {
                return 1;
            }
            break;
        }
        break;
    case 14:
    case 16:
        switch (step)
        {
        case 0:
            {
                p = pos;

                i = 0;
                while (1)
                {
                    if (i >= 2)
                    {
                        break;
                    }
                    for (j = 0; j < 2; j++)
                    {
                        p.x = pos.x + (rand() - 0x3FFF) % 240;
                        p.z = pos.z + (rand() - 0x3FFF) % 240;
                        func_8009B7F4(parent, id, pri, &p, 1, 0, area);
                    }
                    p.y -= 60;
                    i++;
                }
                p = pos;
                p.y -= 10;
                new ShockWave(parent, id, area, &p, 1, pri);
                time = 30;
                new Blast(this, id, area, 0, (u8)no, &pos);
                p = pos;
                func_8009B7F4(parent, id, pri, &p, 1, 20, area);
                func_8009B7F4(parent, id, pri, &p, 1, 24, area);
                step++;
                break;
            }
        case 1:
            if ((D_800CA2E4->frame & 3) == 3)
            {
                Vec3 q = pos;

                func_8009B7F4(parent, id, pri, &q, 1, 21, area);
            }
            if (--time == 0)
            {
                return 1;
            }
            break;
        }
        break;
    case 18:
        if (func_800E0F54())
        {
            return 1;
        }
        break;
    case 20:
        func_8009B7F4(parent, id, pri, &pos, 1, 15, 0);
        return 1;
    case 21:
        func_8009B7F4(parent, id, pri, &pos, 1, 16, area);
        return 1;
    case 22:
        func_8009B7F4(parent, id, pri, &pos, 1, 17, area);
        return 1;
    case 23:
        func_8009B7F4(parent, id, pri, &pos, 1, 14, area);
        return 1;
    case 24:
        if (func_800E0D84())
        {
            return 1;
        }
        break;
    case 28:
        func_8009B7F4(parent, id, pri, &pos, 0, 1, area);
        return 1;
    case 29:
        func_8004602C(&matrix, 0x200);
        new Debris(parent, id, &matrix, 10, pri, area);
        return 1;
    case 30:
        func_8004602C(&matrix, 0x200);
        new Debris(parent, id, &matrix, 0, pri, area);
        return 1;
    case 31:
        func_8004602C(&matrix, 0x200);
        new Debris(parent, id, &matrix, 1, pri, area);
        return 1;
    case 32:
        switch (step)
        {
        case 0:
            {
                m.Copy(&matrix);

                func_8004607C(&m, -0x400);
                new Debris(parent, id, &m, 2, pri, area);
                m.Copy(&matrix);
                func_8004607C(&m, ANGLE(rand() % 20 + 175));
                func_80045FDC(&m, ANGLE(rand() % 40 + 350));
                new Ray(parent, id, pri, &m, 1, area);
                time = 4;
                step++;
                break;
            }
        case 1:
            if ((D_800CA2E4->frame & 3) == 3)
            {
                func_8009B7F4(parent, id, pri, (Vec3*)matrix.t, 0, 6, area);
            }
            if (--time == 0)
            {
                return 1;
            }
            break;
        }
        break;
    case 33:
        switch (step)
        {
        case 0:
            {
                m.Copy(&matrix);

                func_8004607C(&m, -0x400);
                new Debris(parent, id, &m, 3, pri, area);
                for (i = 0; i < 3; i++)
                {
                    m.Copy(&matrix);
                    func_8004607C(&m, ANGLE(rand() % 80 + 320));
                    func_80045FDC(&m, ANGLE(rand() % 60 + 150));
                    new Ray(parent, id, pri, &m, 1, area);
                }
                time = 4;
                step++;
                break;
            }
        case 1:
            if ((D_800CA2E4->frame & 3) == 3)
            {
                func_8009B7F4(parent, id, pri, (Vec3*)matrix.t, 0, 6, area);
            }
            if (--time == 0)
            {
                return 1;
            }
            break;
        }
        break;
    case 34:
        switch (step)
        {
        case 0:
            {
                m.Copy(&matrix);

                func_8004607C(&m, -0x400);
                new Debris(parent, id, &m, 5, pri, area);
                time = 7;
                step++;
                break;
            }
        case 1:
            if ((D_800CA2E4->frame & 3) == 3)
            {
                func_8009B7F4(parent, id, pri, (Vec3*)matrix.t, 0, 6, area);
            }
            if (--time == 0)
            {
                return 1;
            }
            break;
        }
        break;
    case 35:
        {
            func_8009B7F4(parent, id, pri, (Vec3*)matrix.t, 0, 13, area);
            count = 0;
            while (1)
            {
                if (count >= 4)
                {
                    break;
                }
                p.y = matrix.t[1] + (rand() - 0x3FFF) % 50;
                p.x = matrix.t[0] + (rand() - 0x3FFF) % 50;
                p.z = matrix.t[2] + (rand() - 0x3FFF) % 50;
                func_8009B7F4(parent, id, pri, &p, 0, 9, area);
                count++;
            }
            return 1;
        }
    case 36:
        switch (step)
        {
        case 0:
            {
                m.Copy(&matrix);

                func_8004607C(&m, -0x400);
                new Debris(parent, id, &m, 4, pri, area);
                for (i = 0; i < 3; i++)
                {
                    m.Copy(&matrix);
                    func_8004607C(&m, ANGLE(rand() % 80 + 320));
                    func_80045FDC(&m, ANGLE(rand() % 60 + 150));
                    new Ray(parent, id, pri, &m, 2, area);
                }
                time = 7;
                step++;
                break;
            }
        case 1:
            if ((D_800CA2E4->frame & 3) == 3)
            {
                func_8009B7F4(parent, id, pri, (Vec3*)matrix.t, 0, 6, area);
            }
            if (--time == 0)
            {
                return 1;
            }
            break;
        }
        break;
    case 37:
        if (func_800E6F10())
        {
            return 1;
        }
        break;
    case 41:
        if (func_800E6DF8())
        {
            return 1;
        }
        break;
    case 38:
        if (func_800E6BF8())
        {
            return 2;
        }
        break;
    case 40:
        new Blast(this, id, area, 0, 0, &pos);
    case 42:
        switch (step)
        {
        case 0:
            {
                *(Vec3*)m.t = pos;
                for (i = 0; i < 23; i++)
                {
                    func_80045694(&m, rand() % 0x1000, rand() % 0x1000, rand() % 0x1000);
                    new Ray(parent, id, pri, &m, 5, area);
                }
                time = 10;
                step++;
                break;
            }
        case 1:
            if (D_800CA2E4->frame & 1)
            {
                p = pos;

                p.x += (rand() & 0xFFFF) % 100 - 100;
                p.z += (rand() & 0xFFFF) % 100 - 100;
                func_8009B7F4(parent, id, pri, &p, 0, 13, area);
                p = pos;
                p.x += (rand() & 0xFFFF) % 100 - 100;
                p.z += (rand() & 0xFFFF) % 100 - 100;
                func_8009B7F4(parent, id, pri, &p, 0, 14, area);
            }
            if (--time == 0)
            {
                return 1;
            }
            break;
        }
        break;
    case 43:
        func_800E29B4();
        return 1;
    case 44:
        func_800E2AFC();
        return 1;
    case 45:
        func_800E2B90();
        return 1;
    case 47:
        func_800E2BF0();
        return 1;
    case 48:
        if (func_800DE310(no))
        {
            return 1;
        }
        break;
    case 49:
        func_800DE5B0();
        return 1;
    case 50:
        func_800E223C();
        return 1;
    case 51:
        D_800CA2E4->func_80063F30(no, area, &pos);
        func_8009B7F4(parent, id, pri, &pos, 0, 28, area);
        return 1;
    case 52:
        func_800E8C00();
        return 1;
    case 53:
        if (func_800E8890())
        {
            return 1;
        }
        break;
    case 54:
        func_800E24FC();
        return 1;
    case 25:
        func_8009B7F4(parent, id, pri, &pos, 2, 0, area);
        return 1;
    case 58:
        func_8009B7F4(parent, id, pri, &pos, 3, 11, area);
        return 1;
    case 26:
        for (j = 0; j < 12; j++)
        {
            if (rand() < 3000)
            {
                new Spark(parent, id);
            }
        }
        break;
    case 27:
        for (j = 0; j < 12; j++)
        {
            if (rand() < 3000)
            {
                new Spark2(parent, id);
            }
        }
        break;
    case 55:
        func_8004602C(&matrix, 0x200);
        new Debris(parent, id, &matrix, 12, pri, area);
        return 1;
    case 59:
        func_8004602C(&matrix, 0x200);
        new Debris(parent, id, &matrix, 13, pri, area);
        return 1;
    case 56:
        func_8004602C(&matrix, 0x200);
        new Debris(parent, id, &matrix, 11, pri, area);
        return 1;
    }
    D_800CDEA4++;
    return 0;
}

Effect::~Effect()
{
    D_800CA2E4->func_80063E08(voice);
    delete voice;
}

Effect::Effect(s16 newKind, s32 newPri, s32 newArea, MATRIX* m) : Task(D_800CA374, 0x91, eEnabled)
{
    parent = D_800CA374;
    kind = newKind;
    pri = newPri;
    id = 0x91;
    area = newArea;
    matrix.Copy((Matrix*)m);
    step = 0;
    voice = new Voice;
}

Effect::Effect(Task* newParent, s16 newKind, s32 newPri, s32 newId, s32 newArea, MATRIX* m) : Task(newParent, newId, eEnabled)
{
    parent = newParent;
    kind = newKind;
    pri = newPri;
    id = newId;
    area = newArea;
    matrix.Copy((Matrix*)m);
    step = 0;
    voice = new Voice;
}

Effect::Effect(Task* newParent, s16 newKind, s32 newPri, s32 newId, s32 newArea, s32 newNo, Vec3 newPos)
    : Task(newParent, newId, eEnabled)
{
    parent = newParent;
    kind = newKind;
    pri = newPri;
    id = newId;
    area = newArea;
    no = newNo;
    pos = newPos;
    step = 0;
    voice = new Voice;
}

Effect::Effect(Task* newParent, s16 newKind, s32 newId, s32 newArea, s32 newNo, s32 newFlag) : Task(newParent, newId, eEnabled)
{
    parent = newParent;
    kind = newKind;
    id = newId;
    step = 0;
    area = newArea;
    no = newNo;
    flag = newFlag;
    voice = new Voice;
}
