#include "gl_12/gl_12.h"
#include "gl_11/place.h"
#include "gl_13/place.h"

/* In gl_20/place.cpp; its header has names that this overlay uses too */
extern const char* D_800E0D50[];

MessageInfo D_800E16C8[] = {
    { 0x200, D_800E1130 },
    { 0x300, D_800E1184 },
    { 0x400, D_800E11D8 },
    { 0x500, D_800E121C },
    { 0xFF, NULL },
};

/* Names of the places behind the doors; three of them are in other overlays */
const char** D_800E16F0 = D_800E129C;
const char** D_800E16F4 = D_800E0D50;
const char** D_800E16F8 = D_800E0D50;
const char** D_800E16FC = D_800E0D50;
const char* const* D_800E1700 = D_800E1250;

MessageInfo D_800E1704[] = {
    { 0x800, D_800E0EFC },
    { 0x900, D_800E0F48 },
    { 0xA00, D_800E0F8C },
    { 0xB00, D_800E0FCC },
    { 0xFF, NULL },
};

const char* const* D_800E172C = D_800E0CC8;
const char* const* D_800E1730 = D_800E0CF0;
const char* const* D_800E1734 = D_800E100C;
const char* const* D_800E1738 = D_800E1054;
const char* const* D_800E173C = D_800E0D2C;
const char* const* D_800E1740 = D_800E0D58;
const char* const* D_800E1744 = D_800E0DB4;
const char* const* D_800E1748 = D_800E0D80;
const char* const* D_800E174C = D_800E1070;
const char* const* D_800E1750 = D_800E10B0;
const char** D_800E1754 = D_800E548C;
const char** D_800E1758 = D_800E407C;
const char* const* D_800E175C = D_800E10E0;
const char** D_800E1760 = D_800E12C4;

static Voice* D_800E1980;
static s8 D_800E1984;
static s16 D_800E1986;
static Voice* D_800E1988;
static s16 D_800E198C;

#define FLAG(n) D_800CA2E4->func_800647CC(n)

inline s32 IsShake1()
{
    return D_800CA2E4->func_800643C8() == 37 && D_800C5640->func_8001CD64(FLAG(5)) == 0 && IsAction(10);
}

inline s32 IsShake2()
{
    return D_800C5640->func_8001CD64(FLAG(5)) == 1 && D_800C5640->func_8001CD64(FLAG(7)) == 0 && IsAction(7);
}

inline s32 IsShake3() { return D_800C5640->func_8001CD64(FLAG(6)) == 0 && IsAction(3); }

s32 func_800DC258(void)
{
    static const ScriptArea areas[2] = {
        { 0, 0, 0, 6, 0 },
        { 1, 1, 1, 3, 0 },
    };
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        switch (D_800CA2E4->func_80064424())
        {
        case 0:
        case 1:
        case 2:
        case 4:
        case 6:
            D_800CA2E4->func_8006B218(18, 40, 60, -1);
            break;
        case 3:
            D_800CA2E4->func_8006B218(18, 40, 83, -1);
            break;
        case 5:
            D_800CA2E4->func_8006B218(18, 40, 84, -1);
            break;
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        D_800CA2E4->func_8006B23C(13, 24, 26, -1, -1, -1, -1, -1);
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x17000004;
        D_800CA2E4->unk180 = 0x16000004;
        D_800CA2E4->func_80067208(0x120000, 0);
        D_800CA2E4->func_800664DC(0x120000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 2, 90, 8, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 1, 90, 5, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        if (D_800CA2E4->func_800643C8() < 14)
        {
            D_800C5640->func_8001CB1C(FLAG(1), 0);
            D_800C5640->func_8001CC90(FLAG(1), 1);
            D_800C5640->func_8001CC90(FLAG(2), 2);
        }
        else if (D_800CA2E4->func_800643C8() < 16)
        {
            D_800C5640->func_8001CB1C(FLAG(1), 0);
            D_800C5640->func_8001CB1C(FLAG(1), 1);
            D_800C5640->func_8001CB1C(FLAG(2), 2);
        }
        else
        {
            D_800C5640->func_8001CC90(FLAG(1), 0);
            D_800C5640->func_8001CB1C(FLAG(1), 1);
            D_800C5640->func_8001CC90(FLAG(2), 2);
        }
        s32 last = D_800CA2E4->func_80064424() == 6;
        D_800CA2E4->func_800672E8(last, 0, FLAG(2));
    }
    SetStep(-1);
    if (IsStepStart())
    {
        for (s32 i = 0; i < 2; i++)
        {
            D_800CA2E4->func_80065F18(i + 0xFF291600, 0, FLAG(1));
            D_800CA2E4->func_80065F18(i + 0xFF291700, 0, FLAG(1));
        }
        D_800CA2E4->func_80065F18(0xFF293400, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        for (s32 i = 0; i < 3; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E16C8);
    func_800DFEE0();

    SetStep(3);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (IsShake1())
            {
                D_800CA2E4->func_8005FAD0(1, 120);
                D_800CA2E4->func_80063B0C(120, 0, 3);
                D_800C8978->func_80040210(1);
                D_800C5640->func_8001CE18(FLAG(5), 1);
                D_800CA2E4->func_80064050(0x25A);
                D_800CA2E4->func_8006697C(0, 120, 0x1000, 64);
            }
        }
        if (IsStepMain())
        {
            if (IsShake2())
            {
                D_800CA2E4->func_80061954(46, 4, 1);
                D_800C5640->func_8001CE18(FLAG(7), 1);
            }
        }
    }

    SetStep(4);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_800643C8() == 42)
            {
                D_800CA2E4->func_8006A574();
            }
        }
    }

    SetStep(5);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (IsShake3())
            {
                D_800CA2E4->func_8005FAD0(1, 120);
                D_800CA2E4->func_80063B0C(120, 0, 3);
                D_800C8978->func_80040210(1);
                D_800C5640->func_8001CE18(FLAG(6), 1);
                D_800CA2E4->func_80064050(0x25B);
                D_800CA2E4->func_8006697C(0, 120, 0x1000, 64);
            }
        }
    }

    SetStep(6);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_800643C8() == 50)
            {
                D_800CA2E4->func_8006A574();
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(1, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E16F0);
            D_800CA2E4->func_80064CD0(23, 2, 0, 5, 1, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(0, 0, 1))
        {
            if (D_800C5640->func_8001CD64(0x6A6) == 0)
            {
                if (D_800CA2E4->func_800643C8() == 37)
                {
                    D_800CA2E4->func_80064D8C(D_800E16F4);
                    D_800CA2E4->func_80064CD0(30, 1, 8, 4, 0, 3, 0);
                }
                else if (D_800CA2E4->func_800643C8() == 44)
                {
                    D_800CA2E4->func_80064D8C(D_800E16F8);
                    D_800CA2E4->func_8006A5A0();
                    if (D_800CA2E4->func_800675A0() == 21)
                    {
                        if (D_800C5640->func_8001CB9C(0x698, 2))
                        {
                            D_800CA2E4->func_800675E8(22);
                            D_800CA2E4->unk394 = 10;
                        }
                        else
                        {
                            D_800CA2E4->func_800675E8(14);
                            D_800CA2E4->unk394 = 11;
                        }
                    }
                    else
                    {
                        if (D_800C5640->func_8001CB9C(0x698, 2))
                        {
                            D_800CA2E4->func_800675E8(14);
                            D_800CA2E4->unk394 = 11;
                        }
                        else
                        {
                            D_800CA2E4->func_800675E8(15);
                            D_800CA2E4->unk394 = 12;
                        }
                    }
                    D_800CA2E4->func_80064CD0(32, 1, 8, 4, 0, 3, 0);
                }
                else
                {
                    D_800CA2E4->func_80064D8C(D_800E16FC);
                    D_800CA2E4->func_80064CD0(D_800CA2E4->func_8006BC58(), 1, 8, 4, 0, 3, 0);
                }
            }
            else
            {
                D_800CA2E4->func_800617B8(D_800E1700, -1);
            }
        }
    }
    return result;
}

inline s32 IsAfterExplosion()
{
    return D_800CA2E4->func_800643C8() == 16 && D_800C5640->func_8001CD64(FLAG(1)) == 3;
}

inline s32 IsItemThere()
{
    return D_800C5640->func_8001CD64(FLAG(11)) == 0 && D_800CA2E4->func_800643C8() >= 15;
}

inline s32 IsInfirmary() { return D_800CA2E4->func_800643C8() >= 20 && D_800CA2E4->func_800643C8() < 22; }

s32 func_800DCDF0(void)
{
    static const ScriptArea areas[11] = {
        { 0, 0, 0, 33, 0 },
        { 1, 1, 1, 27, 0 },
        { 2, 2, 2, 21, 0 },
        { 3, 3, 3, 15, 0 },
        { 4, 4, 4, 9, 0 },
        { 5, 5, 5, 6, 0 },
        { 6, 6, 6, 3, 0 },
        { 0, 0, 0, 30, 0 },
        { 1, 1, 1, 24, 0 },
        { 2, 2, 2, 18, 0 },
        { 3, 3, 3, 12, 0 },
    };
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        switch (D_800CA2E4->func_80064424())
        {
        case 0:
        case 2:
            D_800CA2E4->func_8006B218(18, 41, 58, -1);
            break;
        case 1:
            D_800CA2E4->func_8006B218(18, 41, 80, -1);
            break;
        case 3:
            D_800CA2E4->func_8006B218(18, 41, 12, -1);
            break;
        case 4:
        case 5:
        case 6:
            D_800CA2E4->func_8006B218(18, 41, 79, -1);
            break;
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            if (D_800CA2E4->func_80064424() == 1)
            {
                if (D_800CA2E4->func_800643C8() >= 20)
                {
                    D_800CA2E4->func_8006B23C(1, 7, 6, -1, -1, -1, -1, -1);
                }
                else
                {
                    D_800CA2E4->func_8006B23C(7, 16, 24, 26, -1, -1, -1, -1);
                }
            }
            else
            {
                D_800CA2E4->func_8006B23C(16, 24, 26, -1, -1, -1, -1, -1);
            }
        }
        else
        {
            D_800CA2E4->func_8006B23C(19, 16, 24, 26, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x17000004;
        D_800CA2E4->unk180 = 0x17000084;
        D_800CA2E4->func_80067208(0x130000, 0);
        D_800CA2E4->func_800664DC(0x130000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[4], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[5], 39, 45, 60, 45);
        D_800CA2E4->func_80066FFC(&areas[6], 41, 60, 46, 60);
        if (D_800C5640->func_8001CD64(FLAG(1)) < 3)
        {
            D_800CA2E4->func_80066FFC(&areas[0], 1, 60, 17, 60);
            D_800CA2E4->func_80066FFC(&areas[1], 17, 60, 32, 60);
            D_800CA2E4->func_80066FFC(&areas[2], 17, 60, 32, 60);
            D_800CA2E4->func_80066FFC(&areas[3], 3, 60, 33, 60);
        }
        else
        {
            D_800CA2E4->func_80066FFC(&areas[7], 1, 60, 17, 60);
            D_800CA2E4->func_80066FFC(&areas[8], 17, 60, 32, 60);
            D_800CA2E4->func_80066FFC(&areas[9], 17, 60, 32, 60);
            D_800CA2E4->func_80066FFC(&areas[10], 3, 60, 33, 60);
        }
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800C5640->func_8001CE18(FLAG(12), 0);
        s32 last = D_800CA2E4->func_80064424() == 6;
        D_800CA2E4->func_800672E8(last, 0, FLAG(12));
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065F18(0xFF190400, 0, 0);
        D_800CA2E4->func_80065F18(0xFF190401, 0, FLAG(5));
        D_800CA2E4->func_80065ECC(FLAG(14));
        D_800CA2E4->func_80065F18(0xFF190000, 0, FLAG(14));
        D_800CA2E4->func_80065ECC(FLAG(3));
        if (D_800C5640->func_8001CD64(FLAG(1)) < 3)
        {
            D_800CA2E4->func_80065ECC(FLAG(2));
        }
        else
        {
            D_800CA2E4->func_80065E7C(FLAG(2));
        }
        if (D_800C5640->func_8001CD64(FLAG(1)) < 3)
        {
            D_800CA2E4->func_80065ECC(FLAG(6));
        }
        else if (D_800CA2E4->func_800643C8() >= 18)
        {
            D_800CA2E4->func_80065ECC(FLAG(6));
        }
        else
        {
            D_800CA2E4->func_80065E7C(FLAG(6));
        }
        D_800CA2E4->func_80065F18(0xFF190001, 0, FLAG(3));
        D_800CA2E4->func_80065F18(0xFF190002, 0, FLAG(2));
        D_800CA2E4->func_80065F18(0xFF190003, 0, FLAG(6));
        D_800CA2E4->func_80065F18(0xFF192F13, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065C70(56, 0, 0);
        D_800CA2E4->func_80065C70(57, 0, FLAG(7));
        D_800CA2E4->func_80065C70(58, 0, FLAG(7));
        if (D_800CA2E4->func_800643C8() < 16)
        {
            D_800CA2E4->func_80065C70(55, 0, FLAG(7));
            D_800CA2E4->func_80065C70(59, 0, FLAG(7));
        }
        if (D_800C5640->func_8001CD64(FLAG(1)) < 3)
        {
            D_800C5640->func_8001CE18(FLAG(9), 0);
            D_800C5640->func_8001CE18(FLAG(10), 1);
        }
        else
        {
            D_800C5640->func_8001CE18(FLAG(9), 1);
            D_800C5640->func_8001CE18(FLAG(10), 0);
        }
        D_800CA2E4->func_80065CD4(0, 0, 0);
        D_800CA2E4->func_80065CD4(1, 0, 0);
        D_800CA2E4->func_80065CD4(2, 0, FLAG(9));
        D_800CA2E4->func_80065CD4(3, 0, FLAG(9));
        D_800CA2E4->func_80065CD4(4, 0, FLAG(10));
        for (s32 i = 0; i < 3; i++)
        {
            D_800CA2E4->func_80065CD4(i + 5, 0, 0);
        }
    }
    func_8009E6A0(D_800E1704);
    func_800DF3FC();

    SetStep(1);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800E1980 = new Voice;
            if (IsAfterExplosion())
            {
                D_800CA2E4->func_80065F18(0xFFFF0A00, 0, 0);
                D_800CA2E4->func_80063FF8(196, D_800E1980);
            }
        }
        if (IsEnd())
        {
            Voice* voice = D_800E1980;
            if (voice != NULL)
            {
                voice->~Voice();
                free3(voice);
            }
        }
        if (D_800CA2E4->func_800643C8() < 20)
        {
            if (IsStepStart())
            {
                if (D_800CA2E4->func_800643C8() == 16)
                {
                    D_800CA2E4->func_8006622C(4, D_800E1730, 0, 0, 0);
                }
                else
                {
                    D_800CA2E4->func_8006622C(4, D_800E172C, 0, 0, 0);
                }
            }
            if (IsStepMain())
            {
                if (D_800CA2E4->func_800643C8() == 14 && D_800CA2E4->unk75 == 4)
                {
                    D_800C5640->func_8001CC90(FLAG(14), 5);
                    D_800CA2E4->func_80061954(28, 2, 0);
                    D_800CA2E4->func_80062E08(0, 16, 0x800);
                    D_800CA2E4->func_800643F4(15);
                }
            }
            if (IsStepStart())
            {
                D_800E1984 = 0;
            }
            if (IsStepMain())
            {
                if (IsItemThere())
                {
                    if (D_800E1984 == 0)
                    {
                        Vec3 pos;

                        pos.Set(0x300, -0x1D0, 0x13D0);
                        D_800CA2E4->func_80066038(27, 1, &pos, 0, FLAG(11), 4);
                        D_800E1984 = 1;
                    }
                    else if (D_800CA2E4->func_8006515C(12, 0))
                    {
                        if (D_800CA2E4->func_800653E8(27, 1, 0))
                        {
                            D_800C5640->func_8001CE18(FLAG(11), 1);
                        }
                    }
                }
            }
            if (IsStepMain())
            {
                if (D_800CA2E4->func_80064EF0(3, 0, 1))
                {
                    s32 timer = D_800C5640->func_8001CD64(FLAG(1));

                    if (timer == 0)
                    {
                        D_800CA2E4->func_80067688(27, -1, -1, -1);
                        if (D_800CA2E4->func_80064AE0() == 27)
                        {
                            if (D_800CA2E4->func_80061F14(8, 0, 0) == 1)
                            {
                                D_800C5640->func_8001CE18(FLAG(1), 2);
                                D_800CA2E4->func_80066F7C(33, 0);
                                D_800CA2E4->func_80066F7C(27, 0);
                                D_800CA2E4->func_80066F7C(21, 0);
                                D_800CA2E4->func_80066F7C(15, 0);
                                D_800CA2E4->func_80066FFC(&areas[7], 1, 60, 17, 60);
                                D_800CA2E4->func_80066FFC(&areas[8], 17, 60, 32, 60);
                                D_800CA2E4->func_80066FFC(&areas[9], 17, 60, 32, 60);
                                D_800CA2E4->func_80066FFC(&areas[10], 3, 60, 33, 60);
                            }
                            else
                            {
                                D_800C5640->func_8001CE18(FLAG(1), 1);
                            }
                        }
                        else if (D_800CA2E4->func_80062204())
                        {
                            D_800CA2E4->func_800617B8(D_800E1734, -1);
                        }
                    }
                    else if (timer == 1)
                    {
                        if (D_800CA2E4->func_80062204())
                        {
                            if (D_800CA2E4->func_80061F14(8, 1, 0) == 1)
                            {
                                D_800C5640->func_8001CE18(FLAG(1), 2);
                                D_800CA2E4->func_80066F7C(33, 0);
                                D_800CA2E4->func_80066F7C(27, 0);
                                D_800CA2E4->func_80066F7C(21, 0);
                                D_800CA2E4->func_80066F7C(15, 0);
                                D_800CA2E4->func_80066FFC(&areas[7], 1, 60, 17, 60);
                                D_800CA2E4->func_80066FFC(&areas[8], 17, 60, 32, 60);
                                D_800CA2E4->func_80066FFC(&areas[9], 17, 60, 32, 60);
                                D_800CA2E4->func_80066FFC(&areas[10], 3, 60, 33, 60);
                            }
                        }
                    }
                    else if (timer == 2)
                    {
                        if (D_800CA2E4->func_80062204())
                        {
                            D_800CA2E4->func_800617B8(D_800E1738, -1);
                        }
                    }
                }
            }
            if (IsStepStart())
            {
                D_800E1986 = 300;
            }
            if (IsStepMain())
            {
            }
            if (IsStepMain())
            {
                if (D_800C5640->func_8001CD64(FLAG(1)) == 2)
                {
                    if (D_800E1986-- <= 0)
                    {
                        D_800C8978->func_80040210(0);
                        D_800CA2E4->func_80063E08((Voice*)D_800C8000->func_80036E4C(0));
                        D_800CA2E4->func_8006697C(2, 300, 0x1000, 64);
                        Vec3 pos;
                        pos.Set(0, 0, 0);
                        D_800CA2E4->func_80065BCC(27, 0, &pos, 0, 0, 0);
                        Vec3 playerPos = *(Vec3*)&D_800CA2E4->unk260->pos.x;
                        func_800787B8(&D_800CA2E4->unk260->collider.unk30, 53, Vec3(playerPos), 0, -1, 0, 0x100);
                        D_800C5640->func_8001CC90(FLAG(2), 1);
                        D_800C5640->func_8001CC90(FLAG(3), 1);
                        D_800C5640->func_8001CC90(FLAG(6), 1);
                        D_800CA2E4->func_80065E7C(FLAG(2));
                        D_800CA2E4->func_80065E7C(FLAG(6));
                        D_800C5640->func_8001CE18(FLAG(7), 1);
                        D_800C5640->func_8001CE18(FLAG(1), 3);
                    }
                    else if (D_800CA2E4->unk75 == 2)
                    {
                        D_800CA2E4->func_8006A574();
                        D_800C8978->func_80040210(5);
                        D_800CA2E4->func_80063E08((Voice*)D_800C8000->func_80036E4C(0));
                        D_800CA2E4->func_8006697C(2, 90, 0x1000, 64);
                        D_800CA2E4->func_80065F18(0xFFFF0A00, 0, 0);
                        D_800CA2E4->func_8005FAD0(1, -1);
                        D_800C5640->func_8001CC90(FLAG(2), 1);
                        D_800C5640->func_8001CC90(FLAG(3), 1);
                        D_800C5640->func_8001CC90(FLAG(6), 1);
                        D_800CA2E4->func_80065E7C(FLAG(2));
                        D_800CA2E4->func_80065E7C(FLAG(6));
                        D_800C5640->func_8001CE18(FLAG(7), 1);
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647BC(1), 1);
                        D_800C5640->func_8001CE18(FLAG(9), 1);
                        D_800C5640->func_8001CE18(FLAG(10), 0);
                        D_800CA2E4->func_80062E08(0, 38, 0xC00);
                        D_800CA2E4->func_80063B5C(28, 0);
                        D_800CA2E4->func_800661B4(4, D_800E1730);
                        D_800C5640->func_8001CE18(FLAG(1), 3);
                        D_800C5640->func_8001CC90(FLAG(12), 1);
                    }
                }
            }
            if (IsStepStart())
            {
                D_800E1988 = new Voice;
                D_800E198C = 60;
                D_800CA2E4->func_8006413C(14);
            }
            if (IsEnd())
            {
                Voice* voice = D_800E1988;
                if (voice != NULL)
                {
                    voice->~Voice();
                    free3(voice);
                }
                D_800CA2E4->func_8006413C(8);
            }
            if (IsStepMain())
            {
                if (D_800CA2E4->func_800643C8() == 15)
                {
                    if (D_800C5640->func_8001CD64(FLAG(1)) == 3)
                    {
                        if (D_800E198C != 0)
                        {
                            D_800E198C--;
                        }
                        if (IsAction(28))
                        {
                            D_800CA2E4->func_80063FF8(196, D_800E1988);
                            D_800CA2E4->func_80065960();
                            D_800CA2E4->func_800643F4(16);
                        }
                    }
                }
            }
        }
        else
        {
            if (IsStepStart())
            {
                if (IsInfirmary())
                {
                    D_800CA2E4->func_8006622C(0, D_800E173C, 0, 0, 0);
                    D_800CA2E4->func_8006622C(1, D_800E1740, 0, 0, 0);
                    if (D_800C5640->func_8001CD64(FLAG(0)) == 1)
                    {
                        D_800CA2E4->func_8006622C(3, D_800E1748, 0, D_800CA2E4->func_800647E4(30), 0);
                    }
                    else
                    {
                        D_800CA2E4->func_8006622C(2, D_800E1744, 0, D_800CA2E4->func_800647E4(31), 0);
                    }
                }
            }
            if (IsStepMain())
            {
                if (D_800CA2E4->func_800643C8() == 20)
                {
                    if (D_800C5640->func_8001CD64(FLAG(0)) == 0)
                    {
                        D_800CA2E4->func_80061954(31, 7, 0);
                        if (D_800CA2E4->func_800653E8(13, 1, 1))
                        {
                            D_800C5640->func_8001CE18(FLAG(0), 2);
                            D_800CA2E4->func_800643F4(21);
                        }
                        else
                        {
                            D_800CA2E4->func_800661D8(D_800CA2E4->func_800647E4(31));
                            D_800CA2E4->func_8006622C(3, D_800E1748, 0, D_800CA2E4->func_800647E4(30), 0);
                            D_800C5640->func_8001CE18(FLAG(0), 1);
                        }
                    }
                    if (D_800C5640->func_8001CD64(FLAG(0)) == 1)
                    {
                        if (D_800CA2E4->func_80066194(3) != -1)
                        {
                            D_800CA2E4->func_80066174(3);
                            if (D_800CA2E4->func_800653E8(13, 1, 1))
                            {
                                D_800CA2E4->func_800661D8(D_800CA2E4->func_800647E4(30));
                                D_800CA2E4->func_8006622C(2, D_800E1744, 0, 0, 0);
                                D_800C5640->func_8001CE18(FLAG(0), 2);
                                D_800CA2E4->func_800643F4(21);
                            }
                        }
                    }
                }
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(13, 0, 1))
        {
            D_800CA2E4->func_80065280(14);
        }
    }
    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_8006515C(6, 0))
        {
            if (D_800CA2E4->func_80065E14(FLAG(6)))
            {
                D_800CA2E4->func_80064050(192);
                D_800CA2E4->func_800617B8(D_800E174C, -1);
            }
        }
        if (D_800C5640->func_8001CD64(FLAG(2)) == 2)
        {
            if (D_800CA2E4->func_80064F28(7, 0) == 1)
            {
                D_800CA2E4->func_80065AD4(D_800E1750, 60);
            }
        }
    }
    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F28(0, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E1754);
            D_800CA2E4->func_80064CD0(11, 1, 0, 0, 0, 3, 0);
        }
        if (D_800CA2E4->func_80065E14(FLAG(5)) == 0)
        {
            if (D_800CA2E4->func_80064F28(1, 0) == 1)
            {
                D_800CA2E4->func_80064D8C(D_800E1758);
                D_800CA2E4->func_80064CD0(5, 0, 0, 0, 1, 3, 0);
            }
        }
        else if (D_800CA2E4->func_8006515C(5, 0))
        {
            D_800CA2E4->func_80064050(192);
            D_800CA2E4->func_800617B8(D_800E175C, -1);
        }
        if (D_800CA2E4->func_800650BC(2, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E1760);
            D_800CA2E4->func_80064CD0(22, 1, 0, 4, 2, 3, 0);
        }
    }
    return result;
}
