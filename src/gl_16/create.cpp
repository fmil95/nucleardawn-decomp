#include "gl_16/create.h"

Task* func_800DDBE4(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag)
{
    Task* task = NULL;

    switch (kind)
    {
    case 0xFF1D0000:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF1D0001:
        task = func_800BDB74(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF1D0002:
        task = func_800BDB74(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF1D0003:
        task = func_800BDB74(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF1D0004:
        task = func_800BDB74(6, b, a, 6, flag, parent, id);
        break;
    case 0xFF1D0005:
        task = func_800BDB74(7, b, a, 7, flag, parent, id);
        break;
    case 0xFF1D0006:
        task = func_800BDB74(8, b, a, 8, flag, parent, id);
        break;
    case 0xFF1D0400:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF1D0401:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF1D1100:
        task = func_800BC44C(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF1D2F00:
        task = func_800B9628(15, b, a, 15, flag, parent, id);
        break;
    case 0xFF2D0000:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF2D0001:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF2D0002:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF2D0003:
        task = func_800BDB74(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF2D0004:
        task = func_800BDB74(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF2D0200:
        task = func_800E18A8(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF2D0900:
        task = func_800BA2FC(13, b, a, 13, flag, parent, id);
        break;
    case 0xFF2D0901:
        task = func_800BA2FC(14, b, a, 14, flag, parent, id);
        break;
    case 0xFF2D0F00:
        task = func_800B9218(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF2D1200:
        task = func_800E5564(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF2D3400:
        task = func_800B9EC0(0, b, a, 4, flag, parent, id);
        break;
    }
    return task;
}
