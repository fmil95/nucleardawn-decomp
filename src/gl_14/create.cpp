#include "gl_14/create.h"

Task* func_800DF318(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag)
{
    Task* task = NULL;

    switch (kind)
    {
    case 0xFF1B0000:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF1B0001:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF1B0002:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF1B0003:
        task = func_800E5420(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF1B0004:
        task = func_800BDB74(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF1B0005:
        task = func_800E5420(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF1B0300:
        task = func_800E4520(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF1B0400:
        task = func_800BDB74(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF1B0401:
        task = func_800BDB74(6, b, a, 6, flag, parent, id);
        break;
    case 0xFF1B0100:
        task = func_800E3F00(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF1B0101:
        task = func_800E3F00(0, b, a, 1, flag, parent, id);
        break;
    case 0xFF1B0102:
        task = func_800E3F00(0, b, a, 2, flag, parent, id);
        break;
    case 0xFF1B0103:
        task = func_800E3F00(0, b, a, 3, flag, parent, id);
        break;
    case 0xFF1B0500:
        task = func_800E3B7C(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF1B0501:
        task = func_800E3B7C(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF1B0600:
    case 0xFF1B0601:
    case 0xFF1B0602:
        break;
    case 0xFF1B0700:
    case 0xFF1B0701:
        break;
    case 0xFF1B2F00:
        task = func_800B9628(14, b, a, 14, flag, parent, id);
        break;
    case 0xFF2B0000:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF2B0001:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF2B0002:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF2B0300:
        task = func_800E4520(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF2B0F00:
        task = func_800B9218(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF2B0F01:
        task = func_800B9218(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF2B0F02:
        task = func_800B9218(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF2B0F03:
        task = func_800B9218(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF2B0F04:
        task = func_800B9218(6, b, a, 6, flag, parent, id);
        break;
    case 0xFF2B0F05:
        task = func_800B9218(7, b, a, 7, flag, parent, id);
        break;
    case 0xFF2B0F06:
        task = func_800B9218(8, b, a, 8, flag, parent, id);
        break;
    case 0xFF2B0F07:
        task = func_800B9218(9, b, a, 9, flag, parent, id);
        break;
    case 0xFF2B1300:
        task = func_800E37E4(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF2B1301:
        task = func_800E37E4(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF2B1302:
        task = func_800E37E4(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF2B1303:
        task = func_800E37E4(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF2B1304:
        task = func_800E37E4(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF2B1305:
        task = func_800E37E4(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF2B1306:
        task = func_800E37E4(6, b, a, 6, flag, parent, id);
        break;
    case 0xFF2B1307:
        task = func_800E37E4(7, b, a, 7, flag, parent, id);
        break;
    case 0xFF2B1308:
        task = func_800E37E4(8, b, a, 8, flag, parent, id);
        break;
    case 0xFF2B1309:
        task = func_800E37E4(9, b, a, 9, flag, parent, id);
        break;
    case 0xFF2B130A:
        task = func_800E37E4(10, b, a, 10, flag, parent, id);
        break;
    case 0xFF2B130B:
        task = func_800E37E4(11, b, a, 11, flag, parent, id);
        break;
    case 0xFF2B130C:
        task = func_800E37E4(12, b, a, 12, flag, parent, id);
        break;
    case 0xFF2B130D:
        task = func_800E37E4(13, b, a, 13, flag, parent, id);
        break;
    case 0xFF2B130E:
        task = func_800E37E4(14, b, a, 14, flag, parent, id);
        break;
    case 0xFF2B130F:
        task = func_800E37E4(15, b, a, 15, flag, parent, id);
        break;
    case 0xFF2B1310:
        task = func_800E37E4(16, b, a, 16, flag, parent, id);
        break;
    case 0xFF2B1311:
        task = func_800E37E4(17, b, a, 17, flag, parent, id);
        break;
    case 0xFF2B1312:
        task = func_800E37E4(18, b, a, 18, flag, parent, id);
        break;
    case 0xFF2B1313:
        task = func_800E37E4(19, b, a, 19, flag, parent, id);
        break;
    case 0xFF2B1314:
        task = func_800E37E4(20, b, a, 20, flag, parent, id);
        break;
    }
    return task;
}
