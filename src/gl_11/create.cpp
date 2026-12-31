#include "gl_11/create.h"

Task* func_800DD7E4(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag)
{
    Task* task = NULL;

    switch (kind)
    {
    case 0xFF180000:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF180001:
        task = func_800BDB74(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF180400:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF180401:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF181400:
        task = func_800E18B0(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF181401:
        task = func_800E18B0(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF181500:
        task = func_800E2534(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF181100:
        task = func_800BC44C(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF181101:
        task = func_800BC44C(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF181102:
        task = func_800BC44C(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF181103:
        task = func_800BC44C(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF181104:
        task = func_800BC44C(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF181105:
        task = func_800BC44C(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF181106:
        task = func_800BC44C(6, b, a, 6, flag, parent, id);
        break;
    case 0xFF181107:
        task = func_800BC44C(7, b, a, 7, flag, parent, id);
        break;
    case 0xFF181108:
        task = func_800BC44C(8, b, a, 8, flag, parent, id);
        break;
    case 0xFF181109:
        task = func_800BC44C(9, b, a, 9, flag, parent, id);
        break;
    case 0xFF182F00:
        task = func_800B9628(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF183400:
        task = func_800B9EC0(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF280000:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF280001:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF280002:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF280003:
        task = func_800BDB74(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF280901:
        task = func_800BA2FC(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF280902:
        task = func_800BA2FC(22, b, a, 22, flag, parent, id);
        break;
    case 0xFF280903:
        task = func_800BA2FC(23, b, a, 23, flag, parent, id);
        break;
    case 0xFF280F00:
        task = func_800B9218(10, b, a, 10, flag, parent, id);
        break;
    case 0xFF280F01:
        task = func_800B9218(11, b, a, 11, flag, parent, id);
        break;
    case 0xFF280F02:
        task = func_800B9218(12, b, a, 12, flag, parent, id);
        break;
    case 0xFF282600:
        task = func_800E1CF0(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF282601:
        task = func_800E1CF0(1, b, a, 1, flag, parent, id);
        break;
    }
    return task;
}
