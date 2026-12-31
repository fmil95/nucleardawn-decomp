#include "gl_14/sign.h"

SignInfo D_800E90A0[4] = {
    { 0x10170026, { 980, -796, -3247 }, { 150, 0, 0 } },
    { 0x10170026, { 980, -796, -2456 }, { 150, 0, 0 } },
    { 0x10170025, { 980, -796, -3247 }, { 150, 0, 0 } },
    { 0x10170025, { 980, -796, -2456 }, { 150, 0, 0 } },
};
/* View by part of the area */
s16 D_800E9100[9] = { -2, -2, -2, -2, -2, -2, -2, -2, 0 };

Sign::Sign(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(D_800E90A0[param.GetType()].pos.x, D_800E90A0[param.GetType()].pos.y, D_800E90A0[param.GetType()].pos.z);
    rot.SetAngles(D_800E90A0[param.GetType()].rot.vx, D_800E90A0[param.GetType()].rot.vy, D_800E90A0[param.GetType()].rot.vz);
    turn.Set(0, 0, 0);
    speed.Set(0, 0, 0);
    view = -1234;
    model.func_80031C04(D_800C7664, D_800E90A0[param.GetType()].model);
}

s32 Sign::Update()
{
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        view = D_800E9100[D_800CA2E4->unk76];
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

Sign::~Sign()
{
}

extern "C"
{

Sign* func_800E3F00(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Sign(&param, parent, id);
}

} // extern "C"
