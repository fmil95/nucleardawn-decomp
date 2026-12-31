#include "gl_15/generator.h"

s32 D_800E9F30[2] = { 0x1000, 0 }; /* not used */

Generator::Generator(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    view = -1234;
    flags = 0;
    damage = 0;
    pos.Set(-136, -404, -3488);
    rot.Set(0, -0x800, 0);
    collider = new Platform;
    collider->kind = 8;
    collider->SetOwner(param.GetOwner());
    collider->SetPos(&pos);
    collider->SetHeight(-240);
    collider->SetRadius(160);
    collider->SetAngle(rot.vy);
    collider->Enable();
    D_800CB61C->func_80076BBC(collider);
    if (IsBroken())
    {
        isBroken = 1;
        model.func_80031C04(D_800C7664, 0x10180020);
    }
    else
    {
        isBroken = 0;
        model.func_80031C04(D_800C7664, 0x1018001F);
    }
    clut = func_800E5B8C(&model)->parts->clut;
}

s32 Generator::Update()
{
    if (isBroken == 0)
    {
        damage += collider->unk30.GetDamage();
        func_800E5B8C(&model)->SetClut(clut + ((count++ & 1) << 6));
        if (damage >= 0x400)
        {
            Break();
        }
        if (IsBroken())
        {
            isBroken = 1;
            D_800CA2E4->func_80063F30(194, param.unk04, &pos);
            model.func_80031C04(D_800C7664, 0x10180020);
            Vec3 center = pos;
            center.y -= 60;
            new Effect(GetParent(), 19, view, GetId(), 0, 0, center);
        }
        func_80078C98(&collider->unk30);
        collider->SetPos(&pos);
    }
    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800E5B8C(&model);
        view = 0;
    }
    if (view != -1)
    {
        pri = D_800CA2E4->func_800677F0(param.unk04, view, &matrix, &model, 1);
        if (pri >= 0)
        {
            DrawModel(GetObjects(), &model, pri + 10);
        }
    }
    return 0;
}

void Generator::Break()
{
    if (param.flag != 0)
    {
        D_800C5640->func_8001CE18(param.flag, D_800C5640->func_8001CD64(param.flag) | BROKEN);
    }
    else
    {
        flags |= BROKEN;
    }
}

s32 Generator::IsBroken()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & BROKEN : flags & BROKEN;
}

Generator::~Generator()
{
    if (collider != NULL)
    {
        D_800CB61C->func_80076B9C(collider);
        delete collider;
    }
}

extern "C"
{

Generator* func_800E5B14(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Generator(&param, parent, id);
}

inline BlinkModel* func_800E5B8C(Resource* model)
{
    return (BlinkModel*)model->info;
}

} // extern "C"
