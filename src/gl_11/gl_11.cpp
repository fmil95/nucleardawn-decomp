#include "gl_11/gl_11.h"

MessageInfo D_800E5D08[] = {
    { 0xF00, D_800E5170 },
    { 0x1000, D_800E5194 },
    { 0x1900, D_800E51D4 },
    { 0x1200, D_800E5218 },
    { 0x1300, D_800E5288 },
    { 0x1400, D_800E52BC },
    { 0x1500, D_800E52FC },
    { 0x1600, D_800E531C },
    { 0x1700, D_800E533C },
    { 0x900, D_800E5370 },
    { 0xFF, NULL },
};
const char** D_800E5D60 = D_800E53A4;
const char** D_800E5D64 = D_800E53D8;
const char** D_800E5D68 = D_800E5414;
const char** D_800E5D6C = D_800E5430;
const char** D_800E5D70 = D_800E5448;
const char** D_800E5D74 = D_800E5468;
const char** D_800E5D78 = D_800E548C;

static s8 D_800E5F20;  /* the thing behind the motor was created */
static s16 D_800E5F22; /* time until the next quake */
static s16 D_800E5F24; /* time since the forklift was started */

#define FLAG(n) D_800CA2E4->func_800647CC(n)
#define GET_FLAG(n) D_800C5640->func_8001CD64(FLAG(n))
#define SET_FLAG(n, value) D_800C5640->func_8001CE18(FLAG(n), value)

/* An item that is not placed if it was taken before */
#define PLACE_ITEM(type, from, flag) \
    { \
        Vec3 p; \
        p.x = from.x; \
        p.y = from.y; \
        p.z = from.z; \
        D_800CA2E4->func_80066038(type, 1, &p, 0, flag, 4); \
    }

inline void Fade(s32 from, s32 to, s32 frames, s32 n)
{
    World* world = D_800C8004;

    func_8004EBD0(&world->fade, from, to, frames, n, func_80037130(world), 8, 2);
}

inline void CheckDoor(s32 a, s32 b, s32 flag)
{
    if (IsStepMain())
    {
        func_8009E758(a, b, flag);
    }
}

inline s32 IsArea02() { return D_800CA2E4->func_80064424() == 0 || D_800CA2E4->func_80064424() == 2; }
inline s32 IsArea025()
{
    return D_800CA2E4->func_80064424() == 0 || D_800CA2E4->func_80064424() == 2 || D_800CA2E4->func_80064424() == 5;
}
inline s32 IsMissileReady() { return D_800CA2E4->func_800643C8() == 16 && GET_FLAG(1) == 0; }
inline s32 IsKeyFree() { return GET_FLAG(1) == 0 && D_800C5640->func_8001CD64(D_800CA2E4->func_800647BC(3)) == 0; }
inline s32 IsGunUsed() { return D_800CA2E4->func_800650BC(10, 0, 1) || D_800CA2E4->func_800650BC(11, 0, 1); }
inline s32 IsGunExamined() { return D_800CA2E4->func_8006515C(10, 0) || D_800CA2E4->func_8006515C(11, 0); }
inline s32 IsAttack() { return D_800CA2E4->func_800643C8() >= 16 && D_800CA2E4->func_800643C8() < 20; }

s32 func_800DEA94(void)
{
    static const ScriptArea areas[7] = {
        { 0, 0, 0, 24, 0 },
        { 1, 1, 1, 21, 0 },
        { 2, 2, 2, 18, 0 },
        { 4, 4, 4, 15, 0 },
        { 6, 6, 6, 12, 0 },
        { 7, 7, 7, 9, 0 },
        { 8, 8, 8, 6, 0 },
    };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        if (D_800CA2E4->func_80064424() == 1)
        {
            D_800CA2E4->func_8006B218(18, 38, 80, -1);
        }
        else if (IsArea02())
        {
            D_800CA2E4->func_8006B218(18, 38, 60, -1);
        }
        else if (D_800CA2E4->func_80064424() == 6)
        {
            D_800CA2E4->func_8006B218(18, 38, 61, -1);
        }
        else
        {
            D_800CA2E4->func_8006B218(18, 38, 15, -1);
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            D_800CA2E4->func_8006B23C(11, 14, 23, 24, 26, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(11, 14, 24, 26, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x0B000004;
        D_800CA2E4->unk180 = 0x0A000004;
        D_800CA2E4->func_80067208(0x100000, 0);
        D_800CA2E4->func_800664DC(0x100000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 6, 60, 8, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 8, 60, 33, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 31, 60, 35, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 32, 60, 49, 60);
        D_800CA2E4->func_80066FFC(&areas[5], 47, 60, 56, 60);
        D_800CA2E4->func_80066FFC(&areas[6], -1, 60, -1, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, FLAG(10));
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065F18(0xFF280000, 0, 0);
        D_800CA2E4->func_80065F18(0xFF280001, 0, 0);
        D_800CA2E4->func_80065F18(0xFF280002, 0, FLAG(6));
        D_800CA2E4->func_80065F18(0xFF280003, 0, 0);
        for (i = 0; i < 3; i++)
        {
            D_800CA2E4->func_80065F18(0xFF280F00 + i, 0, 0);
        }
        D_800E5F20 = 0;
    }
    if (IsStepMain())
    {
        if (D_800E5F20 == 0)
        {
            if (GET_FLAG(7) == 1)
            {
                D_800CA2E4->func_80065F18(0xFF280901, 0, 0);
                D_800E5F20 = 1;
            }
        }
    }
    SetStep(-1);
    if (IsStepStart())
    {
        for (i = 0; i < 7; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
        D_800CA2E4->func_80065C70(69, 0, FLAG(7));
    }
    func_8009E6A0(D_800E5D08);
    func_800E31C8();

    SetStep(1);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (IsMissileReady())
            {
                D_800C5640->func_8001CB1C(FLAG(10), 2);
            }
            else
            {
                D_800C5640->func_8001CC90(FLAG(10), 2);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 18)
            {
                D_800CA2E4->func_8006A574();
                D_800CA2E4->func_80061954(29, 1, 0);
                D_800CA2E4->func_800643F4(19);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 19)
            {
                if (IsAction(50))
                {
                    D_800CA2E4->func_800673E8(-1);
                    D_800CA2E4->func_800643F4(20);
                }
            }
        }
        if (IsStepMain())
        {
            if (IsMissileReady())
            {
                if (D_800CA2E4->func_800650BC(4, 0, 1))
                {
                    if (IsKeyFree())
                    {
                        if (D_800CA2E4->func_80061F14(16, 0, 0) == 1)
                        {
                            SET_FLAG(1, 1);
                        }
                    }
                    else
                    {
                        D_800CA2E4->func_80061F14(16, 1, 0);
                    }
                }
            }
            else if (D_800CA2E4->func_8006515C(4, 0))
            {
                D_800CA2E4->func_800617B8(D_800E5D60, -1);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800650BC(6, 0, 1))
            {
                if (GET_FLAG(7) == 0)
                {
                    if (D_800CA2E4->func_80061F14(15, 0, 0) == 1)
                    {
                        SET_FLAG(7, 1);
                    }
                }
                else
                {
                    D_800CA2E4->func_80061F14(15, 1, 0);
                }
            }
        }
        if (IsStepMain())
        {
            if (GET_FLAG(7) == 1)
            {
                if (D_800CA2E4->func_800643C8() == 17)
                {
                    if (IsGunUsed())
                    {
                        if (D_800CA2E4->func_80061F14(17, 0, 0) == 1)
                        {
                            s32 count = GET_FLAG(2);
                            count++;
                            SET_FLAG(2, count);
                            if (count == 1)
                            {
                                Fade(255, 255, 1, 0);
                                D_800CA2E4->func_800643F4(18);
                            }
                            D_800CA2E4->func_8006A108(4, 1);
                            D_800CA2E4->func_80064C1C(50, 0, 7);
                        }
                    }
                }
                else if (IsGunExamined())
                {
                    D_800CA2E4->func_800617B8(D_800E5D64, -1);
                }
            }
            else if (IsGunExamined())
            {
                D_800CA2E4->func_800617B8(D_800E5D68, -1);
            }
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800E5F22 = ((rand() & 63) + 120) * 30;
    }
    if (IsStepMain())
    {
        D_800E5F22--;
        if (D_800E5F22 < 0)
        {
            D_800E5F22 = ((rand() & 63) + 120) * 30;
            s32 n = rand() % 3;
            if (n < 2)
            {
                D_800CA2E4->func_8006697C(0, 120, 0x1000, 64);
            }
        }
    }
    {
        s32 flag = FLAG(8);
        Vec3 pos = { 64, -324, -372 };

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(89, pos, flag);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(24, 0))
                {
                    if (D_800CA2E4->func_800653E8(89, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }
    {
        s32 flag = FLAG(9);
        Vec3 pos = { -960, -324, -2884 };

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(90, pos, flag);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(5, 0))
                {
                    if (D_800CA2E4->func_800653E8(90, 1, 0))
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
        if (D_800CA2E4->func_80065E14(FLAG(6)))
        {
            if (D_800CA2E4->func_8006515C(14, 0))
            {
                D_800CA2E4->func_80064050(192);
                D_800CA2E4->func_800617B8(D_800E5D6C, -1);
            }
            if (D_800CA2E4->func_80064F28(12, 0) == 1)
            {
                D_800CA2E4->func_80065AD4(D_800E5D70, 30);
                D_800CA2E4->func_80065ECC(FLAG(6));
            }
        }
    }
    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(2, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E5D74);
            D_800CA2E4->func_80064CD0(11, 2, 0, 3, 2, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(3, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E5D78);
            D_800CA2E4->func_80064CD0(11, 3, 0, 3, 3, 3, 0);
        }
    }
    return result;
}

MessageInfo D_800E5D7C[] = {
    { 0x800, D_800E4FC8 },
    { 0x900, D_800E4FE8 },
    { 0xA00, D_800E5008 },
    { 0xB00, D_800E5024 },
    { 0xD00, D_800E5044 },
    { 0xE00, D_800E5068 },
    { 0xFF, NULL },
};
const char** D_800E5DB4 = D_800E5430;
const char** D_800E5DB8 = D_800E50E4;
const char** D_800E5DBC = D_800E510C;
const char** D_800E5DC0 = (const char**)0x800DE144; /* in another overlay */
const char** D_800E5DC4 = (const char**)0x800E1278; /* in another overlay */
const char** D_800E5DC8 = D_800E514C;
const char** D_800E5DCC = D_800E5500;
const char** D_800E5DD0 = D_800E5524;

s32 func_800DFC2C(void)
{
    static const ScriptArea areas[7] = {
        { 0, 0, 0, 24, 0 },
        { 1, 1, 1, 21, 0 },
        { 2, 2, 2, 18, 0 },
        { 3, 3, 3, 15, 0 },
        { 4, 4, 4, 12, 0 },
        { 5, 5, 5, 9, 0 },
        { 6, 6, 6, 6, 0 },
    };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        if (IsArea025())
        {
            D_800CA2E4->func_8006B218(18, 39, 59, -1);
        }
        else if (D_800CA2E4->func_80064424() == 1)
        {
            D_800CA2E4->func_8006B218(18, 39, 80, -1);
        }
        else if (D_800CA2E4->func_80064424() == 3)
        {
            D_800CA2E4->func_8006B218(18, 39, 58, -1);
        }
        else if (D_800CA2E4->func_80064424() == 4)
        {
            D_800CA2E4->func_8006B218(18, 39, 61, -1);
        }
        else if (D_800CA2E4->func_80064424() == 6)
        {
            D_800CA2E4->func_8006B218(18, 39, 73, -1);
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            D_800CA2E4->func_8006B23C(11, 14, 23, 24, 26, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(11, 17, 15, 24, 26, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x0B000004;
        D_800CA2E4->unk180 = 0x0B0000C4;
        D_800CA2E4->func_80067208(0x110000, 0);
        D_800CA2E4->func_800664DC(0x110000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 7, 60, 12, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 6, 60, 14, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 13, 60, 20, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 18, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 24, 60, 25, 60);
        D_800CA2E4->func_80066FFC(&areas[5], 1, 60, 29, 60);
        D_800CA2E4->func_80066FFC(&areas[6], 14, 60, 27, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065F18(0xFF180000, 0, 0);
        D_800CA2E4->func_80065F18(0xFF180001, 0, 0);
        D_800CA2E4->func_80065F18(0xFF180400, 0, FLAG(2));
        D_800CA2E4->func_80065F18(0xFF180401, 0, FLAG(0));
        D_800CA2E4->func_80065F18(0xFF181400, 0, 0);
        D_800CA2E4->func_80065F18(0xFF181401, 0, 0);
        D_800CA2E4->func_80065F18(0xFF181500, 0, FLAG(1));
        s32 level = D_800CA2E4->func_80064424();
        if (level >= 0)
        {
            if (level < 4)
            {
                D_800CA2E4->func_80065F18(0xFF181100, 0, 0);
                D_800CA2E4->func_80065F18(0xFF181101, 0, FLAG(3));
                D_800CA2E4->func_80065F18(0xFF181102, 0, 0);
                D_800CA2E4->func_80065F18(0xFF181103, 0, 0);
            }
        }
        if (D_800CA2E4->func_800643C8() < 16)
        {
            D_800CA2E4->func_80065F18(0xFF181104, 0, 0);
            D_800CA2E4->func_80065F18(0xFF181106, 0, 0);
            D_800CA2E4->func_80065F18(0xFF181105, 0, 0);
        }
        else
        {
            D_800CA2E4->func_80065F18(0xFF181108, 0, 0);
            D_800CA2E4->func_80065F18(0xFF181109, 0, 0);
        }
        D_800CA2E4->func_80065F18(0xFF183400, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065C70(60, 0, FLAG(2));
        for (i = 0; i < 8; i++)
        {
            D_800CA2E4->func_80065C70(61 + i, 0, 0);
        }
        for (i = 0; i < 3; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E5D7C);
    func_800E25B8();

    SetStep(1);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (IsAttack())
            {
                D_800CA2E4->func_80065E7C(FLAG(0));
            }
            else
            {
                D_800CA2E4->func_80065ECC(FLAG(0));
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_80065E14(FLAG(2)))
            {
                if (D_800CA2E4->func_8006515C(6, 0))
                {
                    D_800CA2E4->func_80064050(192);
                    D_800CA2E4->func_800617B8(D_800E5DB4, -1);
                }
            }
        }
    }

    D_800CA2E4->step = -1;
    CheckDoor(3, 5, FLAG(2));
    if (IsStepMain())
    {
        if (GET_FLAG(1) == 0)
        {
            if (D_800CA2E4->func_800650BC(4, 0, 1))
            {
                if (D_800CA2E4->func_800617B8(D_800E5DB8, -1) == 0)
                {
                    SET_FLAG(6, 1);
                    D_800E5F24 = 0;
                    D_800CA2E4->func_8005FAD0(1, 150);
                    D_800CA2E4->func_80063B0C(150, 0, 3);
                }
            }
        }
        else if (D_800CA2E4->func_8006515C(4, 0))
        {
            D_800CA2E4->func_800617B8(D_800E5DBC, -1);
        }
        if (GET_FLAG(6) == 1)
        {
            if (D_800E5F24++ > 30)
            {
                SET_FLAG(1, 1);
                SET_FLAG(6, 0);
            }
        }
    }
    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F28(0, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E5DC0);
            if (D_800CA2E4->func_800675A0() == 5)
            {
                D_800CA2E4->func_800675E8(6);
                D_800CA2E4->unk394 = 4;
            }
            D_800CA2E4->func_80064CD0(21, 1, 0, 0, 0, 3, 0);
        }
        if (D_800CA2E4->func_80065E14(FLAG(0)) == 0)
        {
            if (D_800CA2E4->func_80064F28(1, 0))
            {
                D_800CA2E4->func_80064D8C(D_800E5DC4);
                D_800CA2E4->func_80064CD0(23, 0, 0, 0, 1, 3, 0);
            }
        }
        else if (D_800CA2E4->func_80064F28(7, 0) == 1)
        {
            D_800CA2E4->func_80065AD4(D_800E5DC8, 60);
        }
        if (D_800CA2E4->func_800650BC(2, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E5DCC);
            D_800CA2E4->func_80064CD0(10, 2, 0, 2, 2, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(3, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E5DD0);
            D_800CA2E4->func_80064CD0(10, 3, 0, 2, 3, 3, 0);
        }
    }
    return result;
}
