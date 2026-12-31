#include "gl_07/gl_07.h"

MessageInfo D_800E4800[] = {
    { 0x800, D_800E4158 },
    { 0xA00, D_800E41B8 },
    { 0x1200, D_800E4220 },
    { 0xB00, D_800E4268 },
    { 0xC00, D_800E42A8 },
    { 0x1500, D_800E42E8 },
    { 0xFF, NULL },
};
const char** D_800E4838 = D_800E3BB8;
const char** D_800E483C = D_800E431C;
const char** D_800E4840 = D_800E431C;
const char** D_800E4844 = D_800E4374;
const char** D_800E4848 = D_800E439C;
const char** D_800E484C = D_800E43CC;
const char** D_800E4850 = D_800E43E8;
const char** D_800E4854 = D_800E4488;
const char** D_800E4858 = D_800E4438;
const char** D_800E485C = (const char**)0x800E0D20; /* in another overlay */
const char** D_800E4860 = D_800E4414;
MessageInfo D_800E4864[] = {
    { 0xA00, D_800E3F80 },
    { 0xB00, D_800E3FAC },
    { 0xC00, D_800E3FD0 },
    { 0xE00, D_800E3FF0 },
    { 0xF00, D_800E4010 },
    { 0x1000, D_800E4044 },
    { 0x1100, D_800E4074 },
    { 0x1200, D_800E40AC },
    { 0x1300, D_800E40E4 },
    { 0xFF, NULL },
};
const char** D_800E48B4 = D_800E3A8C;
const char** D_800E48B8 = D_800E3AB4;
const char** D_800E48BC = D_800E3AE8;
const char** D_800E48C0 = D_800E3B48;
const char** D_800E48C4 = D_800E3B80;
const char** D_800E48C8 = D_800E3B80;
const char** D_800E48CC = D_800E4108;
const char** D_800E48D0 = D_800E4120;
const char** D_800E48D4 = D_800E4120;
const char** D_800E48D8 = NULL;
const char** D_800E48DC = (const char**)0x800E018C; /* in another overlay */
const char** D_800E48E0 = (const char**)0x800E7828; /* in another overlay */
const char** D_800E48E4 = D_800E44D0;
const char** D_800E48E8 = D_800E4464;
const char** D_800E48EC = D_800E4120;
const char** D_800E48F0 = (const char**)0x800E784C; /* in another overlay */

static s16 D_800E4D88; /* time until the train talks */
static s16 D_800E4D8A; /* time until the train shakes */
static s16 D_800E4D8C;
static s8 D_800E4D8E;
static s16 D_800E4D90; /* time since the door closed */

#define FLAG(n) D_800CA2E4->func_800647CC(n)
#define GET_FLAG(n) D_800C5640->func_8001CD64(FLAG(n))
#define SET_FLAG(n, value) D_800C5640->func_8001CE18(FLAG(n), value)

/* Flag of the other floor */
#define ALARM_FLAG D_800CA2E4->func_800647C4(0x1A000084, 6)

/* An item that is not placed if it was taken before */
#define PLACE_ITEM(type, from, flag) \
    { \
        Vec3 p; \
        p.x = from.x; \
        p.y = from.y; \
        p.z = from.z; \
        D_800CA2E4->func_80066038(type, 1, &p, 0, flag, 4); \
    }

/* Both statues have the same places on the two sides */
inline s32 IsUsed(s32 a, s32 b) { return D_800CA2E4->func_80064EF0(a, 0, 1) || D_800CA2E4->func_80064EF0(b, 0, 1); }
inline s32 IsLookedAt(s32 a, s32 b) { return D_800CA2E4->func_8006515C(a, 0) || D_800CA2E4->func_8006515C(b, 0); }
inline s32 IsPendant() { return D_800CA2E4->func_80064AE0() == 40 || D_800CA2E4->func_80064AE0() == 22; }
inline s32 IsHurry() { return D_800C5640->func_8001CD64(ALARM_FLAG) == 1 && IsAction(31); }
inline s32 IsOpening() { return D_800CA2E4->func_800643C8() == 43 && GET_FLAG(5) == 0; }
inline s32 IsAtStatue() { return (IsAction(4) || IsAction(7) || IsAction(16)) && D_800C5640->func_8001CD64(ALARM_FLAG) == 2; }
inline s32 IsClosetFull() { return GET_FLAG(13) == 0 && D_800C5640->func_8001CB9C(0x698, 11) == 0; }
inline s32 IsCommandIn(s32 from, s32 to) { return D_800CA2E4->func_800643C8() >= from && D_800CA2E4->func_800643C8() < to; }
inline s32 IsLate() { return D_800CA2E4->func_800643C8() >= 50 && D_800CA2E4->func_800643C8() < 52 && D_800CA2E4->func_8006ADEC() < 3; }
inline s32 IsRescued() { return D_800CA2E4->func_800643C8() >= 52 || D_800CA2E4->func_8006ADEC() >= 3; }
inline s32 IsAtSystem() { return IsAction(37) || IsAction(38) || IsAction(29) || IsAction(30); }
inline s32 IsCoatFull() { return GET_FLAG(0) == 0 && GET_FLAG(11) == 0; }
inline s32 IsMusic() { return D_800CA2E4->func_800675A0() == 23 && D_800CA2E4->func_800643C8() >= 51; }

struct ShortVec3
{
    s16 x;
    s16 y;
    s16 z;
};

inline void Fade(s32 from, s32 to, s32 frames, s32 n)
{
    World* world = D_800C8004;

    func_8004EBD0(&world->fade, from, to, frames, n, func_80037130(world), 8, 2);
}

s32 func_800DC740(void)
{
    static const ScriptArea areas[9] = {
        { 0, 0, 0, 27, 0 },
        { 1, 1, 1, 24, 0 },
        { 3, 3, 3, 21, 0 },
        { 5, 5, 5, 18, 0 },
        { 6, 6, 6, 15, 0 },
        { 7, 7, 7, 12, 0 },
        { 8, 8, 8, 9, 0 },
        { 9, 9, 9, 6, 0 },
        { 10, 10, 10, 3, 0 },
    };
    static const Vec3 doorPos = { 0, -640, 4560 };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        if (D_800CA2E4->func_80064424() == 0)
        {
            D_800CA2E4->func_8006B218(18, 30, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B218(18, 30, 61, -1);
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            D_800CA2E4->func_8006B23C(12, 24, 26, -1, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(3, 12, 24, 26, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x1A000004;
        D_800CA2E4->unk180 = 0x19000004;
        D_800CA2E4->func_80067208(0x80000, 0);
        D_800CA2E4->func_800664DC(0x80000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 6, 60, 16, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 4, 60, 19, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 27, 60, 19, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 27, 60, 18, 60);
        D_800CA2E4->func_80066FFC(&areas[5], 27, 60, 31, 60);
        D_800CA2E4->func_80066FFC(&areas[6], 35, 45, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[7], -1, 60, -1, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065F18(0xFF240000, 0, 0);
        D_800CA2E4->func_80065F18(0xFF240001, 0, FLAG(12));
        D_800CA2E4->func_80065F18(0xFF240002, 0, 0);
        D_800CA2E4->func_80065F18(0xFF240003, 0, 0);
        D_800CA2E4->func_80065F18(0xFF241800, 0, FLAG(5));
        D_800CA2E4->func_80065F18(0xFF242F00, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065C70(115, 0, FLAG(12));
        for (i = 0; i < 8; i++)
        {
            D_800CA2E4->func_80065C70(i + 87, 0, 0);
        }
        for (i = 0; i < 6; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E4800);
    func_800E2B74();

    s32 choice = -1;
    SetStep(4);
    if (IsStep())
    {
        if (D_800CA2E4->func_800643C8() >= 42)
        {
            s32 type1 = 96;
            s32 type2 = 18;
            s32 flag1 = FLAG(3);
            s32 flag2 = FLAG(6);

            if (IsStepStart())
            {
                if (D_800C5640->func_8001CD64(flag1) == 0)
                {
                    Vec3 p;
                    p.Set(-192, -432, 1184);
                    D_800CA2E4->func_80066038(type1, 1, &p, 0, flag1, 4);
                }
                if (D_800C5640->func_8001CD64(flag2) == 0)
                {
                    Vec3 p;
                    p.Set(-192, -432, 1184);
                    D_800CA2E4->func_80066038(type2, 1, &p, 0, flag2, 4);
                }
            }
            if (IsStepMain())
            {
                if (D_800CA2E4->func_8006515C(5, 0))
                {
                    if (GET_FLAG(3) == 0)
                    {
                        if (D_800CA2E4->func_800653E8(type1, 1, 0))
                        {
                            SET_FLAG(3, 1);
                        }
                    }
                    else if (GET_FLAG(6) == 0)
                    {
                        if (D_800CA2E4->func_800653E8(type2, 1, 0))
                        {
                            SET_FLAG(6, 1);
                        }
                    }
                }
            }
        }
        if (IsStepStart())
        {
            D_800E4D88 = 2;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 43)
            {
                if (D_800E4D88 >= 0)
                {
                    if (--D_800E4D88 == 0)
                    {
                        switch (D_800CA2E4->func_8006ADEC())
                        {
                        case 0:
                        case 1:
                        case 2:
                            if (IsHurry())
                            {
                                D_800CA2E4->func_8005FAD0(1, 90);
                                D_800CA2E4->func_80063B0C(90, 0, 3);
                                D_800CA2E4->func_80066ADC(60, 90);
                                D_800CA2E4->func_80066BD0(2, -1);
                                D_800CA2E4->func_8006622C(4, D_800E4838, 0, 0, 0);
                                D_800C5640->func_8001CE18(ALARM_FLAG, 2);
                            }
                            else if (D_800C5640->func_8001CD64(ALARM_FLAG) == 2)
                            {
                                D_800CA2E4->func_8006622C(5, D_800E4838, 0, 0, 0);
                            }
                            break;
                        }
                    }
                }
            }
        }
        s32 flag = FLAG(9);
        if (IsStepMain())
        {
            Vec3 p;
            SVec rot;
            Vec3 pos;
            Vec3 pos2;

            if (IsOpening())
            {
                switch (D_800CA2E4->func_8006ADEC())
                {
                case 3:
                case 4:
                    if (D_800C5640->func_8001CBD8(FLAG(7), 0) == 0)
                    {
                        if (IsUsed(6, 16))
                        {
                            D_800CA2E4->func_80067688(40, 22, -1, -1);
                            if (IsPendant())
                            {
                                D_800CA2E4->func_80061F14(12, 5, 0);
                                func_8008C564();
                                D_800C5640->func_8001CC90(FLAG(7), 0);
                            }
                        }
                    }
                    if (D_800C5640->func_8001CBD8(FLAG(7), 1) == 0)
                    {
                        if (IsUsed(7, 17))
                        {
                            D_800CA2E4->func_80067688(40, 22, -1, -1);
                            if (IsPendant())
                            {
                                D_800CA2E4->func_80061F14(12, 7, 0);
                                func_8008C564();
                                D_800C5640->func_8001CC90(FLAG(7), 1);
                            }
                        }
                    }
                    if (GET_FLAG(7) == 3)
                    {
                        pos = doorPos;
                        p.Set(pos.x, pos.y, pos.z);
                        rot.vx = 990;
                        rot.vy = 0;
                        rot.vz = 0;
                        D_800CA2E4->func_800660DC(36, 1, &p, &rot, 0, flag, 5);
                        D_800CA2E4->func_80063B0C(90, 0, 3);
                        D_800CA2E4->func_80066A9C(p.x, p.y, p.z, 0, 45, 90);
                        D_800CA2E4->func_80066BD0(4, -1);
                        SET_FLAG(5, 1);
                    }
                    break;
                case 0:
                case 1:
                case 2:
                    if (IsAtStatue())
                    {
                        func_8008C618(40);
                        D_800CA2E4->func_80062E08(0, 17, 0);
                        D_800CA2E4->func_80065334(53, 0);
                        D_800C5640->func_8001CC90(FLAG(7), 0);
                        D_800C5640->func_8001CC90(FLAG(7), 1);
                        pos2 = doorPos;
                        p.Set(pos2.x, pos2.y, pos2.z);
                        rot.vx = 990;
                        rot.vy = 0;
                        rot.vz = 0;
                        D_800CA2E4->func_800660DC(36, 1, &p, &rot, 0, flag, 5);
                        SET_FLAG(5, 1);
                    }
                    break;
                case 5:
                    break;
                }
            }
        }
    }

    SetStep(-1);
    if (IsStepMain() && choice == -1)
    {
        if (D_800C5640->func_8001CBD8(FLAG(7), 0) == 0)
        {
            s32 answer = -1;

            if (IsUsed(6, 16))
            {
                D_800CA2E4->func_80067688(40, 22, -1, -1);
                if (IsPendant())
                {
                    answer = 1;
                }
                else if (D_800CA2E4->func_80062204())
                {
                    answer = 0;
                }
                if (answer != -1)
                {
                    D_800CA2E4->func_80061F14(12, answer, 0);
                }
            }
        }
        else if (IsLookedAt(6, 16))
        {
            D_800CA2E4->func_800617B8(D_800E483C, -1);
        }
        if (D_800C5640->func_8001CBD8(FLAG(7), 1) == 0)
        {
            s32 answer = -1;

            if (IsUsed(7, 17))
            {
                D_800CA2E4->func_80067688(40, 22, -1, -1);
                if (IsPendant())
                {
                    answer = 3;
                }
                else if (D_800CA2E4->func_80062204())
                {
                    answer = 2;
                }
                if (answer != -1)
                {
                    D_800CA2E4->func_80061F14(12, answer, 0);
                }
            }
        }
        else if (IsLookedAt(7, 17))
        {
            D_800CA2E4->func_800617B8(D_800E4840, -1);
        }
    }
    if (GET_FLAG(5) == 0)
    {
        if (D_800CA2E4->func_8006515C(9, 0) == 1)
        {
            D_800CA2E4->func_800617B8(D_800E4844, -1);
        }
    }
    else if (D_800CA2E4->func_800650BC(9, 0, 1) == 1)
    {
        if (GET_FLAG(9) == 0)
        {
            if (D_800CA2E4->func_80061F14(13, 0, 0) == 1)
            {
                D_800CA2E4->func_800653E8(36, 1, 1);
                SET_FLAG(9, 1);
                D_800CA2E4->func_800643F4(44);
                D_800CA2E4->func_8006A574();
            }
        }
        else if (D_800CA2E4->func_800643C8() < 50)
        {
            D_800CA2E4->func_80061F14(13, 1, 0);
        }
        else
        {
            D_800CA2E4->func_800617B8(D_800E4848, -1);
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_8006515C(13, 0))
        {
            if (IsClosetFull())
            {
                if (D_800C5640->func_8001CB9C(0x698, 0) == 0)
                {
                    if (D_800CA2E4->func_80061F14(29, 1, 0) == 1)
                    {
                        if (D_800CA2E4->func_800653E8(45, 0, 1))
                        {
                            SET_FLAG(13, 1);
                        }
                    }
                }
                else
                {
                    if (D_800CA2E4->func_80061F14(29, 2, 0) == 2)
                    {
                        if (D_800CA2E4->func_800653E8(64, 1, 1))
                        {
                            SET_FLAG(13, 1);
                        }
                    }
                }
            }
            else
            {
                D_800CA2E4->func_800617B8(D_800E484C, -1);
            }
        }
    }
    {
        s32 flag = FLAG(12);

        if (IsStepMain())
        {
            func_8009E758(9, 19, flag);
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(12)))
        {
            if (D_800CA2E4->func_8006515C(20, 0))
            {
                D_800CA2E4->func_80064050(192);
                D_800CA2E4->func_800617B8(D_800E4850, -1);
            }
        }
    }
    if (IsStepStart())
    {
        D_800E4D8A = ((rand() & 63) + 120) * 30;
    }
    if (IsStepMain())
    {
        if (--D_800E4D8A < 0)
        {
            D_800E4D8A = ((rand() & 63) + 120) * 30;
            s32 n = rand() % 3;
            if (n < 2)
            {
                D_800CA2E4->func_8006697C(0, 120, 0x1000, 64);
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F7C(14, 0, 1))
        {
            D_800CA2E4->func_80065280(6);
        }
    }

    D_800CA2E4->step = -1;
    {
        s32 flag = FLAG(8);
        Vec3 pos = { 552, -244, -776 };

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(95, pos, flag);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(15, 0))
                {
                    if (D_800CA2E4->func_800653E8(95, 1, 0))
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
            D_800CA2E4->func_80064D8C(D_800E4854);
            if (D_800CA2E4->func_800643C8() == 44)
            {
                switch (D_800CA2E4->func_8006ADEC())
                {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                    func_800DF96C(D_800CA2E4, 5);
                    break;
                }
            }
            D_800CA2E4->func_80064CD0(26, 1, 0, 3, 2, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(4, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E4858);
            D_800CA2E4->func_80064CD0(26, 3, 0, 5, 4, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(3, 0, 1))
        {
            if (D_800C5640->func_8001CD64(0x6A6) == 0)
            {
                D_800CA2E4->func_80064D8C(D_800E485C);
                D_800CA2E4->func_80064CD0(D_800CA2E4->func_8006BC58(), 0, 3, 4, 3, 3, 0);
            }
            else
            {
                D_800CA2E4->func_800617B8(D_800E4860, -1);
            }
        }
    }
    return result;
}

s32 func_800DE0E8(void)
{
    static const ScriptArea areas[10] = {
        { 0, 0, 0, 30, 0 },
        { 1, 1, 1, 27, 0 },
        { 2, 2, 2, 24, 0 },
        { 3, 3, 3, 21, 0 },
        { 4, 4, 4, 18, 0 },
        { 5, 5, 5, 15, 0 },
        { 8, 8, 8, 12, 0 },
        { 9, 9, 9, 9, 0 },
        { 10, 10, 10, 6, 0 },
        { 11, 11, 11, 3, 0 },
    };
    static const ScriptArea lateArea = { 6, 6, 6, 33, 0 };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        if (D_800CA2E4->func_80064424() == 0)
        {
            D_800CA2E4->func_8006B218(18, 31, -1, -1);
        }
        else if (D_800CA2E4->func_80064424() == 2)
        {
            D_800CA2E4->func_8006B218(18, 31, 15, -1);
        }
        else if (D_800CA2E4->func_80064424() == 3)
        {
            D_800CA2E4->func_8006B218(18, 31, 15, -1);
        }
        else if (D_800CA2E4->func_80064424() == 4)
        {
            D_800CA2E4->func_8006B218(18, 31, 60, -1);
        }
        else if (D_800CA2E4->func_80064424() == 5)
        {
            D_800CA2E4->func_8006B218(18, 31, 14, -1);
        }
        else
        {
            D_800CA2E4->func_8006B218(18, 31, 61, -1);
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            D_800CA2E4->func_8006B23C(12, 24, 22, 26, -1, -1, -1, -1);
        }
        else if (D_800CA2E4->func_80064424() == 6)
        {
            D_800CA2E4->func_8006B23C(1, 3, 8, -1, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(3, 12, 24, 26, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x1A000004;
        D_800CA2E4->unk180 = 0x1A000084;
        D_800CA2E4->func_80067208(0x90000, 0);
        D_800CA2E4->func_800664DC(0x90000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 25, 60, 18, 60);
        D_800CA2E4->func_80066FFC(&areas[2], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[3], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[4], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[5], 32, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[6], 32, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[7], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[8], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[9], 19, 60, 41, 60);
        if (IsLate())
        {
            D_800CA2E4->func_80066FFC(&lateArea, -1, 60, -1, 60);
        }
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065F18(0xFF140400, 0, FLAG(4));
        D_800CA2E4->func_80065F18(0xFF140401, 0, FLAG(2));
        D_800CA2E4->func_80065F18(0xFF140000, 0, 0);
        D_800CA2E4->func_80065F18(0xFF140001, 0, 0);
        for (i = 0; i < 4; i++)
        {
            D_800CA2E4->func_80065F18(i + 0xFF140003, 0, 0);
        }
        D_800CA2E4->func_80065F18(0xFF142000, 0, 0);
        D_800CA2E4->func_80065F18(0xFF142300, 0, FLAG(1));
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065C70(86, 0, FLAG(4));
        for (i = 0; i < 4; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E4864);
    func_800E2440();

    SetStep(2);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800E4D8C = 0;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 36)
            {
                D_800CA2E4->func_8006A574();
            }
            if (D_800CA2E4->func_800643C8() == 35)
            {
                if (D_800E4D8C++ > 60)
                {
                    D_800CA2E4->func_800673E8(-1);
                    D_800CA2E4->func_800643F4(36);
                }
            }
        }
    }

    SetStep(4);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_800643C8() == 43)
            {
                switch (D_800CA2E4->func_8006ADEC())
                {
                case 0:
                case 1:
                case 2:
                    if (GET_FLAG(6) == 0)
                    {
                        D_800CA2E4->func_8005FAD0(1, 90);
                        D_800CA2E4->func_80063B0C(90, 0, 3);
                        D_800CA2E4->func_80066ADC(60, 90);
                        D_800CA2E4->func_80066BD0(2, -1);
                        D_800CA2E4->func_8006622C(6, D_800E48B4, 0, 0, 0);
                        SET_FLAG(6, 1);
                    }
                    else if (GET_FLAG(6) == 1)
                    {
                        D_800CA2E4->func_8006622C(7, D_800E48B4, 0, 0, 0);
                    }
                    break;
                }
            }
        }
    }

    SetStep(6);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_800643C8() >= 50)
            {
                switch (D_800CA2E4->func_8006ADEC())
                {
                case 0:
                case 1:
                case 2:
                    D_800CA2E4->func_8006622C(1, D_800E48B8, 0, 0, 0);
                    /* fallthrough */
                case 3:
                    if (IsRescued())
                    {
                        D_800CA2E4->func_8006622C(2, D_800E48C4, 0, 0, 0);
                    }
                    else
                    {
                        D_800CA2E4->func_8006622C(2, D_800E48C0, 0, 0, 0);
                    }
                    /* fallthrough */
                case 4:
                    D_800CA2E4->func_8006622C(0, D_800E48BC, 0, 0, 0);
                    break;
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 50)
            {
                if (IsAtSystem())
                {
                    s32 scene;
                    s32 next;

                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647BC(7), 1);
                    switch (D_800CA2E4->func_8006ADEC())
                    {
                    case 3:
                    case 4:
                    case 5:
                        scene = 62;
                        next = 52;
                        break;
                    default:
                        scene = 61;
                        next = 51;
                        break;
                    }
                    D_800CA2E4->func_8006A5A0();
                    D_800CA2E4->func_8006A108(2, 0);
                    D_800CA2E4->func_80065358(60, 60);
                    D_800CA2E4->func_80065334(scene, 0);
                    D_800CA2E4->func_80062E08(0, 32, 0x400);
                    D_800C5640->func_8001CE18(0x6A6, 0);
                    D_800CA2E4->func_800643F4(next);
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 51)
            {
                if (D_800CA2E4->func_8006ADEC() < 3)
                {
                    if (D_800CA2E4->func_80063A8C() == 16)
                    {
                        D_800CA2E4->func_80067688(38, -1, -1, -1);
                        if (D_800CA2E4->func_80064AE0() == 38)
                        {
                            func_8008C564();
                            D_800CA2E4->func_800661B4(2, D_800E48C8);
                            D_800CA2E4->func_80065334(63, 0);
                            D_800CA2E4->func_80065ECC(D_800CA2E4->func_800647C4(0x26000084, 4));
                            D_800CA2E4->func_800643F4(52);
                        }
                    }
                }
            }
        }
        if (IsStepStart())
        {
            D_800E4D8E = 0;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_8006ADEC() >= 3)
            {
                if (GET_FLAG(5) == 0)
                {
                    if (D_800E4D8E == 0)
                    {
                        D_800CA2E4->func_80065F7C(19, 1, 37, 0, FLAG(5), 0);
                        D_800E4D8E = 1;
                    }
                }
            }
        }
    }

    s32 type = 113;
    D_800CA2E4->step = -1;
    {
        s32 flag = FLAG(7);
        Vec3 pos = { 936, -216, -1939 };

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(type, pos, flag);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800C5640->func_8001CB9C(0x698, 0))
                {
                    type = 103;
                }
                if (D_800CA2E4->func_8006501C(13, 0))
                {
                    if (D_800CA2E4->func_800653E8(type, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }
    {
        s32 flag = FLAG(10);
        Vec3 pos = { 720, -560, 3564 };
        ShortVec3 angle = { -1024, 0, 0 };

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                s32 x = pos.x;
                s32 y = pos.y;
                s32 z = pos.z;
                s32 angleX = angle.x;
                s32 angleY = angle.y;
                s32 angleZ = angle.z;
                Vec3 p;
                p.x = x;
                p.y = y;
                p.z = z;
                SVec rot;
                rot.vx = angleX;
                rot.vy = angleY;
                rot.vz = angleZ;
                D_800CA2E4->func_800660DC(120, 1, &p, &rot, 0, flag, 4);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(22, 0))
                {
                    if (D_800CA2E4->func_800653E8(120, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }
    if (IsStepMain())
    {
        if (IsCoatFull())
        {
            if (D_800CA2E4->func_800650BC(5, 0, 1))
            {
                if (D_800CA2E4->func_80061F14(4, 0, 0) == 1)
                {
                    SET_FLAG(0, 1);
                    SET_FLAG(11, 1);
                }
            }
        }
        else if (D_800CA2E4->func_8006515C(5, 0))
        {
            D_800CA2E4->func_800617B8(D_800E48CC, -1);
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(4)))
        {
            if (D_800CA2E4->func_8006515C(9, 0))
            {
                D_800CA2E4->func_80064050(192);
                D_800CA2E4->func_800617B8(D_800E48D0, -1);
            }
        }
    }
    {
        s32 flag = FLAG(4);

        if (IsStepMain())
        {
            func_8009E758(6, 4, flag);
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(2)))
        {
            if (D_800CA2E4->func_8006515C(8, 0))
            {
                D_800CA2E4->func_80064050(192);
                D_800CA2E4->func_800617B8(D_800E48D4, -1);
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F28(0, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E48DC);
            if (D_800CA2E4->func_800643C8() == 42)
            {
                D_800CA2E4->func_8006A108(9, 0);
            }
            if (IsMusic())
            {
                D_800CA2E4->func_800675E8(28);
                D_800CA2E4->unk394 = 14;
            }
            D_800CA2E4->func_80064CD0(38, 1, 0, 0, 0, 3, 0);
        }
        if (D_800CA2E4->func_80064F28(2, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E48E0);
            D_800CA2E4->func_80064CD0(15, 0, 0, 0, 2, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(1, 0, 1))
        {
            if (D_800CA2E4->func_800643C8() == 43)
            {
                D_800CA2E4->func_8006A5A0();
                D_800CA2E4->func_8006A108(12, 0);
            }
            D_800CA2E4->func_80064D8C(D_800E48E4);
            D_800CA2E4->func_80064CD0(25, 2, 0, 2, 1, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(3, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E48E8);
            D_800CA2E4->func_80064CD0(25, 4, 0, 4, 3, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(6, 0, 1))
        {
            if (GET_FLAG(0) == 1)
            {
                SET_FLAG(1, 1);
                D_800CA2E4->func_80064050(251);
                D_800CA2E4->func_80063B0C(255, 98, 3);
                Fade(0, 255, 120, -1);
                D_800E4D90 = 0;
                SET_FLAG(8, 1);
            }
            else
            {
                D_800CA2E4->func_80064050(192);
                D_800CA2E4->func_800617B8(D_800E48EC, -1);
            }
        }
        if (GET_FLAG(8) == 1)
        {
            if (D_800E4D90 == 180)
            {
                D_800CA2E4->func_8006A7A4(124, 60);
            }
            if (D_800E4D90++ >= 240)
            {
                SET_FLAG(8, 0);
                if (D_800CA2E4->func_800643C8() == 30)
                {
                    D_800CA2E4->func_800643F4(31);
                    SET_FLAG(0, 0);
                    SET_FLAG(1, 0);
                }
                D_800CA2E4->func_80064D8C(D_800E48F0);
                D_800CA2E4->func_80064C1C(15, 4, 0);
            }
        }
    }
    return result;
}

void func_800DF96C(Scenario* scenario, s16 n)
{
    scenario->unk10 = n;
}

