#include "gl_11/flap.h"

FlapInfo D_800E5EB8[] = {
    { 0x10100028, { 204, -455, 3976 } },
    { 0x10100029, { 312, -455, -3976 } },
};

Flap::Flap(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    flags = 0;
    pos.Set(D_800E5EB8[param.GetType()].pos.x, D_800E5EB8[param.GetType()].pos.y, D_800E5EB8[param.GetType()].pos.z);
    rot.Set(0, 0, 0);
    angle = 0;
    view = -1234;
    model.func_80031C04(D_800C7664, D_800E5EB8[param.GetType()].model);
    if (IsOpen())
    {
        rot.vx = -0x400;
        pos.y = 0;
        state = 1;
    }
    else
    {
        state = 0;
        angle = 0;
    }
}

s32 Flap::Update()
{
    switch (state)
    {
    case 0:
        angle += 40;
        if (angle > 0)
        {
            angle = 0;
        }
        if (IsOpen())
        {
            state = 1;
            D_800CA2E4->func_80063F30(0x134, param.unk04, &pos);
        }
        break;
    case 1:
        angle -= 40;
        if (angle < -0x400)
        {
            angle = -0x400;
        }
        if (!IsOpen())
        {
            state = 0;
            D_800CA2E4->func_80063F30(0x134, param.unk04, &pos);
        }
        break;
    }

    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
    func_80045FDC(&matrix, angle);
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800E1D68(&model);
        view = 0;
    }
    if (view != -1)
    {
        s32 pri = D_800CA2E4->func_800677F0(param.unk04, view, &matrix, &model, 1);
        if (pri >= 0)
        {
            DrawModel(GetObjects(), &model, pri);
        }
    }
    return 0;
}

s32 Flap::IsOpen()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

Flap::~Flap()
{
}

extern "C"
{

Flap* func_800E1CF0(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Flap(&param, parent, id);
}

inline void* func_800E1D68(Resource* model)
{
    return model->info;
}

} // extern "C"
