#include "gl_05/hatch.h"
#include <inline_c.h>

HatchPlace D_800E3CF8[3] = {
    { { -296, -100, 1556 }, 0, 0, 0 },
    { { 308, -100, -120 }, 0, -0x800, 0 },
    { { 308, -100, -1564 }, 0, -0x800, 0 },
};

Hatch::Hatch(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(D_800E3CF8[param.GetType()].pos.x, D_800E3CF8[param.GetType()].pos.y, D_800E3CF8[param.GetType()].pos.z);

    s32 rx = D_800E3CF8[param.GetType()].rx;
    s32 ry = D_800E3CF8[param.GetType()].ry;
    s32 rz = D_800E3CF8[param.GetType()].rz;
    rot.Set(rx, ry, rz);
    view = -1234;
    flags = 0;
    models[0].func_80031C04(D_800C7664, 0x10050000);
    models[1].func_80031C04(D_800C7664, 0x10050001);

    Vec3 center;
    center.Set(pos.x, 0, pos.z);

    platform = new Platform;
    platform->kind = 8;
    platform->SetOwner(param.GetOwner());
    platform->SetPos(&center);
    platform->SetHeight(-120);
    platform->SetRadius(400);
    platform->SetAngle(0);
    platform->flags |= 1;
    D_800CB61C->func_80076BBC(platform);

    if (IsOpen())
    {
        angle = -0x600;
        state = 1;
    }
    else
    {
        angle = 0;
        state = 0;
    }
}

s32 Hatch::Update()
{
    switch (state)
    {
    case 0:
        if (IsOpen())
        {
            state = 1;
            D_800CA2E4->func_80063F30(222, param.unk04, &pos);
        }
        break;
    case 1:
        angle -= 45;
        if (angle < -0x600)
        {
            angle = -0x600;
        }
        break;
    }

    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800E1EAC(models);
        view = 0;
    }
    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
    if (view != -1)
    {
        s32 pri = D_800CA2E4->func_80059BC0(param.unk04, view, &matrix, 1200, 0, 1);
        if (pri >= 0)
        {
            DrawModel(GetObjects(), &models[0], pri);
            func_800300C4(angle, (MATRIX*)PSX_SPAD(0x1F8003DC));
            gte_SetRotMatrix((MATRIX*)PSX_SPAD(0x1F8003DC));
            DrawModel(GetObjects(), &models[1], pri);
        }
    }
    return 0;
}

s32 Hatch::IsOpen()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

Hatch::~Hatch()
{
    if (platform != NULL)
    {
        D_800CB61C->func_80076B9C(platform);
        delete platform;
    }
}

extern "C"
{

Hatch* func_800E1E34(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Hatch(&param, parent, id);
}

inline void* func_800E1EAC(Resource* model)
{
    return model->info;
}

} // extern "C"
