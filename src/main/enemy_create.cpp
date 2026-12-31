#include "enemy_create.h"
#include "enemy.h"

void func_80058AD8() {
    D_800D847C++;
    D_800D847C &= 7;
}

s32 Enemy::func_80058AF4(const void* data) {
    const BonePlace* place = (const BonePlace*)data;
    Vec3 pos;

    pos.x = place->x;
    pos.y = place->y;
    pos.z = place->z;
    ((HumanView*)unk184)->func_800532C0(place->no, place->bone, &pos);
}

void func_80058B48(s32 slot) {
    if ((u32)slot < SLOTS && D_800C9F18[slot] > 0) {
        D_800C9F18[slot]--;
    }
}

s32 func_80058B78() {
    s32 i = 0;
    s32 count = 0;

    for (; i < SLOTS; i++) {
        count += D_800C9F18[i];
    }
    return SLOTS * MAX_USERS - count;
}

s32 func_80058BAC() {
    s32 i;

    for (i = 0; i < SLOTS; i++) {
        if (D_800C9F18[i] < MAX_USERS) {
            D_800C9F18[i]++;
            break;
        }
    }
    if (i < SLOTS) {
        return i;
    }
    return -1;
}

void func_80058C04() {
    for (s32 i = 0; i < SLOTS; i++) {
        D_800C9F18[i] = 0;
    }
}

s32 func_80058C2C(EnemyParam* param, Task* parent, s32 pri) {
    s32 result = 0;
    EnemyCreator* creator = D_800C9A98;
    s32 kind = param->unk06[1];

    while (1) {
        if (kind == creator->kind || creator->kind == -1) {
            break;
        }
        creator++;
    }
    if (func_80058B78() > 0) {
        if (creator->kind != -1) {
            result = creator->create(param, parent, pri);
        }
    } else {
        result = 1;
        func_80058D30(4, "EnemyOpr Cant Call Enemy s%d i%d\n", param->unk06[1], param->no);
    }
    return result;
}

EnemyWork** func_80058D04(EnemyParam* param) { return &D_800C9E28[param->GetWeapon()].work; }

s32 func_80058D28() { return 0; }

/* Messages of the debug version */
void func_80058D30(s32 isStopping, const char* text, ...) {}
