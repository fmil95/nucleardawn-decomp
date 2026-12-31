#include "main/enemy_create.h"
#include "main/enemy.h"

/* In the overlays of the stages */
#ifndef PLATFORM_PC
extern "C" s32 func_80058D28(EnemyParam*, Task*, s32);
#endif
extern "C" s32 func_800D8BCC(EnemyParam*, Task*, s32);
extern "C" s32 func_800D8CF0(EnemyParam*, Task*, s32);
extern "C" s32 func_800D8E10(EnemyParam*, Task*, s32);
extern "C" s32 func_800D8E60(EnemyParam*, Task*, s32);
extern "C" s32 func_800D8E74(EnemyParam*, Task*, s32);
extern "C" s32 func_800D8EE8(EnemyParam*, Task*, s32);
extern "C" s32 func_800DAE6C(EnemyParam*, Task*, s32);
extern "C" s32 func_800E1804(EnemyParam*, Task*, s32);

static s32 D_800D847C;

EnemyCreator D_800C9A98[44] = {
    { 43, func_800D8BCC },
    { 1, func_800D8BCC },
    { 2, func_800D8BCC },
    { 8, func_800D8BCC },
    { 9, func_800D8BCC },
    { 3, func_800D8BCC },
    { 6, func_800D8BCC },
    { 4, func_800D8BCC },
    { 5, func_800D8BCC },
    { 22, func_800D8BCC },
    { 23, func_800D8BCC },
    { 10, func_800D8BCC },
    { 11, func_800D8BCC },
    { 20, func_800D8BCC },
    { 21, func_800D8BCC },
    { 12, func_800D8E74 },
    { 13, func_800D8E74 },
    { 14, func_800D8E10 },
    { 15, func_800D8E10 },
    { 25, func_800D8BCC },
    { 26, func_800D8BCC },
    { 37, func_800D8BCC },
    { 38, func_800D8BCC },
    { 39, func_800D8EE8 },
    { 40, func_800D8EE8 },
    { 41, func_800D8BCC },
    { 27, func_800E1804 },
    { 28, func_800E1804 },
    { 29, func_800E1804 },
    { 30, func_800E1804 },
    { 31, func_800E1804 },
    { 32, func_800E1804 },
    { 33, func_800E1804 },
    { 34, func_800E1804 },
    { 45, func_800D8BCC },
    { 46, func_800D8BCC },
    { 47, func_800D8BCC },
    { 48, func_800D8BCC },
    { 49, func_800D8BCC },
    { 16, func_800D8BCC },
    { 17, func_800D8CF0 },
    { 18, func_800D8E60 },
    { 19, func_800DAE6C },
    { -1, (s32 (*)(EnemyParam*, Task*, s32))func_80058D28 },
};

WeaponSet D_800C9BF8[20] = {
    { 20, 21 },
    { 22, 23 },
    { 22, 23 },
    { 24, 27 },
    { 24, 27 },
    { 25, 27 },
    { 25, 27 },
    { 26, 23 },
    { 26, 23 },
    { 38, -1 },
    { 35, -1 },
    { 42, 41 },
    { 42, 41 },
    { 31, 32 },
    { 45, 46 },
    { 28, -1 },
    { 29, -1 },
    { 30, -1 },
    { 22, 23 },
    { 24, 27 },
};

EnemyWork D_800C9C48 = { { 19, 0, 0, 0, 33, 32, 39, 38, 2, 0, 0, 0, 255, 255, 255, 255, 3, 0, 144, 1, 255, 8 }, -1 };
EnemyWork D_800C9C60 = { { 17, 0, 0, 0, 29, 28, 35, 34, 2, 0, 0, 0, 255, 255, 255, 255, 2, 0, 144, 1, 255, 8 }, -1 };
EnemyWork D_800C9C78 = { { 18, 0, 0, 0, 31, 30, 37, 36, 2, 0, 0, 0, 255, 255, 255, 255, 2, 0, 145, 1, 255, 8 }, -1 };
EnemyWork D_800C9C90 = { { 20, 0, 0, 0, 35, 34, 41, 40, 2, 0, 0, 0, 255, 255, 255, 255, 1, 0, 144, 1, 255, 8 }, -1 };
EnemyWork D_800C9CA8 = { { 21, 0, 0, 0, 37, 36, 43, 42, 2, 0, 0, 0, 255, 255, 255, 255, 1, 0, 145, 1, 255, 8 }, -1 };
EnemyWork D_800C9CC0 = { { 20, 0, 0, 0, 35, 34, 41, 40, 2, 0, 0, 0, 255, 255, 255, 255, 1, 0, 144, 1, 255, 8 }, -1 };
EnemyWork D_800C9CD8 = { { 21, 0, 0, 0, 37, 36, 43, 42, 2, 0, 0, 0, 255, 255, 255, 255, 1, 0, 145, 1, 255, 8 }, -1 };
EnemyWork D_800C9CF0 = { { 25, 0, 0, 0, 45, 44, 51, 50, 2, 0, 0, 0, 255, 255, 255, 255, 4, 0, 144, 1, 255, 8 }, -1 };
EnemyWork D_800C9D08 = { { 26, 0, 0, 0, 47, 46, 53, 52, 2, 0, 0, 0, 255, 255, 255, 255, 4, 0, 145, 1, 255, 8 }, -1 };
EnemyWork D_800C9D20 = { { 6, 0, 0, 0, 13, 12, 13, 12, 2, 0, 0, 0, 255, 255, 255, 255, 15, 0, 44, 1, 255, 8 }, -1 };

EnemyWork D_800C9D38 = { {
        255, 255, 255, 255, 0, 0, 0, 0, 0, 0, 0, 0, 255, 255, 255, 255, 255, 255, 255, 255,
        255, 255,
    }, -1 };

EnemyWork D_800C9D50 = { { 2, 0, 0, 0, 5, 4, 5, 4, 2, 0, 0, 0, 255, 255, 255, 255, 1, 0, 45, 1, 255, 8 }, -1 };
EnemyWork D_800C9D68 = { { 3, 0, 0, 0, 7, 6, 7, 6, 2, 0, 0, 0, 255, 255, 255, 255, 1, 0, 46, 1, 255, 8 }, -1 };
EnemyWork D_800C9D80 = { { 5, 0, 0, 0, 11, 10, 11, 10, 2, 0, 0, 0, 1, 0, 48, 1, 2, 0, 48, 1, 7, 8 }, -1 };
EnemyWork D_800C9D98 = { { 4, 0, 0, 0, 9, 8, 9, 8, 2, 0, 0, 0, 255, 255, 255, 255, 0, 0, 47, 1, 255, 8 }, -1 };

EnemyWork D_800C9DB0 = { {
        16, 0, 0, 0, 27, 26, 33, 32, 2, 0, 0, 0, 255, 255, 255, 255, 255, 255, 255, 255, 255,
        255,
    }, -1 };

EnemyWork D_800C9DC8 = { {
        23, 0, 0, 0, 41, 40, 47, 46, 2, 0, 0, 0, 255, 255, 255, 255, 255, 255, 255, 255, 255,
        255,
    }, -1 };

EnemyWork D_800C9DE0 = { {
        22, 0, 0, 0, 39, 38, 45, 44, 2, 0, 0, 0, 255, 255, 255, 255, 255, 255, 255, 255, 255,
        255,
    }, -1 };

EnemyWork D_800C9DF8 = { { 28, 0, 0, 0, 51, 50, 57, 56, 2, 0, 0, 0, 255, 255, 255, 255, 2, 0, 145, 1, 255, 8 }, -1 };
EnemyWork D_800C9E10 = { { 24, 0, 0, 0, 43, 42, 49, 48, 2, 0, 0, 0, 255, 255, 255, 255, 1, 0, 145, 1, 255, 8 }, -1 };

EnemyKind D_800C9E28[20] = {
    { &D_800C9C48, 190, 50, 1500 },
    { &D_800C9C60, 190, 50, 1500 },
    { &D_800C9C78, 210, 50, 1500 },
    { &D_800C9C90, 190, 50, 1500 },
    { &D_800C9CA8, 210, 50, 1500 },
    { &D_800C9CC0, 190, 50, 1500 },
    { &D_800C9CD8, 210, 50, 1500 },
    { &D_800C9CF0, 190, 50, 1500 },
    { &D_800C9D08, 210, 50, 1500 },
    { &D_800C9D20, 190, 50, 7000 },
    { &D_800C9D38, 190, 50, 15000 },
    { &D_800C9D50, 190, 50, 6000 },
    { &D_800C9D68, 210, 50, 6000 },
    { &D_800C9D80, 210, 50, 8000 },
    { &D_800C9D98, 210, 50, 7000 },
    { &D_800C9DB0, 120, 40, 100 },
    { &D_800C9DC8, 120, 40, 3000 },
    { &D_800C9DE0, 120, 150, 3000 },
    { &D_800C9DF8, 180, 50, 1000 },
    { &D_800C9E10, 210, 50, 1000 },
};

s8 D_800C9F18[4] = { 0, 0, 0, 0 };

void func_80058AD8()
{
    D_800D847C++;
    D_800D847C &= 7;
}

s32 Enemy::func_80058AF4(const void* data)
{
    const BonePlace* place = (const BonePlace*)data;
    Vec3 pos;

    pos.x = place->x;
    pos.y = place->y;
    pos.z = place->z;
    ((HumanView*)unk184)->func_800532C0(place->no, place->bone, &pos);
}

void func_80058B48(s32 slot)
{
    if ((u32)slot < SLOTS && D_800C9F18[slot] > 0)
    {
        D_800C9F18[slot]--;
    }
}

s32 func_80058B78()
{
    s32 i = 0;
    s32 count = 0;

    for (; i < SLOTS; i++)
    {
        count += D_800C9F18[i];
    }
    return SLOTS * MAX_USERS - count;
}

s32 func_80058BAC()
{
    s32 i;

    for (i = 0; i < SLOTS; i++)
    {
        if (D_800C9F18[i] < MAX_USERS)
        {
            D_800C9F18[i]++;
            break;
        }
    }
    if (i < SLOTS)
    {
        return i;
    }
    return -1;
}

void func_80058C04()
{
    for (s32 i = 0; i < SLOTS; i++)
    {
        D_800C9F18[i] = 0;
    }
}

s32 func_80058C2C(EnemyParam* param, Task* parent, s32 pri)
{
    s32 result = 0;
    EnemyCreator* creator = D_800C9A98;
    s32 kind = param->unk06[1];

    while (1)
    {
        if (kind == creator->kind || creator->kind == -1)
        {
            break;
        }
        creator++;
    }
    if (func_80058B78() > 0)
    {
        if (creator->kind != -1)
        {
            result = creator->create(param, parent, pri);
        }
    }
    else
    {
        result = 1;
        func_80058D30(4, "EnemyOpr Cant Call Enemy s%d i%d\n", param->unk06[1], param->no);
    }
    return result;
}

EnemyWork** func_80058D04(EnemyParam* param) { return &D_800C9E28[param->GetWeapon()].work; }

s32 func_80058D28() { return 0; }

/* Messages of the debug version */
void func_80058D30(s32 isStopping, const char* text, ...) {}
