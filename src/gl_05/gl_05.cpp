#include "gl_05/gl_05.h"

MessageInfo D_800E3B70[] = {
    { 0x200, D_800E3610 },
    { 0x300, D_800E3630 },
    { 0xFF, NULL },
};
const char** D_800E3B88 = D_800E3650;
const char** D_800E3B8C = D_800E3674;
MessageInfo D_800E3B90[] = {
    { 0x700, D_800E3388 },
    { 0x800, D_800E33C8 },
    { 0xA00, D_800E3404 },
    { 0xB00, D_800E3474 },
    { 0xC00, D_800E34EC },
    { 0xD00, D_800E3564 },
    { 0xF00, D_800E358C },
    { 0x1000, D_800E35CC },
    { 0xFF, NULL },
};
const char** D_800E3BD8 = D_800E35F0;
const char** D_800E3BDC = D_800E35F0;
const char** D_800E3BE0 = D_800E35F0;
const char** D_800E3BE4 = (const char**)0x800DBC88; /* in another overlay */
const char** D_800E3BE8 = (const char**)0x800E0148; /* in another overlay */
const char** D_800E3BEC = D_800E3698;
const char** D_800E3BF0 = D_800E36BC;

static s8 D_800E3D48; /* triggering device that is being opened, -1: none */
static s16 D_800E3D4A;
static s16 D_800E3D4C;
static s16 D_800E3D4E;

#define FLAG(n) D_800CA2E4->func_800647CC(n)
#define GET_FLAG(n) D_800C5640->func_8001CD64(FLAG(n))
#define SET_FLAG(n, value) D_800C5640->func_8001CE18(FLAG(n), value)

#define PLACE_ITEM(type, from, flag) \
    { \
        Vec3 p; \
        p.x = from.x; \
        p.y = from.y; \
        p.z = from.z; \
        D_800CA2E4->func_80066038(type, 1, &p, 0, flag, 4); \
    }

inline Voice* GetVoice(s32 n) { return (Voice*)D_800C8000->func_80036E4C(n); }

inline s32 IsHurry() { return D_800CA2E4->func_8006ADEC() == 3 || D_800CA2E4->func_8006ADEC() == 4; }

inline s32 IsAllDisarmed() { return GET_FLAG(0) == 2 && GET_FLAG(1) == 2 && GET_FLAG(2) == 2; }

inline void Fade(s32 from, s32 to, s32 frames, s32 n)
{
    World* world = D_800C8004;

    func_8004EBD0(&world->fade, from, to, frames, n, func_80037130(world), 8, 2);
}

s32 func_800DEA74(void)
{
    static const ScriptArea areas[7] = {
        { 0, 0, 0, 21, 0 },
        { 1, 1, 1, 18, 0 },
        { 2, 2, 2, 15, 0 },
        { 3, 3, 3, 12, 0 },
        { 4, 4, 4, 9, 0 },
        { 5, 5, 5, 6, 0 },
        { 6, 6, 6, 3, 0 },
    };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            D_800CA2E4->func_8006B218(18, 26, -1, -1);
            D_800CA2E4->func_8006B23C(-1, -1, -1, -1, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B218(18, 26, 79, -1);
            D_800CA2E4->func_8006B23C(19, 16, 24, 26, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x28000004;
        D_800CA2E4->unk180 = 0x27000004;
        D_800CA2E4->func_80067208(0x40000, 0);
        D_800CA2E4->func_800664DC(0x40000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 1, 60, 19, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 1, 60, 19, 60);
        D_800CA2E4->func_80066FFC(&areas[3], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 1, 60, 19, 60);
        D_800CA2E4->func_80066FFC(&areas[5], 1, 60, 19, 60);
        D_800CA2E4->func_80066FFC(&areas[6], -1, 60, -1, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        for (i = 0; i < 4; i++)
        {
            D_800CA2E4->func_80065F18(i + 0xFF220000, 0, 0);
        }
    }
    SetStep(-1);
    if (IsStepStart())
    {
        for (i = 0; i < 5; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E3B70);
    func_800E26F8();

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(0, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E3B88);
            D_800CA2E4->func_80064CD0(40, 1, 0, 5, 0, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(1, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E3B8C);
            D_800CA2E4->func_80064CD0(40, 3, 0, 5, 1, 3, 0);
        }
    }
    return result;
}

/* A triggering device: it is opened first and then defused */
#define DEVICE(n, place, message) \
    if (IsStepMain())   \
    {                   \
        s32 no = n; \
        s32 flag = FLAG(no); \
        s32 done = D_800CA2E4->func_800647BC(8 + n); \
 \
        if (D_800C5640->func_8001CD64(flag) != 2)   \
        {                                           \
            if (D_800CA2E4->func_80064EB8(place, 0, 1))   \
            {                                             \
                if (D_800C5640->func_8001CD64(flag) == 0)   \
                {                                           \
                    if (D_800CA2E4->func_80062204())   \
                    {                                  \
                        D_800E3D48 = n; \
                    } \
                }                                                  \
                else if (D_800C5640->func_8001CD64(flag) == 1)     \
                {                                                  \
                    D_800CA2E4->func_80067688(32, -1, -1, -1); \
                    if (D_800CA2E4->func_80064AE0() == 32)   \
                    {                                        \
                        D_800CA2E4->func_8006A614(); \
                        D_800CA2E4->func_80063E08(GetVoice(3)); \
                        s32 answer = func_800D8BCC(D_800CA2E4, 20, n); \
                        D_800CA2E4->func_80063FF8(196, GetVoice(3)); \
                        D_800CA2E4->func_8006A650(); \
                        if (answer == n + 1)   \
                        {                      \
                            D_800C5640->func_8001CE18(flag, 2); \
                            D_800C5640->func_8001CE18(done, 1); \
                        }                         \
                        else if (answer == 0)     \
                        {                         \
                            D_800CA2E4->func_8006A5A0(); \
                            D_800CA2E4->func_8006A6F8(300); \
                            D_800CA2E4->func_80061954(2, -1, 0x201); \
                            D_800CA2E4->func_800643F4(54); \
                            D_800CA2E4->unk30 = 5; \
                        } \
                    }                                         \
                    else if (D_800CA2E4->func_80062204())     \
                    {                                         \
                        D_800CA2E4->func_80061F14(19, 2, 0); \
                    } \
                } \
            } \
        }                                                 \
        else if (D_800CA2E4->func_8006515C(place, 0))     \
        {                                                 \
            D_800CA2E4->func_800617B8(message, -1); \
        } \
    }

s32 func_800DEE94(void)
{
    static const ScriptArea areas[6] = {
        { 0, 0, 0, 15, 0 },
        { 1, 1, 1, 12, 0 },
        { 2, 2, 2, 9, 0 },
        { 4, 4, 4, 6, 0 },
        { 5, 5, 5, 3, 0 },
        { 6, 6, 6, 18, 0 },
    };
    static const s16 cameras[3] = { 29, 30, 31 };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        if (D_800CA2E4->func_80064424() < 4)
        {
            D_800CA2E4->func_8006B218(18, 27, -1, -1);
        }
        else if (D_800CA2E4->func_80064424() == 6)
        {
            D_800CA2E4->func_8006B218(18, 27, 81, -1);
        }
        else
        {
            D_800CA2E4->func_8006B218(18, 27, 23, -1);
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            D_800CA2E4->func_8006B23C(-1, -1, -1, -1, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(16, 22, 26, -1, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x28000004;
        D_800CA2E4->unk180 = 0x28000084;
        D_800CA2E4->func_80067208(0x50000, 0);
        D_800CA2E4->func_800664DC(0x50000);
        D_800CA2E4->func_800670CC(0);
        for (i = 0; i < 6; i++)
        {
            D_800CA2E4->func_80066FFC(&areas[i], -1, 60, -1, 60);
        }
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065F18(0xFF120400, 0, 0);
        D_800CA2E4->func_80065F18(0xFF120401, 0, 0);
        D_800CA2E4->func_80065F18(0xFF120000, 0, 0);
        D_800CA2E4->func_80065F18(0xFF120001, 0, 0);
        for (s32 i = 0; i < 3; i++)
        {
            D_800CA2E4->func_80065F18(i + 0xFF122200, 0, FLAG(i + 3));
        }
    }
    SetStep(-1);
    if (IsStepStart())
    {
        SET_FLAG(8, 1);
        D_800CA2E4->func_80065C70(95, 0, FLAG(8));
        SET_FLAG(9, 1);
        D_800CA2E4->func_80065C70(96, 0, FLAG(9));
        D_800CA2E4->func_80065C70(97, 0, FLAG(6));
        for (i = 0; i < 4; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E3B90);
    func_800E2694();

    SetStep(6);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 52)
            {
                D_800CA2E4->func_8006A574();
                if (IsHurry())
                {
                    D_800CA2E4->func_800673E8(-1);
                }
                else
                {
                    D_800CA2E4->func_80065334(64, 0);
                }
                D_800CA2E4->func_800643F4(53);
            }
        }

        DEVICE(0, 4, D_800E3BD8)
        DEVICE(1, 5, D_800E3BDC)
        DEVICE(2, 6, D_800E3BE0)

        if (IsStepStart())
        {
            D_800E3D48 = -1;
            D_800E3D4A = 0;
        }
        if (IsStepMain())
        {
            if (D_800E3D48 != -1)
            {
                if (++D_800E3D4A == 1)
                {
                    D_800CA2E4->func_80063B0C(60, 0, 3);
                    D_800CA2E4->func_8005FAD0(1, 60);
                    D_800CA2E4->func_800669C0(0, cameras[D_800E3D48], 0, 45, 60);
                    D_800CA2E4->func_80066BD0(4, -1);
                    SET_FLAG(D_800E3D48 + 3, 1);
                }
                if (D_800E3D4A > 60)
                {
                    D_800CA2E4->func_80061F14(19, 2, 0);
                    SET_FLAG(D_800E3D48, 1);
                    D_800E3D48 = -1;
                    D_800E3D4A = 0;
                }
            }
        }

        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 53)
            {
                if (IsAllDisarmed())
                {
                    SET_FLAG(6, 1);
                    D_800CA2E4->func_80063E08(GetVoice(1));
                    D_800CA2E4->func_80063E08(GetVoice(3));
                    Fade(255, 0, 2, 0);
                    if (D_800CA2E4->func_8006ADEC() < 3)
                    {
                        D_800CA2E4->func_80061F14(19, 1, 1);
                        D_800CA2E4->func_8006697C(0, -1, 0x1000, 128);
                    }
                    D_800C5640->func_8001CE18(0x6A6, 1);
                    D_800CA2E4->func_8006A168(-1, 0);
                    D_800CA2E4->func_800643F4(55);
                }
            }
        }

        if (IsStepStart())
        {
            D_800E3D4C = 0;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 55)
            {
                if (++D_800E3D4C == 60)
                {
                    D_800CA2E4->func_800673E8(-1);
                    s32 no = D_800CA2E4->func_8006ADEC();
                    if (no < 3)
                    {
                        if (no >= 0)
                        {
                            D_800CA2E4->func_800643F4(56);
                        }
                    }
                }
                if (D_800E3D4C == 61)
                {
                    D_800CA2E4->func_80063B0C(300, 0, 3);
                    Fade(0, 255, 120, 0);
                }
                if (D_800E3D4C == 180)
                {
                    D_800CA2E4->func_800643F4(69);
                    D_800CA2E4->func_8006A108(-1, 1);
                    func_800E0830(D_800CA2E4, 7);
                    D_800CA2E4->func_80064C1C(34, 0, 0);
                }
            }
        }

        if (IsStepStart())
        {
            D_800E3D4E = 0;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 56)
            {
                if (++D_800E3D4E > 1)
                {
                    D_800CA2E4->func_80065358(120, 0);
                    D_800CA2E4->func_80061954(66, 5, 0);
                    if (D_800CA2E4->func_8006ADEC() == 0)
                    {
                        D_800CA2E4->func_800643F4(57);
                    }
                    else
                    {
                        D_800CA2E4->func_800643F4(59);
                    }
                }
            }
        }
    }

    /* Items */
    D_800CA2E4->step = -1;
    {
        s32 flag = FLAG(12);
        Vec3 pos = { -508, -380, 2864 };

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(98, pos, flag);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(9, 0))
                {
                    if (D_800CA2E4->func_800653E8(98, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }
    {
        s32 type = 109;
        s32 flag = FLAG(13);
        Vec3 pos = { -520, -500, -4360 };

        if (IsHurry())
        {
            if (IsStepStart())
            {
                SVec rot;

                rot.vx = 0;
                rot.vy = 0;
                rot.vz = 110;
                if (D_800CA2E4->func_8006ADEC() == 4)
                {
                    type = 110;
                }
                if (D_800C5640->func_8001CD64(flag) == 0)
                {
                    Vec3 p;

                    p.x = pos.x;
                    p.y = pos.y;
                    p.z = pos.z;
                    D_800CA2E4->func_800660DC(type, 1, &p, &rot, 0, flag, 4);
                }
            }
            if (IsStepMain())
            {
                if (D_800C5640->func_8001CD64(flag) == 0)
                {
                    if (D_800CA2E4->func_8006501C(14, 0))
                    {
                        if (D_800CA2E4->func_8006ADEC() == 4)
                        {
                            type = 110;
                        }
                        if (D_800CA2E4->func_800653E8(type, 1, 0))
                        {
                            D_800C5640->func_8001CE18(flag, 1);
                        }
                    }
                }
            }
        }
    }
    if (IsStepStart())
    {
        if (D_800C5640->func_8001CB9C(0x698, 9) == 0)
        {
            s32 flag = FLAG(10);
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                D_800CA2E4->func_80065F7C(41, 1, 8, 0, flag, 0);
            }
            flag = FLAG(11);
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                D_800CA2E4->func_80065F7C(32, 1, 8, 0, flag, 0);
            }
        }
        else
        {
            s32 flag = FLAG(7);
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                D_800CA2E4->func_80065F7C(23, 1, 19, 0, flag, 0);
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F28(0, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E3BE4);
            D_800CA2E4->func_80064CD0(41, 0, 0, 0, 0, 3, 0);
        }
        if (D_800CA2E4->func_80064F28(2, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E3BE8);
            D_800CA2E4->func_80064CD0(38, 0, 0, 0, 2, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(1, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E3BEC);
            D_800CA2E4->func_80064CD0(39, 0, 0, 4, 1, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(3, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E3BF0);
            D_800CA2E4->func_80064CD0(39, 1, 0, 4, 3, 3, 0);
        }
    }
    return result;
}

inline void func_800E0830(Scenario* scenario, s16 n)
{
    scenario->unk10 = n;
}
