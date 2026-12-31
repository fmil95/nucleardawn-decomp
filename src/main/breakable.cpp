#pragma implementation
#include "main/breakable.h"
#include "main/enemy.h"
#include <stdlib.h>

/* Piece of the thing, in the overlay of the stage */
class BrokenPiece : public Task
{
public:
    u8 unk1C[0x48];

    BrokenPiece(Task* parent, u32 id, Vec3* pos, SVec* rot, s32 no); /* func_800E3B70 */
};

BreakableInfo D_800CF8A4[13] = {
    { 0x101A0015, 270139414, -760, -440, 4079, { 0, 0, 0 }, 200, 220, 1, 0, 10 },
    { 0x10180012, 270008339, 224, -640, -3088, { 0, 0, 0 }, 600, 400, 0, 0, -48 },
    { 0x10160000, -1, 960, -644, 3152, { 0, 0, 0 }, 120, 120, 0, 0, 10 },
    { 0x10160000, -1, 960, -400, 3152, { 0, 0, 0 }, 120, 120, 0, 0, 10 },
    { 0x10160000, -1, 960, -192, 3152, { 0, 0, 0 }, 120, 120, 0, 0, 10 },
    { 0x10160000, -1, 960, -644, 3368, { 0, 0, 0 }, 120, 120, 0, 0, 10 },
    { 0x10160000, -1, 960, -416, 3368, { 0, 0, 0 }, 120, 120, 0, 0, 10 },
    { 0x10160000, -1, 960, -192, 3368, { 0, 0, 0 }, 120, 120, 0, 0, 10 },
    { 0x10160000, -1, 960, -644, 4376, { 0, 0, 0 }, 120, 120, 0, 0, 10 },
    { 0x10160000, -1, 960, -644, 4592, { 0, 0, 0 }, 120, 120, 0, 0, 10 },
    { 0x10100010, -1, 400, -604, 0, { 0, -1024, 0 }, 160, 120, 1, 0, 10 },
    { 0x10100017, -1, -368, -540, 2700, { 0, -1024, 0 }, 160, 120, 1, -1, 10 },
    { 0x1010001E, -1, -368, -540, -2700, { 0, -1024, 0 }, 160, 120, 1, -1, 10 },
};

static inline s32 GetWidth(const BreakableInfo& info) { return info.width; }
static inline s32 GetHeight(const BreakableInfo& info) { return info.height; }
static inline void SetPlace(Vec3* pos, s16 x, s16 y, s16 z)
{
    pos->x = x;
    pos->y = y;
    pos->z = z;
}

Breakable::Breakable(SpawnParam* p, Task* parent, u32 id) : Task(parent, id, eEnabled)
{
    param = *p;
    unk3C = 0;
    state = eWhole;
    flags = 0;
    SetPlace(&pos, D_800CF8A4[param.GetType()].x, D_800CF8A4[param.GetType()].y, D_800CF8A4[param.GetType()].z);
    rot.SetAngles(D_800CF8A4[param.GetType()].rot[0], D_800CF8A4[param.GetType()].rot[1], D_800CF8A4[param.GetType()].rot[2]);
    view = -1234;
    unk40 = 0;
    unk50 = 0;
    model.Load(D_800CF8A4[param.GetType()].model);
    brokenModel = D_800CF8A4[param.GetType()].brokenModel;
    collider = new Collider;
    collider->SetKind(8);
    collider->SetOwner(param.GetOwner());
    collider->SetPos(&pos);
    collider->GetPos().y += D_800CF8A4[param.GetType()].height;
    collider->SetHeight(-800);
    collider->SetRadius(D_800CF8A4[param.GetType()].width);
    collider->SetAngle(rot.vy + 0x400);
    collider->AddFlags(8);
    if (D_800CF8A4[param.GetType()].isSolid)
    {
        collider->Enable();
    }
    else
    {
        collider->Disable();
    }
    D_800CB61C->func_80076C28(collider);
    if (func_800B9128())
    {
        isBroken = 1;
    }
    else
    {
        isBroken = 0;
    }
}

/* Weapons that blow up */
static inline s32 IsBlast(s32 weapon)
{
    s32 result = 0;

    if (weapon == 4)
    {
        result = 1;
    }
    else if (weapon == 5)
    {
        result = 1;
    }
    else if (weapon == 6)
    {
        result = 1;
    }
    else if (weapon == 22)
    {
        result = 1;
    }
    return result;
}

static inline BreakableInfo* GetInfo(BreakableInfo* infos, SpawnParam& param) { return &infos[param.GetType()]; }

s32 Breakable::Update()
{
    if (isBroken)
    {
        return 1;
    }
    switch (state)
    {
    case eWhole:
    {
        HitInfo* hit = &collider->unk30;
        s32 isSet;

        /* The weapon made a difference once */
        if (hit->damage != 0 && IsBlast(hit->weapon))
        {
            isSet = func_800B9128();
        }
        else
        {
            isSet = func_800B9128();
        }
        if (isSet)
        {
            state = eBlast;
            unk40 = 1;
            D_800CA2E4->func_80063F30(0xC2, param.unk04, &pos);
            speed = 0;
            unk3C = 3;
            state = eBlast;
        }
        func_80078C98(&collider->unk30);
        collider->SetPos(&pos);
        collider->GetPos().y += D_800CF8A4[param.type].height;
        break;
    }
    case eBlast:
    {
        Vec3 p = pos;

        p.y -= GetHeight(D_800CF8A4[param.GetType()]);
        for (s32 i = 0; i < 6; i++)
        {
            p.x = pos.x;
            p.z = pos.z;
            Move(&p, rot.vy - 0x400, GetWidth(*GetInfo(D_800CF8A4, param)));
            Move(&p, rot.vy + 0x400, GetWidth(D_800CF8A4[param.GetType()]) / 6);
            for (s32 j = 0; j < 6; j++)
            {
                Vec3 q = p;

                Move(&q, rot.vy + 0x400, (rand() - 0x3FFF) % GetWidth(D_800CF8A4[param.GetType()]) / 3);
                q.y += (rand() - 0x3FFF) % GetHeight(D_800CF8A4[param.GetType()]) / 3;
                new Effect(GetParent(), 20, view, GetId(), 0, 0, ({ Vec3 place = q; place; }));
                Move(&p, rot.vy + 0x400, GetWidth(D_800CF8A4[param.GetType()]) / 3);
            }
            p.y += GetHeight(D_800CF8A4[param.GetType()]) / 3;
        }
        if (D_800CA2E4->func_80064480() == 10)
        {
            state = eEnd;
        }
        else
        {
            state = eFalling;
        }
        break;
    }
    case eFalling:
        if (brokenModel != -1)
        {
            model.Load(brokenModel);
        }
        pos.y += speed;
        speed += 4;
        if (pos.y >= -39)
        {
            state = eEnd;
        }
        break;
    case ePieces:
        switch (param.type)
        {
        case 10:
            new BrokenPiece(GetParent(), id, &pos, &rot, 0);
            new BrokenPiece(GetParent(), id, &pos, &rot, 1);
            new BrokenPiece(GetParent(), id, &pos, &rot, 2);
            new BrokenPiece(GetParent(), id, &pos, &rot, 3);
            new BrokenPiece(GetParent(), id, &pos, &rot, 4);
            break;
        case 11:
            new BrokenPiece(GetParent(), id, &pos, &rot, 5);
            new BrokenPiece(GetParent(), id, &pos, &rot, 6);
            new BrokenPiece(GetParent(), id, &pos, &rot, 7);
            new BrokenPiece(GetParent(), id, &pos, &rot, 8);
            new BrokenPiece(GetParent(), id, &pos, &rot, 9);
            break;
        case 12:
            new BrokenPiece(GetParent(), id, &pos, &rot, 10);
            new BrokenPiece(GetParent(), id, &pos, &rot, 11);
            new BrokenPiece(GetParent(), id, &pos, &rot, 12);
            new BrokenPiece(GetParent(), id, &pos, &rot, 13);
            new BrokenPiece(GetParent(), id, &pos, &rot, 14);
            break;
        }
        state = eEnd;
        break;
    case eEnd:
        return 1;
    }
    matrix.Identity();
    matrix.SetTrans(&pos);
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;

        center.y -= 0x80;
        func_800B9290(&model);
        view = 0;
    }
    if (view != -1)
    {
        pri = D_800CA2E4->func_800677F0(param.GetOwner(), view, &matrix, &model, 1);
        if (pri >= 0)
        {
            DrawModel(GetObjects(), &model, pri + D_800CF8A4[param.GetType()].priOffset);
        }
    }
    return 0;
}

s32 Breakable::func_800B9128()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

Breakable::~Breakable()
{
    if (collider != NULL)
    {
        D_800CB61C->func_80076C08(collider);
        delete collider;
    }
}

extern "C" Breakable* func_800B9218(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Breakable(&param, parent, id);
}

extern "C" inline void* func_800B9290(Resource* model)
{
    return model->info;
}
