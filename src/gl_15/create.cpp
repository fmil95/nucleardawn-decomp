#include "gl_15/create.h"

Task* func_800DC9C8(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag)
{
    Task* task = NULL;

    switch (kind)
    {
    case 0xFF1C0400:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF1C0401:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF1C0000:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF1C0001:
        task = func_800BDB74(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF1C0002:
        task = func_800BDB74(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF1C0003:
        task = func_800BDB74(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF1C0004:
        task = func_800BDB74(6, b, a, 6, flag, parent, id);
        break;
    case 0xFF1C0005:
        task = func_800BDB74(7, b, a, 7, flag, parent, id);
        break;
    case 0xFF1C0D00:
        task = func_800E60A4(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF1D0D00:
        task = func_800B5A94(parent, id, flag, 2);
        break;
    case 0xFF1C1100:
        task = func_800BC44C(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF1C1101:
        task = func_800BC44C(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF1C3400:
        task = func_800B9EC0(0, b, a, 5, flag, parent, id);
        break;
    case 0xFF2C0000:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF2C0001:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF2C0002:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF2C0003:
        task = func_800BDB74(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF2C0900:
        task = func_800BA2FC(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF2C0901:
        task = func_800BA2FC(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF2C0902:
        task = func_800BA2FC(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF2C0903:
        task = func_800BA2FC(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF2C0904:
        task = func_800BA2FC(6, b, a, 6, flag, parent, id);
        break;
    case 0xFF2C0905:
        task = func_800BA2FC(7, b, a, 7, flag, parent, id);
        break;
    case 0xFF2C0906:
        task = func_800BA2FC(8, b, a, 8, flag, parent, id);
        break;
    case 0xFF2C0907:
        task = func_800BA2FC(9, b, a, 9, flag, parent, id);
        break;
    case 0xFF2C0908:
        task = func_800BA2FC(10, b, a, 10, flag, parent, id);
        break;
    case 0xFF2C0909:
        task = func_800BA2FC(11, b, a, 11, flag, parent, id);
        break;
    case 0xFF2C090A:
        task = func_800BA2FC(12, b, a, 12, flag, parent, id);
        break;
    case 0xFF2C1B00:
        task = func_800E5B14(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF2C0F00:
        task = func_800B9218(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF2C3400:
        task = func_800B9EC0(0, b, a, 2, flag, parent, id);
        break;
    }
    return task;
}
