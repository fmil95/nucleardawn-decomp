#include "gl_14/lamp.h"

LampInfo D_800E9080[2] = {
    { 34, -320, -760, 1880, { 0, 0, 0 } },
    { 34, -320, -760, 1600, { 0, 0, 0 } },
};

Lamp::Lamp(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(D_800E9080[param.GetType()].x, D_800E9080[param.GetType()].y, D_800E9080[param.GetType()].z);
    rot.SetAngles(D_800E9080[param.GetType()].rot.vx, D_800E9080[param.GetType()].rot.vy, D_800E9080[param.GetType()].rot.vz);
    turn.Set(0, 0, 0);
    speed.Set(0, 0, 0);
    view = -1234;
    model.func_80031C04(D_800C7664, D_800E9080[param.GetType()].model | 0x10170000);
}

s32 Lamp::Update()
{
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800E3BF4(&model);
        view = 0;
    }
    if (view < 0)
    {
        return 0;
    }
    rot.vx += speed.vx;
    speed.vx += -rot.vx >> 5;
    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
    func_8004602C(&matrix, turn.vy);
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

Lamp::~Lamp()
{
}

extern "C"
{

Lamp* func_800E3B7C(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Lamp(&param, parent, id);
}

inline void* func_800E3BF4(Resource* model)
{
    return model->info;
}

} // extern "C"
