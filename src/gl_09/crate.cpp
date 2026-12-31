#include "gl_09/crate.h"

CrateInfo D_800E9238[2] = {
    { 0x101A0014, { -600, 0, 6520 }, { 0, -0x400, 0 }, 0x012C0001 },
    { 0x100D0021, { 919, 0, 3240 }, { 0, -0x400, 0 }, 0x012C0001 },
};

Crate::Crate(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(D_800E9238[param.GetType()].pos.x, D_800E9238[param.GetType()].pos.y, D_800E9238[param.GetType()].pos.z);
    rot.SetAngles(D_800E9238[param.GetType()].rot.vx, D_800E9238[param.GetType()].rot.vy, D_800E9238[param.GetType()].rot.vz);
    model.func_80031C04(D_800C7664, D_800E9238[param.GetType()].model);
    color = ((u16*)func_800E55DC(&model)->color)[3];
    view = -1234;
    unk7C = 0;
    width = 100;
    depth = 100;
    height = -400;

    box = new PushBox;
    box->SetKind(10);
    box->SetOwner(param.GetOwner());
    box->SetPos(&pos);
    box->SetAngle(rot.vy);
    box->func_800773DC(depth, width, height);
    box->radius = 0;
    box->Enable();
    D_800CB61C->func_80076B50(box);

    HitShape shape;
    shape.Load(D_800CA5B8, D_800E9238[param.GetType()].shape);
    collider = D_800CA304->collider;
    collider->unk14 = param.flag;
    collider->SetOwner(4);
    collider->func_80076D98(&shape);
    D_800CB61C->func_80076D4C(collider);
    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
    MoveCollider(&matrix);
}

s32 Crate::Update()
{
    PushBox* b = box;
    if (b->pushState == 1)
    {
        pos = b->pos;
        b->pushState = 0;
    }
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800E55DC(&model);
        view = 0;
    }
    if (view != -1)
    {
        matrix.SetRot(&rot);
        matrix.SetTrans(&pos);
        s32 pri = D_800CA2E4->func_800677F0(param.unk04, view, &matrix, &model, 1);
        if (pri >= 0)
        {
            DrawModel(GetObjects(), &model, pri);
        }
    }
    MoveCollider(&matrix);
    return 0;
}

void Crate::MoveCollider(Matrix* m)
{
    if (collider != NULL)
    {
        collider->SetMatrix(m);
        collider->model->model->local.Identity();
        *(Vec3*)collider->model->model->local.t = *(Vec3*)m->t;
        collider->SetHeight(height);
        collider->SetRadius(width);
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

Crate::~Crate()
{
    if (collider != NULL)
    {
        D_800CB61C->func_80076D2C(collider);
    }
    if (box != NULL)
    {
        D_800CB61C->func_80076B30(box);
        delete box;
    }
}

extern "C"
{

Crate* func_800E5564(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Crate(&param, parent, id);
}

inline ModelData* func_800E55DC(Resource* model)
{
    return (ModelData*)model->info;
}

} // extern "C"
