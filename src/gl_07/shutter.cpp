#include "gl_07/shutter.h"

s32 Shutter::Update()
{
    switch (state)
    {
    case 0:
        if (IsClosed())
        {
            state = 1;
            speed = 0;
        }
        break;
    case 1:
        speed += 6;
        pos.y += speed;
        if (pos.y >= 0)
        {
            pos.y = 0;
            state = 2;
        }
        break;
    case 2:
        if (!IsClosed())
        {
            pos.Set(-620, -1120, 3679);
            state = 0;
        }
        break;
    }

    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800E2434(&model);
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

s32 Shutter::IsClosed()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

Shutter::~Shutter()
{
}

Shutter::Shutter(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(-620, -1120, 3679);
    rot.Set(0, 0, 0);
    view = -1234;
    flags = 0;
    model.func_80031C04(D_800C7664, 0x10080000);
    if (IsClosed())
    {
        pos.y = 0;
        state = 2;
    }
    else
    {
        state = 0;
    }
}

extern "C"
{

Shutter* func_800E23BC(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Shutter(&param, parent, id);
}

inline void* func_800E2434(Resource* model)
{
    return model->info;
}

} // extern "C"
