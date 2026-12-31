#include "gl_17/create.h"

s16 D_800DE058[2] = { 0x7FFF, 0x7FFF };

EnemyInfo D_800DE05C[] = {
    {
        0xFFFF, 0xFFFF, { { 0, 0, 0x800, 3, 2 }, 3 },
        0, 0, 0, D_800DE058,
        { 341, 400, 2000, 56, 48, -1, 0, 0 }, 0,
    },
};

extern "C"
{

s32 func_800D8BCC(EnemyParam* param)
{
    EnemyInfo* info = &D_800DE05C[param->no];
    EnemyHead head;

    head.stat = info->stat;
    param->stat = head.stat;
    (*func_80058D04(param))->unk16 = info->unk00;
    switch (param->stat.type)
    {
    case 0: case 1: case 3: case 4: case 5: case 6: case 7: case 8:
    case 10: case 11: case 12: case 13: case 14: case 15: case 16:
    case 17: case 18: case 19: case 20:
        break;
    default:
        func_800D8CDC(1, "EnemyCreate Error %d\n", param->stat.type);
        break;
    }
    return 0;
}

void func_800D8CDC(s32 level, const char* format, ...)
{
}

Task* func_800D8CF0(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag)
{
    Task* task = NULL;

    switch (kind)
    {
    case 0xFF1F0400:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF1F0401:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF1F0000:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF1F2700:
        task = func_800DD888(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF1F2800:
        task = func_800DCF80(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF1F3200:
        task = func_800DD424(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF1F1100:
        task = func_800BC44C(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF1F1101:
        task = func_800BC44C(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF1F1102:
        task = func_800BC44C(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF1F1103:
        task = func_800BC44C(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF1F1104:
        task = func_800BC44C(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF1F1105:
        task = func_800BC44C(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF1F1106:
        task = func_800BC44C(6, b, a, 6, flag, parent, id);
        break;
    case 0xFF1F1107:
        task = func_800BC44C(7, b, a, 7, flag, parent, id);
        break;
    case 0xFF1F1108:
        task = func_800BC44C(8, b, a, 8, flag, parent, id);
        break;
    case 0xFF1F1109:
        task = func_800BC44C(9, b, a, 9, flag, parent, id);
        break;
    case 0xFF1F110A:
        task = func_800BC44C(10, b, a, 10, flag, parent, id);
        break;
    case 0xFF1F110B:
        task = func_800BC44C(11, b, a, 11, flag, parent, id);
        break;
    case 0xFF1F2F00:
        task = func_800B9628(16, b, a, 16, flag, parent, id);
        break;
    }
    return task;
}

} // extern "C"
