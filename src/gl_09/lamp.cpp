#include "gl_09/lamp.h"

s32 Lamp::Update()
{
    if (isOn != IsSet())
    {
        isOn = IsSet();
        if (isOn)
        {
            model.func_80031C04(D_800C7664, 0x100C0001);
        }
        else
        {
            model.func_80031C04(D_800C7664, 0x100C0002);
        }
    }
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800E4974(&model);
        view = 0;
    }
    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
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

s32 Lamp::IsSet()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

Lamp::~Lamp() {}

Lamp::Lamp(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(720, 0, -2720);
    rot.Set(0, 0, 0);
    view = -1234;
    flags = 0;
    isOn = IsSet();
    if (isOn)
    {
        model.func_80031C04(D_800C7664, 0x100C0001);
    }
    else
    {
        model.func_80031C04(D_800C7664, 0x100C0002);
    }
}

extern "C"
{

Lamp* func_800E48FC(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Lamp(&param, parent, id);
}

inline void* func_800E4974(Resource* model)
{
    return model->info;
}

} // extern "C"
