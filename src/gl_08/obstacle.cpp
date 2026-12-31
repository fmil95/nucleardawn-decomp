#include "gl_08/obstacle.h"

s32 Obstacle::Update()
{
    if (isGone)
    {
        return 1;
    }
    if (IsSet())
    {
        isGone = 1;
    }

    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800E4438(&model);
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

s32 Obstacle::IsSet()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

Obstacle::~Obstacle() {}

Obstacle::Obstacle(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(0, -508, 4800);
    rot.Set(0, 0, 0);
    flags = 0;
    view = -1234;
    model.func_80031C04(D_800C7664, 0x100B0006);
    if (IsSet())
    {
        isGone = 1;
    }
    else
    {
        isGone = 0;
    }
}

extern "C"
{

Obstacle* func_800E43C0(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Obstacle(&param, parent, id);
}

inline void* func_800E4438(Resource* model)
{
    return model->info;
}

} // extern "C"
