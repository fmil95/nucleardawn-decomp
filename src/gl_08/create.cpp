#include "gl_08/create.h"

Task* func_800DDBB4(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag)
{
    Task* task = NULL;

    switch (kind)
    {
    case 0xFF150000:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF150001:
        task = func_800BDB74(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF150002:
        task = func_800BDB74(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF150400:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF150401:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF151A00:
        task = func_800E4054(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF152500:
        task = func_800E43C0(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF152300:
        task = func_800B71DC(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF153000:
        task = func_800E36A4(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF250000:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF250001:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    }
    return task;
}
