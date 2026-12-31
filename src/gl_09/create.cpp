#include "gl_09/create.h"

Task* func_800DBF0C(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag)
{
    Task* task = NULL;

    switch (kind)
    {
    case 0xFF160000:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF160001:
        task = func_800BDB74(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF160002:
        task = func_800BDB74(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF160003:
        task = func_800BDB74(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF160004:
        task = func_800BDB74(6, b, a, 6, flag, parent, id);
        break;
    case 0xFF160005:
        task = func_800BDB74(7, b, a, 7, flag, parent, id);
        break;
    case 0xFF160006:
        task = func_800BDB74(8, b, a, 8, flag, parent, id);
        break;
    case 0xFF160400:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF160401:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF161000:
        task = func_800BABD0(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF161200:
        task = func_800E5564(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF162F00:
        task = func_800B9628(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF162F01:
        task = func_800B9628(6, b, a, 6, flag, parent, id);
        break;
    case 0xFF162F02:
        task = func_800B9628(7, b, a, 7, flag, parent, id);
        break;
    case 0xFF162F03:
        task = func_800B9628(8, b, a, 8, flag, parent, id);
        break;
    case 0xFF162F10:
        task = func_800B9628(12, b, a, 12, flag, parent, id);
        break;
    case 0xFF260000:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF260001:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF260002:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF260003:
        task = func_800BDB74(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF260004:
        task = func_800BDB74(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF260005:
        task = func_800BDB74(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF261000:
        task = func_800BABD0(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF260901:
        task = func_800BA2FC(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF262A00:
        task = func_800E48FC(0, b, a, 0, flag, parent, id);
        break;
    }
    return task;
}
