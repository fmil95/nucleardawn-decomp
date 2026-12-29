#pragma implementation
#include "auto_door.h"
#include "gte_turn.h"
#include <libgte.h>
#include <stdlib.h>
#include <inline_c.h>

extern "C" {
void func_8004DF6C(MATRIX* view, Vec3 pos);
s32 func_8008F974(Vec3 from, Vec3 to);   /* direction */
s32 func_8008F9E8(Vec3* from, Vec3* to); /* distance */
}

static inline void SetView(MATRIX* view) {
    gte_SetRotMatrix(view);
    gte_SetTransMatrix(view);
}

AutoDoor::AutoDoor(SpawnParam* p, Task* parent, u32 id) : Task(parent, id, eEnabled) {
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
    for (s32 i = 0; i < PARTS; i++) {
        modelIds[i] = infos[param.GetVariant()].models[i];
        if (modelIds[i] != NONE) {
            Resource* m = &models[i];

            modelIds[i] |= D_800D0000[param.GetMap()].bank;
            m->Load(modelIds[i]);
        }
    }
    if (func_800BD994(eForceOpen)) {
        func_800BD8EC(eIsOpen);
        state = eOpen;
        step = steps;
    } else {
        func_800BD880(eIsOpen);
        state = eClosed;
        step = 0;
    }
    func_800BD880(eHidden);
    if (func_800BDA24() == 1) {
        isUnlocked = 1;
    } else {
        isUnlocked = 0;
    }
    turn = D_800D0398 & 3;
    D_800D0398++;
}

s32 AutoDoor::Update() {
    if (func_800BD9E4() && isBroken == 0) {
        isBroken = 1;
        func_800BD880(eIsOpen);
        switch (modelIds[0]) {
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
    if (func_800BDA24() == 1 && isUnlocked == 0) {
        isUnlocked = 1;
        if (info->unlockSound != -1) {
            D_800CA2E4->func_80063F30(info->unlockSound, param.unk04, &pos);
        }
    }
    if (func_800BDA24() == 0 && isUnlocked == 1) {
        isUnlocked = 0;
        if (info->lockSound != -1) {
            D_800CA2E4->func_80063F30(info->lockSound, param.unk04, &pos);
        }
    }
    switch (state) {
    case eClosed:
        if (func_800BDA24()) {
            if (nearTime > 10) {
                D_800CA2E4->func_80063F30(info->sound, param.unk04, &pos);
                state = eOpening;
                step = 0;
                awayTime = 0;
            }
        } else {
            nearTime = 0;
        }
        if (func_800BD994(eForceOpen)) {
            D_800CA2E4->func_80063F30(info->sound, param.unk04, &pos);
            state = eOpening;
            step = 0;
            awayTime = 0;
        }
        break;
    case eOpening:
        if (++step >= steps) {
            step = steps - 1;
            state = eOpen;
            collider->Disable();
            awayTime = 0;
            func_800BD8EC(eIsOpen);
        }
        break;
    case eOpen:
        if (awayTime > 12 && !func_800BD994(eForceOpen)) {
            D_800CA2E4->func_80063F30(info->sound, param.unk04, &pos);
            state = eClosing;
            collider->Enable();
            nearTime = 0;
            func_800BD880(eIsOpen);
        }
        break;
    case eClosing:
        if (--step <= 0) {
            step = 0;
            state = eClosed;
        }
        break;
    }
    if (func_800BD994(eReset)) {
        nearTime = 0;
        state = eClosed;
        step = steps;
        func_800BD880(eReset);
        func_800BD880(eIsOpen);
        collider->Enable();
    }
    if (turn == (frame & 3)) {
        if (D_800CB61C->func_80076704(0, &area, area.height, 250, collider) != NULL) {
            nearTime += 4;
        } else {
            awayTime += 4;
        }
    }
    *(Vec3*)matrix.t = pos;
    func_800BCF78();
    frame++;
    return 0;
}

void AutoDoor::func_800BCF78() {
    Vec3 eye;

    GetCameraPos(&eye);
    if (state == eOpening || state == eClosing || view == -1234) {
        matrix.GetTrans(&center);
        Move(&center, rot.vy, area.radius / 2);

        Vec3 p = center;

        p.y -= 0x80;
        if (view == -1234) {
            view = -1;
        }
        func_800BDBEC(&models[0]);
        view = 0;
    }
    if (D_800CA2E4->unk74 != 0 || inArea == -1) {
        inArea = D_800CA2E4->func_80067920(param.unk04, &matrix);
    }
    if (inArea == 1 && view != -1 && state != eOpen && !func_800BD954()) {
        s32 pri = D_800CA2E4->func_8006771C(param.unk04, view, &matrix, models);

        if (pri >= 0) {
            func_800BD404();
            for (s32 i = 0; i < PARTS; i++) {
                if (modelIds[i] == NONE) {
                    continue;
                }
                if (scales[i] == -1) {
                    DrawModel(GetObjects(), &models[i], pri + pris[i]);
                } else if (scales[i] != 0) {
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
static inline s32 GetDirection(Vec3* a, Vec3* b) {
    Vec3 from;
    Vec3 start = *a;

    from = start;

    Vec3 to = *b;

    return func_8008F974(from, to);
}

void AutoDoor::func_800BD404() {
    Vec3 eye;

    GetCameraPos(&eye);

    Vec3 end = pos;

    Move(&end, rot.vy, 400);

    s32 startDistance = func_8008F9E8(&pos, &eye);
    s32 endDistance = func_8008F9E8(&end, &eye);

    if (endDistance == 0) {
        endDistance = 1;
    }

    s32 difference = (startDistance << 12) / endDistance;

    difference = abs(0x1000 - difference);

    u32 direction = (u32)GetDirection(&pos, &eye) >> 10;
    s16 newPris[PARTS];

    newPris[0] = D_800D0168[facing][direction & 3] * (size * 16 + 64);
    if (newPris[0] < 0) {
        newPris[2] = -newPris[0];
        newPris[0] = newPris[0] >> 4;
        if (endDistance > 1200) {
            if (difference < 400) {
                newPris[2] = 0;
            } else if (difference < 512) {
                newPris[2] = newPris[2] >> 3;
            }
        }
    } else {
        newPris[2] = -newPris[0] >> 4;
        if (startDistance > 1200) {
            if (difference < 400) {
                newPris[0] = 0;
            } else if (difference < 512) {
                newPris[0] = newPris[0] >> 3;
            }
        }
    }
    if (state == eOpening || state == eClosing) {
        s32 motion = info->motion;

        for (s32 i = 0; i < PARTS; i++) {
            offsets[i] = D_800D017C[motion][step][i].offset;
            scales[i] = D_800D017C[motion][step][i].scale;
            newPris[i] = newPris[0] + ((newPris[i] - newPris[0]) * D_800D017C[motion][step][i].scale >> 12);
        }
    } else {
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

void AutoDoor::func_800BD880(s32 mask) {
    if (param.flag != 0) {
        D_800C5640->func_8001CE18(param.flag, D_800C5640->func_8001CD64(param.flag) & ~mask);
    }
}

void AutoDoor::func_800BD8EC(s32 mask) {
    if (param.flag != 0) {
        D_800C5640->func_8001CE18(param.flag, D_800C5640->func_8001CD64(param.flag) | mask);
    }
}

s32 AutoDoor::func_800BD954() { return flag != 0 && (D_800C5640->func_8001CD64(flag) & eHidden) != 0; }

s32 AutoDoor::func_800BD994(s32 mask) { return flag != 0 && (D_800C5640->func_8001CD64(flag) & mask) != 0; }

s32 AutoDoor::func_800BD9E4() { return flag != 0 && (D_800C5640->func_8001CD64(flag) & eBroken) != 0; }

s32 AutoDoor::func_800BDA24() {
    if (D_800C5640->func_8001CD64(0x69C) == 1) {
        return 1;
    }
    if (flag == 0 || (D_800C5640->func_8001CD64(flag) & eUnlocked)) {
        return 1;
    }
    return 0;
}

AutoDoor::~AutoDoor() {
    if (collider != NULL) {
        D_800CB61C->func_80076C08(collider);
        delete collider;
    }
}

extern "C" AutoDoor* func_800BDB74(s32 variant, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id) {
    SpawnParam param(flag, a1, type, variant, a2);

    return new AutoDoor(&param, parent, id);
}

extern "C" inline ModelData* func_800BDBEC(Resource* model) {
    return model->info;
}
