#pragma implementation
#include "main/blast_box.h"
#include "main/enemy.h"
#include "main/vibrator.h"
#include "main/camera.h"
#include <stdlib.h>

extern "C" void func_800932FC(Task* parent, s32 id, u32 color, s32, s32, s32); /* flash */

/* In the overlays of the stages */
extern BlastBoxInfo D_800DDD00;
extern BlastBoxInfo D_800DFF08;
extern BlastBoxInfo D_800E36B8;
extern BlastBoxInfo D_800E43E0;
extern BlastBoxInfo D_800E4618;
extern BlastBoxInfo D_800E4640;
extern BlastBoxInfo D_800E4CC0;
extern BlastBoxInfo D_800E6450;
extern BlastBoxInfo D_800E64A0;
extern BlastBoxInfo D_800E64B4;
extern BlastBoxInfo D_800E8830;

BlastBoxInfo* D_800CFF10[51] = {
    NULL,
    NULL,
    &D_800E43E0,
    NULL,
    NULL,
    &D_800E36B8,
    NULL,
    NULL,
    NULL,
    &D_800E8830,
    NULL,
    &D_800E4CC0,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &D_800E6450,
    &D_800E64A0,
    &D_800E64B4,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &D_800DFF08,
    NULL,
    NULL,
    NULL,
    NULL,
    &D_800DDD00,
    NULL,
    NULL,
    NULL,
    &D_800E4618,
    &D_800E4640,
    NULL,
    NULL,
};

s16 D_800CFFDC[3][4] = { { 37, 38, 39, 530 }, { 40, 41, 42, 528 }, { 43, 44, 45, 528 } };

BlastBox::BlastBox(SpawnParam* p, Task* parent, u32 id) : Task(parent, id, eEnabled)
{
    param = *p;

    BlastBoxInfo* infos = D_800CFF10[param.GetMap()];

    pos.Set(infos[param.GetType()].x, infos[param.GetType()].y, infos[param.GetType()].z);
    darkens = infos[param.GetType()].darkens;
    rot.Set(0, -(infos[param.GetType()].angle * 2 * 0x1000) / 360, 0);
    kind = infos[param.GetType()].kind;
    sound = infos[param.GetType()].sound;
    moveSound = infos[param.GetType()].moveSound;
    flags = 0;
    func_800BC2B4(infos[param.GetType()].flags);
    delay = infos[param.GetType()].delay;
    limit = 0x600;
    hitTime = 0;
    damage = 0;
    switch (kind)
    {
    case eBarrel:
        depth = 500;
        width = 500;
        height = -500;
        break;
    case eBig:
        depth = 320;
        width = 320;
        height = -800;
        break;
    case eOther:
        break;
    case eLow:
        depth = 160;
        width = 240;
        height = -500;
        break;
    }
    model.Load(infos[param.GetType()].model);
    model.func_80031B10();
    clut = func_800BC4C4(&model)->color->clut;
    box = new BoxPlatform;
    box->SetKind(8);
    box->SetOwner(param.GetOwner());
    box->SetPos(&pos);
    box->SetAngle(rot.vy);
    box->func_800773DC(width, depth, height);
    box->radius = 80;
    box->Enable();
    D_800CB61C->func_80076B50(box);
    view = -1234;
    inArea = -1;
    if (!func_800BC334(ePushed))
    {
        box->pushState = 2;
    }
}

s32 BlastBox::Update()
{
    if (func_800BC334(eBroken))
    {
        return 1;
    }
    BoxPlatform* b = box;

    if (b->pushes != 0)
    {
        if (b->pushes == b->unk68)
        {
            b->unk68 = 0;
            b->pushes = 0;
            if (moveSound != 0)
            {
                D_800CA2E4->func_80063E08(&voice);
            }
        }
        else if (b->pushes == 2)
        {
            if (moveSound != 0)
            {
                D_800CA2E4->func_80063E4C(moveSound, &voice, param.unk04, &pos, 0);
            }
        }
    }
    box->unk68 = box->pushes;
    b = box;
    if (b->pushState == 1)
    {
        pos = b->pos;
        b->pushState = 0;
    }
    if (func_800BC334(eSolid))
    {
        HitInfo* hit = &box->unk30;

        if (hit->weapon != 0x2A)
        {
            damage += hit->GetDamage();
        }

        HitInfo* hit2 = &box->unk30;

        if (hit2->damage != 0)
        {
            func_800BBD5C(hit2->angle);
            hitTime = 1;
        }
        box->SetPos(&pos);

        s32 light = 0x80 - damage * 48 / limit;

        if (darkens)
        {
            for (s32 i = 0; i < func_800BC4C4(&model)->materialCount; i++)
            {
                model.SetColor(i, light, light, light);
            }
        }
        if (damage >= limit)
        {
            func_800BC2B4(eBroken);
            if (sound != 0)
            {
                D_800CA2E4->func_80063F30(sound, param.unk04, &pos);
            }
            switch (kind)
            {
            case eBarrel:
                new Effect(GetParent(), 15, view, GetId(), 0, 0, pos);
                break;
            case eBig:
                func_800932FC(GetParent(), 4000, 0xFFFF3300, 0, 0, 0);
                D_800C8978->func_80040210(6);
                new Effect(GetParent(), 16, view, GetId(), 0, 1, pos);
                D_800CC5FC->func_8007AED4(2, 15, 0x1000, 0x40);
                break;
            case eOther:
                break;
            case eLow:
                new Effect(GetParent(), 24, view, GetId(), 0, 0, pos);
                break;
            }
        }
    }
    if (box->unk30.damage > 0 && damage < limit)
    {
s32 set;
        s16 no;
switch (kind)
{
case eBig:
set = 0;
break;
case eLow:
set = 2;
break;
case eBarrel:
default:
set = 1;
break;
case eOther:
set = 1;
break;
}
        switch (box->unk30.weapon)
        {
        case 0:
        case 1:
        case 2:
        case 3:
        case 13:
        case 14:
        case 15:
        case 16:
            no = 3;
            break;
        default:
            no = rand() % 3;
            break;
        }
        D_800CA2E4->func_80063F30(D_800CFFDC[set][no], param.unk04, &pos);
    }
    func_80078C98(&box->unk30);
    if (func_800BC334(eBurning))
    {
        if (--delay == -1)
        {
            if (sound != 0)
            {
                D_800CA2E4->func_80063F30(sound, param.unk04, &pos);
            }
            if (kind == eBarrel)
            {
                s32 effect = func_800BC334(eBigBlast) ? 15 : 14;

                new Effect(GetParent(), effect, view, GetId(), 0, 0, pos);
            }
        }
        if (delay == -3)
        {
            func_800BC2B4(eBroken);
        }
    }
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;

        center.y -= 0x80;
        func_800BC4C4(&model);
        view = 0;
    }
    if (D_800CA2E4->unk74 != 0 || inArea == -1)
    {
        inArea = D_800CA2E4->func_80067A00(param.unk04, &pos);
    }
    if (inArea == 1 && view != -1)
    {
        matrix.SetRot(&rot);
        matrix.SetTrans(&pos);
        if (hitTime & 1)
        {
            func_80045E88(&matrix, 0, 0, 10);
        }

        s32 pri = D_800CA2E4->func_8006771C(param.unk04, view, &matrix, &model);

        if (pri >= 0)
        {
            DrawModel(GetObjects(), &model, pri);
        }
    }
    if (hitTime != 0)
    {
        hitTime--;
    }
    return 0;
}

s32 BlastBox::func_800BBD5C(s16 angle)
{
    Vec3 p = pos;

    switch (kind)
    {
    case eOther:
        break;
    case eLow:
        Move(&p, angle, width / 2);
        p.y = height / 2;
        break;
    default:
        angle = (angle - rot.vy + 0x200) & ~0x3FF;
        angle += rot.vy;
        Move(&p, angle, 240);
        Move(&p, angle + 0x400, (rand() - 0x3FFF) % 180);
        p.y -= 240;
        p.y += (rand() - 0x3FFF) % 180;
        break;
    }

    s32 effect = 22;

    if (damage <= 0x800)
    {
        effect = 21;
    }
    new Effect(GetParent(), effect, view, GetId(), 0, 0, p);
    return 0;
}

void BlastBox::func_800BC2B4(s32 mask)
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

s32 BlastBox::func_800BC334(s32 mask)
{
    return ((param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) : flags) & mask) != 0;
}

BlastBox::~BlastBox()
{
    if (box != NULL)
    {
        D_800CB61C->func_80076B30(box);
        delete box;
    }
}

extern "C" BlastBox* func_800BC44C(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new BlastBox(&param, parent, id);
}

extern "C" inline ModelData* func_800BC4C4(Resource* model)
{
    return model->info;
}
