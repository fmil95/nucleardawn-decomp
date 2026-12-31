#include "gl_19/gl_19.h"

MessageInfo D_800E52B0[] = {
    { 0, D_800E4768 },
    { 0x400, D_800E47AC },
    { 0x500, D_800E47E8 },
    { 0x600, D_800E4824 },
    { 0x700, D_800E4868 },
    { 0x800, D_800E48B8 },
    { 0x900, D_800E48E0 },
    { 0xB00, D_800E4914 },
    { 0xA00, D_800E4940 },
    { 0xD00, D_800E4978 },
    { 0x1400, D_800E49B4 },
    { 0xFF, NULL },
};
const char** D_800E5310 = D_800E49D0;
const char** D_800E5314 = D_800E4DB8;
const char** D_800E5318 = D_800E4D78;
const char** D_800E531C = D_800E4D98;
MessageInfo D_800E5320[] = {
    { 0x100, D_800E49F0 },
    { 0x200, D_800E4A10 },
    { 0x400, D_800E4A40 },
    { 0xFF, NULL },
};
const char** D_800E5340 = D_800E4CA0;
MessageInfo D_800E5344[] = {
    { 0x100, D_800E4A64 },
    { 0x400, D_800E4A84 },
    { 0x500, D_800E4AC0 },
    { 0xFF, NULL },
};
const char** D_800E5364 = D_800E4AE0;
const char** D_800E5368 = D_800E4CA0;
MessageInfo D_800E536C[] = {
    { 0x200, D_800E4B00 },
    { 0x300, D_800E4B20 },
    { 0x400, D_800E4B40 },
    { 0x500, D_800E4B60 },
    { 0x600, D_800E4B98 },
    { 0x700, D_800E4BD4 },
    { 0xFF, NULL },
};
const char** D_800E53A4 = D_800E4D34;
const char** D_800E53A8 = D_800E4D54;
const char** D_800E53AC = D_800E4D98;
const char** D_800E53B0 = D_800E4C44;
const char** D_800E53B4 = (const char**)0x800E0D20; /* in another overlay */
const char** D_800E53B8 = D_800E4C7C;
const char** D_800E53BC = D_800E45E8;

static s8 D_800E58A8; /* the camera shows the locked door */
static const char** D_800E58AC;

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

inline s32 IsTapeLeft(s32 flag) { return D_800C5640->func_8001CD64(flag) == 0 && D_800C5640->func_8001CB9C(0x698, 9); }
inline s32 IsLocked() { return D_800CA2E4->unk75 == 4 && D_800CA2E4->func_80065E14(FLAG(2)) == 0; }
inline s32 IsAtPlane() { return D_800CA2E4->func_8006501C(2, 0) || D_800CA2E4->func_8006501C(3, 0); }

s32 func_800DE468(void)
{
    static const ChurchArea areas[10] = {
        { 0, 0, 0, 33, 0 },
        { 1, 1, 1, 30, 0 },
        { 2, 2, 2, 27, 0 },
        { 3, 3, 3, 24, 0 },
        { 4, 4, 4, 21, 0 },
        { 5, 5, 5, 18, 0 },
        { 6, 6, 6, 15, 0 },
        { 7, 7, 7, 12, 0 },
        { 8, 8, 8, 9, 0 },
        { 4, 4, 4, 6, 0 },
    };
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        D_800CA2E4->unk17C = 0x2D000004;
        D_800CA2E4->unk180 = 0x2D000084;
        D_800CA2E4->func_8006B218(65, 75, -1, -1);
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        if (GET_FLAG(0) < 2)
        {
            if (GET_FLAG(0) == 0)
            {
                D_800C5640->func_8001CE18(52, D_800C81D0.unk58 >> 8);
                D_800C5640->func_8001CE18(136, D_800C81D0.unk58 >> 8);
                D_800CA2E4->func_80067570(0x1000);
                SET_FLAG(0, 1);
            }
            D_800CA2E4->func_80064B94(1);
            D_800CA2E4->func_8006B274(1);
            D_800CA2E4->func_8006B23C(0, 11, 24, 26, -1, -1, -1, -1);
        }
        else
        {
            if (GET_FLAG(0) == 2)
            {
                D_800C5640->func_8001CE18(52, 43);
                D_800C5640->func_8001CE18(136, 43);
                D_800CA2E4->func_80067570(0x1000);
                SET_FLAG(0, 3);
            }
            D_800CA2E4->func_80064B94(0);
            D_800CA2E4->func_8006B274(0);
            D_800CA2E4->func_8006B23C(1, 11, 24, 26, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80067208(0x240000, 0);
        D_800CA2E4->func_800664DC(0x240000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 8, 60, 13, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 0, 60, 26, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 11, 60, 28, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 37, 60, 41, 60);
        D_800CA2E4->func_80066FFC(&areas[5], 37, 60, 34, 60);
        D_800CA2E4->func_80066FFC(&areas[6], 3, 60, 36, 60);
        D_800CA2E4->func_80066FFC(&areas[7], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[8], -1, 60, -1, 60);
        D_800CA2E4->func_8005F018(D_800CA2E4->func_80064B68());
        D_800CA2E4->func_80069A98(6);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        for (s32 i = 0; i < 3; i++)
        {
            D_800CA2E4->func_80065F18(i + 0xFF412D00, 0, FLAG(i + 11));
        }
        for (s32 i = 0; i < 5; i++)
        {
            D_800CA2E4->func_80065F18(i + 0xFF412E00, 0, FLAG(i + 1));
        }
    }
    SetStep(-1);
    if (IsStepStart())
    {
        for (s32 i = 0; i < 4; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E52B0);
    func_800E253C();

    SetStep(-1);
    if (IsStepStart())
    {
        if (GET_FLAG(0) == 3)
        {
            D_800CA2E4->func_8005FAD0(1, 60);
            D_800CA2E4->func_80063B0C(60, 0, 3);
            SET_FLAG(0, 4);
        }
    }
    {
        s32 flag = FLAG(7);
        Vec3 pos = { 220, -780, 6020 };

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(100, pos, flag);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006501C(18, 0))
                {
                    if (D_800CA2E4->func_800653E8(100, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }
    {
        s32 flag = FLAG(8);
        Vec3 pos = { -3040, -560, 9840 };

        if (IsStepStart())
        {
            if (IsTapeLeft(flag))
            {
                SVec rot;
                Vec3 p;

                rot.vx = 110;
                rot.vy = -110;
                rot.vz = 0;
                p.x = pos.x;
                p.y = pos.y;
                p.z = pos.z;
                D_800CA2E4->func_800660DC(117, 1, &p, &rot, 0, flag, 4);
            }
        }
        if (IsStepMain())
        {
            if (IsTapeLeft(flag))
            {
                if (D_800CA2E4->func_8006515C(12, 0))
                {
                    if (D_800CA2E4->func_800653E8(117, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        func_800E0C10();
    }
    if (IsEnd())
    {
        func_800E0CA4();
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (GET_FLAG(6) == 0)
        {
            D_800CA2E4->func_80065358(0, 90);
            D_800CA2E4->func_80065334(40, 0);
            SET_FLAG(6, 1);
        }
        if (GET_FLAG(0) == 1)
        {
            if (IsLocked())
            {
                D_800CA2E4->func_80065ECC(FLAG(3));
                D_800CA2E4->func_80065334(41, 1);
                SET_FLAG(0, 2);
                D_800CA2E4->func_80064C1C(45, 4, 0);
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(1)))
        {
            if (D_800CA2E4->func_80064F28(17, 0))
            {
                D_800CA2E4->func_80065ECC(FLAG(1));
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(2)))
        {
            if (D_800CA2E4->func_80064EF0(14, 0, 2))
            {
                D_800CA2E4->func_80067688(21, -1, -1, -1);
                if (D_800CA2E4->func_80064AE0() == 21)
                {
                    func_8008C564();
                    D_800CA2E4->func_80065ECC(FLAG(2));
                    D_800CA2E4->func_80064050(400);
                }
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(3)))
        {
            if (D_800CA2E4->func_80064F28(15, 0))
            {
                D_800CA2E4->func_80065ECC(FLAG(3));
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(4)))
        {
            if (D_800CA2E4->func_80064F28(16, 0))
            {
                D_800CA2E4->func_80065ECC(FLAG(4));
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(5)))
        {
            if (D_800CA2E4->func_80064F28(2, 0))
            {
                D_800CA2E4->func_80065ECC(FLAG(5));
            }
        }
    }
    if (IsStepStart())
    {
        D_800E58A8 = 0;
    }
    if (IsStepMain())
    {
        const ChurchArea* area = areas;
        if (D_800CA2E4->func_80065E14(FLAG(2)))
        {
            s32 isAtDoor = D_800CA2E4->func_80064F28(14, 0);

            if (D_800CA2E4->unk260->unk1D0 == 5)
            {
                if (D_800E58A8 == 0)
                {
                    if (D_800CA2E4->func_80064F28(14, 0))
                    {
                        D_800E58A8 = 1;
                        D_800CA2E4->func_80065DC8(FLAG(2));
                        D_800CA2E4->func_8005EB9C(&area[4], &area[9], 57);
                    }
                }
                else
                {
                    D_800CA2E4->unk390 = 6;
                }
            }
            else if (D_800E58A8 == 1)
            {
                D_800E58A8 = 2;
                D_800CA2E4->func_80065D78(FLAG(2));
                D_800CA2E4->func_8005EDE8();
            }
            else if (D_800E58A8 == 2)
            {
                if (D_800CA2E4->func_800658A8())
                {
                    D_800E58A8 = 0;
                }
            }
            else
            {
                if (isAtDoor)
                {
                    D_800CA2E4->unk390 = 2;
                }
                if (D_800CA2E4->func_8006515C(14, 0))
                {
                    D_800CA2E4->func_80064050(399);
                    D_800CA2E4->func_800617B8(D_800E5310, -1);
                }
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(1, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E5314);
            D_800CA2E4->func_80064CD0(46, 0, 0, 2, 1, 3, 0);
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F28(19, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E5318);
            D_800CA2E4->func_80064CD0(47, 0, 0, 0, 2, 3, 0);
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(3, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E531C);
            D_800CA2E4->func_80064CD0(48, 0, 0, 5, 3, 34, 0);
        }
    }
    return result;
}

s32 func_800DF574(void)
{
    static const ChurchArea area = { 0, 0, 0, 3, 0 };
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        D_800CA2E4->func_8006B218(65, 74, -1, -1);
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        if (D_800CA2E4->func_80064B68() == 0)
        {
            D_800CA2E4->func_8006B274(0);
            D_800CA2E4->func_8006B23C(1, -1, -1, -1, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B274(1);
            D_800CA2E4->func_8006B23C(0, -1, -1, -1, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x2D000004;
        D_800CA2E4->unk180 = 0x2E000004;
        D_800CA2E4->func_80067208(0x250000, 0);
        D_800CA2E4->func_800664DC(0x250000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&area, 1, 60, 5, 60);
        D_800CA2E4->func_8005F018(D_800CA2E4->func_80064B68());
        D_800CA2E4->func_80069A98(6);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065F18(0xFF422F00, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065CD4(0, 0, 0);
    }
    func_8009E6A0(D_800E5320);
    func_800E2A50();

    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064B68())
        {
            s32 flag = FLAG(0);

            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                D_800CA2E4->func_80065F7C(49, 0, 5, 0, flag, 0);
            }
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        func_800E0C10();
    }
    if (IsEnd())
    {
        func_800E0CA4();
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F7C(3, 0, 1))
        {
            D_800CA2E4->func_80065280(10);
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(0, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E5340);
            D_800CA2E4->func_80064CD0(45, 1, 0, 3, 0, 3, 0);
        }
    }
    return result;
}

s32 func_800DF96C(void)
{
    static const ChurchArea areas[4] = {
        { 0, 0, 0, 15, 0 },
        { 1, 1, 1, 12, 0 },
        { 2, 2, 2, 9, 0 },
        { 3, 3, 3, 6, 0 },
    };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        D_800CA2E4->func_8006B218(50, 73, -1, -1);
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        if (D_800CA2E4->func_80064B68() == 0)
        {
            D_800CA2E4->func_8006B274(0);
            D_800CA2E4->func_8006B23C(1, 17, 15, 23, 26, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B274(1);
            D_800CA2E4->func_8006B23C(0, 17, 15, 23, 26, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x2D000004;
        D_800CA2E4->unk180 = 0x2F000004;
        D_800CA2E4->func_80067208(0x260000, 0);
        D_800CA2E4->func_800664DC(0x260000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 13, 60, 2, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 17, 60, 21, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 16, 60, 19, 60);
        D_800CA2E4->func_80066FFC(&areas[3], -1, 60, -1, 60);
        D_800CA2E4->func_8005F018(D_800CA2E4->func_80064B68());
        D_800CA2E4->func_80069A98(6);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        for (i = 0; i < 2; i++)
        {
            D_800CA2E4->func_80065F18(i + 0xFF432C00, 0, FLAG(i + 8));
        }
        D_800CA2E4->func_80065ECC(FLAG(0));
        D_800CA2E4->func_80065F18(0xFF432E00, 0, FLAG(0));
        D_800CA2E4->func_80065ECC(FLAG(1));
        D_800CA2E4->func_80065F18(0xFF432E01, 0, FLAG(1));
    }
    SetStep(-1);
    if (IsStepStart())
    {
        for (i = 0; i < 2; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E5344);
    func_800E2AFC();

    SetStep(-1);
    if (IsStepMain())
    {
        if (IsAtPlane())
        {
            D_800CA2E4->func_800617B8(D_800E5364, -1);
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        func_800E0C10();
    }
    if (IsEnd())
    {
        func_800E0CA4();
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800C8000->func_80036948(20, 20);
        D_800CA2E4->func_80064050(408);
        D_800CA2E4->func_80064050(410);
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F28(0, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E5368);
            D_800CA2E4->func_80064CD0(45, 2, 0, 0, 0, 3, 0);
        }
    }
    if (IsEnd())
    {
        D_800C8000->func_80036948(35, 35);
    }
    return result;
}

s32 func_800DFEF0(void)
{
    static const ChurchArea areas[5] = {
        { 0, 0, 0, 18, 0 },
        { 1, 1, 1, 15, 0 },
        { 2, 2, 2, 12, 0 },
        { 3, 3, 3, 9, 0 },
        { 4, 4, 4, 6, 0 },
    };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        D_800CA2E4->func_8006B218(65, 15, -1, -1);
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        if (D_800CA2E4->func_80064B68() == 0)
        {
            D_800CA2E4->func_8006B274(0);
            D_800CA2E4->func_8006B23C(1, 11, 24, 26, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B274(1);
            D_800CA2E4->func_8006B23C(0, 11, 24, 26, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x2D000004;
        D_800CA2E4->unk180 = 0x30000004;
        D_800CA2E4->func_80067208(0x270000, 0);
        D_800CA2E4->func_80067208(0x12C0004, 1);
        D_800CA2E4->func_800664DC(0x270000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 11, 60, 27, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 16, 60, 27, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 29, 60, 27, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 32, 60, 18, 60);
        D_800CA2E4->func_8005F018(D_800CA2E4->func_80064B68());
        D_800CA2E4->func_80069A98(6);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        for (i = 0; i < 7; i++)
        {
            D_800CA2E4->func_80065F18(i + 0xFF441100, 0, FLAG(i + 8));
        }
        SET_FLAG(1, 0);
        D_800CA2E4->func_80065F18(0xFF441A00, 0, FLAG(1));
        D_800CA2E4->func_80065F18(0xFF442E00, 0, FLAG(0));
    }
    SetStep(-1);
    if (IsStepStart())
    {
        for (i = 0; i < 2; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E536C);
    func_800E3060();

    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064B68())
        {
            s32 flag = FLAG(15);

            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                D_800CA2E4->func_80065F7C(3, 1, 2, 0, flag, 0);
            }
        }
    }
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064B68())
        {
            s32 flag = FLAG(16);

            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                D_800CA2E4->func_80065F7C(3, 1, 45, 0, flag, 0);
            }
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        func_800E0C10();
    }
    if (IsEnd())
    {
        func_800E0CA4();
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(0)))
        {
            if (D_800CA2E4->func_80064F28(8, 0))
            {
                D_800CA2E4->func_80065ECC(FLAG(0));
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(0, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E53A4);
            D_800CA2E4->func_80064CD0(45, 3, 0, 4, 0, 33, 0);
        }
        if (D_800CA2E4->func_80063A78(1))
        {
            if (D_800CA2E4->func_800650BC(0, 1, 1))
            {
                SET_FLAG(1, 1);
                D_800CA2E4->func_80064D8C(D_800E53A8);
                D_800CA2E4->func_80064CD0(49, 0, 1, 9, 0, 3, 1);
            }
        }
    }
    return result;
}

s32 func_800E0594(void)
{
    static const ChurchArea area = { 0, 0, 0, 6, 0 };
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        D_800CA2E4->func_8006B218(65, 59, -1, -1);
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        if (D_800CA2E4->func_80064B68() == 0)
        {
            D_800CA2E4->func_8006B274(0);
            D_800CA2E4->func_8006B23C(1, -1, -1, -1, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B274(1);
            D_800CA2E4->func_8006B23C(0, -1, -1, -1, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x2D000004;
        D_800CA2E4->unk180 = 0x31000004;
        D_800CA2E4->func_80067208(0x280000, 0);
        D_800CA2E4->func_80067208(0x12C0004, 1);
        D_800CA2E4->func_800664DC(0x280000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&area, -1, 60, -1, 60);
        D_800CA2E4->func_8005F018(D_800CA2E4->func_80064B68());
        D_800CA2E4->func_80069A98(6);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065F18(0xFF451A00, 0, D_800CA2E4->func_800647C4(0x30000004, 1));
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065CD4(0, 0, 0);
    }
    func_800E336C();

    SetStep(-1);
    if (IsStepStart())
    {
        func_800E0C10();
    }
    if (IsEnd())
    {
        func_800E0CA4();
    }

    D_800CA2E4->step = -1;
    {
        s32 flag = FLAG(1);
        Vec3 pos = { 3515, -344, 12020 };

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(101, pos, flag);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006501C(2, 0))
                {
                    if (D_800CA2E4->func_800653E8(101, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }
    if (IsStepStart())
    {
        if (GET_FLAG(0) == 0)
        {
            Vec3 p;
            p.Set(3600, 0, 12800);
            D_800CA2E4->func_80066038(21, 1, &p, 0, FLAG(0), 0);
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80063A78(1))
        {
            if (D_800CA2E4->func_800650BC(0, 1, 1))
            {
                D_800C5640->func_8001CE18(D_800CA2E4->func_800647C4(0x30000004, 1), 0);
                D_800CA2E4->func_80064D8C(D_800E53AC);
                D_800CA2E4->func_80064CD0(48, 0, 1, 9, 0, 3, 1);
            }
        }
        if (D_800CA2E4->func_800650BC(1, 0, 1))
        {
            if (D_800CA2E4->unk260->unk1FE == 0)
            {
                if (D_800CA2E4->func_800617B8(D_800E53B0, -1) == 0)
                {
                    D_800CA2E4->func_80065358(90, 0);
                    D_800CA2E4->func_80065334(42, 1);
                    D_800CA2E4->func_8006A108(1, 0);
                    D_800CA2E4->func_800643F4(34);
                    D_800CA2E4->func_80064D8C(D_800E53B4);
                    D_800CA2E4->func_800675E8(25);
                    D_800CA2E4->func_80064C1C(29, 0, 3);
                }
            }
            else
            {
                D_800CA2E4->func_800617B8(D_800E53B8, -1);
            }
        }
    }
    return result;
}

void func_800E0C10(void)
{
    s32 no = func_800E0CAC();

    if (no != -1)
    {
        if (no != 0)
        {
            D_800E58AC = D_800E53BC;
        }
        else
        {
            D_800E58AC = NULL;
        }
        s32 item = 0;
        if (no == 4)
        {
            item = D_800CA2E4->func_800647E4(31);
        }
        D_800CA2E4->func_8006622C(no, D_800E58AC, 0, item, 0);
    }
}

void func_800E0CA4(void)
{
}

/* Which talk starts when the player enters */
s32 func_800E0CAC(void)
{
    s32 result = -1;
    s32 from = D_800CA2E4->func_80064480();

    if (D_800CA2E4->func_80064B68() == 1)
    {
        if (from == 45)
        {
            result = 0;
        }
    }
    else
    {
        D_800CA2E4->func_80063C58();
        s32 n = D_800CA2E4->func_80063C2C();

        switch (from)
        {
        case 45:
            switch (n)
            {
            case 1:
            case 2:
            case 3:
                break;
            case 4:
                result = 4;
                break;
            }
            break;
        case 46:
            switch (n)
            {
            case 0:
                break;
            }
            break;
        case 47:
            switch (n)
            {
            case 0:
                break;
            }
            break;
        case 48:
            switch (n)
            {
            case 0:
                break;
            }
            break;
        case 49:
            result = 9;
            break;
        }
    }
    return result;
}
