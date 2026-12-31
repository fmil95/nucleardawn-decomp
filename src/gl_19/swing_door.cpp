#include "gl_19/swing_door.h"

/* Angle of every direction, in degrees */
s16 D_800E57A8[] = { 0, 90, 180, -90, -150, 0 };

SwingDoorPlace D_800E57B4[8] = {
    { { 0x10260005, 0x10260006, 0x10260007 }, { 1800, 0, 7216 }, 3, 0 },
    { { 0x10260008, 0x10260009, 0x1026000A }, { -2760, 0, 9200 }, 2, 1 },
    { { 0x1026000B, 0x1026000C, 0x1026000D }, { -1720, 0, 9000 }, 3, 0 },
    { { 0x1026000E, 0x1026000F, 0x10260010 }, { -840, 0, 9000 }, 3, 0 },
    { { 0x10260011, 0x10260012, 0x10260013 }, { 2720, 0, 10040 }, 1, 1 },
    { { 0x10280002, 0x10280003, 0x10280004 }, { 2720, 0, 10040 }, 1, 1 },
    { { 0x10280005, 0x10280006, 0x10280007 }, { 2400, 0, 12480 }, 3, 0 },
    { { 0x10290008, 0x10290009, 0x1029000A }, { -1920, 0, 10040 }, 1, 1 },
};

/* On which side the door panels are drawn first, by direction and view angle */
s8 D_800E5894[] = {
    -1, 1, 1, -1,
    1, 1, -1, -1,
    1, -1, -1, 1,
    -1, -1, 1, 1,
    1, -1, -1, 1,
};

SwingDoor::SwingDoor(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(D_800E57B4[param.GetType()].pos.x, D_800E57B4[param.GetType()].pos.y, D_800E57B4[param.GetType()].pos.z);
    direction = D_800E57B4[param.GetType()].direction;
    rot.Set(0, -D_800E57A8[direction] * 0x1000 / 360, 0);
    view = -1234;
    flags = 0;

    Vec3 center = pos;
    Move(&center, rot.vy, 200);

    collider = new Collider;
    collider->SetKind(4);
    collider->SetOwner(p->unk04);
    collider->SetPos(&center);
    collider->SetHeight(-800);
    collider->SetRadius(200);
    collider->SetAngle(rot.vy);
    collider->Enable();
    D_800CB61C->func_80076C28(collider);
    for (s32 i = 0; i < 3; i++)
    {
        models[i].func_80031C04(D_800C7664, D_800E57B4[param.GetType()].models[i]);
    }
    if (IsOpen())
    {
        SetFlag(8);
        state = 2;
        angle = 0x400;
    }
    else
    {
        ClearFlag(8);
        state = 0;
        angle = 0;
    }
    ClearFlag(0x10);
}

s32 SwingDoor::Update()
{
    switch (state)
    {
    case 0:
        angle -= 37;
        if (angle < 0)
        {
            angle = 0;
        }
        if (IsOpen())
        {
            state = 1;
            D_800CA2E4->func_80063F30(401, param.unk04, &pos);
        }
        break;
    case 1:
        angle += 37;
        if (angle > 0x400)
        {
            angle = 0x400;
            state = 2;
            SetFlag(8);
        }
        break;
    case 2:
        collider->Disable();
        if (!IsOpen())
        {
            state = 0;
            D_800CA2E4->func_80063F30(401, param.unk04, &pos);
            ClearFlag(8);
            collider->Enable();
        }
        break;
    }

    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
    s32 turn = angle;
    if (D_800E57B4[param.GetType()].opensRight == 0)
    {
        turn = -turn;
    }
    func_8004602C(&matrix, turn);

    turn += rot.vy;
    Vec3 center = pos;
    Move(&center, turn, 200);
    collider->SetPos(&center);
    collider->SetAngle(turn);

    if (D_800CA2E4->unk74 != 0 || view == -1234 || state == 1)
    {
        Vec3 top = pos;
        top.y -= 0x80;
        func_800E2530(models);
        view = 0;
    }
    if (view != -1 && !IsHidden())
    {
        s32 pri = D_800CA2E4->func_800677F0(param.unk04, view, &matrix, models, 1);
        if (pri >= 0)
        {
            Vec3 eye;
            GetCameraPos(&eye);
            u32 view = GetDirection(&pos, &eye) >> 10;
            s32 side = D_800E5894[(view & 3) + direction * 4];
            s16 pri1 = side << 6;
            s16 pri2;
            if (pri1 < 0)
            {
                pri2 = -pri1;
                pri1 >>= 4;
            }
            else
            {
                pri2 = -pri1 >> 4;
            }
            if (state != 0)
            {
                pri2 = 0;
            }
            DrawModel(GetObjects(), &models[0], pri);
            DrawModel(GetObjects(), &models[1], pri + pri2);
            DrawModel(GetObjects(), &models[2], pri + pri1);
        }
    }
    return 0;
}

s32 SwingDoor::IsHidden()
{
    return param.flag != 0 && (D_800C5640->func_8001CD64(param.flag) & 0x10);
}

void SwingDoor::ClearFlag(s32 mask)
{
    if (param.flag != 0)
    {
        D_800C5640->func_8001CE18(param.flag, D_800C5640->func_8001CD64(param.flag) & ~mask);
    }
    else
    {
        flags &= ~mask;
    }
}

void SwingDoor::SetFlag(s32 mask)
{
    if (param.flag != 0)
    {
        D_800C5640->func_8001CE18(param.flag, D_800C5640->func_8001CD64(param.flag) | mask);
    }
    else
    {
        flags |= mask;
    }
}

s32 SwingDoor::IsOpen()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

SwingDoor::~SwingDoor()
{
    if (collider != NULL)
    {
        D_800CB61C->func_80076C08(collider);
        delete collider;
    }
}

extern "C"
{

SwingDoor* func_800E24B8(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, a0, a2);

    return new SwingDoor(&param, parent, id);
}

inline void* func_800E2530(Resource* model)
{
    return model->info;
}

} // extern "C"
