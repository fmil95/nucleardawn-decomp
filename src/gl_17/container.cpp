#include "gl_17/container.h"

Container::Container(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    rot.Set(0, 0, 0);
    view = -1234;
    model.func_80031C04(D_800C7664, 0x101F001A);

    platform = new Platform;
    platform->kind = 8;
    platform->SetOwner(param.GetOwner());
    platform->SetHeight(-40);
    platform->SetRadius(40);
    platform->SetAngle(rot.vy);
    platform->flags |= 1;
    D_800CB61C->func_80076BBC(platform);
    SetPlace();
}

s32 Container::Update()
{
    SetPlace();
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800DD49C(&model);
        view = 0;
    }
    if (view != -1)
    {
        matrix.SetRot(&rot);
        matrix.SetTrans(pos.x, pos.y, pos.z);
        s32 pri = D_800CA2E4->func_800677F0(param.unk04, view, &matrix, &model, 1);
        if (pri >= 0)
        {
            DrawModel(GetObjects(), &model, pri);
        }
    }
    return 0;
}

void Container::SetPlace()
{
    pos.Set(480, -919, 1760);
    rot.Set(0, -0xE3, 0);
    if (param.flag != 0 && (D_800C5640->func_8001CD64(param.flag) & 1))
    {
        pos.Set(720, -80, 2440);
        rot.Set(0, -0x155, 0);
    }
    platform->SetPos(&pos);
}

Container::~Container()
{
    if (platform != NULL)
    {
        D_800CB61C->func_80076B9C(platform);
        delete platform;
    }
}

extern "C"
{

Container* func_800DD424(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Container(&param, parent, id);
}

inline void* func_800DD49C(Resource* model)
{
    return model->info;
}

} // extern "C"
