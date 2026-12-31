#pragma implementation
#include "main/pickup.h"

inline void SetItem(SpotCollider* spot, s32 kind) { spot->unk56 = kind; }
inline void SetCount(SpotCollider* spot, s32 count) { spot->unk58 = count; }

Pickup::Pickup(s32 newArea, Vec3* newPos, SVec* newRot, s32 newKind, s32 newCount, s32 newFlag, s32 newState)
    : Task(D_800CA2E4->GetObjects(), 15, eEnabled)
{
    flag = newFlag;
    pos.Set(newPos);
    rot.Copy(newRot);
    pri = -2;
    area = newArea;
    unk56 = 0;
    time = 0;
    isTaken = 0;
    kind = newKind;
    count = newCount;
    state = newState;
    if (newKind >= eStageItem)
    {
        state = newState | eStill;
    }
    else
    {
        newState = 0; /* matching trick: not used after this */
    }
    glow = D_800CDC5C[newKind].glow;
    if (flag == 0 || !(state & eNoCollider))
    {
        spot = new SpotCollider;
        spot->unk14 = flag;
        spot->SetOwner(newArea);
        spot->SetPos(newPos);

        s16 height = -200;
        s32 radius = 110;

        if (D_800CA2E4->func_80067B58() == 1)
        {
            height = -100;
            radius = 55;
        }
        spot->SetHeight(height);
        spot->SetRadius(radius);
        spot->SetAngle(0);
        SetItem(spot, kind);
        SetCount(spot, count);
        spot->Enable();
        D_800CB61C->func_80076AE4(spot);
    }
    else
    {
        spot = NULL;
    }
    matrix.SetTrans(&pos);
    matrix.SetRot(&rot);
    if (newKind < eStageItem)
    {
        modelId = D_800CDC5C[newKind].model | D_800CDC58;
    }
    else
    {
        modelId = D_800CDC5C[68].model | D_800CDC58;
    }
    model.Load(modelId);
}

s32 Pickup::Update()
{
    if (func_8007FE98())
    {
        isTaken = 1;
        return 2;
    }
    if (!(D_800CA2F4[area]->collider->flags & 1))
    {
        return 2;
    }
    if (state & eTurns)
    {
        rot.vx = 80;
        rot.vy += 128;
    }
    matrix.SetRot(&rot);
    *(Vec3*)matrix.t = pos;
    func_800460CC(&matrix, 0x400, 0x400, 0x400);
    if (!(state & eHidden))
    {
        func_8007FC50();
    }
    if (state & eBreaks)
    {
        if (func_8007FE58())
        {
            new Effect(GetParent(), 16, pri, id, area, 2, pos);
            D_800CA2E4->func_80063F30(D_800CA2E4->func_80067B58() == 0 ? 0x95 : 0x96, area, &pos);
            D_800CC5FC->func_8007AED4(2, 15, 0x1000, 0x40);
            return 2;
        }
    }
    time++;
    return 0;
}

void Pickup::func_8007FC50()
{
    if (modelId == -1)
    {
        return;
    }
    if (D_800CA2E4->unk74 != 0 || pri == -2)
    {
        Vec3 place = pos;

        place.y -= 400;
        model.GetModel();
        pri = 0;
    }
    if (pri < 0)
    {
        return;
    }

    s32 depth = D_800CA2E4->func_80059BC0(area, pri, &matrix, model.GetModel()->radius, 0, 1);

    if (depth < 0)
    {
        return;
    }
    if (state & eInFront)
    {
        depth -= 0x60;
    }
    model.Draw(&D_800C8004->objects, depth);
    if (!(state & eStill))
    {
        if (time % 30 == 0)
        {
            s32 effect = -1;

            if (glow & 1)
            {
                effect = 25;
            }
            else if (glow & 2)
            {
                effect = 58;
            }
            if (effect != -1)
            {
                Vec3 place = pos;

                place.y -= 20;
                new Effect(this, effect, 17, -1, area, 0, place);
            }
        }
    }
}

s32 Pickup::func_8007FE58()
{
    s32 result = 0;

    if (flag != 0)
    {
        s32 isBroken = D_800C5640->func_8001CD64(flag) & 2;

        result = isBroken != 0;
    }
    return result;
}

s32 Pickup::func_8007FE98()
{
    s32 result = 0;

    if (flag != 0)
    {
        result = D_800C5640->func_8001CD64(flag) & 1;
    }
    if (spot != NULL && (spot->unk54 & 1))
    {
        result = 1;
    }
    return result;
}

Pickup::~Pickup()
{
    if (spot != NULL)
    {
        D_800CB61C->func_80076AC4(spot);
        delete spot;
    }
    if (isTaken == 1 && flag != 0)
    {
        s32 old = D_800C5640->func_8001CD64(flag);

        D_800C5640->func_8001CE18(flag, old | 1);
    }
}

inline ModelData* Resource::GetModel() { return info; }
