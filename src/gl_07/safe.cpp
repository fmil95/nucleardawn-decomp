#include "gl_07/safe.h"

s32 Safe::Update()
{
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800E1CC4(models);
        view = 0;
    }
    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
    if (view != -1)
    {
        s32 pri = D_800CA2E4->func_800677F0(param.unk04, view, &matrix, models, 1);
        if (pri >= 0)
        {
            if (!IsFlagSet(1))
            {
                DrawModel(GetObjects(), &models[0], pri);
            }
            DrawModel(GetObjects(), &models[1], pri);
        }
    }
    return 0;
}

s32 Safe::IsFlagSet(s32 mask)
{
    return ((param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) : flags) & mask) != 0;
}

Safe::~Safe()
{
}

Safe::Safe(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(0, -459, 4400);
    rot.Set(0, 0, 0);
    view = -1234;
    flags = 0;
    models[0].func_80031C04(D_800C7664, 0x10080015);
    models[1].func_80031C04(D_800C7664, 0x10080014);
}

extern "C"
{

Safe* func_800E1C4C(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Safe(&param, parent, id);
}

inline void* func_800E1CC4(Resource* model)
{
    return model->info;
}

} // extern "C"
