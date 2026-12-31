#include "gl_13/create.h"

Task* func_800DD240(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag)
{
    Task* task = NULL;

    switch (kind)
    {
    case 0xFF1A0000:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF1A0002:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF1A0003:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF1A0004:
        task = func_800BDB74(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF1A0005:
        task = func_800BDB74(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF1A0400:
        task = func_800BDB74(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF1A0401:
        task = func_800BDB74(6, b, a, 6, flag, parent, id);
        break;
    case 0xFF1A2F00:
        task = func_800B9628(13, b, a, 13, flag, parent, id);
        break;
    case 0xFF1A1100:
        task = func_800BC44C(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF2A0000:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF2A0002:
        break;
    case 0xFF2A0003:
        task = func_800BDB74(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF2A0004:
        task = func_800BDB74(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF2A0005:
        task = func_800BDB74(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF2A0006:
        task = func_800BDB74(6, b, a, 6, flag, parent, id);
        break;
    case 0xFF2A0800:
        task = func_800E154C(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF2A3100:
        task = func_800B9628(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF2A3400:
        task = func_800B9EC0(0, b, a, 3, flag, parent, id);
        break;
    }
    return task;
}
