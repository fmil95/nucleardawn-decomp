#include "gl_18/create.h"

Task* func_800DC32C(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag)
{
    Task* task = NULL;

    switch (kind)
    {
    case 0xFF310000:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF320000:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF320001:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF321100:
        task = func_800BC44C(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF321101:
        task = func_800BC44C(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF322100:
        task = func_800BC44C(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF322101:
        task = func_800BC44C(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF330000:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF330001:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF331100:
        task = func_800BC44C(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF332F00:
        task = func_800B9628(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF332F01:
        task = func_800B9628(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF332F02:
        task = func_800B9628(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF332F10:
        task = func_800B9628(17, b, a, 17, flag, parent, id);
        break;
    case 0xFF340000:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF340001:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF341100:
        task = func_800BC44C(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF342100:
        task = func_800BC44C(1, b, a, 1, flag, parent, id);
        break;
    }
    return task;
}
