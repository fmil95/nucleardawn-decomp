#include "gl_09/gl_09.h"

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

const char** D_800E8A68 = D_800E7588;
MessageInfo D_800E8A6C[] = {
    { 0x1200, D_800E8028 },
    { 0x1300, D_800E8068 },
    { 0x1400, D_800E809C },
    { 0x1500, D_800E80C0 },
    { 0x1600, D_800E80E0 },
    { 0x1700, D_800E8118 },
    { 0x1800, D_800E813C },
    { 0x1900, D_800E8180 },
    { 0x600, D_800E81D4 },
    { 0x1F00, D_800E8208 },
    { 0x2000, D_800E8238 },
    { 0x700, D_800E8260 },
    { 0x800, D_800E8280 },
    { 0x2100, D_800E82B0 },
    { 0xFF, NULL },
};
const char** D_800E8AE4 = D_800E82E4;
const char** D_800E8AE8 = D_800E73A0;
const char** D_800E8AEC = D_800E73C0;
const char** D_800E8AF0 = D_800E73F0;
const char** D_800E8AF4 = D_800E7440;
const char** D_800E8AF8 = D_800E7494;
const char** D_800E8AFC = D_800E74C8;
const char** D_800E8B00 = D_800E7564;
const char** D_800E8B04 = D_800E7610;
const char** D_800E8B08 = D_800E73C0;
const char** D_800E8B0C = D_800E74C8;
const char** D_800E8B10 = D_800E7470;
const char** D_800E8B14 = D_800E73C0;
const char** D_800E8B18 = D_800E7494;
const char** D_800E8B1C = D_800E7564;
const char** D_800E8B20 = D_800E7610;
const char** D_800E8B24 = D_800E75DC;
const char** D_800E8B28 = D_800E7514;
const char** D_800E8B2C = D_800E7534;
const char** D_800E8B30 = D_800E74F8;
const char** D_800E8B34 = D_800E741C;
const char** D_800E8B38 = D_800E7564;
const char** D_800E8B3C = D_800E7610;
const char** D_800E8B40 = D_800E7564;
const char** D_800E8B44 = D_800E7610;
const char** D_800E8B48 = D_800E75DC;
const char** D_800E8B4C = D_800E8334;
const char** D_800E8B50 = D_800E837C;
const char** D_800E8B54 = D_800E8398;
const char** D_800E8B58 = D_800E83D8;
const char** D_800E8B5C = D_800E8404;
const char** D_800E8B60 = D_800E8428;
const char** D_800E8B64 = D_800E7F30;
const char** D_800E8B68 = D_800E8398;
const char** D_800E8B6C = D_800E7EA0;
const char** D_800E8B70 = D_800E7EA0;
const char** D_800E8B74 = D_800E7EA0;
const char** D_800E8B78 = D_800E84C8;
const char** D_800E8B7C = D_800E84EC;
const char** D_800E8B80 = (const char**)0x800E0D38; /* in another overlay */;
const char** D_800E8B84 = D_800E84A4;
MessageInfo D_800E8B88[] = {
    { 0xE00, D_800E7C40 },
    { 0xF00, D_800E7C7C },
    { 0x1000, D_800E7CA0 },
    { 0x1100, D_800E7CC0 },
    { 0x1200, D_800E7CE0 },
    { 0x1300, D_800E7D20 },
    { 0x1400, D_800E7D44 },
    { 0x1500, D_800E7D74 },
    { 0x1600, D_800E7DA8 },
    { 0x1700, D_800E7DEC },
    { 0x1800, D_800E7E10 },
    { 0x1900, D_800E7E4C },
    { 0x1A00, D_800E7E70 },
    { 0xFF, NULL },
};
const char** D_800E8BF8 = D_800E7EA0;
const char** D_800E8BFC = D_800E8398;
const char** D_800E8C00 = D_800E8428;
const char** D_800E8C04 = D_800E8428;
const char** D_800E8C08 = D_800E8404;
const char** D_800E8C0C = D_800E7EDC;
const char** D_800E8C10 = D_800E7F30;
const char** D_800E8C14 = D_800E7EBC;
const char** D_800E8C18 = D_800E7EBC;
const char** D_800E8C1C = (const char**)0x800E784C; /* in another overlay */;
const char** D_800E8C20 = (const char**)0x800DE120; /* in another overlay */;
const char** D_800E8C24 = D_800E8584;
const char** D_800E8C28 = D_800E85A8;
const char** D_800E8C2C = D_800E7F7C;
const char** D_800E8C30 = D_800E8560;
const char** D_800E8C34 = D_800E7FE4;

static Voice* D_800E9270; /* sound of the gas */
static s8 D_800E9274;     /* answer of the screen of the blood machine */
static s8 D_800E9275;     /* the wounded officer has something to say */
static s16 D_800E9276;    /* time until the gas is gone */
static s8 D_800E9278;     /* the medicine is placed */
static s8 D_800E9279;     /* lock of the first door: 1: is being picked, 2: ends */
static s16 D_800E927A;    /* time in the second part */
static s8 D_800E927C;     /* lock of the second door */
static s16 D_800E927E;    /* time since the light went out */
static s8 D_800E9280;     /* lock of the third door */

inline void CheckDoor(s32 a, s32 b, s32 flag)
{
    if (IsStepMain())
    {
        func_8009E758(a, b, flag);
    }
}

inline s32 IsBloodMissing() { return GET_FLAG(24) == 1 && D_800CA2E4->func_800643C8() < 35; }
inline s32 IsInGas() { return GET_FLAG(1) == 0 && D_800CA2E4->unk75 == 4; }
inline s32 IsPatientHere() { return D_800CA2E4->func_80064424() < 3 || D_800C5640->func_8001CB9C(0x698, 0) || GET_FLAG(3) == 0; }
inline s32 IsMedicineWanted(s32 isTalk) { return isTalk && GET_FLAG(24) == 1 && GET_FLAG(3) != 0 && D_800CA2E4->func_800643C8() < 35; }
inline s32 IsMachineOff() { return GET_FLAG(2) != 1 && D_800CA2E4->func_800643C8() < 24; }
inline s32 IsTooLate(s32 time) { return time <= 0 && D_800CA2E4->unk75 == 5 && GET_FLAG(11) == 0; }
inline s32 IsBloodReady() { return GET_FLAG(2) == 1 && D_800CA2E4->unk75 == 5 && func_8008C6E4(33) > 0; }
inline s32 IsBloodWrong() { return GET_FLAG(2) == 2 && D_800CA2E4->func_80063A8C() == 11; }
inline s32 IsQuietMusic() { return D_800CA2E4->func_800675A0() == 20 || D_800CA2E4->func_800675A0() == 25; }
inline s32 IsFirstReturn() { return D_800CA2E4->func_800643C8() == 37 && GET_FLAG(25) == 0; }
inline s32 IsGasOpen() { return GET_FLAG(1) == 1 && GET_FLAG(13) == 0 && D_800CA2E4->func_800643C8() >= 23; }
inline s32 IsLockerClosed() { return D_800CA2E4->func_80064F28(5, 0) && GET_FLAG(17) < 2; }
inline s32 IsAgain(s32 flag) { return GET_FLAG(flag) != 0 && D_800CA2E4->func_80062204() != 0; }

s32 func_800DC6F0(void)
{
    static const ScriptArea areas[9] = {
        { 0, 0, 0, 30, 0 },
        { 1, 1, 1, 27, 0 },
        { 2, 2, 2, 24, 0 },
        { 3, 3, 3, 21, 0 },
        { 4, 4, 4, 18, 0 },
        { 5, 5, 5, 15, 0 },
        { 6, 6, 6, 12, 0 },
        { 7, 7, 7, 9, 0 },
        { 0, 0, 0, 6, 0 },
    };
    s32 result = -1;
    s32 near;
    s32 isTalk;

    if (D_800CA2E4->event == 100)
    {
        D_800CA2E4->func_8006B218(18, 34, 58, -1);
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            D_800CA2E4->func_8006B23C(1, 7, 6, -1, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(1, 7, 12, 24, 26, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x0D000004;
        D_800CA2E4->unk180 = 0x0C000004;
        D_800CA2E4->func_80067208(0xC0000, 0);
        D_800CA2E4->func_800664DC(0xC0000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 2, 60, 67, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 13, 60, 67, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 9, 60, 23, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 13, 60, 25, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 57, 45, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[5], 69, 60, 38, 60);
        D_800CA2E4->func_80066FFC(&areas[6], 1, 60, 40, 60);
        D_800CA2E4->func_80066FFC(&areas[7], 50, 60, 52, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        if (GET_FLAG(1) == 1)
        {
            D_800C5640->func_8001CB1C(FLAG(16), 2);
        }
        else
        {
            D_800C5640->func_8001CC90(FLAG(16), 2);
        }
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, FLAG(16));
        if (IsBloodMissing())
        {
            D_800CA2E4->func_8006622C(5, NULL, 0, 0, 0);
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800E9270 = new Voice;
    }
    if (IsEnd())
    {
        delete D_800E9270;
    }
    if (IsStepMain())
    {
        if (GET_FLAG(26) == 1)
        {
            SET_FLAG(26, 0);
            SET_FLAG(1, 0);
            D_800C5640->func_8001CC90(FLAG(16), 2);
        }
        if (IsInGas())
        {
            SET_FLAG(27, 1);
            func_800787B8(&D_800CA2E4->unk260->collider.unk30, 48, Vec3(D_800CA2E4->unk260->pos), 0, -1, 0, 0x100);
            if (D_800E9270->no == -1)
            {
                D_800CA2E4->func_80063FF8(196, D_800E9270);
            }
        }
        else
        {
            D_800CA2E4->func_80063E08(D_800E9270);
            SET_FLAG(27, 0);
        }
    }

    SetStep(-1);
    if (IsPatientHere())
    {
        if (IsStepMain())
        {
            isTalk = 0;
            near = D_800CA2E4->func_80064F28(17, 0);
            if (near && D_800CA2E4->func_80062204())
            {
                isTalk = near;
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (IsMedicineWanted(isTalk))
        {
            D_800CA2E4->func_800617B8(D_800E8A68, -1);
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065F18(0xFF260000, 0, FLAG(12));
        D_800CA2E4->func_80065F18(0xFF260001, 0, FLAG(0));
        D_800CA2E4->func_80065F18(0xFF260002, 0, FLAG(13));
        D_800CA2E4->func_80065F18(0xFF260004, 0, FLAG(14));
        D_800CA2E4->func_80065F18(0xFF260005, 0, FLAG(15));
        SET_FLAG(27, 0);
        func_800932FC(D_800CA2E4->GetObjects(), 17, 0xFFFF0A01, 0, 0, FLAG(27));
        D_800CA2E4->func_80065F18(0xFF260901, 0, 0);
        if (D_800CA2E4->func_800643C8() < 25)
        {
            D_800CA2E4->func_80065F18(0xFF262A00, 0, FLAG(18));
        }
        func_800932FC(D_800CA2E4->GetObjects(), 17, 0xFFFF0C00, 0, 0, D_800CA2E4->func_800647C4(0x0D000084, 12));
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065C70(76, 0, FLAG(1));
        D_800CA2E4->func_80065C70(77, 0, 0);
        D_800CA2E4->func_80065C70(78, 0, FLAG(1));
        for (s32 i = 0; i < 7; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E8A6C);
    func_800E61A8();

    SetStep(-1);
    if (IsStepMain())
    {
        if (IsMachineOff())
        {
            if (D_800CA2E4->func_80064EF0(29, 0, 1))
            {
                if (GET_FLAG(2) < 3)
                {
                    D_800CA2E4->func_80067688(34, -1, -1, -1);
                }
                if (D_800CA2E4->func_80064AE0() == 34)
                {
                    if (GET_FLAG(2) != 2)
                    {
                        D_800CA2E4->func_80061F14(32, 0, 0);
                        D_800E9274 = D_800CA2E4->func_80061F14(33, 0, 0);
                        if (D_800E9274 != 0)
                        {
                            func_8008C564();
                            if (D_800CA2E4->func_800653E8(33, 1, 1))
                            {
                                SET_FLAG(2, D_800E9274);
                            }
                            else
                            {
                                SET_FLAG(2, D_800E9274 + 2);
                            }
                        }
                    }
                    else
                    {
                        D_800CA2E4->func_80061F14(32, 2, 0);
                    }
                }
                else if (D_800CA2E4->func_80062204())
                {
                    if (GET_FLAG(2) == 2)
                    {
                        D_800CA2E4->func_80061F14(32, 2, 0);
                    }
                    else if (GET_FLAG(2) >= 3)
                    {
                        if (D_800CA2E4->func_80061F14(32, 3, 0))
                        {
                            if (D_800CA2E4->func_800653E8(33, 1, 1))
                            {
                                SET_FLAG(2, GET_FLAG(2) - 2);
                            }
                        }
                    }
                    else
                    {
                        D_800CA2E4->func_80061F14(32, 1, 0);
                    }
                }
            }
        }
        else if (D_800CA2E4->func_800643C8() >= 24)
        {
            D_800CA2E4->func_8006515C(29, 0);
        }
        else if (D_800CA2E4->func_800650BC(29, 0, 1))
        {
            D_800CA2E4->func_80061F14(32, 2, 0);
        }
    }

    SetStep(1);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_800643C8() >= 25)
            {
                if (D_800CA2E4->func_80063C2C() == 1)
                {
                    if (D_800C5640->func_8001CB9C(0x698, 0) == 0)
                    {
                        D_800CA2E4->func_8006622C(7, NULL, 0, 0, 0);
                    }
                    else
                    {
                        D_800CA2E4->func_8006622C(0, NULL, 0, D_800CA2E4->func_800647E4(31), 0);
                    }
                }
                if (D_800C5640->func_8001CB9C(0x698, 0) == 0)
                {
                    D_800CA2E4->func_8006622C(1, NULL, 0, 0x0C000026, 0);
                }
                D_800CA2E4->func_8006622C(2, D_800E8AF0, 0, 0, 0);
                D_800E9275 = 1;
            }
            else if (D_800CA2E4->func_800643C8() >= 22)
            {
                if (D_800CA2E4->func_80063C2C() == 1)
                {
                    if (D_800CA2E4->func_800643C8() >= 24)
                    {
                        if (D_800C5640->func_8001CB9C(0x698, 0) == 0)
                        {
                            D_800CA2E4->func_8006622C(7, D_800E8AF8, 0, 0, 0);
                        }
                        else
                        {
                            D_800CA2E4->func_8006622C(0, D_800E8AFC, 0, 0, 0);
                        }
                    }
                    else
                    {
                        D_800CA2E4->func_8006622C(0, D_800E8AF4, 0, D_800CA2E4->func_800647E4(31), 0);
                    }
                }
                if (D_800C5640->func_8001CB9C(0x698, 0) == 0)
                {
                    if (D_800CA2E4->func_800643C8() >= 24)
                    {
                        if (D_800C5640->func_8001CB9C(0x698, 1) == 0)
                        {
                            if (GET_FLAG(3) == 1)
                            {
                                D_800CA2E4->func_8006622C(1, D_800E8B00, 0, 0x0C000026, 0);
                            }
                            else
                            {
                                D_800CA2E4->func_8006622C(1, NULL, 0, 0x0C000026, 0);
                            }
                        }
                        else
                        {
                            D_800CA2E4->func_8006622C(1, D_800E8B04, 0, 0x0C000026, 0);
                        }
                    }
                    else
                    {
                        D_800CA2E4->func_8006622C(1, NULL, 0, 0x0C000026, 0);
                    }
                }
                if (D_800CA2E4->func_800643C8() >= 24)
                {
                    D_800CA2E4->func_8006622C(2, D_800E8AEC, 0, 0, 0);
                }
                else
                {
                    D_800CA2E4->func_8006622C(2, D_800E8AE8, 0, 0, 0);
                }
                D_800E9275 = 1;
            }
            else
            {
                D_800E9275 = 0;
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 22)
            {
                if (IsAction(37))
                {
                    s32 time = 18000;

                    if (D_800C5640->func_8001CB9C(0x698, 9))
                    {
                        time = 14400;
                    }
                    if (GET_FLAG(1) == 1)
                    {
                        D_800CA2E4->func_80065ECC(FLAG(13));
                    }
                    D_800CA2E4->func_80061954(32, 9, 0);
                    D_800C5640->func_8001CC90(FLAG(14), 5);
                    D_800CA2E4->func_80062E08(0, 33, 0);
                    D_800C5640->func_8001CDC0(0x5E0, time);
                    D_800CA2E4->func_800643F4(23);
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 23)
            {
                if (IsTooLate(D_800C5640->func_8001CD04(0x5E0)))
                {
                    D_800CA2E4->func_8006A5A0();
                    D_800CA2E4->func_80065334(34, 0);
                    D_800CA2E4->func_800643F4(24);
                    D_800C5640->func_8001CC90(FLAG(14), 5);
                    D_800CA2E4->func_80062E08(0, 33, 0);
                    D_800C5640->func_8001CC54(0x698, 0);
                    SET_FLAG(24, 1);
                    D_800CA2E4->func_800661D8(0x0C000026);
                    D_800CA2E4->func_8006622C(5, NULL, 0, 0, 0);
                    D_800CA2E4->func_800661B4(2, D_800E8B08);
                    D_800CA2E4->func_800661B4(0, D_800E8B0C);
                    D_800CA2E4->func_800675E8(9);
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 23)
            {
                if (D_800C5640->func_8001CD04(0x5E0) > 0)
                {
                    if (IsBloodReady())
                    {
                        D_800CA2E4->func_8006A5A0();
                        D_800CA2E4->func_80065334(33, 0);
                        D_800CA2E4->func_800643F4(24);
                        D_800C5640->func_8001CC90(FLAG(14), 5);
                        D_800CA2E4->func_80062E08(0, 33, 0);
                        func_8008C618(33);
                        D_800CA2E4->func_800661D8(D_800CA2E4->func_800647E4(31));
                        D_800CA2E4->func_8006622C(7, D_800E8B18, 0, 0, 0);
                        D_800CA2E4->func_800661B4(2, D_800E8B14);
                        D_800CA2E4->func_800675E8(17);
                        D_800C5640->func_8001CDC0(0x5E0, 0);
                        SET_FLAG(18, 1);
                    }
                    else if (IsBloodWrong())
                    {
                        D_800CA2E4->func_80067688(33, -1, -1, -1);
                        if (D_800CA2E4->func_80064AE0() == 33)
                        {
                            func_8008C564();
                            D_800CA2E4->func_800617B8(D_800E8B10, -1);
                            D_800C5640->func_8001CDC0(0x5E0, 0);
                            SET_FLAG(2, 0);
                        }
                    }
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800E9275 == 1)
            {
                if (D_800CA2E4->func_800643C8() >= 24)
                {
                    if (D_800C5640->func_8001CB9C(0x698, 0) == 0)
                    {
                        if (D_800C5640->func_8001CB9C(0x698, 1) == 0)
                        {
                            if (near)
                            {
                                D_800CA2E4->func_80067688(39, -1, -1, -1);
                                if (D_800CA2E4->func_80064AE0() == 39)
                                {
                                    func_8008C564();
                                    if (GET_FLAG(3) == 1)
                                    {
                                        D_800CA2E4->func_800617B8(D_800E8B24, -1);
                                    }
                                    D_800C5640->func_8001CC54(0x698, 1);
                                }
                                else if (GET_FLAG(3) == 1)
                                {
                                    D_800CA2E4->func_800661B4(1, D_800E8B1C);
                                }
                                else
                                {
                                    D_800CA2E4->func_800661B4(1, NULL);
                                }
                            }
                        }
                        else if (GET_FLAG(3) == 1)
                        {
                            D_800CA2E4->func_800661B4(1, D_800E8B20);
                        }
                    }
                }
                else if (isTalk)
                {
                    D_800CA2E4->func_80061F14(31, 0, 0);
                    if (D_800C5640->func_8001CD04(0x5E0) <= 0)
                    {
                        D_800CA2E4->func_800617B8(D_800E8B2C, -1);
                    }
                    else
                    {
                        D_800CA2E4->func_800617B8(D_800E8B28, -1);
                    }
                }
            }
        }
    }

    SetStep(2);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_800643C8() < 36)
            {
                if (D_800CA2E4->func_80063C2C() == 1)
                {
                    if (D_800C5640->func_8001CB9C(0x698, 0) == 0)
                    {
                        D_800CA2E4->func_8006622C(7, D_800E8B30, 0, 0, 0);
                    }
                    else
                    {
                        D_800CA2E4->func_8006622C(0, D_800E8B30, 0, 0, 0);
                    }
                }
                D_800CA2E4->func_8006622C(2, D_800E8B34, 0, 0, 0);
                if (D_800C5640->func_8001CB9C(0x698, 0) == 0)
                {
                    if (D_800C5640->func_8001CB9C(0x698, 1) == 0)
                    {
                        if (GET_FLAG(3) == 1)
                        {
                            D_800CA2E4->func_8006622C(1, D_800E8B38, 0, 0x0C000026, 0);
                        }
                        else
                        {
                            D_800CA2E4->func_8006622C(1, NULL, 0, 0x0C000026, 0);
                        }
                    }
                    else
                    {
                        D_800CA2E4->func_8006622C(1, D_800E8B3C, 0, 0x0C000026, 0);
                    }
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() < 36)
            {
                if (D_800C5640->func_8001CB9C(0x698, 0) == 0)
                {
                    if (D_800C5640->func_8001CB9C(0x698, 1) == 0)
                    {
                        if (near)
                        {
                            D_800CA2E4->func_80067688(39, -1, -1, -1);
                            if (D_800CA2E4->func_80064AE0() == 39)
                            {
                                func_8008C564();
                                if (GET_FLAG(3) == 1)
                                {
                                    D_800CA2E4->func_800617B8(D_800E8B48, -1);
                                }
                                D_800C5640->func_8001CC54(0x698, 1);
                            }
                            else if (GET_FLAG(3) == 1)
                            {
                                D_800CA2E4->func_800661B4(1, D_800E8B40);
                            }
                            else
                            {
                                D_800CA2E4->func_800661B4(1, NULL);
                            }
                        }
                    }
                    else if (GET_FLAG(3) == 1)
                    {
                        D_800CA2E4->func_800661B4(1, D_800E8B44);
                    }
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 36)
            {
                if (IsAction(37))
                {
                    D_800CA2E4->func_80061954(43, 12, 1);
                    if (IsQuietMusic())
                    {
                        D_800CA2E4->func_800675E8(21);
                    }
                    else
                    {
                        D_800CA2E4->func_800675E8(13);
                    }
                    D_800CA2E4->func_80064450(3);
                    D_800CA2E4->func_800643F4(37);
                    D_800CA2E4->func_80064A20(11);
                    func_800D8BCC(D_800CA2E4, 1, 0);
                    D_800CA2E4->func_80064C1C(12, 4, 0);
                }
            }
        }
    }

    SetStep(3);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (IsFirstReturn())
            {
                D_800CA2E4->func_8005FAD0(1, 120);
                D_800CA2E4->func_80063B0C(120, 0, 3);
                D_800CA2E4->func_8006622C(6, NULL, 0, D_800CA2E4->func_800647E4(31), 0);
                SET_FLAG(25, 1);
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->unk75 == 5)
        {
            SET_FLAG(11, 1);
        }
        else
        {
            SET_FLAG(11, 0);
        }
    }
    {
        s32 flag = FLAG(20);
        Vec3 pos = { 1068, -336, -6000 };

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(92, 1, pos, flag, 4);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(28, 0))
                {
                    if (D_800CA2E4->func_800653E8(92, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }
    {
        s32 flag = FLAG(21);
        Vec3 pos = { -788, -316, 2388 };

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(93, 1, pos, flag, 4);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(27, 0))
                {
                    if (D_800CA2E4->func_800653E8(93, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }
    {
        s32 flag = FLAG(22);
        Vec3 pos = { 576, -324, 2872 };

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(94, 1, pos, flag, 4);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(26, 0))
                {
                    if (D_800CA2E4->func_800653E8(94, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }
    if (IsStepStart())
    {
        if (GET_FLAG(10) == 0)
        {
            D_800CA2E4->func_80065F7C(119, 1, 60, 0, FLAG(10), 4);
        }
    }
    if (IsStepMain())
    {
        if (GET_FLAG(10) == 0)
        {
            if (D_800CA2E4->func_8006515C(16, 0))
            {
                if (D_800CA2E4->func_800653E8(119, 1, 0))
                {
                    SET_FLAG(10, 1);
                }
            }
        }
    }
    {
        Vec3 pos = { -188, -408, -500 };

        if (IsStepStart())
        {
            if (GET_FLAG(4) == 0)
            {
                PLACE_ITEM(34, 1, pos, FLAG(4), 4);
            }
        }
        if (IsStepMain())
        {
            if (GET_FLAG(4) == 0)
            {
                if (D_800CA2E4->func_8006515C(30, 0))
                {
                    if (D_800CA2E4->func_800653E8(34, 2, 0))
                    {
                        SET_FLAG(4, 1);
                    }
                }
            }
        }
    }
    if (IsStepStart())
    {
        D_800E9276 = 15;
    }
    if (IsStepMain())
    {
        if (GET_FLAG(1) == 0)
        {
            if (D_800CA2E4->func_800650BC(3, 0, 1))
            {
                if (D_800CA2E4->func_800617B8(D_800E8B4C, -1) == 0)
                {
                    D_800C5640->func_8001CB1C(FLAG(16), 2);
                    SET_FLAG(1, 1);
                    D_800CA2E4->func_80064050(0x11B);
                }
            }
        }
        else
        {
            if (D_800CA2E4->func_8006515C(3, 0))
            {
                D_800CA2E4->func_800617B8(D_800E8B50, -1);
            }
        }
        if (IsGasOpen())
        {
            D_800E9276--;
            if (D_800E9276 < 0)
            {
                D_800CA2E4->func_80065ECC(FLAG(13));
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(13)))
        {
            if (D_800CA2E4->func_8006515C(12, 0))
            {
                if (GET_FLAG(1) == 1)
                {
                    D_800CA2E4->func_800617B8(D_800E8B58, -1);
                }
                else
                {
                    D_800CA2E4->func_80064050(192);
                    D_800CA2E4->func_800617B8(D_800E8B54, -1);
                }
            }
        }
    }
    {
        Vec3 pos = { 321, -408, -2441 };

        if (IsStepStart())
        {
            D_800E9278 = 0;
        }
        if (IsStepMain())
        {
            if (GET_FLAG(3) == 0)
            {
                if (D_800E9278 == 0)
                {
                    if (D_800CA2E4->func_800643C8() >= 24)
                    {
                        PLACE_ITEM(15, 1, pos, FLAG(3), 36);
                        D_800E9278 = 1;
                    }
                }
                if (isTalk)
                {
                    if (D_800E9278 == 1)
                    {
                        if (D_800CA2E4->func_800653E8(15, 1, 0))
                        {
                            SET_FLAG(3, 1);
                        }
                    }
                }
            }
        }
    }
    if (IsStepMain())
    {
        if (IsLockerClosed())
        {
            D_800CA2E4->func_80067688(23, -1, -1, -1);
            if (D_800CA2E4->func_80064AE0() == 23)
            {
                goto open_locker;
            }
            if (IsAgain(17))
            {
        open_locker:
                SET_FLAG(17, 1);
                if (D_800CA2E4->func_80061F14(10, 7, 0) == 8)
                {
                    if (D_800CA2E4->func_800653E8(41, 1, 1))
                    {
                        SET_FLAG(17, 2);
                    }
                }
            }
            else if (D_800CA2E4->func_80062204())
            {
                D_800CA2E4->func_800617B8(D_800E8B5C, -1);
            }
        }
        else if (D_800CA2E4->func_8006515C(5, 0))
        {
            if (GET_FLAG(17) == 2)
            {
                if (D_800CA2E4->func_80061F14(10, 0, 0) == 1)
                {
                    if (D_800CA2E4->func_800653E8(32, 1, 1))
                    {
                        SET_FLAG(17, 3);
                        SET_FLAG(5, 1);
                    }
                }
            }
            else if (GET_FLAG(17) == 3)
            {
                D_800CA2E4->func_800617B8(D_800E8B60, -1);
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(12)))
        {
            if (D_800CA2E4->func_80064F28(9, 0) == 1)
            {
                D_800CA2E4->func_80065AD4(D_800E8B64, 30);
                D_800CA2E4->func_80065ECC(FLAG(12));
            }
        }
    }
    if (IsStepStart())
    {
        D_800E9279 = 0;
    }
    if (IsStepMain())
    {
        const ScriptArea* area = areas;

        if (D_800CA2E4->func_80065E14(FLAG(12)))
        {
            s32 isNear = D_800CA2E4->func_80064F28(11, 0);

            if (D_800CA2E4->unk260->unk1D0 == 5)
            {
                if (D_800E9279 == 0)
                {
                    if (D_800CA2E4->func_80064F28(11, 0))
                    {
                        D_800E9279 = 1;
                        D_800CA2E4->func_80065DC8(FLAG(12));
                        D_800CA2E4->func_8005EB9C(&area[0], &area[8], 5);
                    }
                }
                else
                {
                    D_800CA2E4->unk390 = 6;
                }
            }
            else if (D_800E9279 == 1)
            {
                D_800E9279 = 2;
                D_800CA2E4->func_80065D78(FLAG(12));
                D_800CA2E4->func_8005EDE8();
            }
            else if (D_800E9279 == 2)
            {
                if (D_800CA2E4->func_800658A8())
                {
                    D_800E9279 = 0;
                }
            }
            else
            {
                if (isNear)
                {
                    D_800CA2E4->unk390 = 2;
                }
                if (D_800CA2E4->func_8006515C(11, 0))
                {
                    D_800CA2E4->func_80064050(192);
                    D_800CA2E4->func_800617B8(D_800E8B68, -1);
                }
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(0)))
        {
            if (D_800CA2E4->func_80064F28(13, 0) == 1)
            {
                D_800CA2E4->func_80065AD4(D_800E8B6C, 30);
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(14)))
        {
            if (D_800CA2E4->func_80064F28(14, 0) == 1)
            {
                D_800CA2E4->func_80065AD4(D_800E8B70, 30);
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(15)))
        {
            if (D_800CA2E4->func_80064F28(15, 0) == 1)
            {
                D_800CA2E4->func_80065AD4(D_800E8B74, 30);
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(0, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E8B78);
            D_800CA2E4->func_80064CD0(13, 0, 0, 3, 0, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(1, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E8B7C);
            D_800CA2E4->func_80064CD0(13, 1, 0, 3, 1, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(2, 0, 1))
        {
            if (D_800C5640->func_8001CD64(0x6A6) == 0)
            {
                D_800CA2E4->func_80064D8C(D_800E8B80);
                if (D_800CA2E4->func_800643C8() == 24)
                {
                    D_800CA2E4->func_800643F4(25);
                    D_800CA2E4->func_800E1488(2);
                    if (D_800CA2E4->func_800675A0() == 17)
                    {
                        D_800CA2E4->func_800675E8(18);
                        D_800CA2E4->unk394 = 6;
                    }
                    else
                    {
                        D_800CA2E4->func_800675E8(10);
                        D_800CA2E4->unk394 = 7;
                    }
                    D_800CA2E4->func_80064CD0(29, 0, 5, 4, 2, 3, 0);
                }
                else
                {
                    D_800CA2E4->func_80064CD0(D_800CA2E4->func_8006BC58(), 0, 5, 4, 2, 3, 0);
                }
            }
            else
            {
                D_800CA2E4->func_800617B8(D_800E8B84, -1);
            }
        }
    }
    return result;
}

inline s32 IsCaseClosed()
{
    return D_800CA2E4->func_80064F28(8, 0) && (GET_FLAG(4) == 0 || GET_FLAG(4) == 1);
}
inline s32 IsCaseAgain() { return GET_FLAG(4) == 1 && D_800CA2E4->func_80062204() != 0; }

s32 func_800DFA3C(void)
{
    static const ScriptArea areas[12] = {
        { 0, 0, 0, 41, 0 },
        { 1, 1, 1, 38, 0 },
        { 2, 2, 2, 35, 0 },
        { 3, 3, 3, 32, 0 },
        { 4, 4, 4, 29, 0 },
        { 6, 6, 6, 26, 0 },
        { 7, 7, 7, 23, 0 },
        { 8, 8, 8, 20, 0 },
        { 9, 9, 9, 17, 0 },
        { 10, 10, 10, 14, 0 },
        { 6, 6, 6, 11, 0 },
        { 9, 9, 9, 8, 0 },
    };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        switch (D_800CA2E4->func_80064424())
        {
        case 0:
        case 1:
        case 3:
            D_800CA2E4->func_8006B218(18, 35, 77, -1);
            break;
        case 2:
        case 4:
            D_800CA2E4->func_8006B218(18, 35, 56, -1);
            break;
        case 5:
            D_800CA2E4->func_8006B218(18, 35, 13, -1);
            break;
        case 6:
            D_800CA2E4->func_8006B218(18, 35, 23, -1);
            break;
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            D_800CA2E4->func_8006B23C(12, 23, 26, -1, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(12, 24, 22, 26, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x0D000004;
        D_800CA2E4->unk180 = 0x0D000084;
        D_800CA2E4->func_80067208(0xD0000, 0);
        D_800CA2E4->func_80067208(0x012C0000, 4);
        D_800CA2E4->func_800664DC(0xD0000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 6, 60, 10, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 11, 60, 17, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 17, 60, 31, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 17, 60, 33, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 37, 60, 40, 60);
        D_800CA2E4->func_80066FFC(&areas[5], 44, 60, 46, 60);
        D_800CA2E4->func_80066FFC(&areas[6], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[7], 46, 60, 57, 60);
        D_800CA2E4->func_80066FFC(&areas[8], 51, 60, 66, 60);
        D_800CA2E4->func_80066FFC(&areas[9], 42, 45, -1, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    if (IsStepMain())
    {
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065F18(0xFF160000, 0, FLAG(7));
        D_800CA2E4->func_80065F18(0xFF160001, 0, FLAG(10));
        D_800CA2E4->func_80065F18(0xFF160003, 0, 0);
        D_800CA2E4->func_80065F18(0xFF160004, 0, FLAG(9));
        D_800CA2E4->func_80065F18(0xFF160006, 0, FLAG(8));
        D_800CA2E4->func_80065F18(0xFF160400, 0, FLAG(6));
        D_800CA2E4->func_80065F18(0xFF161000, 0, FLAG(11));
        D_800CA2E4->func_80065F18(0xFF161200, 0, 0);
        D_800CA2E4->func_80065F18(0xFF162F10, 0, 0);
        func_800932FC(D_800CA2E4->GetObjects(), 17, 0xFFFF0C00, 0, 0, FLAG(12));
        if (GET_FLAG(12) == 0)
        {
            D_800CA2E4->func_800668FC(64, 64, 64);
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065C70(70, 0, FLAG(9));
        for (i = 0; i < 4; i++)
        {
            if (i != 1)
            {
                D_800CA2E4->func_80065C70(72 + i, 0, 0);
            }
        }
        if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647C4(0x0C000004, 1)) == 0)
        {
            D_800CA2E4->func_80065C70(71, 0, 0);
        }
        for (i = 0; i < 7; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E8B88);
    func_800E55E8();

    SetStep(1);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800650BC(4, 0, 1))
            {
                if (GET_FLAG(0) == 0)
                {
                    if (D_800CA2E4->func_80061F14(14, 0, 0) == 1)
                    {
                        SET_FLAG(0, 1);
                        SET_FLAG(12, 1);
                        D_800C5640->func_8001CC90(D_800CA2E4->func_800647BC(25), 2);
                        D_800CA2E4->func_800668FC(128, 128, 128);
                        D_800CA2E4->func_80065ECC(FLAG(7));
                        D_800CA2E4->func_80065ECC(FLAG(8));
                        D_800CA2E4->func_80065ECC(D_800CA2E4->func_800647C4(0x0C000004, 0));
                        D_800CA2E4->func_80065ECC(D_800CA2E4->func_800647C4(0x0C000004, 14));
                        D_800CA2E4->func_80065ECC(D_800CA2E4->func_800647C4(0x0C000004, 15));
                    }
                }
                else
                {
                    D_800CA2E4->func_80061F14(14, 1, 0);
                }
            }
        }
    }

    SetStep(2);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800E927A = 0;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 36)
            {
                D_800CA2E4->func_8006A574();
            }
            if (D_800CA2E4->func_800643C8() == 35)
            {
                if (D_800E927A++ > 10)
                {
                    D_800CA2E4->func_800673E8(-1);
                    D_800CA2E4->func_800643F4(36);
                }
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F7C(27, 0, 1))
        {
            D_800CA2E4->func_80065280(5);
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(7)))
        {
            if (D_800CA2E4->func_80064F28(28, 0) == 1)
            {
                D_800CA2E4->func_80065AD4(D_800E8BF8, 30);
            }
        }
        if (D_800CA2E4->func_80065E14(FLAG(8)))
        {
            if (D_800CA2E4->func_80064F28(29, 0) == 1)
            {
                D_800CA2E4->func_80065AD4(D_800E8BF8, 30);
            }
        }
    }
    if (IsStepStart())
    {
        D_800E927C = 0;
    }
    if (IsStepMain())
    {
        const ScriptArea* area = areas;

        if (D_800CA2E4->func_80065E14(FLAG(9)))
        {
            s32 isNear = D_800CA2E4->func_80064F28(12, 0);

            if (D_800CA2E4->unk260->unk1D0 == 5)
            {
                if (D_800E927C == 0)
                {
                    if (D_800CA2E4->func_80064F28(12, 0))
                    {
                        D_800E927C = 1;
                        D_800CA2E4->func_80065DC8(FLAG(9));
                        D_800CA2E4->func_8005EB9C(&area[8], &area[11], 55);
                    }
                }
                else
                {
                    D_800CA2E4->unk390 = 6;
                }
            }
            else if (D_800E927C == 1)
            {
                D_800E927C = 2;
                D_800CA2E4->func_80065D78(FLAG(9));
                D_800CA2E4->func_8005EDE8();
            }
            else if (D_800E927C == 2)
            {
                if (D_800CA2E4->func_800658A8())
                {
                    D_800E927C = 0;
                }
            }
            else
            {
                if (isNear)
                {
                    D_800CA2E4->unk390 = 2;
                }
                if (D_800CA2E4->func_8006515C(12, 0))
                {
                    D_800CA2E4->func_80064050(192);
                    D_800CA2E4->func_800617B8(D_800E8BFC, -1);
                }
            }
        }
    }
    CheckDoor(4, 10, FLAG(9));
    if (IsStepMain())
    {
        if (GET_FLAG(5) == 0)
        {
            if (D_800CA2E4->func_8006515C(30, 0))
            {
                D_800CA2E4->func_80064050(0x113);
                World* world = D_800C8004;
                func_8004EBD0(&world->fade, 0, 255, 30, 30, func_80037130(world), 8, 2);
                D_800CA2E4->func_80063B0C(30, 0, 3);
                SET_FLAG(5, 1);
                D_800E927E = 0;
            }
        }
        if (GET_FLAG(5) == 1)
        {
            if (D_800E927E++ > 30)
            {
                SET_FLAG(5, 0);
                if (D_800C5640->func_8001CD34(0x32000002) >= 5)
                {
                    if (D_800CA2E4->func_800653E8(66, 1, 1))
                    {
                        SET_FLAG(5, 2);
                    }
                }
                else
                {
                    if (D_800CA2E4->func_800653E8(65, 1, 1))
                    {
                        SET_FLAG(5, 2);
                    }
                }
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_8006515C(5, 0))
        {
            if (GET_FLAG(2) == 0)
            {
                if (D_800CA2E4->func_80061F14(10, 1, 0) == 2)
                {
                    if (D_800CA2E4->func_800653E8(39, 1, 1))
                    {
                        SET_FLAG(2, 1);
                    }
                }
            }
            else if (GET_FLAG(2) == 1)
            {
                if (D_800CA2E4->func_80061F14(10, 2, 0) == 3)
                {
                    if (D_800CA2E4->func_800653E8(31, 1, 1))
                    {
                        SET_FLAG(2, 2);
                    }
                }
            }
            else
            {
                D_800CA2E4->func_800617B8(D_800E8C00, -1);
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_8006515C(7, 0))
        {
            if (GET_FLAG(3) == 0)
            {
                if (D_800CA2E4->func_80061F14(10, 6, 0) == 7)
                {
                    if (D_800CA2E4->func_800653E8(3, 1, 1))
                    {
                        SET_FLAG(3, 1);
                    }
                }
            }
            else
            {
                D_800CA2E4->func_800617B8(D_800E8C04, -1);
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647C4(0x29000024, 9)) == 0)
        {
            if (IsCaseClosed())
            {
                D_800CA2E4->func_80067688(16, -1, -1, -1);
                if (D_800CA2E4->func_80064AE0() == 16)
                {
                    goto open_case;
                }
                if (IsCaseAgain())
                {
            open_case:
                    SET_FLAG(4, 1);
                    if (D_800CA2E4->func_80061F14(10, 3, 0) == 4)
                    {
                        if (D_800CA2E4->func_800653E8(61, 30, 1))
                        {
                            SET_FLAG(4, 2);
                        }
                    }
                }
                else if (D_800CA2E4->func_80062204())
                {
                    D_800CA2E4->func_800617B8(D_800E8C08, -1);
                }
            }
            else if (D_800CA2E4->func_8006515C(8, 0))
            {
                if (GET_FLAG(4) == 2)
                {
                    if (D_800CA2E4->func_80061F14(10, 5, 0) == 6)
                    {
                        if (D_800CA2E4->func_800653E8(53, 0, 1))
                        {
                            SET_FLAG(4, 3);
                        }
                    }
                }
                else if (GET_FLAG(4) == 3)
                {
                    D_800CA2E4->func_800617B8(D_800E8C0C, -1);
                }
            }
        }
    }
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064424() >= 3)
        {
            D_800CA2E4->func_80065ECC(FLAG(10));
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(10)))
        {
            if (D_800CA2E4->func_80064F28(9, 0) == 1)
            {
                D_800CA2E4->func_80065ECC(FLAG(10));
                D_800CA2E4->func_80065AD4(D_800E8C10, 60);
            }
        }
    }
    if (IsStepStart())
    {
        D_800E9280 = 0;
    }
    if (IsStepMain())
    {
        const ScriptArea* area = areas;

        if (D_800CA2E4->func_80065E14(FLAG(10)))
        {
            s32 isNear = D_800CA2E4->func_80064F28(13, 0);

            if (D_800CA2E4->unk260->unk1D0 == 5)
            {
                if (D_800E9280 == 0)
                {
                    if (D_800CA2E4->func_80064F28(13, 0))
                    {
                        D_800E9280 = 1;
                        D_800CA2E4->func_80065DC8(FLAG(10));
                        D_800CA2E4->func_8005EB9C(&area[5], &area[10], 44);
                    }
                }
                else
                {
                    D_800CA2E4->unk390 = 6;
                }
            }
            else if (D_800E9280 == 1)
            {
                D_800E9280 = 2;
                D_800CA2E4->func_80065D78(FLAG(10));
                D_800CA2E4->func_8005EDE8();
            }
            else if (D_800E9280 == 2)
            {
                if (D_800CA2E4->func_800658A8())
                {
                    D_800E9280 = 0;
                }
            }
            else
            {
                if (isNear)
                {
                    D_800CA2E4->unk390 = 2;
                }
                if (D_800CA2E4->func_8006515C(13, 0))
                {
                    D_800CA2E4->func_80064050(192);
                    D_800CA2E4->func_800617B8(D_800E8C14, -1);
                }
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(6)))
        {
            if (D_800CA2E4->func_8006515C(11, 0))
            {
                D_800CA2E4->func_80064050(192);
                D_800CA2E4->func_800617B8(D_800E8C18, -1);
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F28(2, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E8C1C);
            D_800CA2E4->func_80064CD0(15, 2, 0, 0, 2, 3, 0);
        }
        if (D_800CA2E4->func_80064F28(3, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E8C20);
            D_800CA2E4->func_80064CD0(21, 0, 0, 0, 3, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(0, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E8C24);
            D_800CA2E4->func_80064CD0(12, 0, 0, 2, 0, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(1, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E8C28);
            D_800CA2E4->func_80064CD0(12, 1, 0, 2, 1, 3, 0);
        }
        if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647C4(0x0C000004, 1)) == 1)
        {
            if (D_800CA2E4->func_800650BC(0, 4, 1))
            {
                if (D_800CA2E4->func_800617B8(D_800E8C2C, -1) == 0)
                {
                    D_800CA2E4->func_80064D8C(D_800E8C30);
                    SET_FLAG(11, 1);
                    D_800CA2E4->func_80064CD0(12, 3, 0, 2, 6, 3, 0);
                }
            }
        }
        else if (D_800CA2E4->func_8006515C(0, 4))
        {
            if (D_800CA2E4->func_80064F28(6, 0))
            {
                D_800CA2E4->func_800617B8(D_800E8C34, -1);
            }
        }
    }
    return result;
}

inline void Scenario::func_800E1488(s32 n) { unk10 = n; }
