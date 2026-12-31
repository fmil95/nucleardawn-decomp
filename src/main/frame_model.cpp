#pragma implementation
#include "main/frame_model.h"

u32 D_800CF884[8] = {
    0xC010000, 0xC010000, 0xC010000, 0xC010000, 0xC010000, 0xC010000, 0xC010000, 0xC010000,
};

s32 FrameModel::Update()
{
    if (D_800CA2E4->func_80064480() != 32)
    {
        return 1;
    }
    frame++;
    frame %= 4;
    if (isSecond)
    {
        frame += 4;
    }
    models[0].Load(D_800CF884[frame]);
    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);

    s32 pri = D_800CA2E4->func_800677F0(param.unk04, view, &matrix, models, 1);

    if (pri >= 0)
    {
        DrawModel(GetObjects(), &models[0], pri - 130);
    }
    return 0;
}

FrameModel::~FrameModel() {}

FrameModel::FrameModel(SpawnParam* p, Task* parent, u32 id) : Task(parent, id, eEnabled)
{
    param = *p;
    view = -1234;
    unk34 = 0;
    frame = 0;
    pos.Set(0, 0, 0);
    rot.Set(0, 0, 0);
    models[0].Load(D_800CF884[0]);
}

extern "C" FrameModel* func_800B8104(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new FrameModel(&param, parent, id);
}
