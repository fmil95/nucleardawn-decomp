#include "gl_04/door.h"

/* Angle of every direction, in degrees */
s16 D_800DBD58[] = { 0, 90, 180, -90, -150, 0 };

/* On which side the door panels are drawn first, by direction and view angle */
s8 D_800DBD64[] = {
    -1, 1, 1, -1,
    1, 1, -1, -1,
    1, -1, -1, 1,
    -1, -1, 1, 1,
    1, -1, -1, 1,
};

u8 D_800DBD78 = 0;

Door::Door(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    static const DoorInfo table[2][2] = {
        {
            { { { 0x02, 0x00, 0x01, 0x0D } }, -200, 0, -0x1BE4, 0xC3, 0xC0, 0xC1 },
            { { { 0x04, 0xFF, 0xFF, 0x11 } }, 0x3D8, -0x280, -0xBE8, 0xD4, 0xC0, -1 },
        },
        {
            { { { 0x00, 0x01, 0x02, 0x46 } }, -200, 0, -0x1BE4, 0xC3, 0xC0, 0xC1 },
            { { { 0x04, 0xFF, 0xFF, 0x48 } }, 0x3D8, -0x280, -0xBE8, 0xD4, 0xC0, -1 },
        },
    };

    param = *p;
    width = slideMax = 400;
    flag = param.flag;

    const DoorInfo* info = table[1];
    unkE4 = info[param.GetType()].u.bits.unk24;
    pos.Set(info[param.GetType()].x, info[param.GetType()].y, info[param.GetType()].z);
    direction = info[param.GetType()].u.bits.direction;
    rot.Set(0, -D_800DBD58[direction] * 0x1000 / 360, 0);
    openSound = info[param.GetType()].openSound;
    unlockSound = info[param.GetType()].unk0C;
    lockSound = info[param.GetType()].unk0E;
    swing = info[param.GetType()].u.bits.swing;
    unk78 = -1234;
    unk6E = -1;
    count = 0;
    farCount = 0;
    nearCount = 0;
    speed = 0;
    unkD4 = 0;
    area.height = -800;
    area.radius = width;
    area.pos = pos;
    Move(&area.pos, rot.vy, area.radius / 2);
    unkB0 = area.pos;

    collider = new Collider;
    collider->kind = 4;
    collider->SetOwner(p->unk04);
    collider->SetPos(&area.pos);
    collider->SetHeight(area.height);
    collider->SetRadius(area.radius / 2);
    collider->SetAngle(rot.vy);
    collider->flags |= 1;
    D_800CB61C->func_80076C28(collider);

    matrix.SetTrans(&pos);
    matrix.SetRot(&rot);
    for (s32 i = 0; i < 3; i++)
    {
        s32 modelId = info[param.GetVariant()].u.models[i];
        modelIds[i] = modelId;
        if (modelId != 0xFF)
        {
            models[i].func_80031C04(D_800C7664, modelIds[i] = modelId | 0x10030000);
        }
    }

    if (TestFlag(4))
    {
        SetFlag(8);
        state = 2;
        slide = slideMax;
        depth = slideMax;
    }
    else
    {
        ClearFlag(8);
        state = 0;
        slide = 0;
        depth = 0;
    }
    ClearFlag(0x10);
    if (IsUnlocked() == 1)
    {
        unlocked = 1;
    }
    else
    {
        unlocked = 0;
    }
    phase = D_800DBD78 & 3;
    D_800DBD78++;
}

s32 Door::Update()
{
    if (IsUnlocked() == 1 && unlocked == 0)
    {
        unlocked = 1;
        if (lockSound != -1)
        {
            D_800CA2E4->func_80063F30(lockSound, param.unk04, &pos);
        }
    }
    if (IsUnlocked() == 0 && unlocked == 1)
    {
        unlocked = 0;
        if (unlockSound != -1)
        {
            D_800CA2E4->func_80063F30(unlockSound, param.unk04, &pos);
        }
    }

    switch (state)
    {
    case 0:
        if (IsUnlocked())
        {
            if (nearCount > 10)
            {
                farCount = 0;
                speed = 0;
                D_800CA2E4->func_80063F30(openSound, param.unk04, &pos);
                if (modelIds[0] == 0x10030004)
                {
                    state = 4;
                }
                else
                {
                    state = 1;
                }
            }
        }
        else
        {
            nearCount = 0;
        }
        if (TestFlag(4))
        {
            state = 1;
            farCount = 0;
            speed = 0;
            D_800CA2E4->func_80063F30(openSound, param.unk04, &pos);
        }
        break;
    case 4:
        depth += speed * 2;
        speed += 3;
        if (depth >= 140)
        {
            depth = 140;
            state = 5;
            speed = 0;
            wait = 6;
            collider->flags &= ~1;
            farCount = 0;
        }
        break;
    case 5:
        if (--wait < 0)
        {
            state = 6;
        }
        break;
    case 6:
        slide += speed;
        speed += 5;
        if (slide >= 400)
        {
            slide = 400;
            state = 2;
            collider->flags &= ~1;
            farCount = 0;
            SetFlag(8);
        }
        break;
    case 1:
        slide += speed;
        speed += 4;
        if (slide >= slideMax)
        {
            slide = slideMax;
            state = 2;
            collider->flags &= ~1;
            farCount = 0;
            SetFlag(8);
        }
        break;
    case 2:
        if (farCount > 12 && !TestFlag(4))
        {
            state = 3;
            collider->flags |= 1;
            nearCount = 0;
            speed = 0;
            D_800CA2E4->func_80063F30(openSound, param.unk04, &pos);
            ClearFlag(8);
        }
        break;
    case 3:
        slide -= speed;
        speed += 2;
        if (slide <= 0)
        {
            slide = 0;
            state = 0;
            depth = 0;
        }
        break;
    }

    if (TestFlag(0x20))
    {
        speed = 0;
        slide = 0;
        state = 0;
        nearCount = 0;
        ClearFlag(0x20);
        ClearFlag(8);
        collider->flags |= 1;
    }
    if (phase == (count & 3))
    {
        s32 mask = 0;
        s16 range = 250;
        Collider* hit = D_800CB61C->func_80076704(mask, &area, area.height, range, collider);
        if (hit != NULL)
        {
            if (unkE4 == 1)
            {
                s32 isPlayer = 0;
                if (hit->GetType() == 4)
                {
                    isPlayer = hit->kind == 2;
                }
                if (isPlayer)
                {
                    SetFlag(1);
                }
            }
            nearCount += 4;
        }
        else
        {
            farCount += 4;
        }
    }
    *(Vec3*)matrix.t = pos;
    func_80045E88(&matrix, -depth, 0, slide);
    DrawDoor();
    count++;
    return 0;
}

void Door::DrawDoor()
{
    Vec3 eye;

    GetCameraPos(&eye);
    if (state == 1 || state == 3 || unk78 == -1234)
    {
        matrix.GetTrans(&unkB0);
        Move(&unkB0, rot.vy, area.radius / 2);
        Vec3 center = unkB0;
        center.y -= 0x80;
        GetCameraPos(&eye);
        if (unk78 == -1234)
        {
            unk78 = -1;
        }
        func_800DB7B8(models);
        unk78 = 0;
    }
    if (D_800CA2E4->unk74 != 0 || unk6E == -1)
    {
        unk6E = D_800CA2E4->func_80067920(param.unk04, &matrix);
    }
    if (unk6E == 1 && unk78 != -1 && state != 2 && !IsHidden())
    {
        s32 pri = D_800CA2E4->func_8006771C(param.unk04, unk78, &matrix, models);
        if (pri >= 0)
        {
            Vec3 edge = pos;
            Move(&edge, rot.vy, 400);
            s32 distance1 = func_8008F9E8(&pos, &eye);
            s32 distance2 = func_8008F9E8(&edge, &eye);
            if (distance2 == 0)
            {
                distance2 = 1;
            }
            s32 ratio = (distance1 << 12) / distance2;
            ratio = abs(0x1000 - ratio);
            u32 side = GetDirection(&pos, &eye) >> 10;
            s16 pri2 = (D_800DBD64[(side & 3) + direction * 4] << 4) * swing;
            s16 pri1;
            if (pri2 < 0)
            {
                pri1 = -pri2;
                pri2 >>= 4;
                if (distance2 > 1200)
                {
                    if (ratio < 400)
                    {
                        pri1 = 0;
                    }
                    else if (ratio < 512)
                    {
                        pri1 >>= 3;
                    }
                }
            }
            else
            {
                pri1 = -pri2 >> 4;
                if (distance1 > 1200)
                {
                    if (ratio < 400)
                    {
                        pri2 = 0;
                    }
                    else if (ratio < 512)
                    {
                        pri2 >>= 3;
                    }
                }
            }
            if (state == 1 || state == 3)
            {
                pri += slide * 0x800 >> 12;
                if (pri2 > 0)
                {
                    pri1 = 0;
                    if (slide > 200)
                    {
                        pri2 = 0;
                    }
                }
                else
                {
                    pri2 = 0;
                    if (slide > 200)
                    {
                        pri1 = 0;
                    }
                }
            }
            if (modelIds[0] != 0xFF)
            {
                DrawModel(GetObjects(), &models[0], pri);
            }
            if (modelIds[1] != 0xFF)
            {
                DrawModel(GetObjects(), &models[1], pri + pri1);
            }
            if (modelIds[2] != 0xFF)
            {
                DrawModel(GetObjects(), &models[2], pri + pri2);
            }
        }
    }
}

void Door::ClearFlag(s32 mask)
{
    if (param.flag != 0)
    {
        s8 value = D_800C5640->func_8001CD64(param.flag) & ~mask;
        D_800C5640->func_8001CE18(param.flag, value);
    }
}

void Door::SetFlag(s32 mask)
{
    if (param.flag != 0)
    {
        s8 value = D_800C5640->func_8001CD64(param.flag) | mask;
        D_800C5640->func_8001CE18(param.flag, value);
    }
}

s32 Door::IsHidden()
{
    return flag != 0 && (D_800C5640->func_8001CD64(flag) & 0x10) != 0;
}

s32 Door::TestFlag(s32 mask)
{
    return flag != 0 && (D_800C5640->func_8001CD64(flag) & mask) != 0;
}

s32 Door::IsUnlocked()
{
    if (D_800C5640->func_8001CD64(0x69C) == 1)
    {
        return 1;
    }
    if (flag == 0 || (D_800C5640->func_8001CD64(flag) & 1))
    {
        return 1;
    }
    return 0;
}

Door::~Door()
{
    if (collider != NULL)
    {
        D_800CB61C->func_80076C08(collider);
        delete collider;
    }
}

extern "C"
{

Door* func_800DB740(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, a0, a2);

    return new Door(&param, parent, id);
}

inline void* func_800DB7B8(Resource* model)
{
    return model->info;
}

} // extern "C"
