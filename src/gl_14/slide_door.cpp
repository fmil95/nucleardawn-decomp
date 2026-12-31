#include "gl_14/slide_door.h"

/* Priorities of the parts by part of the area */
const s8 D_800E7D20[12][3] = {
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 64 }, { 0, 0, 64 }, { 0, 0, 0 }, { 0, 0, 0 },
};
const s32 D_800E7D44[2][3] = {
    { 0x10170019, 0x1017001A, 0x1017001B },
    { 0x1017001C, 0x1017001D, 0x1017001E },
};

SlideDoor::SlideDoor(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    flag = param.flag;
    pos.Set(340, 0, -1628);
    rot.Set(0, 0x400, 0);
    view = -1234;
    width = slideMax = 800;
    light = 0;
    state = 0;
    count = 0;
    farCount = 0;
    nearCount = 0;
    slide = 0;
    speed = 0;
    isBroken = 0;
    area.height = -800;
    area.radius = width;
    area.pos = pos;
    Move(&area.pos, rot.vy, area.radius / 2);
    center = area.pos;

    collider = new Collider;
    collider->SetKind(4);
    collider->SetOwner(p->unk04);
    collider->SetPos(&area.pos);
    collider->SetHeight(area.height);
    collider->SetRadius(area.radius / 2);
    collider->SetAngle(rot.vy);
    collider->Enable();
    D_800CB61C->func_80076C28(collider);
    matrix.SetTrans(&pos);
    matrix.SetRot(&rot);
    s32 set = param.type == 3;
    for (s32 i = 0; i < 3; i++)
    {
        models[i].func_80031C04(D_800C7664, D_800E7D44[set][i]);
    }
    ClearFlag(8);
}

s32 SlideDoor::Update()
{
    if (IsBroken() && !isBroken)
    {
        isBroken = 1;
        for (s32 i = 0; i < 3; i++)
        {
            models[i].func_80031C04(D_800C7664, D_800E7D44[1][i]);
        }
        ClearFlag(8);
    }

    switch (state)
    {
    case 0:
        if (IsUnlocked())
        {
            if (nearCount > 2)
            {
                farCount = 0;
                speed = 0;
                state = 4;
            }
        }
        else
        {
            nearCount = 0;
        }
        break;
    case 4:
        light += 34;
        if (light >= 0x200)
        {
            state = 1;
            D_800CA2E4->func_80063F30(336, param.unk04, &pos);
        }
        break;
    case 1:
        slide += speed;
        speed += 2;
        if (slide >= slideMax)
        {
            slide = slideMax;
            state = 2;
            collider->Disable();
            farCount = 0;
            SetFlag(8);
        }
        break;
    case 2:
        if (farCount > 10)
        {
            state = 3;
            collider->Enable();
            nearCount = 0;
            speed = 0;
            D_800CA2E4->func_80063F30(337, param.unk04, &pos);
            ClearFlag(8);
        }
        break;
    case 3:
        slide -= speed;
        speed += 2;
        if (slide <= 0)
        {
            slide = 0;
            state = 5;
        }
        break;
    case 5:
        light -= 34;
        if (light <= 0)
        {
            light = 0;
            state = 0;
        }
        break;
    }

    if (D_800CB61C->func_80076704(0, &area, area.height, area.radius / 2 + 120, collider) != NULL)
    {
        nearCount++;
    }
    else
    {
        farCount++;
    }
    *(Vec3*)matrix.t = pos;
    func_80045E88(&matrix, 0, 0, -slide);
    DrawDoor();
    count++;
    return 0;
}

void SlideDoor::DrawDoor()
{
    Vec3 p = center;

    if (D_800CA2E4->unk74 != 0 || view == -1234 || state == 1 || state == 3)
    {
        matrix.GetTrans(&center);
        Move(&center, rot.vy, area.radius / 2);
        p.y -= 0x80;
        Vec3 eye;
        GetCameraPos(&eye);
        if (rot.vy & 0x400)
        {
            if (eye.z - pos.z < 0)
            {
                p.z += 80;
            }
            else
            {
                p.z -= 80;
            }
        }
        else
        {
            if (eye.x - pos.x < 0)
            {
                p.x += 80;
            }
            else
            {
                p.x -= 80;
            }
        }
        if (view == -1234)
        {
            view = -1;
        }
        view = 0;
    }
    if (view != -1 && state != 2)
    {
        s32 pri = D_800CA2E4->func_800678A0(param.unk04, view, &p, 1000, 0, 1);
        if (pri >= 0)
        {
            if (state == 1 || state == 3)
            {
                pri += slide * 0x400 >> 12;
            }
            D_800CA2E4->func_80059BC0(param.unk04, view, &matrix, 1000, 0, 1);
            for (s32 i = 0; i < 3; i++)
            {
                s32 offset = D_800E7D20[D_800CA2E4->unk76][i];
                DrawModel(GetObjects(), &models[i], pri + offset);
            }
        }
    }
}

void SlideDoor::ClearFlag(s32 mask)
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

void SlideDoor::SetFlag(s32 mask)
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

s32 SlideDoor::IsBroken()
{
    return flag != 0 && (D_800C5640->func_8001CD64(flag) & 2) != 0;
}

s32 SlideDoor::IsUnlocked()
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

SlideDoor::~SlideDoor()
{
    if (collider != NULL)
    {
        D_800CB61C->func_80076C08(collider);
        delete collider;
    }
}

extern "C" SlideDoor* func_800E5420(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, a0, a2, 1);

    return new SlideDoor(&param, parent, id);
}
