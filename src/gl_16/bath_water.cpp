#include "gl_16/bath_water.h"

ViewPlace D_800E5B20[] = {
    { -1, 0 }, { -1, 0 }, { -1, 0 }, { -1, 0 }, { -1, 0 }, { -1, 0 }, { -1, 0 }, { -1, 0 }, { 5, 48 }, { 4, 49 },
};

s32 BathWater::Update()
{
    switch (state)
    {
    case 0:
        rot.vz += speed.vz;
        speed.vz += -rot.vz >> 5;
        if (IsPulled())
        {
            state = 1;
            isEmpty = 1;
            D_800CA2E4->func_80063E08(&voice);
            D_800CA2E4->func_80063F30(0x173, param.unk04, &pos);
        }
        break;
    case 1:
        rot.vz += -rot.vz >> 4;
        pos.y += 2;
        if (pos.y > -60)
        {
            pos.y = -60;
            state = 2;
        }
        break;
    case 2:
        if (scale > 0)
        {
            scale -= 34;
        }
        else
        {
            scale = 0;
        }
        break;
    }

    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
    func_80045FDC(&matrix, angle.vz);
    func_80045E88(&matrix, 0, 0, 300);
    if (scale != 0x1000)
    {
        func_800460CC(&matrix, scale, scale, scale);
    }
    func_80045E88(&matrix, 0, 0, -300);
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        s32 part = D_800CA2E4->unk76;
        s32 n = D_800E5B20[part].view;
        if (n > 0)
        {
            view = D_800E5B20[part].area;
        }
        else
        {
            view = n;
        }
    }
    if (view != -1)
    {
        if (isEmpty == 0)
        {
            soundWait--;
            if (soundWait < 0)
            {
                soundWait = 45;
                D_800CA2E4->func_80063E4C(rand() & 1 ? 0x171 : 0x172, &voice, param.unk04, &pos, 0);
            }
        }
        s32 pri = D_800CA2E4->func_800677F0(param.unk04, view, &matrix, &model, 1);
        if (pri >= 0)
        {
            DrawModel(GetObjects(), &model, pri);
        }
    }
    return 0;
}

s32 BathWater::IsPulled()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

BathWater::~BathWater() {}

BathWater::BathWater(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    view = -1234;
    scale = 0x1000;
    state = 0;
    flags = 0;
    pos.Set(840, -200, -6080);
    rot.Set(0, 0, 50);
    angle.Set(0, 0, 0);
    speed.Set(0, 0, 0);
    model.func_80031C04(D_800C7664, 0x101A0017);
    if (IsPulled())
    {
        state = 2;
        pos.y = 173;
        isEmpty = 1;
    }
    else
    {
        isEmpty = 0;
    }
}

extern "C" BathWater* func_800E18A8(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param;
    SpawnParam* p = &param;

    p->unk04 = a1;
    p->type = type;
    p->flag = flag;
    p->unk10 = a2;

    return new BathWater(&param, parent, id);
}
