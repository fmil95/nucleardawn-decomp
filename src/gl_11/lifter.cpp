#include "gl_11/lifter.h"
#include "gte_ext.h"
#include <inline_c.h>

#define SCRATCH_MATRIX ((MATRIX*)PSX_SPAD(0x1F8003DC))

inline void SetColor(ModelData* model, s32 r, s32 g, s32 b)
{
    ((s8*)model->color)[0] = r;
    ((s8*)model->color)[1] = g;
    ((s8*)model->color)[2] = b;
}

inline void MoveView(s32 x, s32 y, s32 z)
{
    gte_ldIR(x, y, z);
    gte_rtirtr();
    gte_mvlvtr();
}

Lifter::Lifter(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(-200, 0, 260);
    rot.Set(0, 0, 0);
    unk4C.Set(0, -40, 0);
    unk6C.Set(0, 0, 0);
    lampPos.Set(128, -484, 372);
    unk74.Set(0, -0x200, 0);
    view = -1234;
    flags = 0;
    models[0].func_80031C04(D_800C7664, 0x10110000);
    models[1].func_80031C04(D_800C7664, 0x10110001);
    models[2].func_80031C04(D_800C7664, 0x1011001C);

    collider = new BoxPlatform;
    collider->kind = 8;
    collider->SetOwner(param.GetOwner());
    collider->SetPos(&pos);
    collider->SetAngle(0);
    collider->func_800773DC(480, 480, -480);
    collider->flags |= 1;
    collider->pushState = 2;
    D_800CB61C->func_80076B50(collider);

    if (IsOn())
    {
        collider->flags &= ~1;
        height = 800;
        state = 2;
    }
    else
    {
        height = 0;
        state = 0;
    }
}

s32 Lifter::Update()
{
    switch (state)
    {
    case 0:
        if (blink-- >> 1 & 1)
        {
            SetColor(func_800E25AC(&models[2]), 0, 255, 0);
        }
        else
        {
            SetColor(func_800E25AC(&models[2]), 0, 128, 0);
        }
        if (IsOn())
        {
            state = 1;
            D_800CA2E4->func_80063F30(0x12D, param.unk04, &pos);
        }
        break;
    case 1:
        if (blink-- & 1)
        {
            SetColor(func_800E25AC(&models[2]), 0, 255, 0);
        }
        else
        {
            SetColor(func_800E25AC(&models[2]), 0, 128, 0);
        }
        height += 10;
        if (height > 800)
        {
            height = 800;
            state = 2;
            collider->flags &= ~1;
        }
        break;
    case 2:
        if (blink-- >> 1 & 1)
        {
            SetColor(func_800E25AC(&models[2]), 0, 255, 0);
        }
        else
        {
            SetColor(func_800E25AC(&models[2]), 0, 128, 0);
        }
        if (!IsOn())
        {
            state = 3;
        }
        break;
    case 3:
        if (height >= 40)
        {
            height -= 10;
        }
        else
        {
            height -= 2;
        }
        if (height < 0)
        {
            height = 0;
            state = 0;
            collider->flags |= 1;
        }
        break;
    }

    matrix.SetRot(&rot);
    matrix.SetTrans(pos.x, pos.y - height, pos.z);
    SpawnParam* p = &param;
    func_800E25AC(models);
    view = 0;
    s32 pri = D_800CA2E4->func_800677F0(p->unk04, view, &matrix, models, 1);
    if (pri >= 0)
    {
        DrawModel(GetObjects(), &models[0], pri);
        D_800C7660->func_80030F54();
        func_8002FF50(0x200, SCRATCH_MATRIX);
        gte_SetRotMatrix(SCRATCH_MATRIX);
        DrawModel(GetObjects(), &models[1], pri);
        D_800C7660->func_80030EFC();
        MoveView(-pos.x + lampPos.x, -pos.y + lampPos.y + height, -pos.z + lampPos.z);
        DrawModel(GetObjects(), &models[2], pri);
    }
    return 0;
}

s32 Lifter::IsOn()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

Lifter::~Lifter()
{
    if (collider != NULL)
    {
        D_800CB61C->func_80076B30(collider);
        delete collider;
    }
}

extern "C"
{

Lifter* func_800E2534(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Lifter(&param, parent, id);
}

inline ModelData* func_800E25AC(Resource* model)
{
    return (ModelData*)model->info;
}

} // extern "C"
