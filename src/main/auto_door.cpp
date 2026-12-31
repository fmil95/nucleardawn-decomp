#pragma implementation
#include "main/auto_door.h"
#include "main/gte_turn.h"
#include <libgte.h>
#include <stdlib.h>
#include <inline_c.h>

/* In the overlays of the stages */
extern AutoDoorInfo D_800DB9C0;
extern AutoDoorInfo D_800DDDD0;
extern AutoDoorInfo D_800DDDE0;
extern AutoDoorInfo D_800DFF30;
extern AutoDoorInfo D_800DFF90;
extern AutoDoorInfo D_800E0DF0;
extern AutoDoorInfo D_800E30C8;
extern AutoDoorInfo D_800E3108;
extern AutoDoorInfo D_800E36D0;
extern AutoDoorInfo D_800E3740;
extern AutoDoorInfo D_800E3C28;
extern AutoDoorInfo D_800E3CB8;
extern AutoDoorInfo D_800E43F8;
extern AutoDoorInfo D_800E4488;
extern AutoDoorInfo D_800E4D88;
extern AutoDoorInfo D_800E4DC8;
extern AutoDoorInfo D_800E64E0;
extern AutoDoorInfo D_800E64F0;
extern AutoDoorInfo D_800E6510;
extern AutoDoorInfo D_800E6530;
extern AutoDoorInfo D_800E7428;
extern AutoDoorInfo D_800E7478;
extern AutoDoorInfo D_800E7678;
extern AutoDoorInfo D_800E7708;
extern AutoDoorInfo D_800E7D60;
extern AutoDoorInfo D_800E7DD0;
extern AutoDoorInfo D_800E8858;
extern AutoDoorInfo D_800E88D8;

s16 D_800CFFF4[6] = { 0, 90, 180, -90, -150, 0 };

DoorSet D_800D0000[45] = {
    { NULL, 0 },
    { &D_800E4488, 0x101A0000 },
    { &D_800E43F8, 0x101B0000 },
    { &D_800E7DD0, 0x10160000 },
    { &D_800E3740, 0x10140000 },
    { &D_800E36D0, 0x10150000 },
    { &D_800E7D60, 0x10170000 },
    { NULL, 0 },
    { &D_800E88D8, 0x10180000 },
    { &D_800E8858, 0x10190000 },
    { &D_800E4DC8, 0x10100000 },
    { &D_800E4D88, 0x10110000 },
    { &D_800E7708, 0x100C0000 },
    { &D_800E7678, 0x100D0000 },
    { &D_800E7478, 0x100A0000 },
    { &D_800E7428, 0x100B0000 },
    { &D_800E64E0, 0x10220000 },
    { &D_800E64F0, 0x10230000 },
    { &D_800E6510, 0x10240000 },
    { &D_800E6530, 0x10250000 },
    { NULL, 0 },
    { &D_800DDDD0, 0x100F0000 },
    { NULL, 0 },
    { &D_800E0DF0, 0x10130000 },
    { NULL, 0 },
    { &D_800E3CB8, 0x10080000 },
    { &D_800E3C28, 0x10090000 },
    { NULL, 0 },
    { NULL, 0 },
    { NULL, 0 },
    { NULL, 0 },
    { NULL, 0 },
    { NULL, 0 },
    { NULL, 0 },
    { NULL, 0 },
    { NULL, 0 },
    { NULL, 0 },
    { &D_800DFF90, 0x10060000 },
    { &D_800DFF30, 0x10070000 },
    { &D_800E3108, 0x10040000 },
    { &D_800E30C8, 0x10050000 },
    { &D_800DB9C0, 0x10030000 },
    { NULL, 0 },
    { &D_800DDDE0, 0x101F0000 },
    { NULL, 0 },
};

s8 D_800D0168[5][4] = {
    { -1, 1, 1, -1 },
    { 1, 1, -1, -1 },
    { 1, -1, -1, 1 },
    { -1, -1, 1, 1 },
    { 1, -1, -1, 1 },
};

DoorStep D_800D017C[3][15][3] = {
    {
        { { 0, 4096 }, { 0, 4096 }, { 0, 4096 } },
        { { 0, 3768 }, { 4, 4096 }, { 4, 4096 } },
        { { 0, 3112 }, { 11, 4096 }, { 11, 4096 } },
        { { 0, 2129 }, { 23, 4096 }, { 23, 4096 } },
        { { 0, 819 }, { 40, 4096 }, { 40, 4096 } },
        { { 0, 0 }, { 48, 3939 }, { 59, 4096 } },
        { { 0, 0 }, { 43, 3564 }, { 83, 4096 } },
        { { 0, 0 }, { 38, 3126 }, { 112, 4096 } },
        { { 0, 0 }, { 32, 2626 }, { 143, 4096 } },
        { { 0, 0 }, { 25, 2063 }, { 180, 4096 } },
        { { 0, 0 }, { 17, 1438 }, { 220, 4096 } },
        { { 0, 0 }, { 9, 750 }, { 264, 4096 } },
        { { 0, 0 }, { 0, 0 }, { 312, 4096 } },
        { { 0, 0 }, { 0, 0 }, { 127, 1675 } },
        { { 0, 0 }, { 0, 0 }, { 0, 0 } },
    },
    {
        { { 0, 4096 }, { 0, 4096 }, { 0, 4096 } },
        { { 0, 3880 }, { 4, 4096 }, { 4, 4096 } },
        { { 0, 3449 }, { 11, 4096 }, { 11, 4096 } },
        { { 0, 2802 }, { 23, 4096 }, { 23, 4096 } },
        { { 0, 1940 }, { 40, 4096 }, { 40, 4096 } },
        { { 0, 862 }, { 59, 4096 }, { 59, 4096 } },
        { { 0, 0 }, { 73, 3963 }, { 83, 4096 } },
        { { 0, 0 }, { 64, 3501 }, { 112, 4096 } },
        { { 0, 0 }, { 55, 2972 }, { 143, 4096 } },
        { { 0, 0 }, { 44, 2378 }, { 180, 4096 } },
        { { 0, 0 }, { 31, 1717 }, { 220, 4096 } },
        { { 0, 0 }, { 18, 990 }, { 264, 4096 } },
        { { 0, 0 }, { 3, 198 }, { 312, 4096 } },
        { { 0, 0 }, { 0, 0 }, { 153, 1940 } },
        { { 0, 0 }, { 0, 0 }, { 0, 0 } },
    },
    {
        { { 0, 4096 }, { 0, 4096 }, { 0, 4096 } },
        { { 0, 3909 }, { 4, 4096 }, { 4, 4096 } },
        { { 0, 3537 }, { 11, 4096 }, { 11, 4096 } },
        { { 0, 2978 }, { 23, 4096 }, { 23, 4096 } },
        { { 0, 2234 }, { 40, 4096 }, { 40, 4096 } },
        { { 0, 1303 }, { 59, 4096 }, { 59, 4096 } },
        { { 0, 186 }, { 83, 4096 }, { 83, 4096 } },
        { { 0, 0 }, { 79, 3723 }, { 112, 4096 } },
        { { 0, 0 }, { 69, 3227 }, { 143, 4096 } },
        { { 0, 0 }, { 57, 2668 }, { 180, 4096 } },
        { { 0, 0 }, { 43, 2047 }, { 220, 4096 } },
        { { 0, 0 }, { 29, 1365 }, { 264, 4096 } },
        { { 0, 0 }, { 13, 620 }, { 312, 4096 } },
        { { 0, 0 }, { 0, 0 }, { 303, 3537 } },
        { { 0, 0 }, { 0, 0 }, { 79, 930 } },
    },
};

u8 D_800D0398 = 0;

extern "C"
{
void func_8004DF6C(MATRIX* view, Vec3 pos);
s32 func_8008F974(Vec3 from, Vec3 to);   /* direction */
s32 func_8008F9E8(Vec3* from, Vec3* to); /* distance */
}

static inline void SetView(MATRIX* view)
{
    gte_SetRotMatrix(view);
    gte_SetTransMatrix(view);
}

AutoDoor::AutoDoor(SpawnParam* p, Task* parent, u32 id) : Task(parent, id, eEnabled)
{
    param = *p;
    flag = param.flag;

    AutoDoorInfo* infos = D_800D0000[param.GetMap()].doors;

    info = &infos[param.GetType()];
    steps = 15;
    width = 400;
    pos.Set(info->x, info->y, info->z);
    facing = info->facing;
    rot.Set(0, -D_800CFFF4[facing] * 0x1000 / 360, 0);
    size = info->size;
    view = -1234;
    frame = 0;
    awayTime = 0;
    nearTime = 0;
    unk66 = 0;
    isBroken = 0;
    inArea = -1;
    area.height = -920;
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
    for (s32 i = 0; i < PARTS; i++)
    {
        modelIds[i] = infos[param.GetVariant()].models[i];
        if (modelIds[i] != NONE)
        {
            Resource* m = &models[i];

            modelIds[i] |= D_800D0000[param.GetMap()].bank;
            m->Load(modelIds[i]);
        }
    }
    if (func_800BD994(eForceOpen))
    {
        func_800BD8EC(eIsOpen);
        state = eOpen;
        step = steps;
    }
    else
    {
        func_800BD880(eIsOpen);
        state = eClosed;
        step = 0;
    }
    func_800BD880(eHidden);
    if (func_800BDA24() == 1)
    {
        isUnlocked = 1;
    }
    else
    {
        isUnlocked = 0;
    }
    turn = D_800D0398 & 3;
    D_800D0398++;
}

s32 AutoDoor::Update()
{
    if (func_800BD9E4() && isBroken == 0)
    {
        isBroken = 1;
        func_800BD880(eIsOpen);
        switch (modelIds[0])
        {
        case 0x100B0009:
            models[0].Load(0x100B000C);
            models[1].Load(0x100B000A);
            models[2].Load(0x100B000B);
            break;
        case 0x100B0019:
            models[0].Load(0x100B001C);
            models[1].Load(0x100B001A);
            models[2].Load(0x100B001B);
            break;
        case 0x10130015:
            models[0].Load(0x10130018);
            models[1].Load(0x10130016);
            models[2].Load(0x10130017);
            break;
        case 0x1013001B:
            models[0].Load(0x1013000F);
            models[1].Free();
            models[2].Free();
            modelIds[1] = NONE;
            modelIds[2] = NONE;
            break;
        case 0x1013001E:
            models[0].Load(0x10130021);
            models[1].Load(0x1013001F);
            models[2].Load(0x10130020);
            break;
        }
    }
    if (func_800BDA24() == 1 && isUnlocked == 0)
    {
        isUnlocked = 1;
        if (info->unlockSound != -1)
        {
            D_800CA2E4->func_80063F30(info->unlockSound, param.unk04, &pos);
        }
    }
    if (func_800BDA24() == 0 && isUnlocked == 1)
    {
        isUnlocked = 0;
        if (info->lockSound != -1)
        {
            D_800CA2E4->func_80063F30(info->lockSound, param.unk04, &pos);
        }
    }
    switch (state)
    {
    case eClosed:
        if (func_800BDA24())
        {
            if (nearTime > 10)
            {
                D_800CA2E4->func_80063F30(info->sound, param.unk04, &pos);
                state = eOpening;
                step = 0;
                awayTime = 0;
            }
        }
        else
        {
            nearTime = 0;
        }
        if (func_800BD994(eForceOpen))
        {
            D_800CA2E4->func_80063F30(info->sound, param.unk04, &pos);
            state = eOpening;
            step = 0;
            awayTime = 0;
        }
        break;
    case eOpening:
        if (++step >= steps)
        {
            step = steps - 1;
            state = eOpen;
            collider->Disable();
            awayTime = 0;
            func_800BD8EC(eIsOpen);
        }
        break;
    case eOpen:
        if (awayTime > 12 && !func_800BD994(eForceOpen))
        {
            D_800CA2E4->func_80063F30(info->sound, param.unk04, &pos);
            state = eClosing;
            collider->Enable();
            nearTime = 0;
            func_800BD880(eIsOpen);
        }
        break;
    case eClosing:
        if (--step <= 0)
        {
            step = 0;
            state = eClosed;
        }
        break;
    }
    if (func_800BD994(eReset))
    {
        nearTime = 0;
        state = eClosed;
        step = steps;
        func_800BD880(eReset);
        func_800BD880(eIsOpen);
        collider->Enable();
    }
    if (turn == (frame & 3))
    {
        if (D_800CB61C->func_80076704(0, &area, area.height, 250, collider) != NULL)
        {
            nearTime += 4;
        }
        else
        {
            awayTime += 4;
        }
    }
    *(Vec3*)matrix.t = pos;
    func_800BCF78();
    frame++;
    return 0;
}

void AutoDoor::func_800BCF78()
{
    Vec3 eye;

    GetCameraPos(&eye);
    if (state == eOpening || state == eClosing || view == -1234)
    {
        matrix.GetTrans(&center);
        Move(&center, rot.vy, area.radius / 2);

        Vec3 p = center;

        p.y -= 0x80;
        if (view == -1234)
        {
            view = -1;
        }
        func_800BDBEC(&models[0]);
        view = 0;
    }
    if (D_800CA2E4->unk74 != 0 || inArea == -1)
    {
        inArea = D_800CA2E4->func_80067920(param.unk04, &matrix);
    }
    if (inArea == 1 && view != -1 && state != eOpen && !func_800BD954())
    {
        s32 pri = D_800CA2E4->func_8006771C(param.unk04, view, &matrix, models);

        if (pri >= 0)
        {
            func_800BD404();
            for (s32 i = 0; i < PARTS; i++)
            {
                if (modelIds[i] == NONE)
                {
                    continue;
                }
                if (scales[i] == -1)
                {
                    DrawModel(GetObjects(), &models[i], pri + pris[i]);
                }
                else if (scales[i] != 0)
                {
                    Matrix m;

                    m.Copy(&matrix);
                    func_80045E88(&m, 0, 0, -offsets[i]);
                    func_800460CC(&m, 0x1000, 0x1000, scales[i]);

                    MATRIX* v = &D_800C8004->view;

                    SetView(v);
                    func_8004DF6C(v, *(Vec3*)m.t);
                    func_8002FBF8(&m);
                    DrawModel(GetObjects(), &models[i], pri + pris[i]);
                }
            }
        }
    }
}

/* From one place to another */
static inline s32 GetDirection(Vec3* a, Vec3* b)
{
    Vec3 from;
    Vec3 start = *a;

    from = start;

    Vec3 to = *b;

    return func_8008F974(from, to);
}

void AutoDoor::func_800BD404()
{
    Vec3 eye;

    GetCameraPos(&eye);

    Vec3 end = pos;

    Move(&end, rot.vy, 400);

    s32 startDistance = func_8008F9E8(&pos, &eye);
    s32 endDistance = func_8008F9E8(&end, &eye);

    if (endDistance == 0)
    {
        endDistance = 1;
    }

    s32 difference = (startDistance << 12) / endDistance;

    difference = abs(0x1000 - difference);

    u32 direction = (u32)GetDirection(&pos, &eye) >> 10;
    s16 newPris[PARTS];

    newPris[0] = D_800D0168[facing][direction & 3] * (size * 16 + 64);
    if (newPris[0] < 0)
    {
        newPris[2] = -newPris[0];
        newPris[0] = newPris[0] >> 4;
        if (endDistance > 1200)
        {
            if (difference < 400)
            {
                newPris[2] = 0;
            }
            else if (difference < 512)
            {
                newPris[2] = newPris[2] >> 3;
            }
        }
    }
    else
    {
        newPris[2] = -newPris[0] >> 4;
        if (startDistance > 1200)
        {
            if (difference < 400)
            {
                newPris[0] = 0;
            }
            else if (difference < 512)
            {
                newPris[0] = newPris[0] >> 3;
            }
        }
    }
#ifdef PLATFORM_PC
    /* The original forgets it while the door moves, and the wall came before the middle part or not by chance */
    newPris[1] = 0;
#endif
    if (state == eOpening || state == eClosing)
    {
        s32 motion = info->motion;

        for (s32 i = 0; i < PARTS; i++)
        {
            offsets[i] = D_800D017C[motion][step][i].offset;
            scales[i] = D_800D017C[motion][step][i].scale;
            newPris[i] = newPris[0] + ((newPris[i] - newPris[0]) * D_800D017C[motion][step][i].scale >> 12);
        }
    }
    else
    {
        newPris[1] = 0;
        offsets[2] = 0;
        offsets[1] = 0;
        offsets[0] = 0;
        scales[2] = 0x1000;
        scales[1] = 0x1000;
        scales[0] = 0x1000;
    }
    pris[0] = newPris[0];
    pris[1] = newPris[1];
    pris[2] = newPris[2];
}

void AutoDoor::func_800BD880(s32 mask)
{
    if (param.flag != 0)
    {
        D_800C5640->func_8001CE18(param.flag, D_800C5640->func_8001CD64(param.flag) & ~mask);
    }
}

void AutoDoor::func_800BD8EC(s32 mask)
{
    if (param.flag != 0)
    {
        D_800C5640->func_8001CE18(param.flag, D_800C5640->func_8001CD64(param.flag) | mask);
    }
}

s32 AutoDoor::func_800BD954() { return flag != 0 && (D_800C5640->func_8001CD64(flag) & eHidden) != 0; }

s32 AutoDoor::func_800BD994(s32 mask) { return flag != 0 && (D_800C5640->func_8001CD64(flag) & mask) != 0; }

s32 AutoDoor::func_800BD9E4() { return flag != 0 && (D_800C5640->func_8001CD64(flag) & eBroken) != 0; }

s32 AutoDoor::func_800BDA24()
{
    if (D_800C5640->func_8001CD64(0x69C) == 1)
    {
        return 1;
    }
    if (flag == 0 || (D_800C5640->func_8001CD64(flag) & eUnlocked))
    {
        return 1;
    }
    return 0;
}

AutoDoor::~AutoDoor()
{
    if (collider != NULL)
    {
        D_800CB61C->func_80076C08(collider);
        delete collider;
    }
}

extern "C" AutoDoor* func_800BDB74(s32 variant, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id)
{
    SpawnParam param(flag, a1, type, variant, a2);

    return new AutoDoor(&param, parent, id);
}

extern "C" inline ModelData* func_800BDBEC(Resource* model)
{
    return model->info;
}
