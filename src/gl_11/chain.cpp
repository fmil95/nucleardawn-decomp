#include "gl_11/chain.h"
#include "gte_ext.h"
#include <inline_c.h>

ViewPlace D_800E5E68[10] = { { 0, 0 } };

ChainInfo D_800E5E90[] = {
    { 0x1011000A, 0x1011000B, { -400, -1152, -2720 } },
    { 0x1011000A, 0x1011000B, { 0, -1152, -600 } },
};

#define SCRATCH_MATRIX ((MATRIX*)PSX_SPAD(0x1F8003DC))

inline void MoveView(s32 x, s32 y, s32 z)
{
    gte_ldIR(x, y, z);
    gte_rtirtr();
    gte_mvlvtr();
}

Chain::Chain(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(D_800E5E90[param.type].pos.x, D_800E5E90[param.type].pos.y, D_800E5E90[param.type].pos.z);
    rot.Set(0, 0, 0);
    for (s32 i = 0; i < COUNT; i++)
    {
        angles[i] = 113;
        speeds[i] = 0;
    }
    view = -1234;
    models[0].func_80031C04(D_800C7664, D_800E5E90[param.GetType()].link);
    models[1].func_80031C04(D_800C7664, D_800E5E90[param.GetType()].link);
    models[2].func_80031C04(D_800C7664, D_800E5E90[param.GetType()].link);
    models[3].func_80031C04(D_800C7664, D_800E5E90[param.GetType()].link);
    models[4].func_80031C04(D_800C7664, D_800E5E90[param.GetType()].link);
    models[5].func_80031C04(D_800C7664, D_800E5E90[param.GetType()].link);
    models[6].func_80031C04(D_800C7664, D_800E5E90[param.GetType()].link);
    models[7].func_80031C04(D_800C7664, D_800E5E90[param.GetType()].hook);
}

s32 Chain::Update()
{
    for (s32 i = 0; i < COUNT; i++)
    {
        angles[i] += speeds[i];
        s32 accel = -angles[i] >> 6;
        if (-angles[i] >> 5 == -1)
        {
            accel = 0;
        }
        speeds[i] += accel;
    }

    matrix.SetRot(&rot);
    matrix.SetTrans(pos.x, pos.y, pos.z);
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        s32 n = D_800E5E68[D_800CA2E4->unk76].view;
        if (n > 0)
        {
            view = D_800CA2E4->func_80067AD4(param.unk04, n);
            view |= D_800E5E68[D_800CA2E4->unk76].area;
        }
        else
        {
            view = n;
        }
    }
    if (view != -1)
    {
        wait--;
        if (wait < 0)
        {
            wait = 30;
        }
        s32 pri = D_800CA2E4->func_80059BC0(param.unk04, view, &matrix, 1600, 0, 1);
        if (pri >= 0)
        {
            func_8002FDD8(angles[0] / 8, SCRATCH_MATRIX);
            gte_SetRotMatrix(SCRATCH_MATRIX);
            DrawModel(GetObjects(), &models[0], pri);
            MoveView(0, 40, 0);
            func_8002FDD8(angles[1] / 7, SCRATCH_MATRIX);
            gte_SetRotMatrix(SCRATCH_MATRIX);
            DrawModel(GetObjects(), &models[1], pri);
            MoveView(0, 40, 0);
            func_8002FDD8(angles[2] / 6, SCRATCH_MATRIX);
            gte_SetRotMatrix(SCRATCH_MATRIX);
            DrawModel(GetObjects(), &models[2], pri);
            MoveView(0, 40, 0);
            func_8002FDD8(angles[3] / 5, SCRATCH_MATRIX);
            gte_SetRotMatrix(SCRATCH_MATRIX);
            DrawModel(GetObjects(), &models[3], pri);
            MoveView(0, 40, 0);
            func_8002FDD8(angles[4] / 4, SCRATCH_MATRIX);
            gte_SetRotMatrix(SCRATCH_MATRIX);
            DrawModel(GetObjects(), &models[4], pri);
            MoveView(0, 40, 0);
            func_8002FDD8(angles[5] / 3, SCRATCH_MATRIX);
            gte_SetRotMatrix(SCRATCH_MATRIX);
            DrawModel(GetObjects(), &models[5], pri);
            MoveView(0, 40, 0);
            func_8002FDD8(angles[6] / 3, SCRATCH_MATRIX);
            gte_SetRotMatrix(SCRATCH_MATRIX);
            DrawModel(GetObjects(), &models[6], pri);
            MoveView(0, 108, 0);
            func_8002FDD8(angles[7] / 3, SCRATCH_MATRIX);
            gte_SetRotMatrix(SCRATCH_MATRIX);
            DrawModel(GetObjects(), &models[7], pri);
        }
    }
    return 0;
}

Chain::~Chain()
{
}

extern "C" Chain* func_800E18B0(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Chain(&param, parent, id);
}
