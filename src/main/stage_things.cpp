#include "main/stage_things.h"
#include "main/effect.h"
#include "main/lamp.h"
#include "main/signal_lamp.h"
#include "main/wall_lamp.h"
#include "gl_08/blasts.h"
#include "gl_08/lasers.h"
#include "gl_18/rails.h"
#include "gl_20/flare.h"

static s16 D_800D8900[2]; /* turn of the signal lamps, light of the lens flares */

Task* func_8007C2CC(Task* parent, u32 id, u32 kind, s32 unused, s32 area, s32 flag)
{
    Task* result = NULL;
    s32 i;

    switch (kind)
    {
    case 0:
        result = func_800AAE00(parent, id, 44, flag);
        break;
    case 1:
        result = func_800AAE00(parent, id, 45, flag);
        break;
    case 2:
        result = func_800AA62C(parent, id, 0, 1);
        break;
    case 3:
        result = func_800AA62C(parent, id, 1, 0);
        break;
    case 4:
        result = func_800AA62C(parent, id, 2, 1);
        break;
    case 5:
        result = func_800AA62C(parent, id, 3, 1);
        break;
    case 6:
        result = new Effect(parent, 0, id, area, 0, flag);
        break;
    case 7:
        result = func_800AAE00(parent, id, 46, flag);
        break;
    case 8:
        result = func_800AAE00(parent, id, 56, flag);
        break;
    case 9:
        result = func_800AAE00(parent, id, 47, flag);
        break;
    case 10:
        result = func_800AA62C(parent, id, 0, 0);
        break;
    case 11:
        result = func_800AA62C(parent, id, 1, 0);
        break;
    case 12:
        result = func_800AA62C(parent, id, 2, 0);
        break;
    case 13:
        result = func_800AA62C(parent, id, 3, 0);
        break;
    case 14:
        result = func_800AA62C(parent, id, 5, 2);
        break;
    case 15:
        result = func_800AA62C(parent, id, 6, 2);
        break;
    case 16:
        result = func_800AA62C(parent, id, 0, 1);
        break;
    case 17:
        result = func_800AA62C(parent, id, 1, 1);
        break;
    case 18:
        result = func_800AA62C(parent, id, 26, 0);
        break;
    case 19:
        result = func_800AA62C(parent, id, 3, 0);
        break;
    case 20:
        result = func_800AA62C(parent, id, 23, 2);
        break;
    case 21:
        result = func_800AA62C(parent, id, 24, 2);
        break;
    case 22: break;
    case 23:
        result = func_800AAE00(parent, id, 42, flag);
        break;
    case 24:
        result = func_800AAE00(parent, id, 43, flag);
        break;
    case 25:
        result = func_800AA62C(parent, id, 0, 0);
        break;
    case 26:
        result = func_800AA62C(parent, id, 1, 0);
        break;
    case 27:
        result = func_800AA62C(parent, id, 2, 0);
        break;
    case 28:
        result = func_800AA62C(parent, id, 3, 0);
        break;
    case 29:
        result = func_800AA62C(parent, id, 20, 2);
        break;
    case 30:
        result = func_800AA62C(parent, id, 21, 2);
        break;
    case 31:
        result = func_800AA62C(parent, id, 22, 2);
        break;
    case 32:
        result = func_800AAE00(parent, id, 48, flag);
        break;
    case 33:
        result = func_800AA62C(parent, id, 0, 0);
        break;
    case 34:
        result = func_800AA62C(parent, id, 1, 0);
        break;
    case 35:
        result = func_800AA62C(parent, id, 2, 0);
        break;
    case 36:
        result = func_800AA62C(parent, id, 3, 0);
        break;
    case 37:
        result = func_800AA62C(parent, id, 25, 2);
        break;
    case 38:
        result = func_800AA62C(parent, id, 23, 2);
        break;
    case 39:
        result = func_800AA62C(parent, id, 0, 0);
        break;
    case 40:
        result = func_800AA62C(parent, id, 1, 0);
        break;
    case 41:
        result = func_800AA62C(parent, id, 2, 0);
        break;
    case 42:
        result = func_800AA62C(parent, id, 3, 0);
        break;
    case 43:
        result = func_800AA62C(parent, id, 4, 2);
        break;
    case 44:
        result = func_800AA62C(parent, id, 25, 2);
        break;
    case 45:
        result = func_800AA62C(parent, id, 6, 2);
        break;
    case 46:
        result = func_800AA62C(parent, id, 7, 2);
        break;
    case 47:
        result = new Effect(parent, 1, id, area, 0, flag);
        break;
    case 48:
        result = func_800AA62C(parent, id, 2, 0);
        break;
    case 49:
        result = func_800AA62C(parent, id, 27, 0);
        break;
    case 50:
        result = func_800AA62C(parent, id, 28, 2);
        break;
    case 51:
        result = func_800AA62C(parent, id, 29, 2);
        break;
    case 52:
        result = func_800AAE00(parent, id, 49, flag);
        break;
    case 53:
        result = func_800AAE00(parent, id, 55, flag);
        break;
    case 54:
        result = new Effect(parent, 2, id, area, 0, flag);
        break;
    case 55:
        i = 0;
        while (1)
        {
            if (i >= 2)
            {
                break;
            }
            result = new Effect(parent, 3, id, area, i, flag);
            i++;
        }
        break;
    case 56:
        result = func_800AAE00(parent, id, 39, flag);
        break;
    case 57:
        result = func_800AAE00(parent, id, 40, flag);
        break;
    case 58:
        result = func_800AAE00(parent, id, 41, flag);
        break;
    case 59:
        result = new Effect(parent, 10, id, area, 0, flag);
        break;
    case 60:
        result = func_800AAE00(parent, id, 37, flag);
        break;
    case 61:
        result = func_800AA62C(parent, id, 30, 0);
        break;
    case 62:
        result = func_800AA62C(parent, id, 31, 0);
        break;
    case 63:
        result = func_800AA62C(parent, id, 32, 0);
        break;
    case 64:
        result = func_800AA62C(parent, id, 33, 0);
        break;
    case 65:
        result = func_800AA62C(parent, id, 34, 2);
        break;
    case 66:
        result = func_800AA62C(parent, id, 35, 2);
        break;
    case 67:
        result = func_800AA62C(parent, id, 36, 2);
        break;
    case 68:
        result = func_800AA62C(parent, id, 37, 2);
        break;
    case 69:
        result = func_800AAE00(parent, id, 38, flag);
        break;
    case 70:
        result = func_800AAE00(parent, id, 35, flag);
        break;
    case 71:
        result = new Effect(parent, 4, id, area, 0, flag);
        break;
    case 72:
        result = func_800AA62C(parent, id, 16, 0);
        break;
    case 73:
        result = func_800AA62C(parent, id, 17, 0);
        break;
    case 74:
        result = func_800AA62C(parent, id, 18, 0);
        break;
    case 75:
        result = func_800AA62C(parent, id, 19, 0);
        break;
    case 76:
        result = func_800AAE00(parent, id, 36, flag);
        break;
    case 77:
        result = func_800AA62C(parent, id, 3, 0);
        break;
    case 78:
        result = new Effect(parent, 12, id, area, 1, flag);
        break;
    case 79:
        result = new Lasers(parent, id, flag);
        break;
    case 80:
        result = new Effect(parent, 5, id, area, 0, flag);
        break;
    case 81:
        result = func_800AAE00(parent, id, 33, flag);
        break;
    case 82:
        result = new Effect(parent, 6, id, area, 0, flag);
        break;
    case 83:
        result = new Blasts(parent, id, flag);
        break;
    case 84:
        i = 0;
        while (1)
        {
            if (i >= 4)
            {
                break;
            }
            new Effect(parent, 11, id, area, i, flag);
            i++;
        }
        result = NULL;
        break;
    case 85:
        result = func_800AAE00(parent, id, 34, flag);
        break;
    case 86:
        result = func_800AAE00(parent, id, 32, flag);
        break;
    case 87:
        result = func_800AA62C(parent, id, 8, 0);
        break;
    case 88:
        result = func_800AA62C(parent, id, 9, 0);
        break;
    case 89:
        result = func_800AA62C(parent, id, 10, 0);
        break;
    case 90:
        result = func_800AA62C(parent, id, 11, 0);
        break;
    case 91:
        result = func_800AA62C(parent, id, 12, 2);
        break;
    case 92:
        result = func_800AA62C(parent, id, 13, 2);
        break;
    case 93:
        result = func_800AA62C(parent, id, 14, 2);
        break;
    case 94:
        result = func_800AA62C(parent, id, 15, 2);
        break;
    case 95:
        for (i = 19; i < 31; i++)
        {
            func_800AAE00(parent, id, i, flag);
        }
        result = NULL;
        break;
    case 96:
        result = func_800AAE00(parent, id, 31, flag);
        break;
    case 97:
        i = 0;
        while (1)
        {
            if (i >= 6)
            {
                break;
            }
            new Effect(parent, 7, id, area, i, flag);
            i++;
        }
        result = NULL;
        break;
    case 98:
        result = new Effect(parent, 8, id, area, 0, flag);
        break;
    case 99:
        {
        s32 type = 0;

        while (1)
        {
            if (type >= 4)
            {
                break;
            }
            new SignalLamp(parent, id, area, type + 2, flag, D_800D8900);
            type++;
        }
        }
        result = NULL;
        break;
    case 100:
        result = new Rails(parent, id, flag);
        break;
    case 101:
        {
        Vec3 pos;

        i = 0;
        pos.x = 240;
        pos.y = 0;
        pos.z = 3360;
        while (1)
        {
            if (i >= 2)
            {
                break;
            }
            if (i != 0)
            {
                pos.x = -pos.x;
            }
            result = new LensFlare(parent, id, &pos, 0, 0, D_800D8900);
            i++;
        }
        }
        break;
    case 102:
        i = 0;
        while (1)
        {
            if (i >= 7)
            {
                break;
            }
            new Effect(parent, 9, id, area, i, flag);
            i++;
        }
        result = NULL;
        break;
    case 103:
        result = new SignalLamp(parent, id, area, 0, flag, NULL);
        break;
    case 104:
        result = new SignalLamp(parent, id, area, 0, flag, NULL);
        break;
    case 105:
        result = new SignalLamp(parent, id, area, 1, flag, NULL);
        break;
    case 106:
        result = new SignalLamp(parent, id, area, 0, flag, NULL);
        break;
    case 107:
        result = func_800AAE00(parent, id, 0, flag);
        break;
    case 108:
        for (i = 1; i < 19; i++)
        {
            func_800AAE00(parent, id, i, flag);
        }
        result = NULL;
        break;
    case 109:
        result = func_800AAE00(parent, id, 50, flag);
        break;
    case 110:
        result = func_800AAE00(parent, id, 51, flag);
        break;
    case 111:
        result = func_800AAE00(parent, id, 52, flag);
        break;
    case 112:
        result = func_800AAE00(parent, id, 53, flag);
        break;
    case 113:
        result = func_800AAE00(parent, id, 54, flag);
        break;
    case 114:
        result = new Effect(parent, 57, id, area, 0, flag);
        break;
    case 115:
        result = func_800AAE00(parent, id, 57, flag);
        break;
    }
    return result;
}
