#include "gl_14/crate.h"
#include "gl_14/enemy.h"

CrateInfo D_800E9040[8] = {
    { 2, 0, 1052, -636, 3760 }, { 3, 2, 1019, -636, 3576 }, { 0, 5, 1019, -636, 3356 }, { 1, 6, 1052, -636, 3172 },
    { 1, 1, 1019, -408, 3760 }, { 0, 3, 1052, -408, 3576 }, { 2, 4, 1052, -408, 3356 }, { 3, 7, 1019, -408, 3172 },
};

Crate::Crate(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(D_800E9040[param.GetType()].x, D_800E9040[param.GetType()].y, D_800E9040[param.GetType()].z);
    rot.Set(0, 0, 0);
    state = 0;
    flags = 0;
    damage = 0;
    view = -1234;
    delay = D_800E9040[param.GetType()].delay * 2;

    platform = new Platform;
    platform->SetKind(8);
    platform->SetOwner(param.GetOwner());
    platform->SetPos(&pos);
    platform->SetHeight(-800);
    platform->SetRadius(40);
    platform->SetAngle(rot.vy);
    platform->Enable();
    D_800CB61C->func_80076BBC(platform);
    model.func_80031C04(D_800C7664, D_800E9040[param.GetType()].model | 0x10160000);
    if (TestFlag(1))
    {
        isGone = 1;
    }
    else
    {
        isGone = 0;
    }
}

s32 Crate::Update()
{
    if (isGone)
    {
        return 1;
    }

    switch (state)
    {
    case 0:
        damage += platform->unk30.GetDamage();
        if (damage >= 0x100)
        {
            SetFlag();
            D_800CA2E4->func_80063F30(348, param.unk04, &pos);
        }
        if (TestFlag(2))
        {
            if (--delay <= 0)
            {
                SetFlag();
            }
        }
        if (TestFlag(1))
        {
            state = 1;
            delay = 2;
            Vec3 p;
            p.Set(pos.x, pos.y, pos.z);
            new Effect(GetParent(), 13, view, GetId(), 0, 0, p);
        }
        func_80078C98(&platform->unk30);
        {
            Vec3 p;
            p.Set(pos.x, 0, pos.z);
            platform->SetPos(&p);
        }
        break;
    case 1:
        if (--delay <= 0)
        {
            state = 2;
        }
        break;
    case 2:
        return 1;
    }

    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800E385C(&model);
        view = 0;
    }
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

void Crate::SetFlag()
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

s32 Crate::TestFlag(s32 mask)
{
    return ((param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) : flags) & mask) != 0;
}

Crate::~Crate()
{
    if (platform != NULL)
    {
        D_800CB61C->func_80076B9C(platform);
        delete platform;
    }
}

extern "C"
{

Crate* func_800E37E4(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Crate(&param, parent, id);
}

inline void* func_800E385C(Resource* model)
{
    return model->info;
}

} // extern "C"
