#include "gl_22/gl_22.h"

s16 D_800E2D60[2] = { 0x7FFF, 0x7FFF };

EnemyInfo D_800E2D64[] = {
    {
        0xCD, 0, { { 13, 36, 0, 4, 2 }, 3 },
        0x500, 0x60001, 0, D_800E2D60,
        { 341, 1600, 4000, 56, 48, -1, 0, 0 }, 0,
    },
};

MissileStart D_800E2D98[] = {
    { 300, -440, 0, 120 },
    { 0, -440, 0, 100 },
    { -300, -440, 0, 80 },
    { 300, -160, 0, 60 },
    { 0, -160, 0, 40 },
    { -300, -160, 0, 20 },
};

s32 D_800E2DF8 = 0;
s32 D_800E2DFC = 0;

extern "C"
{

s32 func_800E1804(EnemyParam* param)
{
    EnemyInfo* info = &D_800E2D64[param->no];
    EnemyHead head;

    head.stat = info->stat;
    param->stat = head.stat;
    (*func_80058D04(param))->unk16 = info->unk00;
    switch (param->stat.type)
    {
    case 0: case 1: case 3: case 4: case 5: case 6: case 8:
    case 10: case 11: case 12: case 13: case 14: case 15:
    case 16: case 17: case 18: case 19: case 20:
        break;
    case 2:
    case 7:
    case 9:
    default:
        func_800E1914(1, "EnemyCreate Error %d\n", param->stat.type);
        break;
    }
    return 0;
}

void func_800E1914(s32 level, const char* format, ...)
{
}

s32 func_800E1928(void)
{
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        D_800CA2E4->func_8006B218(0x37, 0x3E, -1, -1);
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(D_800CA2E4->func_8006AD3C());
        D_800CA2E4->func_8006B274(0);
        D_800CA2E4->func_8006B23C(-1, -1, -1, -1, -1, -1, -1, -1);
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800E2DF8 = D_800CA2E4->func_8006C398();
        if (D_800CA2E4->func_800643C8() == 13 || D_800CA2E4->func_800643C8() == 14)
        {
            D_800CA2E4->func_8006A574();
        }
        else
        {
            D_800CA2E4->func_8006A5A0();
        }
        D_800CA2E4->unk17C = 0x1C000004;
        D_800CA2E4->unk180 = 0x1C000084;
        D_800CA2E4->func_80067208(0x1000000, 0);
        D_800CA2E4->func_80067208(0x1000001, 1);
        D_800CA2E4->func_80067208(0x1000002, 2);
        D_800CA2E4->func_80067208(0x1000003, 3);
        D_800CA2E4->func_80067208(0x1000004, 4);
        D_800CA2E4->func_80067208(0x1000005, 5);
        D_800CA2E4->func_80067208(0x1000006, 6);
        D_800CA2E4->func_80067208(-1, 7);
        D_800CA2E4->func_80067208(0x1000008, 8);
        D_800CA2E4->func_80067208(0x1000009, 9);
        D_800CA2E4->func_80067208(0x100000a, 10);
        D_800CA2E4->func_80067208(0x100000b, 11);
        D_800CA2E4->func_80067208(0x100000c, 12);
        D_800CA2E4->func_80067208(0x100000d, 13);
        D_800CA2E4->func_80067208(0x100000e, 14);
        D_800CA2E4->func_80067208(0x100000f, 15);
        D_800CA2E4->func_800670CC(0x14);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(0, 0, 0);
        s32 area = D_800CA2E4->func_8006AD3C();
        func_800DFBF4();
        D_800CA2E4->func_8006647C(area);
        D_800CA2E4->func_8006473C(12, 1, 11, 0x2B);
        D_800CA2E4->func_8006473C(11, 1, 10, 0x2B);
        D_800CA2E4->func_8006473C(10, 1, 9, 0x2B);
        D_800CA2E4->func_8006473C(9, 1, 8, 0x13);
        D_800CA2E4->func_8006473C(6, 1, 5, 0x2B);
        D_800CA2E4->func_8006473C(5, 1, 4, 0x2B);
        D_800CA2E4->func_8006473C(4, 1, 3, 0x2B);
        D_800CA2E4->func_8006473C(3, 1, 2, 0x2B);
        D_800CA2E4->func_8006473C(2, 1, 1, 0x2B);
        D_800CA2E4->func_8006473C(1, 1, 0, 0x11);
    }
    if (IsEnd())
    {
        if (D_800E2DF8 != 0)
        {
            D_800CA2E4->func_8006A574();
        }
        else
        {
            D_800CA2E4->func_8006A5A0();
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065CD4(0, 0, 0);
    }
    func_800E2C60();

    D_800CA2E4->step = -1;
    if (IsStepStart())
    {
    }
    SetStep(1);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800E2DFC = 0;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 13)
            {
                if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 0)
                {
                    if (IsAlarm())
                    {
                        if (IsAction(0x15) || IsAction(0x16) || IsAction(0x17))
                        {
                            D_800CA2E4->func_80065F18(0xFFF92900, 0, D_800CA2E4->func_800647CC(0));
                            D_800CA2E4->func_80065F18(0xFFF92901, 0, D_800CA2E4->func_800647CC(0));
                            D_800CA2E4->func_80065F18(0xFFF92902, 0, D_800CA2E4->func_800647CC(0));
                            D_800CA2E4->func_80065F18(0xFFF92903, 0, D_800CA2E4->func_800647CC(0));
                            D_800CA2E4->func_80065F18(0xFFF92904, 0, D_800CA2E4->func_800647CC(0));
                            D_800CA2E4->func_80065F18(0xFFF92905, 0, D_800CA2E4->func_800647CC(0));
                            D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 1);
                            D_800CA2E4->func_80063B0C(180, 0, 3);
                            D_800CA2E4->func_80066ADC(0x2D, -1);
                            D_800CA2E4->func_80066CC4(0x20, -1);
                            D_800CA2E4->func_8005FAD0(1, 180);
                        }
                    }
                }
                else if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 1)
                {
                    if (++D_800E2DFC == 20)
                    {
                        D_800CA2E4->func_8006697C(2, 0x82, 0x1000, 0x80);
                    }
                    if (D_800E2DFC == 150)
                    {
                        D_800CA2E4->func_80066CC4(0x14, 0x200);
                    }
                    if (D_800E2DFC > 240 && D_800CA2E4->unk260->unk1D0 == 3)
                    {
                        D_800CA2E4->func_800643F4(14);
                        D_800CA2E4->func_800673E8(-1);
                    }
                }
            }
        }
    }
    func_800DEC24();
    func_800DF910();
    return result;
}

void func_800E21BC(ParticleWork* work)
{
    switch (work->step)
    {
    case 0:
        work->scale = 8000;
        work->unk69 = -1;
        work->step++;
        /* fallthrough */
    case 1:
        work->unk74 += 60;
        work->unk7C += 60;
        work->scale += 500;
        if (work->scale > 30000)
        {
            work->scale = 30000;
        }
        break;
    }
}

s32 func_800E223C(FlashWork* work)
{
    work->size.y -= 400;
    work->size.x += 800;
    work->size.z += 1500;
    func_8009B7F4(work->unk34, work->unk2C, 0, &work->size, 3, 7, work->unk30);
    return 1;
}

} // extern "C"

Missile::Missile(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2), param(*p)
{
    model = new Model;
    model->func_8004F2E0(D_800CA2E4->unk2A8->unk58->unk30->unk16C->model);

    Ref<ModelNode> node;
    node = new ModelNode;
    node->model = model;
    AddNode(&node->link);
    D_800C8004->objects.func_80032024(&obj);
    obj.node = node;
    obj.model = model;
    obj.resource.func_80031C04(D_800C7664, 0x8060027);
    obj.Hide();
    rot.Set(0, 0x800, 0);
    rotOffset.Set(0, 0, 0);
    pos.Set(D_800E2D98[param.GetType()].x, D_800E2D98[param.GetType()].y, D_800E2D98[param.GetType()].z);
    delay = D_800E2D98[param.GetType()].delay;
    unk58 = -1234;
    unk5C = 0;
    unk60 = 0;
    state = 0;
    count = 0;
    speed = 0;
    if (IsStarted())
    {
        done = 1;
    }
    else
    {
        done = 0;
    }
    light = NULL;
}

s32 Missile::Update()
{
    s32 sound;

    if (done)
    {
        return 1;
    }

    LVec dir;
    Matrix33 m;
    dir.Set(0, 0, 0x400);
    func_80045694((MATRIX*)&m, rot.vx, rot.vy, rot.vz);
    func_80070270(&dir, (MATRIX*)&m, &dir);
    pos.x += speed * dir.vx / 0x400;
    pos.y += speed * dir.vy / 0x400;
    pos.z += speed * dir.vz / 0x400;
    sound = -1;

    switch (state)
    {
    case 0:
        if (IsStarted())
        {
            state = 1;
        }
        break;
    case 1:
        if (delay-- < 0)
        {
            state = 2;
            speed = 100;
            count = 0;
            obj.Show();
            light = new Effect(2, 8);
            D_800C8978->func_80040210(5);
            sound = 0x200;
            if (param.type >= 4)
            {
                new Smoke(GetParent(), 0x32, 0, id, 8, 0, pos);
            }
        }
        break;
    case 2:
        if (speed < 0x300)
        {
            speed += 4;
        }
        if (count == 20)
        {
            obj.resource.func_80031C04(D_800C7664, 0x8060028);
        }
        if (count > 100)
        {
            done = 1;
        }
        break;
    case 99:
        speed = 0;
        break;
    }

    func_80045694(&model->local, rot.vx + rotOffset.vx, rot.vy, rot.vz);
    model->local.SetTrans(pos.x, pos.y, pos.z);

    MATRIX view;
    model->func_8004F0E0(&view, D_800C8004->camera);
    D_800CA2E4->func_800645D0(&view, &view, 8);
    if (param.GetType() == 5)
    {
        D_800CA388 = 8;
        D_800CA38C.Set(view.t[0], view.t[1], view.t[2]);
    }
    if (state == 2)
    {
        if (count < 20)
        {
            if (param.GetType() >= 4)
            {
                func_80045E88(&view, (rand() - 0x3FFF) % 100, (rand() - 0x3FFF) % 100, -500);
            }
            smokePos.Copy(view.t);
            new Smoke(GetParent(), 0x31, 0, id, 8, 0, smokePos);
        }
        else if ((count - 20) % 2 == 1)
        {
            func_80045E88(&view, (rand() - 0x3FFF) % 100, (rand() - 0x3FFF) % 100, -500);
            smokePos.Copy(view.t);
            new Smoke(GetParent(), 0x31, 0, id, 8, 0, smokePos);
        }
        func_80045E88(&view, 0, 0, -700);
        func_8004607C(&view, 0x400);
        if (light != NULL)
        {
            light->func_800C3100(0, view, 0);
        }
        if (sound != -1)
        {
            D_800CA2E4->func_80064050(sound);
        }
    }
    count++;
    return 0;
}



s32 Missile::IsStarted()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : unk5C & 1;
}

Missile::~Missile()
{
    if (light != NULL)
    {
        delete light;
    }
}

extern "C"
{



Missile* func_800E2B54(s32 unused, s16 a1, s16 a2, s16 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Missile(&param, parent, id);
}



inline void func_800E2C60(void)
{
    SetStep(0);
    if (IsStep())
    {
        if (IsStepStart())
        {
        }
        if (IsStepMain())
        {
        }
        if (IsEnd())
        {
        }
    }
}

} // extern "C"
