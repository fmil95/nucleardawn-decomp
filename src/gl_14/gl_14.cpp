#include "gl_14/gl_14.h"

#define FLAG(n) D_800CA2E4->func_800647CC(n)
#define GET_FLAG(n) D_800C5640->func_8001CD64(FLAG(n))
#define SET_FLAG(n, value) D_800C5640->func_8001CE18(FLAG(n), value)

/* An item that is not placed if it was taken before */
#define PLACE_ITEM(type, count, from, flag, n) \
    { \
        Vec3 p; \
        p.x = from.x; \
        p.y = from.y; \
        p.z = from.z; \
        D_800CA2E4->func_80066038(type, count, &p, 0, flag, n); \
    }

MessageInfo D_800E8E10[] = {
    { 0x400, D_800E8230 },
    { 0x500, D_800E8250 },
    { 0x800, D_800E8288 },
    { 0x900, D_800E82AC },
    { 0xA00, D_800E82E0 },
    { 0xF00, D_800E8314 },
    { 0xB00, D_800E8338 },
    { 0xE00, D_800E8368 },
    { 0xC00, D_800E838C },
    { 0xD00, D_800E83AC },
    { 0x1000, D_800E83DC },
    { 0xFF, NULL },
};
const char** D_800E8E70 = D_800E8424;
const char** D_800E8E74 = D_800E858C;
const char** D_800E8E78 = D_800E8484;
const char** D_800E8E7C = D_800E84A8;
const char** D_800E8E80 = D_800E8518;
const char** D_800E8E84 = D_800E85B0;
const char** D_800E8E88 = D_800E8540;
const char** D_800E8E8C = (const char**)0x800E0D6C; /* in another overlay */

static s32 D_800E91C8; /* time since the lift was broken */
static s16 D_800E91CC; /* time until the next quake */
static s16 D_800E91CE; /* time until the camera returns */
static s8 D_800E91D0;  /* lock of the first door: 1: is being picked, 2: ends */
static s8 D_800E91D1;  /* lock of the second door */

inline void CheckDoor(s32 a, s32 b, s32 flag)
{
    if (IsStepMain())
    {
        func_8009E758(a, b, flag);
    }
}

inline s32 IsFirstShake() { return GET_FLAG(9) == 0 && D_800CA2E4->func_800643C8() == 13; }

s32 func_800DFAD0(void)
{
    static const ScriptArea areas[8] = {
        { 0, 0, 1, 27, 0 },
        { 1, 1, 0, 24, 0 },
        { 2, 2, 2, 21, 0 },
        { 3, 3, 3, 18, 0 },
        { 4, 4, 4, 15, 0 },
        { 5, 5, 5, 12, 0 },
        { 6, 6, 6, 9, 0 },
        { 7, 7, 7, 6, 0 },
    };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        switch (D_800CA2E4->func_80064424())
        {
        case 0:
            D_800CA2E4->func_8006B218(18, 44, 75, -1);
            break;
        case 2:
            D_800CA2E4->func_8006B218(18, 44, 60, -1);
            break;
        case 3:
            D_800CA2E4->func_8006B218(18, 44, 59, -1);
            break;
        case 4:
            D_800CA2E4->func_8006B218(18, 44, 58, -1);
            break;
        case 5:
            D_800CA2E4->func_8006B218(18, 44, 14, -1);
            break;
        case 1:
        case 6:
            D_800CA2E4->func_8006B218(18, 44, 61, -1);
            break;
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            D_800CA2E4->func_8006B23C(11, 23, 24, 26, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(11, 22, 24, 26, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x06000004;
        D_800CA2E4->unk180 = 0x03000004;
        D_800CA2E4->func_80067208(0x160000, 0);
        D_800CA2E4->func_800664DC(0x160000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 38, 60, 45, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 1, 60, 44, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 0, 60, 15, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 6, 60, 15, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 2, 60, 25, 60);
        D_800CA2E4->func_80066FFC(&areas[5], 48, 60, 24, 60);
        D_800CA2E4->func_80066FFC(&areas[6], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[7], -1, 60, -1, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        for (i = 0; i < 3; i++)
        {
            D_800CA2E4->func_80065F18(0xFF2B0000 + i, 0, 0);
        }
        D_800CA2E4->func_80065F18(0xFF2B0300, 0, FLAG(1));
        for (i = 0; i < 8; i++)
        {
            D_800CA2E4->func_80065F18(0xFF2B1300 + i, 0, FLAG(5));
        }
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065C70(9, 0, FLAG(0));
        for (i = 0; i < 6; i++)
        {
            D_800CA2E4->func_80065C70(10 + i, 0, 0);
        }
        for (i = 0; i < 6; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E8E10);
    func_800E5F54();

    {
        s16* step = &D_800CA2E4->step;
        *step = -1;
    }
    {
        Vec3 pos = { 304, -300, 4784 };

        if (IsStepStart())
        {
            if (GET_FLAG(2) > 0)
            {
                Vec3 p;
                SVec rot;
                rot.Set(990, 0, 0);
                p.x = pos.x;
                p.y = pos.y;
                p.z = pos.z;
                D_800CA2E4->func_800660DC(24, 1, &p, &rot, 0, FLAG(10), 5);
            }
        }
    }

    SetStep(5);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_800643C8() == 45)
            {
                D_800CA2E4->func_8006A574();
            }
        }
    }

    SetStep(0);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800E91C8 = 0;
            SET_FLAG(1, 0);
        }
        if (IsStepMain())
        {
            if (GET_FLAG(2) == 0)
            {
                if (D_800CA2E4->func_80064EF0(3, 0, 1))
                {
                    s32 none = -1; s32* p = &none; D_800CA2E4->func_80067688(24, -1, -1, -1);
                    if (D_800CA2E4->func_80064AE0() == 24)
                    {
                        Vec3 pos = { 304, -300, 4784 };
                        Vec3 p;
                        SVec rot;
                        rot.Set(990, 0, 0);
                        p.x = pos.x;
                        p.y = pos.y;
                        p.z = pos.z;
                        D_800CA2E4->func_800660DC(24, 1, &p, &rot, 0, FLAG(10), 5);
                        D_800CA2E4->func_80061F14(2, 0, 1);
                        func_8008C564();
                        SET_FLAG(0, 1);
                        SET_FLAG(2, 1);
                        SET_FLAG(1, 1);
                        D_800CA2E4->func_80063E08((Voice*)D_800C8000->func_80036E4C(0));
                        D_800CA2E4->func_80063B0C(none, 0, 3);
                        D_800CA2E4->func_8005FAD0(1, none);
                    }
                    else if (D_800CA2E4->func_80064AE0() != none)
                    {
                        D_800CA2E4->func_80061F14(2, 1, 0);
                    }
                    if (D_800CA2E4->func_80062204())
                    {
                        D_800CA2E4->func_80061F14(2, 2, 0);
                    }
                }
            }
            else if (GET_FLAG(2) == 1)
            {
                if (D_800E91C8 == 60)
                {
                    switch (GetLevel())
                    {
                    case 0:
                    case 1:
                        START_ENEMY(2);
                        START_ENEMY(3);
                        break;
                    case 2:
                    case 3:
                        START_ENEMY(2);
                        START_ENEMY(3);
                        break;
                    }
                    D_800CA2E4->func_80066DA0(D_800E8610[1], 4, 30, 0, 0, 0);
                    D_800CA2E4->func_80066BD0(3, -1);
                    D_800CA2E4->func_80063B0C(36, 0, 3);
                    if (GET_FLAG(5) == 0)
                    {
                        D_800CA2E4->func_80064050(0x15C);
                    }
                    SET_FLAG(5, 1);
                }
                else if (D_800E91C8 == 96)
                {
                    D_800CA2E4->func_80065960();
                    SET_FLAG(2, 2);
                }
                D_800E91C8++;
            }
            else if (GET_FLAG(2) == 2)
            {
                if (D_800CA2E4->func_800650BC(3, 0, 1))
                {
                    if (D_800CA2E4->func_800617B8(D_800E8E70, -1) == 0)
                    {
                        SET_FLAG(2, 3);
                        if (D_800CA2E4->func_800643C8() == 2)
                        {
                            D_800CA2E4->func_800643F4(3);
                        }
                        D_800CA2E4->func_8006A5A0();
                        D_800CA2E4->func_8006A108(0, 0);
                        D_800CA2E4->func_80064D8C(D_800E8E74);
                        D_800CA2E4->func_80064CD0(6, 4, 0, 8, 3, 3, 0);
                    }
                }
            }
            else if (GET_FLAG(2) == 3)
            {
                if (D_800CA2E4->func_8006515C(3, 0))
                {
                    D_800CA2E4->func_800617B8(D_800E8E78, -1);
                }
            }
        }
        if (IsEnd())
        {
            SET_FLAG(1, 0);
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_8006515C(7, 0))
        {
            if (GET_FLAG(5) == 0)
            {
                D_800CA2E4->func_800617B8(D_800E8E7C, -1);
            }
            else
            {
                D_800CA2E4->func_800617B8(D_800E8E80, -1);
            }
        }
    }
    if (IsFirstShake())
    {
        if (IsStepStart())
        {
            D_800CA2E4->func_8006697C(0, -1, 0x1000, 64);
        }
        if (IsEnd())
        {
            D_800CA2E4->func_80066954(0);
            SET_FLAG(9, 1);
        }
    }
    if (IsStepStart())
    {
        D_800E91CC = ((rand() & 63) + 120) * 30;
    }
    if (IsStepMain())
    {
        D_800E91CC--;
        if (D_800E91CC < 0)
        {
            D_800E91CC = ((rand() & 63) + 120) * 30;
            s32 n = rand() % 3;
            if (n < 2)
            {
                D_800CA2E4->func_8006697C(0, 120, 0x1000, 64);
            }
        }
    }
    {
        Vec3 pos = { 416, -480, 520 };
        s32 flag = FLAG(7);

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(82, 1, pos, flag, 36);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006501C(6, 0))
                {
                    if (D_800CA2E4->func_800653E8(82, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(2, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E8E84);
            D_800CA2E4->func_80064CD0(6, 2, 0, 3, 2, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(0, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E8E88);
            D_800CA2E4->func_80064CD0(6, 1, 0, 5, 0, 34, 0);
        }
        if (D_800CA2E4->func_800650BC(1, 0, 1))
        {
            if (D_800C5640->func_8001CD64(0x6A6) == 0)
            {
                if (D_800CA2E4->func_800643C8() == 42)
                {
                    D_800CA2E4->func_8006A5A0();
                    D_800CA2E4->func_8006A108(8, 0);
                }
                if (D_800CA2E4->func_800643C8() == 50)
                {
                    D_800CA2E4->func_8006A5A0();
                    D_800CA2E4->func_8006A108(10, 0);
                }
                D_800CA2E4->func_80064D8C(D_800E8E8C);
                D_800CA2E4->func_80064CD0(D_800CA2E4->func_8006BC58(), 0, 10, 4, 1, 33, 0);
            }
            else
            {
                /* "Find the nuclear weapons as soon as possible" */
                static const char* findWeapons[] = { "\x88\xEA""\x8D\x8F""\x82\xE0""\x91\x81""\x82\xAD""\x8A\x6A""\x82\xF0""\x94\xAD""\x8C\xA9""\x82\xB5""\x82\xC8""\x82\xAF""\x82\xEA""\x82\xCE""\x81""B", NULL };

                D_800CA2E4->func_800617B8(findWeapons, -1);
            }
        }
    }
    return result;
}

MessageInfo D_800E8E98[] = {
    { 0x1000, D_800E7ED8 },
    { 0x1100, D_800E7F00 },
    { 0x1200, D_800E7F18 },
    { 0x1300, D_800E7F40 },
    { 0x1500, D_800E7F78 },
    { 0x1400, D_800E7FB8 },
    { 0x1600, D_800E7FE0 },
    { 0x1800, D_800E8018 },
    { 0x1700, D_800E803C },
    { 0x1900, D_800E8058 },
    { 0x1A00, D_800E807C },
    { 0x1C00, D_800E80A0 },
    { 0xFF, NULL },
};
const char** D_800E8F00 = D_800E80E8;
const char** D_800E8F04 = D_800E8124;
const char** D_800E8F08 = D_800E8154;
const char** D_800E8F0C = D_800E81A8;
const char** D_800E8F10 = D_800E81DC;
const char** D_800E8F14 = D_800E81F8;
const char** D_800E8F18 = D_800E8210;
const char** D_800E8F1C = D_800E81F8;
const char** D_800E8F20 = D_800E8210;
const char** D_800E8F24 = D_800E8210;
const char** D_800E8F28 = (const char**)0x800E40A0; /* in another overlay */
const char** D_800E8F2C = (const char**)0x800E90E0; /* in another overlay */
const char** D_800E8F30 = D_800E8600;
const char** D_800E8F34 = D_800E85DC;

s32 func_800E0D90(void)
{
    static const ScriptArea areas[13] = {
        { 0, 0, 0, 42, 0 },
        { 2, 2, 2, 39, 0 },
        { 3, 3, 3, 36, 0 },
        { 4, 4, 4, 33, 0 },
        { 5, 5, 5, 30, 0 },
        { 6, 6, 6, 27, 0 },
        { 7, 7, 7, 24, 0 },
        { 8, 8, 8, 18, 0 },
        { 10, 10, 10, 12, 0 },
        { 7, 7, 7, 21, 0 },
        { 8, 8, 8, 15, 0 },
        { 5, 5, 5, 9, 0 },
        { 7, 7, 7, 6, 0 },
    };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        switch (D_800CA2E4->func_80064424())
        {
        case 0:
            D_800CA2E4->func_8006B218(18, 45, 81, -1);
            break;
        case 1:
        case 5:
            D_800CA2E4->func_8006B218(18, 45, 75, -1);
            break;
        case 2:
            D_800CA2E4->func_8006B218(18, 45, 58, -1);
            break;
        case 3:
            D_800CA2E4->func_8006B218(18, 45, 59, -1);
            break;
        case 4:
            D_800CA2E4->func_8006B218(18, 45, 60, -1);
            break;
        case 6:
            D_800CA2E4->func_8006B218(18, 45, 23, -1);
            break;
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            D_800CA2E4->func_8006B23C(11, 23, 24, 26, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(11, 24, 25, 26, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x06000004;
        D_800CA2E4->unk180 = 0x060000C4;
        D_800CA2E4->func_80067208(0x170000, 0);
        D_800CA2E4->func_800664DC(0x170000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 0, 60, 8, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 36, 75, 8, 75);
        D_800CA2E4->func_80066FFC(&areas[2], 44, 60, 8, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 44, 60, 48, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 80, 75, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[5], 11, 60, 23, 60);
        D_800CA2E4->func_80066FFC(&areas[6], 11, 60, 61, 60);
        D_800CA2E4->func_80066FFC(&areas[8], 51, 45, -1, 60);
        if (GET_FLAG(10) == 1)
        {
            SET_FLAG(2, 0);
        }
        else
        {
            SET_FLAG(2, 1);
        }
        if (GET_FLAG(2) == 1)
        {
            D_800CA2E4->func_80066FFC(&areas[6], 57, 60, -1, 60);
            D_800CA2E4->func_80066FFC(&areas[7], 27, 60, -1, 60);
        }
        else
        {
            D_800CA2E4->func_80066FFC(&areas[9], 57, 60, -1, 60);
            D_800CA2E4->func_80066FFC(&areas[10], 27, 60, -1, 60);
        }
        D_800CA2E4->func_800659D8();
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, FLAG(9));
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065F18(0xFF1B0000, 0, FLAG(5));
        D_800CA2E4->func_80065F18(0xFF1B0001, 0, 0);
        D_800CA2E4->func_80065F18(0xFF1B0002, 0, FLAG(6));
        D_800CA2E4->func_80065F18(0xFF1B0004, 0, 0);
        D_800CA2E4->func_80065F18(0xFF1B0400, 0, 0);
        D_800CA2E4->func_80065F18(0xFF1B0401, 0, FLAG(7));
        if (GET_FLAG(2) == 1)
        {
            D_800CA2E4->func_80065F18(0xFF1B0005, 0, 0);
            D_800CA2E4->func_80065F18(0xFF1B0102, 0, 0);
            D_800CA2E4->func_80065F18(0xFF1B0103, 0, 0);
        }
        else
        {
            D_800CA2E4->func_80065F18(0xFF1B0003, 0, 0);
            D_800CA2E4->func_80065F18(0xFF1B0100, 0, 0);
            D_800CA2E4->func_80065F18(0xFF1B0101, 0, 0);
        }
        if (D_800CA2E4->func_80063C2C() == 4)
        {
            SET_FLAG(8, 1);
        }
        else
        {
            SET_FLAG(8, 0);
        }
        D_800CA2E4->func_80065F18(0xFF1B0300, 0, FLAG(8));
        D_800CA2E4->func_80065F18(0xFF1B0500, 0, 0);
        D_800CA2E4->func_80065F18(0xFF1B0501, 0, 0);
        D_800CA2E4->func_80065F18(0xFF1B2F00, 0, 0);
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80063C2C() == 4)
        {
            if (GET_FLAG(8) == 1)
            {
                SET_FLAG(8, 0);
            }
        }
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065C70(0, 0, 0);
        D_800CA2E4->func_80065C70(1, 0, FLAG(2));
        D_800CA2E4->func_80065C70(8, 0, FLAG(13));
        for (i = 0; i < 4; i++)
        {
            if (i != 1)
            {
                D_800CA2E4->func_80065C70(2 + i, 0, 0);
            }
        }
        D_800CA2E4->func_80065C70(6, 0, FLAG(10));
        D_800CA2E4->func_80065C70(7, 0, FLAG(7));
        D_800CA2E4->func_80065CD4(7, 0, 0);
        for (i = 0; i < 4; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
        if (GET_FLAG(2) == 1)
        {
            D_800CA2E4->func_80065CD4(4, 0, 0);
        }
        else
        {
            D_800CA2E4->func_80065CD4(5, 0, 0);
        }
        D_800CA2E4->func_80065CD4(6, 0, 0);
    }
    func_8009E6A0(D_800E8E98);
    func_800E549C();

    SetStep(0);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800E91CE = 35;
        }
        if (IsStepMain())
        {
            if (GET_FLAG(0) == 0)
            {
                if (D_800CA2E4->unk75 == 8)
                {
                    if (D_800CA2E4->func_8006676C(61, 28, -1, -1))
                    {
                        D_800CA2E4->func_80066DA0(D_800E86A0, 10, 0, 50, 0, 0);
                        D_800CA2E4->func_80066BD0(3, -1);
                        D_800CA2E4->func_80064050(560);
                        D_800CA2E4->func_8006A6F8(75);
                        D_800CA2E4->func_80063B0C(56, 0, 3);
                        D_800CA2E4->func_8005FAD0(1, 76);
                        SET_FLAG(0, 1);
                    }
                }
            }
            else if (GET_FLAG(0) == 1)
            {
                D_800E91CE--;
                if (D_800E91CE < 0)
                {
                    D_800CA2E4->func_8006A574();
                    SET_FLAG(0, 2);
                }
            }
        }
        if (IsStepStart())
        {
            if (GET_FLAG(1) == 0)
            {
                Vec3 p;
                p.Set(500, -60, -2880);
                D_800CA2E4->func_80066038(10, 1, &p, 0, FLAG(1), 0);
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F7C(15, 0, 1))
        {
            D_800CA2E4->func_80065280(3);
        }
    }
    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_8006501C(13, 0))
        {
            D_800CA2E4->func_800617B8(D_800E8F00, -1);
        }
    }
    if (IsStepStart())
    {
        if (GET_FLAG(13) == 0)
        {
            D_800CA2E4->func_800668D4(224);
            D_800CA2E4->func_800668E4(0, 0x404);
            D_800CA2E4->func_800668E4(2, 0x200);
            D_800CA2E4->func_800668E4(5, 0x400);
            D_800CA2E4->func_800668E4(6, 0x400);
            D_800CA2E4->func_800668E4(7, 0x800);
            D_800CA2E4->func_800668E4(8, 128);
        }
        else
        {
            D_800CA2E4->func_800668D4(0);
            D_800CA2E4->func_800668E4(0, 0);
            D_800CA2E4->func_800668E4(2, 0);
            D_800CA2E4->func_800668E4(5, 0);
            D_800CA2E4->func_800668E4(6, 0);
            D_800CA2E4->func_800668E4(7, 0);
            D_800CA2E4->func_800668E4(8, 0);
        }
    }
    if (IsStepMain())
    {
        if (GET_FLAG(13) == 0)
        {
            if (D_800CA2E4->func_800650BC(27, 0, 1))
            {
                if (D_800CA2E4->func_800617B8(D_800E8F04, -1) == 0)
                {
                    SET_FLAG(13, 1);
                    D_800CA2E4->func_80064050(0x158);
                    D_800CA2E4->func_800668D4(0);
                    D_800CA2E4->func_800668E4(0, 0);
                    D_800CA2E4->func_800668E4(2, 0);
                    D_800CA2E4->func_800668E4(5, 0);
                    D_800CA2E4->func_800668E4(6, 0);
                    D_800CA2E4->func_800668E4(7, 0);
                    D_800CA2E4->func_800668E4(8, 0);
                }
            }
        }
        else if (D_800CA2E4->func_8006515C(27, 0))
        {
            D_800CA2E4->func_800617B8(D_800E8F08, -1);
        }
    }
    if (IsStepMain())
    {
        if (GET_FLAG(2) == 1)
        {
            if (D_800CA2E4->func_800650BC(5, 0, 1))
            {
                if (D_800CA2E4->func_800617B8(D_800E8F0C, -1) == 0)
                {
                    D_800CA2E4->func_80064050(0x14F);
                    D_800C5640->func_8001CC90(FLAG(9), 2);
                    SET_FLAG(10, 1);
                    SET_FLAG(2, 0);
                }
            }
        }
        else if (D_800CA2E4->func_8006515C(5, 0))
        {
            D_800CA2E4->func_800617B8(D_800E8F10, -1);
        }
    }
    if (IsStepStart())
    {
        if (D_800C5640->func_8001CB9C(0x698, 11) == 0)
        {
            if (GET_FLAG(2) == 0)
            {
                if (GET_FLAG(3) == 0)
                {
                    Vec3 pos = { 760, 0, -3600 };
                    PLACE_ITEM(59, 15, pos, FLAG(3), 0);
                }
            }
        }
        else
        {
            if (GET_FLAG(3) == 0)
            {
                D_800CA2E4->func_80065F7C(53, 30, 38, 0, FLAG(3), 0);
            }
            if (GET_FLAG(15) == 0)
            {
                D_800CA2E4->func_80065F7C(67, 1, 29, 0, FLAG(15), 0);
            }
        }
    }
    if (IsStepStart())
    {
        if (GET_FLAG(4) == 0)
        {
            Vec3 p;
            p.Set(32, -432, 2528);
            D_800CA2E4->func_80066038(81, 1, &p, 0, FLAG(4), 4);
        }
    }
    if (IsStepMain())
    {
        if (GET_FLAG(4) == 0)
        {
            if (D_800CA2E4->func_8006515C(14, 0))
            {
                if (D_800CA2E4->func_800653E8(81, 1, 0))
                {
                    SET_FLAG(4, 1);
                }
            }
        }
    }
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064424() >= 3)
        {
            D_800CA2E4->func_80065ECC(FLAG(5));
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(5)))
        {
            if (D_800CA2E4->func_80064F28(9, 0) == 1)
            {
                D_800CA2E4->func_80065ECC(FLAG(5));
                D_800CA2E4->func_80065AD4(D_800E8F14, 60);
            }
        }
    }
    if (IsStepStart())
    {
        D_800E91D0 = 0;
    }
    if (IsStepMain())
    {
        const ScriptArea* area = areas;

        if (D_800CA2E4->func_80065E14(FLAG(5)))
        {
            s32 isNear = D_800CA2E4->func_80064F28(8, 0);

            if (D_800CA2E4->unk260->unk1D0 == 5)
            {
                if (D_800E91D0 == 0)
                {
                    if (D_800CA2E4->func_80064F28(8, 0))
                    {
                        D_800E91D0 = 1;
                        D_800CA2E4->func_80065DC8(FLAG(5));
                        D_800CA2E4->func_8005EB9C(&area[4], &area[11], 10);
                    }
                }
                else
                {
                    D_800CA2E4->unk390 = 6;
                }
            }
            else if (D_800E91D0 == 1)
            {
                D_800E91D0 = 2;
                D_800CA2E4->func_80065D78(FLAG(5));
                D_800CA2E4->func_8005EDE8();
            }
            else if (D_800E91D0 == 2)
            {
                if (D_800CA2E4->func_800658A8())
                {
                    D_800E91D0 = 0;
                }
            }
            else
            {
                if (isNear)
                {
                    D_800CA2E4->unk390 = 2;
                }
                if (D_800CA2E4->func_8006515C(8, 0))
                {
                    D_800CA2E4->func_80064050(192);
                    D_800CA2E4->func_800617B8(D_800E8F18, -1);
                }
            }
        }
    }
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064424() >= 3)
        {
            D_800CA2E4->func_80065ECC(FLAG(6));
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(6)))
        {
            if (D_800CA2E4->func_80064F28(11, 0) == 1)
            {
                D_800CA2E4->func_80065ECC(FLAG(6));
                D_800CA2E4->func_80065AD4(D_800E8F1C, 60);
            }
        }
    }
    if (IsStepStart())
    {
        D_800E91D1 = 0;
    }
    if (IsStepMain())
    {
        const ScriptArea* area = areas;

        if (D_800CA2E4->func_80065E14(FLAG(6)))
        {
            s32 isNear = D_800CA2E4->func_80064F28(10, 0);

            if (D_800CA2E4->unk260->unk1D0 == 5)
            {
                if (D_800E91D1 == 0)
                {
                    if (D_800CA2E4->func_80064F28(10, 0))
                    {
                        D_800E91D1 = 1;
                        D_800CA2E4->func_80065DC8(FLAG(6));
                        D_800CA2E4->func_8005EB9C(&area[6], &area[12], 23);
                    }
                }
                else
                {
                    D_800CA2E4->unk390 = 6;
                }
            }
            else if (D_800E91D1 == 1)
            {
                D_800E91D1 = 2;
                D_800CA2E4->func_80065D78(FLAG(6));
                D_800CA2E4->func_8005EDE8();
            }
            else if (D_800E91D1 == 2)
            {
                if (D_800CA2E4->func_800658A8())
                {
                    D_800E91D1 = 0;
                }
            }
            else
            {
                if (isNear)
                {
                    D_800CA2E4->unk390 = 2;
                }
                if (D_800CA2E4->func_8006515C(10, 0))
                {
                    D_800CA2E4->func_80064050(192);
                    D_800CA2E4->func_800617B8(D_800E8F20, -1);
                }
            }
        }
    }
    CheckDoor(2, 7, FLAG(7));
    if (GET_FLAG(7) == 0)
    {
        if (D_800CA2E4->func_8006515C(12, 0))
        {
            D_800CA2E4->func_80064050(192);
            D_800CA2E4->func_800617B8(D_800E8F24, -1);
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F28(0, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E8F28);
            D_800CA2E4->func_80064CD0(5, 2, 0, 0, 0, 3, 0);
        }
        if (D_800CA2E4->func_80064F28(3, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E8F2C);
            D_800CA2E4->func_80064CD0(9, 0, 0, 0, 3, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(2, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E8F30);
            D_800CA2E4->func_80064CD0(3, 2, 0, 2, 2, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(1, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E8F34);
            D_800CA2E4->func_80064CD0(3, 0, 0, 4, 1, 3, 0);
        }
    }
    return result;
}
