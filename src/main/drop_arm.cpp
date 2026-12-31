#pragma implementation
#include "main/drop_arm.h"
#include "enemy_fx.h"
#include <libgte.h>
#include "main/gte_turn.h"
#include "gte_ext.h"
#include <inline_c.h>

#define SCRATCH_MATRIX ((MATRIX*)PSX_SPAD(0x1F8003DC))

ObjectView D_800CF5D8[9] = {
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

ObjectView D_800CF5FC[9] = {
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

DropArmInfo D_800CF620[4] = {
    { { 0x100E0000, 0x100E0001 }, { 348, -8, 4628 }, { 0, -2048, 0 }, D_800CF5D8 },
    { { 0x100E0000, 0x100E0001 }, { -500, -8, 4628 }, { 0, -2048, 0 }, D_800CF5D8 },
    { { 0x10120000, 0x10120001 }, { 348, -8, -5028 }, { 0, 0, 0 }, D_800CF5FC },
    { { 0x10120000, 0x10120001 }, { -348, -8, -5028 }, { 0, 0, 0 }, D_800CF5FC },
};

static inline void MoveView(s32 x, s32 y, s32 z)
{
    gte_ldIR(x, y, z);
    gte_rtirtr();
    gte_mvlvtr();
}

static inline DropArmInfo* GetInfo(DropArmInfo* infos, SpawnParam& param) { return &infos[param.GetType()]; }

DropArm::DropArm(SpawnParam* p, Task* parent, u32 id) : Task(parent, id, eEnabled)
{
    param = *p;
    pos.Set(D_800CF620[param.GetType()].pos.x, D_800CF620[param.GetType()].pos.y, D_800CF620[param.GetType()].pos.z);
    rot.SetAngles(D_800CF620[param.GetType()].rot[0], D_800CF620[param.GetType()].rot[1], D_800CF620[param.GetType()].rot[2]);
    view = -1234;
    unk54 = 0;
    unk56 = 0;
    angle = 0x400;
    speed = 0;
    flags = 0;

    Vec3 center;

    center.Set(pos.x, 0, pos.z);
    platform = new Platform;
    platform->SetKind(8);
    platform->SetOwner(param.GetOwner());
    platform->SetPos(&center);
    platform->SetHeight(-800);
    platform->SetRadius(200);
    platform->SetAngle(0);
    platform->Enable();
    D_800CB61C->func_80076BBC(platform);
    models[0].Load(D_800CF620[param.GetType()].models[0]);
    models[1].Load(D_800CF620[param.GetType()].models[1]);
}

s32 DropArm::Update()
{
    switch (func_800B6410())
    {
    case eFalling:
        angle += speed;
        if (angle <= 0)
        {
            speed = 64;
        }
        speed -= 2;
        break;
    case eRaised:
        angle = 0x400;
        break;
    case eDown:
        angle = 0;
        break;
    }

    Vec3 center;

    center.Set(&pos);
    Move(&center, rot.vy + 0x800, (0x1000 - Sin(angle)) * 600 / 0x1000);
    platform->SetPos(&center);
    center.y -= 80;

    Collider* other = D_800CB61C->func_80076704(0, (Cylinder*)&center, -800, 200, (Collider*)platform);

    if (other != NULL)
    {
        Vec3 from;

        from = Vec3(center);
        func_800787B8(&other->unk30, 0x31, from, 0, -1, 0, 0x100);
    }

    s32 length = 900;
    s32 y = 400 - Sin(angle) * 600 / 0x1000;

    rodAngle = angle + ratan2(y, SquareRoot0(length * length - y * y));
    matrix.SetRot(&rot);
    matrix.SetTrans(pos.x, pos.y, pos.z);
    func_8004607C(&matrix, -angle);
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        s32 n = GetInfo(D_800CF620, param)->views[D_800CA2E4->unk76].area;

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
        if (speed == 62)
        {
            D_800CA2E4->func_80063F30(0x140, param.GetOwner(), &pos);
        }
        view |= GetInfo(D_800CF620, param)->views[D_800CA2E4->unk76].flags;

        s32 pri = D_800CA2E4->func_800677F0(param.GetOwner(), view, &matrix, models, 1);

        if (pri >= 0)
        {
            DrawModel(GetObjects(), &models[0], pri);
        }
        MoveView(0, -100, -600);
        func_8002FDD8(rodAngle, SCRATCH_MATRIX);
        gte_SetRotMatrix(SCRATCH_MATRIX);
        if (pri >= 0)
        {
            DrawModel(GetObjects(), &models[1], pri + 10);
        }
    }
    return 0;
}

s32 DropArm::func_800B6410()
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

DropArm::~DropArm()
{
    if (platform != NULL)
    {
        D_800CB61C->func_80076B9C(platform);
        delete platform;
    }
}

extern "C" DropArm* func_800B656C(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new DropArm(&param, parent, id);
}
