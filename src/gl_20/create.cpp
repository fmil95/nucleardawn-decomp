#include "gl_20/create.h"

extern "C"
{

Task* func_800DBE78(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag)
{
    Task* task = NULL;

    switch (kind)
    {
    case 0xFFF11E00:
        task = func_800BB124(0, b, a, 0, flag, parent, id);
        break;
    case 0xFFF11F00:
        task = func_800B8104(0, b, a, 0, flag, parent, id);
        break;
    case 0xFFF92900:
        task = func_800E2B54(0, b, a, 0, flag, parent, id);
        break;
    case 0xFFF92901:
        task = func_800E2B54(1, b, a, 1, flag, parent, id);
        break;
    case 0xFFF92902:
        task = func_800E2B54(2, b, a, 2, flag, parent, id);
        break;
    case 0xFFF92903:
        task = func_800E2B54(3, b, a, 3, flag, parent, id);
        break;
    case 0xFFF92904:
        task = func_800E2B54(4, b, a, 4, flag, parent, id);
        break;
    case 0xFFF92905:
        task = func_800E2B54(5, b, a, 5, flag, parent, id);
        break;
    }
    return task;
}

} // extern "C"
