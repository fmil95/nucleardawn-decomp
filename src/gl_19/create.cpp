#include "gl_19/create.h"

Task* func_800DDED0(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag)
{
    Task* task = NULL;

    switch (kind)
    {
    case 0xFF412D00:
        task = func_800E17E4(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF412D01:
        task = func_800E17E4(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF412D02:
        task = func_800E17E4(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF412E00:
        task = func_800E24B8(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF412E01:
        task = func_800E24B8(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF412E02:
        task = func_800E24B8(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF412E03:
        task = func_800E24B8(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF412E04:
        task = func_800E24B8(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF422F00:
        task = func_800B9628(18, b, a, 18, flag, parent, id);
        break;
    case 0xFF432C00:
        task = func_800BC44C(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF432C01:
        task = func_800BC44C(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF432E00:
        task = func_800E24B8(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF432E01:
        task = func_800E24B8(6, b, a, 6, flag, parent, id);
        break;
    case 0xFF441100:
        task = func_800BC44C(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF441101:
        task = func_800BC44C(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF441102:
        task = func_800BC44C(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF441103:
        task = func_800BC44C(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF441104:
        task = func_800BC44C(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF441105:
        task = func_800BC44C(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF441106:
        task = func_800BC44C(6, b, a, 6, flag, parent, id);
        break;
    case 0xFF442B00:
        task = func_800BC44C(7, b, a, 7, flag, parent, id);
        break;
    case 0xFF442B01:
        task = func_800BC44C(8, b, a, 8, flag, parent, id);
        break;
    case 0xFF442B02:
        task = func_800BC44C(9, b, a, 9, flag, parent, id);
        break;
    case 0xFF442B03:
        task = func_800BC44C(10, b, a, 10, flag, parent, id);
        break;
    case 0xFF441A00:
        task = func_800B7DB0(6, b, a, 6, flag, parent, id);
        break;
    case 0xFF442E00:
        task = func_800E24B8(7, b, a, 7, flag, parent, id);
        break;
    case 0xFF451A00:
        task = func_800B7DB0(7, b, a, 7, flag, parent, id);
        break;
    }
    return task;
}
