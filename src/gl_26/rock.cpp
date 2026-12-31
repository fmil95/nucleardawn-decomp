#include "gl_26/rock.h"

Rock::Rock(Vec3* newPos, s16 newArea, s32 delay, s32 newKind) : Task(D_800CA2E4->unk48, 15, 2)
{
    area = newArea;
    time = -delay;
    kind = newKind;
    pos.Set(newPos->x, newPos->y, newPos->z);
    matrix.Identity();
    matrix.t[0] = newPos->x;
    matrix.t[1] = newPos->y - 1500;
    matrix.t[2] = newPos->z;
    switch (kind)
    {
    case BIG:
    case SMALL:
    case MISSED:
        modelId = 0xC010002;
        break;
    case LOUD:
        modelId = 0xC010002;
        break;
    }
    model.func_80031C04(D_800C7664, modelId);
    info = &D_800CBE30[33];
    shadow = NULL;
    result = 0;
}

void Rock::DrawRock()
{
    s32 z = D_800CA2E4->func_80059BC0(area, pri, &matrix, model.GetModel()->radius, 0, 1);

    DrawModel(GetObjects(), &model, z + 10);
    if (shadow != NULL)
    {
        z = D_800CA2E4->func_80059BC0(area, pri, &floor, 800, 0, 1);

        s32 height = matrix.t[1] - pos.y;
        s32 size;
        if (height <= 0)
        {
            size = height * 2 + 0x1000;
            if (size < 0)
            {
                size = 0;
            }
            size *= 2;
        }
        else
        {
            size = 0x2000;
        }
        shadow->func_800794B8(&pos, z - 4, area, size, 1);
    }
}

void Rock::Explode()
{
    new Effect(GetParent(), 0x26, pri, 0, area, 0, pos);
    D_800CA2E4->func_80063F30(rand() & 1 ? 0x1D0 : 0x1D1, area, &pos);
    s32 side = 0;
    if (rand() & 1)
    {
        side = 1;
    }
    D_800CA2E4->func_8006697C(side, 30, 0x1000, 0x40);
    D_800C8978->func_80040210(2);
}

s32 Rock::CheckFloor()
{
    s32 landed = 0;

    if (matrix.t[1] >= pos.y)
    {
        landed = 1;
        switch (kind)
        {
        case BIG:
        {
            Explode();
            ColliderBase* target = D_800CB61C->func_80076704(area, (Cylinder*)&pos, -info->unk08, (info->unk06 + info->unk0A) * 2, NULL);
            if (target != NULL)
            {
                switch (target->kind)
                {
                case 0:
                case 1:
                case 2:
                case 3:
                    func_800787B8(&target->unk30, 33, Vec3(pos), area, -1, 0, 0x100);
                    break;
                }
            }
            break;
        }
        case SMALL:
            Explode();
            break;
        case LOUD:
            D_800CA2E4->func_80063F30(rand() & 1 ? 0x1CE : 0x1CF, area, &pos);
            break;
        }
    }
    return landed;
}

void Rock::Fall()
{
    matrix.t[1] += info->speed * time;
    s32 x = rand() & 0xFFF;
    func_80045694(&matrix, x, (rand() & 0xFFF), 0);
}

s32 Rock::Update()
{
    if (time == 0)
    {
        Start();
    }
    else if (time > 0)
    {
        Fall();
        if (CheckFloor())
        {
            result = 2;
        }
        else
        {
            DrawRock();
        }
    }
    time += time < 21;
    return result;
}

void Rock::Start()
{
    switch (kind)
    {
    case BIG:
    case SMALL:
        if (D_800CB61C->func_80076948(area, &pos, 0x1000, &hit) != NULL)
        {
            pos = hit.pos;
            shadow = new Shadow;
            pri = 0;
        }
        else if (abs(pos.x) > 500)
        {
            kind = MISSED;
        }
        break;
    case MISSED:
    case LOUD:
        break;
    }
}

Rock::~Rock() { delete shadow; }

inline ModelData* Resource::GetModel() { return info; }

/* The compiled code has no branch for one of the random numbers */
INCLUDE_ASM("../asm/gl_26/nonmatchings/gl_26/rock", Explode__4Rock);
