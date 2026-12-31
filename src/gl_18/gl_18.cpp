#include "gl_18/gl_18.h"

MessageInfo D_800E6E20[] = {
    { 0x300, D_800E672C },
    { 0x400, D_800E6770 },
    { 0x500, D_800E6794 },
    { 0xFF, NULL },
};
const char** D_800E6E40 = D_800E67D4;
const char** D_800E6E44 = (const char**)0x800E0D20; /* in another overlay */
const char** D_800E6E48 = (const char**)0x800E0D20; /* in another overlay */
const char** D_800E6E4C = D_800E6810;
const char** D_800E6E50 = D_800E6ADC;
const char** D_800E6E54 = D_800E682C;
const char** D_800E6E58 = D_800E6AB0;
const char** D_800E6E5C = D_800E682C;
const char** D_800E6E60 = D_800E6B2C;

MessageInfo D_800E6E64[] = {
    { 0x400, D_800E6868 },
    { 0x600, D_800E68A8 },
    { 0x500, D_800E68E8 },
    { 0x700, D_800E6928 },
    { 0x800, D_800E694C },
    { 0xFF, NULL },
};
const char** D_800E6E94 = D_800E6B04;
const char** D_800E6E98 = D_800E6B80;

MessageInfo D_800E6E9C[] = {
    { 0x100, D_800E6988 },
    { 0x200, D_800E69C8 },
    { 0x300, D_800E6A08 },
    { 0x700, D_800E6A48 },
    { 0x500, D_800E6A88 },
    { 0xFF, NULL },
};
const char** D_800E6ECC = D_800E6B54;

static s16 D_800E7090; /* time after the train was aligned */
static s8 D_800E7092; /* the boss is dead */

#define FLAG(n) D_800CA2E4->func_800647CC(n)
#define GET_FLAG(n) D_800C5640->func_8001CD64(FLAG(n))
#define SET_FLAG(n, value) D_800C5640->func_8001CE18(FLAG(n), value)

/* Flags of the whole train */
#define TRAIN_FLAG(n) D_800CA2E4->func_800647BC(n)

/* An item that is not placed if it was taken before */
#define PLACE_ITEM(type, from, flag) \
    { \
        Vec3 p; \
        p.x = from.x; \
        p.y = from.y; \
        p.z = from.z; \
        D_800CA2E4->func_80066038(type, 1, &p, 0, flag, 4); \
    }

#define PLACE_ITEM_ROT(type, from, rx, ry, rz, flag) \
    { \
        Vec3 p; \
        SVec rot; \
        p.x = from.x; \
        p.y = from.y; \
        p.z = from.z; \
        rot.vx = rx; \
        rot.vy = ry; \
        rot.vz = rz; \
        D_800CA2E4->func_800660DC(type, 1, &p, &rot, 0, flag, 4); \
    }

struct ShortVec3
{
    s16 x;
    s16 y;
    s16 z;
};

inline void DebugPrint(s32 level, const char* format, ...);

inline void CheckDoor(s32 a, s32 b, s32 flag)
{
    if (IsStepMain())
    {
        func_8009E758(a, b, flag);
    }
}

inline s32 IsFrontClosed() { return D_800CA2E4->func_8006515C(2, 0) == 1 && D_800CA2E4->func_80065E14(FLAG(1)) != 0; }
inline s32 IsRearClosed() { return D_800CA2E4->func_8006515C(4, 0) == 1 && D_800CA2E4->func_80065E14(FLAG(2)) != 0; }
inline s32 IsAtContainers() { return IsAction(4) || IsAction(18); }
inline s32 IsItemThere(s32 flag)
{
    return D_800C5640->func_8001CD64(flag) == 0 && D_800C5640->func_8001CB9C(0x698, 0) != 0;
}

s32 func_800DC658(void)
{
    static const ScriptArea areas[1] = {
        { 0, 0, 0, 3, 0 },
    };
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        D_800CA2E4->func_8006B218(19, 52, -1, -1);
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        D_800CA2E4->func_8006B23C(-1, -1, -1, -1, -1, -1, -1, -1);
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x10000004;
        D_800CA2E4->unk180 = 0x10000024;
        D_800CA2E4->func_80067208(0x200000, 0);
        D_800CA2E4->func_800664DC(0x200000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], -1, 60, -1, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065F18(0xFF310000, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065C70(100, 0, FLAG(0));
        D_800CA2E4->func_80065CD4(0, 0, 0);
    }
    func_8009E6A0(D_800E6E20);
    func_800E4B3C();

    SetStep(2);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800E7090 = 0;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 28)
            {
                if (D_800E7090 >= 30)
                {
                    D_800CA2E4->func_800643F4(29);
                    D_800C5640->func_8001CE18(TRAIN_FLAG(5), 1);
                }
                D_800E7090++;
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800650BC(2, 0, 1))
            {
                if (GET_FLAG(0) == 1)
                {
                    D_800CA2E4->func_800617B8(D_800E6E40, -1);
                }
                else
                {
                    s32 answer = D_800CA2E4->func_80061F14(26, 0, 2);

                    if (answer == 0 || answer == -3)
                    {
                        D_800CA2E4->func_80065358(60, 0);
                        D_800CA2E4->func_80061954(18, -1, 1);
                        D_800CA2E4->func_800643F4(54);
                        D_800CA2E4->unk30 = 5;
                    }
                    else if (answer == 1)
                    {
                        D_800CA2E4->func_8006A5A0();
                        D_800CA2E4->func_8006A108(9, 0);
                        SET_FLAG(0, 1);
                    }
                    else if (answer == 2)
                    {
                        SET_FLAG(0, 2);
                    }
                    else if (answer == 3)
                    {
                        SET_FLAG(0, 3);
                    }
                }
            }
        }
    }
    D_800CA2E4->step = -1;
    {
        s32 flag = FLAG(2);
        Vec3 pos = { 712, -500, -3192 };

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(112, pos, flag);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006501C(6, 0))
                {
                    if (D_800CA2E4->func_800653E8(112, 1, 0))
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
        if (D_800CA2E4->func_800650BC(0, 0, 1))
        {
            if (GET_FLAG(0) == 1)
            {
                D_800C5640->func_8001CE18(TRAIN_FLAG(6), 1);
                D_800CA2E4->func_80065358(60, 60);
                D_800CA2E4->func_80065334(37, 1);
                if (D_800CA2E4->func_800643C8() == 29)
                {
                    D_800CA2E4->func_800643F4(30);
                    if (D_800CA2E4->func_800675A0() == 19)
                    {
                        D_800CA2E4->func_800675E8(20);
                        D_800CA2E4->unk394 = 8;
                    }
                    else
                    {
                        D_800CA2E4->func_800675E8(12);
                        D_800CA2E4->unk394 = 9;
                    }
                    D_800CA2E4->func_80064D8C(D_800E6E44);
                    D_800CA2E4->func_80064C1C(29, 0, 3);
                }
                else
                {
                    D_800CA2E4->func_80064D8C(D_800E6E48);
                    D_800CA2E4->func_80064C1C(D_800CA2E4->func_8006BC58(), 0, 3);
                }
            }
            else if (GET_FLAG(0) == 2)
            {
                D_800C5640->func_8001CE18(TRAIN_FLAG(6), 1);
                D_800CA2E4->func_80061954(38, -1, 1);
                D_800CA2E4->unk30 = 5;
            }
            else if (GET_FLAG(0) == 3)
            {
                D_800C5640->func_8001CE18(TRAIN_FLAG(6), 1);
                D_800CA2E4->func_80061954(38, -1, 1);
                D_800CA2E4->unk30 = 5;
            }
            else
            {
                D_800CA2E4->func_800617B8(D_800E6E4C, -1);
            }
        }
        if (D_800CA2E4->func_80064F28(1, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E6E50);
            D_800CA2E4->func_80064CD0(17, 0, 0, 0, 1, 3, 0);
        }
    }
    return result;
}

s32 func_800DCF50(void)
{
    static const ScriptArea areas[5] = {
        { 0, 0, 0, 3, 0 },
        { 1, 1, 1, 6, 0 },
        { 2, 2, 2, 9, 0 },
        { 3, 3, 3, 12, 0 },
        { 4, 4, 4, 15, 0 },
    };
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        if (D_800C5640->func_8001CD64(TRAIN_FLAG(5)) != 0)
        {
            D_800CA2E4->func_8006B218(19, 64, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B218(19, 68, -1, -1);
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        D_800CA2E4->func_8006B23C(20, 26, -1, -1, -1, -1, -1, -1);
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x11000004;
        D_800CA2E4->unk180 = 0x11000024;
        D_800CA2E4->func_80067208(0x210000, 0);
        D_800CA2E4->func_800664DC(0x210000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 33, 60, 17, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 23, 60, 25, 60);
        D_800CA2E4->func_80066FFC(&areas[3], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 34, 60, 18, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065F18(0xFF320000, 0, FLAG(1));
        D_800CA2E4->func_80065ECC(FLAG(2));
        D_800CA2E4->func_80065F18(0xFF320001, 0, FLAG(2));
        D_800CA2E4->func_80065F18(0xFF322100, 0, FLAG(8));
        D_800CA2E4->func_80065F18(0xFF322101, 0, FLAG(9));
        D_800CA2E4->func_80065F18(0xFF321100, 0, FLAG(6));
        D_800CA2E4->func_80065F18(0xFF321101, 0, FLAG(7));
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065C70(112, 0, FLAG(1));
        D_800CA2E4->func_80065CD4(0, 0, 0);
    }
    func_800E4BEC();

    SetStep(2);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800E7092 = 0;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 27)
            {
                if (D_800E7092 == 0)
                {
                    if (D_800CA2E4->unk76 == 3)
                    {
                        if (D_800CA2E4->func_8006393C(0, 1, 1))
                        {
                            D_800CA2E4->func_80063A48(0, 0);
                            D_800CA2E4->func_8006A574();
                            ShortVec3 pos = { 0, -512, 1536 };
                            D_800CA2E4->func_80066A9C(pos.x, pos.y, pos.z, 0, 45, 90);
                            D_800CA2E4->func_80066BD0(4, -1);
                            D_800CA2E4->func_8005FAD0(1, 90);
                            D_800CA2E4->func_80063B0C(90, 0, 3);
                            D_800CA2E4->func_80065E7C(FLAG(2));
                            D_800E7092 = 1;
                        }
                        D_800C5640->func_8001CE18(0x6A6, 1);
                    }
                }
                else
                {
                    if (D_800C5640->func_8001CD64(TRAIN_FLAG(13)) == 0)
                    {
                        if (D_800CA2E4->func_800638D4(0) > 0)
                        {
                            D_800CA2E4->func_80065ECC(FLAG(2));
                            D_800C5640->func_8001CE18(TRAIN_FLAG(13), 1);
                            D_800C5640->func_8001CE18(0x6A6, 0);
                            D_800CA2E4->func_8006A5A0();
                            D_800CA2E4->func_8006A108(2, 0);
                            D_800CA2E4->func_800643F4(28);
                        }
                    }
                }
            }
        }
        CheckDoor(5, 3, FLAG(1));
    }
    SetStep(-1);
    if (IsStepMain())
    {
        DebugPrint(0x10, "mem %d\n", GET_FLAG(1));
        if (IsFrontClosed())
        {
            D_800CA2E4->func_80064050(192);
            D_800CA2E4->func_800617B8(D_800E6E54, -1);
        }
        if (D_800CA2E4->func_80064F28(0, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E6E58);
            D_800CA2E4->func_80064CD0(16, 1, 0, 0, 0, 3, 0);
        }
        if (IsRearClosed())
        {
            D_800CA2E4->func_80064050(192);
            D_800CA2E4->func_800617B8(D_800E6E5C, -1);
        }
        if (D_800CA2E4->func_80064F28(1, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E6E60);
            D_800CA2E4->func_80064CD0(18, 0, 0, 0, 1, 3, 0);
        }
    }
    return result;
}

s32 func_800DD7C8(void)
{
    static const ScriptArea areas[5] = {
        { 0, 0, 0, 3, 0 },
        { 1, 1, 1, 6, 0 },
        { 2, 2, 2, 9, 0 },
        { 3, 3, 3, 12, 0 },
        { 4, 4, 4, 15, 0 },
    };
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        D_800CA2E4->func_8006B218(19, 64, 75, -1);
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        D_800CA2E4->func_8006B23C(11, 23, 26, -1, -1, -1, -1, -1);
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x12000004;
        D_800CA2E4->unk180 = 0x12000044;
        D_800CA2E4->func_80067208(0x220000, 0);
        D_800CA2E4->func_800664DC(0x220000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 0, 60, 12, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 0, 60, 16, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 1, 60, 21, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 10, 60, 26, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 2, 60, 21, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065F18(0xFF330000, 0, 0);
        D_800CA2E4->func_80065F18(0xFF330001, 0, 0);
        D_800CA2E4->func_80065F18(0xFF331100, 0, FLAG(2));
        D_800CA2E4->func_80065F18(0xFF332F10, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065CD4(0, 0, 0);
    }
    func_8009E6A0(D_800E6E64);
    func_800E4C18();

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F7C(3, 0, 1))
        {
            D_800CA2E4->func_80065280(9);
        }
    }
    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F28(0, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E6E94);
            D_800CA2E4->func_80064CD0(17, 1, 0, 0, 0, 3, 0);
        }
        if (D_800CA2E4->func_80064F28(1, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E6E98);
            D_800CA2E4->func_80064CD0(19, 0, 0, 0, 1, 3, 0);
        }
    }
    return result;
}

s32 func_800DDBD8(void)
{
    static const ScriptArea areas[3] = {
        { 0, 0, 0, 3, 0 },
        { 1, 1, 1, 6, 0 },
        { 2, 2, 2, 9, 0 },
    };
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        D_800CA2E4->func_8006B218(19, 64, 73, -1);
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        D_800CA2E4->func_8006B23C(17, 15, 23, 26, -1, -1, -1, -1);
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x13000004;
        D_800CA2E4->unk180 = 0x13000044;
        D_800CA2E4->func_80067208(0x230000, 0);
        D_800CA2E4->func_800664DC(0x230000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 0, 60, 11, 60);
        D_800CA2E4->func_80066FFC(&areas[1], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 34, 45, -1, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065F18(0xFF340000, 0, 0);
        D_800CA2E4->func_80065F18(0xFF340001, 0, 0);
        D_800CA2E4->func_80065F18(0xFF341100, 0, FLAG(3));
        D_800CA2E4->func_80065F18(0xFF342100, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065CD4(0, 0, 0);
    }
    func_8009E6A0(D_800E6E9C);
    func_800E4ECC();

    SetStep(2);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (GET_FLAG(0) == 0)
            {
                if (IsAtContainers())
                {
                    D_800CA2E4->func_8005FAD0(1, 60);
                    D_800CA2E4->func_80063B0C(60, 0, 3);
                    D_800CA2E4->func_800669C0(0, 22, 0, 45, 60);
                    D_800CA2E4->func_80066BD0(4, -1);
                    SET_FLAG(0, 1);
                }
            }
        }
    }
    D_800CA2E4->step = -1;
    {
        s32 flag = FLAG(4);
        Vec3 pos = { -720, -544, -1040 };

        if (IsStepStart())
        {
            if (IsItemThere(flag))
            {
                PLACE_ITEM_ROT(102, pos, 0, 0, 110, flag);
            }
        }
        if (IsStepMain())
        {
            if (IsItemThere(flag))
            {
                if (D_800CA2E4->func_8006501C(6, 0))
                {
                    if (D_800CA2E4->func_800653E8(102, 1, 0))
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
        if (D_800CA2E4->func_80064F28(0, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E6ECC);
            D_800CA2E4->func_80064CD0(18, 1, 0, 0, 0, 3, 0);
        }
    }
    return result;
}

inline void DebugPrint(s32 level, const char* format, ...)
{
}
