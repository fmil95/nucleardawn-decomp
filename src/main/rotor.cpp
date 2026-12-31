#pragma implementation
#include "main/rotor.h"
#include "main/matrix_stack.h"
#include "main/gte_turn.h"
#include "gte_ext.h"
#include <inline_c.h>

#define SCRATCH_MATRIX ((MATRIX*)PSX_SPAD(0x1F8003DC))

ObjectView D_800CF6A0[9] = {
    { 0, 0 },
    { 0, 0 },
    { -1, 0 },
    { -1, 0 },
    { -1, 0 },
    { -1, 0 },
    { -1, 0 },
    { -1, 0 },
    { -1, 0 },
};

ObjectView D_800CF6C4[9] = {
    { 0, 0 },
    { 0, 0 },
    { -1, 0 },
    { -1, 0 },
    { -1, 0 },
    { -1, 0 },
    { -1, 0 },
    { -1, 0 },
    { -1, 0 },
};

RotorInfo D_800CF6E8[4] = {
    { { 0x100E0002, 0x100E0003 }, { 88, -632, 4760 }, { 0, -2048, 0 }, 0, D_800CF6A0 },
    { { 0x100E0002, 0x100E0003 }, { -88, -632, 4760 }, { 0, -2048, 0 }, 0, D_800CF6A0 },
    { { 0x10120002, 0x10120003 }, { 88, -632, -5160 }, { 0, 0, 0 }, 0, D_800CF6C4 },
    { { 0x10120002, 0x10120003 }, { -88, -632, -5160 }, { 0, 0, 0 }, 0, D_800CF6C4 },
};

s16 D_800CF758 = 204;

static inline void MoveView(s32 x, s32 y, s32 z)
{
    gte_ldIR(x, y, z);
    gte_rtirtr();
    gte_mvlvtr();
}

static inline RotorInfo* GetInfo(RotorInfo* infos, SpawnParam& param) { return &infos[param.GetType()]; }

Rotor::Rotor(SpawnParam* p, Task* parent, u32 id) : Task(parent, id, eEnabled)
{
    param = *p;
    pos.Set(D_800CF6E8[param.GetType()].pos[0], D_800CF6E8[param.GetType()].pos[1], D_800CF6E8[param.GetType()].pos[2]);
    rot.SetAngles(D_800CF6E8[param.GetType()].rot[0], D_800CF6E8[param.GetType()].rot[1], D_800CF6E8[param.GetType()].rot[2]);
    view = -1234;
    unk52 = 0;
    unk54 = 0;
    angle = 0;
    bladeAngle = 0;
    flags = 0;

    Vec3 center;

    center.Set(pos.x, 0, pos.z);
    platform = new Platform;
    platform->SetKind(8);
    platform->SetOwner(param.GetOwner());
    platform->SetPos(&center);
    platform->SetHeight(-400);
    platform->SetRadius(160);
    platform->SetAngle(0);
    platform->Enable();
    D_800CB61C->func_80076BBC(platform);
    models[0].Load(D_800CF6E8[param.GetType()].models[0]);
    models[1].Load(D_800CF6E8[param.GetType()].models[1]);
    models[2].Load(D_800CF6E8[param.GetType()].models[1]);
}

s32 Rotor::Update()
{
    switch (func_800B6BFC())
    {
    case eTurning:
        angle += D_800CF758;
        break;
    case eStopped:
        angle = 0;
        break;
    case eTurned:
        angle = 0x400;
        break;
    }
    matrix.SetRot(&rot);
    matrix.SetTrans(pos.x, pos.y, pos.z);
    func_8004607C(&matrix, -angle);
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        s32 n = GetInfo(D_800CF6E8, param)->views[D_800CA2E4->unk76].area;

        if (n > 0)
        {
            view = D_800CA2E4->func_80067AD4(param.GetOwner(), n);
        }
        else
        {
            view = n;
        }
    }
    if (view != -1)
    {
        view |= GetInfo(D_800CF6E8, param)->views[D_800CA2E4->unk76].flags;

        s32 pri = D_800CA2E4->func_800677F0(param.GetOwner(), view, &matrix, models, 1);

        if (pri >= 0)
        {
            DrawModel(GetObjects(), &models[0], pri);
        }
        D_800C7660->func_80030F54();
        MoveView(40, 100, 0);
        func_8002FDD8(angle + bladeAngle, SCRATCH_MATRIX);
        gte_SetRotMatrix(SCRATCH_MATRIX);
        if (pri >= 0)
        {
            DrawModel(GetObjects(), &models[1], pri + 10);
        }
        D_800C7660->func_80030EFC();
        MoveView(-40, -100, 0);
        func_8002FDD8(angle + bladeAngle, SCRATCH_MATRIX);
        gte_SetRotMatrix(SCRATCH_MATRIX);
        if (pri >= 0)
        {
            DrawModel(GetObjects(), &models[2], pri + 10);
        }
    }
    return 0;
}

s32 Rotor::func_800B6BFC()
{
    s32 state;

    if (param.flag != 0)
    {
        state = D_800C5640->func_8001CD64(param.flag) & 1;
        if (D_800C5640->func_8001CD64(param.flag) & 2)
        {
            state = 2;
        }
    }
    else
    {
        if (flags & 1)
        {
            state = 1;
        }
        else if (flags & 2)
        {
            state = 2;
        }
        else
        {
            state = 0;
        }
    }
    return state;
}

Rotor::~Rotor()
{
    if (platform != NULL)
    {
        D_800CB61C->func_80076B9C(platform);
        delete platform;
    }
}

extern "C" Rotor* func_800B6D58(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Rotor(&param, parent, id);
}
