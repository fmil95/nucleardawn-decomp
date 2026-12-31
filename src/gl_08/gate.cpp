#include "gl_08/gate.h"
#include <inline_c.h>
#include "gte_ext.h"

/* Moves the origin of the matrix of the GTE */
inline void MoveOrigin(s32 x, s32 y, s32 z)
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

Gate::Gate(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(0, -20, 1200);
    rot.Set(0, 0, 0);
    view = -1234;
    flags = 0;

    HitShape shape;
    shape.Load(D_800CA5B8, 0x012C0002);
    collider = D_800CA2F4[1]->collider;
    collider->unk14 = param.flag;
    collider->SetOwner(1);
    collider->func_80076D98(&shape);
    D_800CB61C->func_80076D4C(collider);

    models[0].func_80031C04(D_800C7664, 0x100B0025);
    models[1].func_80031C04(D_800C7664, 0x100B0024);
    SetColor(func_800E40CC(&models[1]), 0, 0x80, 0);
    if (IsSet())
    {
        height = 1200;
        state = OPEN;
    }
    else
    {
        height = 0;
        state = CLOSED;
    }
    wait = 0;
    do
    {
    } while (0);
    SVec* r = &rot;
    matrix.SetRot(r);
    matrix.SetTrans(&pos);
    MoveCollider(&matrix);
}

s32 Gate::Update()
{
    switch (state)
    {
    case CLOSED:
        if (IsSet())
        {
            state = OPENING;
            wait = 8;
            D_800CA2E4->func_80063E4C(0x102, &voice, param.unk04, &pos, 0);
        }
        break;
    case OPENING:
        blink--;
        wait--;
        if (wait < 0)
        {
            wait = -1;
            height += 11;
            if (height > 1200)
            {
                height = 1200;
                state = OPEN;
                D_800CA2E4->func_80063E08(&voice);
                D_800CA2E4->func_80063F30(0x103, param.unk04, &pos);
            }
        }
        break;
    case OPEN:
        if (!IsSet())
        {
            state = CLOSING;
            wait = 8;
            D_800CA2E4->func_80063E4C(0x102, &voice, param.unk04, &pos, 0);
        }
        break;
    case CLOSING:
        blink--;
        wait--;
        if (wait < 0)
        {
            wait = -1;
            height -= 11;
            if (height < 0)
            {
                height = 0;
                state = CLOSED;
                D_800CA2E4->func_80063E08(&voice);
                D_800CA2E4->func_80063F30(0x103, param.unk04, &pos);
            }
        }
        break;
    }

    if ((blink-- >> 1) & 1)
    {
        SetColor(func_800E40CC(&models[1]), 0, 0xFF, 0);
    }
    else
    {
        SetColor(func_800E40CC(&models[1]), 0, 0x80, 0);
    }

    matrix.SetRot(&rot);
    matrix.SetTrans(pos.x, pos.y - height, pos.z);
    MoveCollider(&matrix);
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800E40CC(models);
        view = 0;
    }
    view = 0;
    s32 pri = D_800CA2E4->func_800677F0(param.unk04, view, &matrix, models, 1);
    if (pri >= 0)
    {
        DrawModel(GetObjects(), &models[0], pri);
        MoveOrigin(312, -280, 596);
        DrawModel(GetObjects(), &models[1], pri);
    }
    return 0;
}

void Gate::MoveCollider(Matrix* m)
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

s32 Gate::IsSet()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

Gate::~Gate()
{
    if (collider != NULL)
    {
        D_800CB61C->func_80076D2C(collider);
    }
}

extern "C"
{

Gate* func_800E4054(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Gate(&param, parent, id);
}

inline ModelData* func_800E40CC(Resource* model)
{
    return (ModelData*)model->info;
}

} // extern "C"
