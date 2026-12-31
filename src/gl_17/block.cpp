#include "gl_17/block.h"

Block::Block(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(0, 0, -0x1420);
    rot.Set(0, 0, 0);
    view = -1234;
    flags = 0;
    model.func_80031C04(D_800C7664, 0x101F0019);

    collider = new Collider;
    collider->kind = 4;
    collider->SetOwner(param.GetOwner());
    collider->SetPos(&pos);
    collider->SetHeight(-1200);
    collider->SetRadius(800);
    collider->SetAngle(rot.vy + 0x400);
    collider->flags |= 1;
    D_800CB61C->func_80076C28(collider);
}

s32 Block::Update()
{
    if (IsHidden())
    {
        return 1;
    }
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800DD900(&model);
        view = 0;
    }
    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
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

s32 Block::IsHidden()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

Block::~Block()
{
    if (collider != NULL)
    {
        D_800CB61C->func_80076C08(collider);
        delete collider;
    }
}

extern "C"
{

Block* func_800DD888(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Block(&param, parent, id);
}

inline void* func_800DD900(Resource* model)
{
    return model->info;
}

} // extern "C"
