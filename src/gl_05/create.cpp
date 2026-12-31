#include "gl_05/create.h"

Task* func_800DBE28(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag)
{
    Task* task = NULL;

    switch (kind)
    {
    case 0xFF120400:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF120401:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF120000:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF120001:
        task = func_800BDB74(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF122200:
        task = func_800E1E34(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF122201:
        task = func_800E1E34(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF122202:
        task = func_800E1E34(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF220000:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF220001:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF220002:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF220003:
        task = func_800BDB74(3, b, a, 3, flag, parent, id);
        break;
    }
    return task;
}
