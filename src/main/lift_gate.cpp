#pragma implementation
#include "main/lift_gate.h"
#include "gte_ext.h"
#include <inline_c.h>

LiftGateInfo D_800CF760[8] = {
    { { 0x1007001B, 0x1007001A }, 0x12C0006, { -700, -40, -4980 }, { 0, -2048, 0 }, 1, 231, 232, 0, 0 },
    { { 0x1007001B, 0x1007001A }, 0x12C0006, { 20, -40, -4980 }, { 0, -2048, 0 }, 2, 231, 232, 0, 0 },
    { { 0x1007001B, 0x1007001A }, 0x12C0004, { 0, 40, 4944 }, { 0, 0, 0 }, 3, 231, 232, 0, 0 },
    { { 0x1006000B, 0x1006000A }, 0x12C0006, { -700, 1160, -4980 }, { 0, -2048, 0 }, 1, 241, 242, 1, 1 },
    { { 0x1006000B, 0x1006000A }, 0x12C0006, { 20, 1160, -4980 }, { 0, -2048, 0 }, 2, 241, 242, 1, 1 },
    { { 0x1006000B, 0x1006000A }, 0x12C0004, { 0, 1200, 4944 }, { 0, 0, 0 }, 3, 241, 242, 1, 1 },
    { { 0x1029000C, 0x1029000B }, 0x12C0007, { 4208, 0, 13700 }, { 0, 1024, 0 }, 1, 402, 403, 0, 0 },
    { { 0x102A0001, 0x102A0000 }, 0x12C0007, { 4208, 1192, 13700 }, { 0, 1024, 0 }, 1, 402, 403, 1, 1 },
};

s32 D_800CF880 = 64;

/* Moves the origin of the matrix of the GTE */
static inline void MoveOrigin(s32 x, s32 y, s32 z)
{
    gte_ldIR(x, y, z);
    gte_rtirtr();
    gte_mvlvtr();
}

inline void SetColor(ModelData* model, s32 r, s32 g, s32 b)
{
    ((s8*)model->color)[0] = r;
    ((s8*)model->color)[1] = g;
    ((s8*)model->color)[2] = b;
}

LiftGate::LiftGate(SpawnParam* p, Task* parent, u32 id) : Task(parent, id, eEnabled)
{
    param = *p;
    pos.Set(D_800CF760[param.GetType()].pos[0], D_800CF760[param.GetType()].pos[1], D_800CF760[param.GetType()].pos[2]);
    rot.SetAngles(D_800CF760[param.GetType()].rot[0], D_800CF760[param.GetType()].rot[1], D_800CF760[param.GetType()].rot[2]);
    sound = D_800CF760[param.GetType()].sound;
    endSound = D_800CF760[param.GetType()].endSound;
    view = -1234;
    flags = 0;

    HitShape shape;

    shape.Load(D_800CA5B8, D_800CF760[param.GetType()].shape);
    AreaInfo* info = D_800CA2F4[D_800CF760[param.GetType()].area];
    collider = info->collider;
    collider->unk14 = param.flag;
    collider->SetOwner(D_800CF760[param.GetType()].area);
    collider->func_80076D98(&shape);
    D_800CB61C->func_80076D4C(collider);
    models[0].Load(D_800CF760[param.GetType()].models[0]);
    models[1].Load(D_800CF760[param.GetType()].models[1]);
    SetColor(func_800B7E28(&models[1]), 0, 0x80, 0);
    if (func_800B7C98())
    {
        height = 1200;
        wait = 0;
        if (D_800CF760[param.GetType()].opensOnce == 1)
        {
            state = eOpen;
        }
        else
        {
            state = eStuck;
        }
    }
    else
    {
        height = 0;
        wait = 0;
        if (D_800CF760[param.GetType()].opensOnce == 0)
        {
            state = eClosed;
        }
        else
        {
            state = eStuck;
        }
    }
    isDrawnBehind = D_800CF760[param.type].isDrawnBehind;
    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
    func_800B7A58(&matrix);
}

s32 LiftGate::Update()
{
    s32 offset = 0;

    switch (state)
    {
    case eClosed:
        if (func_800B7C98())
        {
            state = eOpening;
            wait = 8;
            D_800CA2E4->func_80063E4C(sound, &voice, param.GetOwner(), &pos, 0);
        }
        else if (D_800CF760[param.type].opensOnce == 1)
        {
            state = eStuck;
        }
        break;
    case eOpening:
        blink--;
        wait--;
        if (wait < 0)
        {
            wait = -1;
            height += 11;
            if (height > 1200)
            {
                height = 1200;
                state = eOpen;
                D_800CA2E4->func_80063E08(&voice);
                D_800CA2E4->func_80063F30(endSound, param.unk04, &pos);
            }
        }
        break;
    case eOpen:
        if (!func_800B7C98())
        {
            state = eClosing;
            wait = 8;
            D_800CA2E4->func_80063E4C(sound, &voice, param.GetOwner(), &pos, 0);
        }
        else if (D_800CF760[param.type].opensOnce == 0)
        {
            state = eStuck;
        }
        break;
    case eClosing:
        blink--;
        if (isDrawnBehind == 1)
        {
            offset = D_800CF880;
        }
        wait--;
        if (wait < 0)
        {
            wait = -1;
            height -= 11;
            if (height < 0)
            {
                height = 0;
                state = eClosed;
                D_800CA2E4->func_80063E08(&voice);
                D_800CA2E4->func_80063F30(endSound, param.unk04, &pos);
            }
        }
        break;
    default:
        return 2;
    }

    if ((blink-- >> 1) & 1)
    {
        SetColor(func_800B7E28(&models[1]), 0, 0xFF, 0);
    }
    else
    {
        SetColor(func_800B7E28(&models[1]), 0, 0x80, 0);
    }
    matrix.SetRot(&rot);
    matrix.SetTrans(pos.x, pos.y - height, pos.z);
    func_800B7A58(&matrix);
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;

        center.y -= 0x80;
        func_800B7E28(models);
        view = 0;
    }
    view = 0;
    {
        s32 pri = D_800CA2E4->func_800677F0(param.unk04, view, &matrix, models, 1);

        if (pri >= 0)
        {
            DrawModel(GetObjects(), &models[0], pri + offset);
            MoveOrigin(-240, -504, -44);
            DrawModel(GetObjects(), &models[1], pri + offset);
        }
    }
    return 0;
}

void LiftGate::func_800B7A58(Matrix* m)
{
    if (collider != NULL)
    {
        collider->SetMatrix(m);
        collider->model->model->local.Identity();
        *(Vec3*)collider->model->model->local.t = *(Vec3*)m->t;
        collider->SetHeight(-200);
        collider->SetRadius(200);
        collider->SetAngle(0);
        collider->Enable();
    }
}

HitTable* HitShape::Find(HitTable* first, u32 id)
{
    HitTable* table = GetBankTable(first, id & 0xFFFF0000);

    id &= 0xFFFF;
    if (table != NULL && id < table->count)
    {
        table->users++;
        ptr = &table->shapes[id];
        return table;
    }
    return NULL;
}

HitTable* HitShape::Free(HitTable* first)
{
    if (ptr != NULL)
    {
        HitTable* table = GetShapeTable(first, ptr);

        if (table != NULL)
        {
            table->users--;
            ptr = NULL;
            return table;
        }
    }
    return NULL;
}

s32 LiftGate::func_800B7C98()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

LiftGate::~LiftGate()
{
    if (collider != NULL)
    {
        D_800CB61C->func_80076D2C(collider);
    }
}

extern "C"
{

LiftGate* func_800B7DB0(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new LiftGate(&param, parent, id);
}

inline ModelData* func_800B7E28(Resource* model)
{
    return (ModelData*)model->info;
}

} // extern "C"
