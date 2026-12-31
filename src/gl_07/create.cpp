#include "gl_07/create.h"

Task* func_800DC270(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag)
{
    Task* task = NULL;

    switch (kind)
    {
    case 0xFF140400:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF140401:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF140000:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF140001:
        task = func_800BDB74(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF140002:
        task = func_800BDB74(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF140003:
        task = func_800BDB74(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF140004:
        task = func_800BDB74(6, b, a, 6, flag, parent, id);
        break;
    case 0xFF140005:
        task = func_800BDB74(7, b, a, 7, flag, parent, id);
        break;
    case 0xFF140006:
        task = func_800BDB74(8, b, a, 8, flag, parent, id);
        break;
    case 0xFF142000:
        task = func_800E1FC0(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF142300:
        task = func_800B71DC(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF140900:
        task = func_800BA2FC(17, b, a, 17, flag, parent, id);
        break;
    case 0xFF140901:
        task = func_800BA2FC(18, b, a, 18, flag, parent, id);
        break;
    case 0xFF140902:
        task = func_800BA2FC(19, b, a, 19, flag, parent, id);
        break;
    case 0xFF140903:
        task = func_800BA2FC(20, b, a, 20, flag, parent, id);
        break;
    case 0xFF140904:
        task = func_800BA2FC(21, b, a, 21, flag, parent, id);
        break;
    case 0xFF240000:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF240001:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF240002:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF240003:
        task = func_800BDB74(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF241800:
        task = func_800E1C4C(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF242400:
        task = func_800E23BC(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF242F00:
        task = func_800B9628(11, b, a, 11, flag, parent, id);
        break;
    }
    return task;
}
