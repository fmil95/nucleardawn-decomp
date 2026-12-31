#include "gl_19/broken_wall.h"

WallPlace D_800E5768[3] = {
    { 0x10260014, 0x1026001A, { -1300, 0, 4268 } },
    { 0x10260015, 0x1026001B, { 1300, 0, 3756 } },
    { 0x10260016, 0x1026001C, { 1300, 0, 1556 } },
};

BrokenWall::BrokenWall(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    view = -1234;
    flags = 0;
    damage = 0;
    pos.Set(D_800E5768[param.GetType()].pos.x, D_800E5768[param.GetType()].pos.y, D_800E5768[param.GetType()].pos.z);
    rot.Set(0, 0, 0);

    Vec3 center = pos;
    for (s32 i = 0; i < 3; i++)
    {
        platforms[i] = new Platform;
        platforms[i]->SetKind(8);
        platforms[i]->SetOwner(param.GetOwner());
        if (i == 1)
        {
            center.x = pos.x - 480;
        }
        else if (i == 2)
        {
            center.x = pos.x + 480;
        }
        platforms[i]->SetPos(&center);
        platforms[i]->SetHeight(-500);
        platforms[i]->SetRadius(400);
        platforms[i]->SetAngle(rot.vy);
        platforms[i]->Enable();
        D_800CB61C->func_80076BBC(platforms[i]);
    }
    if (IsBroken())
    {
        broken = 1;
        model.func_80031C04(D_800C7664, D_800E5768[param.GetType()].brokenModel);
    }
    else
    {
        broken = 0;
        model.func_80031C04(D_800C7664, D_800E5768[param.GetType()].model);
    }
}

s32 BrokenWall::Update()
{
    if (broken == 0)
    {
        for (s32 i = 0; i < 3; i++)
        {
            damage += platforms[i]->unk30.GetDamage();
            func_80078C98(&platforms[i]->unk30);
        }
        if (damage >= 0x600)
        {
            Break();
        }
        if (IsBroken())
        {
            broken = 1;
            D_800CA2E4->func_80063F30(404, param.GetOwner(), &pos);
            model.func_80031C04(D_800C7664, D_800E5768[param.GetType()].brokenModel);

            Vec3 p = pos;
            p.y -= 60;
            new Effect(GetParent(), 18, view, GetId(), 0, 0, p);
        }
    }

    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800E185C(&model);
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

void BrokenWall::Break()
{
    if (param.flag != 0)
    {
        D_800C5640->func_8001CE18(param.flag, D_800C5640->func_8001CD64(param.flag) | 1);
    }
    else
    {
        flags |= 1;
    }
}

s32 BrokenWall::IsBroken()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

BrokenWall::~BrokenWall()
{
    for (s32 i = 0; i < 3; i++)
    {
        if (platforms[i] != NULL)
        {
            D_800CB61C->func_80076B9C(platforms[i]);
            delete platforms[i];
        }
    }
}

extern "C"
{

BrokenWall* func_800E17E4(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new BrokenWall(&param, parent, id);
}

inline void* func_800E185C(Resource* model)
{
    return model->info;
}

} // extern "C"
