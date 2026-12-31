#include "gl_12/create.h"

Task* func_800DB214(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag)
{
    Task* task = NULL;

    switch (kind)
    {
    case 0xFF190400:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF190401:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF190000:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF190001:
        task = func_800BDB74(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF190002:
        task = func_800BDB74(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF190003:
        task = func_800BDB74(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF192F13:
        task = func_800B9628(19, b, a, 19, flag, parent, id);
        break;
    case 0xFF291600:
        task = func_800B656C(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF291601:
        task = func_800B656C(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF291700:
        task = func_800B6D58(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF291701:
        task = func_800B6D58(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF293400:
        task = func_800B9EC0(0, b, a, 1, flag, parent, id);
        break;
    }
    return task;
}
