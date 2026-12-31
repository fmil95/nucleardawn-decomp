#include "gl_17/gl_17.h"
#include "gl_20/place.h"

MessageInfo D_800DE090[] = {
    { 0x800, D_800DDE98 },
    { 0x1300, D_800DDECC },
    { 0xFF, NULL },
};
const char* const* D_800DE0A8 = D_800DDC90;
const char* const* D_800DE0AC = D_800DDC64;
const char* const* D_800DE0B0 = D_800DDF00;
const char* const* D_800DE0B4 = D_800DDF00;
const char* const* D_800DE0B8 = D_800DDC90;
const char* const* D_800DE0BC = D_800DDFB8;
const char** D_800DE0C0 = D_800E0D8C;
const char* const* D_800DE0C4 = D_800DDF64;
const char* const* D_800DE0C8 = D_800DDF64;
const char* const* D_800DE0CC = D_800DDFF4;
const char* const* D_800DE0D0 = D_800DE018;
const char* const* D_800DE0D4 = D_800DE030;
const char** D_800DE0D8 = D_800E0D8C;

static s8 D_800DE2D0;
static s32 D_800DE2D4;
static s16 D_800DE2D8;
static s16 D_800DE2DA;
static s16 D_800DE2DC;
static s16 D_800DE2DE;

#define FLAG(n) D_800CA2E4->func_800647CC(n)
#define GET_FLAG(n) D_800C5640->func_8001CD64(FLAG(n))
#define SET_FLAG(n, value) D_800C5640->func_8001CE18(FLAG(n), value)

inline s32 IsHatchOpen()
{
    return D_800CA2E4->func_800643C8() >= 0x2E && GET_FLAG(2) == 2;
}

inline s32 IsCommandRange(s32 first, s32 last)
{
    return D_800CA2E4->func_800643C8() >= first && D_800CA2E4->func_800643C8() < last;
}

inline s32 IsJackFree()
{
    return IsAction(0x1D) || IsAction(0x1E) || IsAction(0x1F);
}

inline s32 IsDiscLeft()
{
    return D_800CA2E4->func_800643C8() >= 0x2B && D_800CA2E4->func_8006ADEC() < 3;
}

inline s32 IsContainerExamined()
{
    return D_800CA2E4->func_8006515C(12, 0) || D_800CA2E4->func_8006515C(10, 0) || D_800CA2E4->func_8006515C(1, 0);
}

inline s32 IsGuardGone()
{
    return D_800CA2E4->func_80064A68(0x24) <= 0 && D_800CA2E4->func_80064A68(0x25) <= 0;
}

inline void Fade(s32 from, s32 to, s32 frames, s32 n)
{
    World* world = D_800C8004;

    func_8004EBD0(&world->fade, from, to, frames, n, func_80037130(world), 8, 2);
}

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

extern "C"
{

s32 func_800D90E0(void)
{
    static const ScriptArea areas[5] = {
        { 1, 1, 1, 3, 0 },
        { 2, 2, 2, 6, 0 },
        { 3, 3, 3, 9, 0 },
        { 4, 4, 4, 12, 0 },
        { 5, 5, 5, 15, 0 },
    };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        if (D_800CA2E4->func_80064424() == 0)
        {
            D_800CA2E4->func_8006B218(0x12, 0x35, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B218(0x12, 0x35, 0x39, -1);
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
            D_800CA2E4->func_8006B23C(1, 6, -1, -1, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x2B000004;
        D_800CA2E4->unk180 = 0x2B000024;
        D_800CA2E4->func_80067208(0x1F0000, 0);
        D_800CA2E4->func_800664DC(0x1F0000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 0, 60, 27, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 0, 60, 27, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 0, 60, 37, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 24, 60, 60, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 24, 60, 60, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }

    if (IsStepStart())
    {
        if (GET_FLAG(0x13) == 0)
        {
            D_800CA2E4->func_80065ECC(FLAG(0xB));
        }
        else
        {
            D_800CA2E4->func_80065E7C(FLAG(0xB));
        }
        D_800CA2E4->func_80065F18(0xFF1F0400, 0, FLAG(0xB));
        D_800CA2E4->func_80065F18(0xFF1F0401, 0, 0);
        D_800CA2E4->func_80065F18(0xFF1F0000, 0, FLAG(0x12));
        D_800CA2E4->func_80065F18(0xFF1F2F00, 0, 0);
        for (i = 0; i < 3; i++)
        {
            D_800CA2E4->func_80065F18(0xFF1F1100 + i, 0, 0);
        }
        D_800CA2E4->func_80065F18(0xFF1F1104, 0, 0);
        if (GET_FLAG(5) == 0)
        {
            D_800CA2E4->func_80065F18(0xFF1F1105, 0, FLAG(5));
        }
        if (GET_FLAG(6) == 0)
        {
            D_800CA2E4->func_80065F18(0xFF1F1106, 0, FLAG(6));
        }
        if (GET_FLAG(7) == 0)
        {
            D_800CA2E4->func_80065F18(0xFF1F1107, 0, FLAG(7));
        }
        if (GET_FLAG(8) == 0)
        {
            D_800CA2E4->func_80065F18(0xFF1F1108, 0, FLAG(8));
        }
        if (GET_FLAG(9) == 0)
        {
            D_800CA2E4->func_80065F18(0xFF1F110A, 0, FLAG(9));
        }
        D_800CA2E4->func_80065F18(0xFF1F3200, 0, FLAG(0x10));
        D_800CA2E4->func_80065F18(0xFF1F2700, 0, 0);
    }

    SetStep(-1);
    if (IsStepStart())
    {
        SET_FLAG(0xF, 1);
        for (i = 0; i < 3; i++)
        {
            D_800CA2E4->func_80065C70(0x6D + i, 0, FLAG(0xF));
        }
        for (i = 0; i < 2; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800DE090);
    func_800DD90C();

    SetStep(5);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (IsHatchOpen())
            {
                D_800CA2E4->func_80064050(0x180);
            }
        }
        if (IsStepStart())
        {
            if (IsCommandRange(0x2D, 0x30))
            {
                if (D_800CA2E4->func_800643C8() == 0x2F)
                {
                    D_800CA2E4->func_8006622C(4, D_800DE0A8, 0, 0, 0);
                }
                else if (GET_FLAG(0) == 0)
                {
                    D_800CA2E4->func_8006622C(0, D_800DE0AC, 0, 0x2B00003C, 0);
                }
                else if (GET_FLAG(0) == 2)
                {
                    D_800CA2E4->func_8006622C(0, D_800DE0AC, 0, 0x2B00003C, 0);
                }
            }
        }

        /* Jack is freed */
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 0x2D)
            {
                if (GET_FLAG(0) == 0)
                {
                    if (IsJackFree())
                    {
                        if (D_800CA2E4->func_8006ADEC() == 5)
                        {
                            D_800CA2E4->func_80065334(0x39, 0);
                            D_800CA2E4->func_800661D8(0x2B00003C);
                            D_800CA2E4->func_8006622C(3, NULL, 0, 0, 0);
                            D_800CA2E4->func_800643F4(0x31);
                            D_800CA2E4->func_800661D8(0x2B00003E);
                            D_800CA2E4->func_80062E08(0, 0x2B, 0x800);
                            D_800CA2E4->func_80063B0C(-1, 0, 3);
                            D_800CA2E4->func_800669C0(0, 0x4B, 0, 90, -1);
                            D_800CA2E4->func_80066BD0(4, -1);
                        }
                        else
                        {
                            D_800CA2E4->func_80062E08(0, 0x2B, 0x800);
                            D_800CA2E4->func_80065334(0x37, 0);
                        }
                        SET_FLAG(0, 1);
                    }
                }
                else
                {
                    D_800CA2E4->func_80067688(0x24, 0x25, -1, -1);
                    D_800CA2E4->func_800654F0();
                    if (D_800CA2E4->func_80064AE0() == 0x24)
                    {
                        func_8008C564();
                        D_800C5640->func_8001CC90(FLAG(0x12), 5);
                        D_800CA2E4->func_80065358(0, 60);
                        D_800CA2E4->func_80065334(0x38, 0);
                        D_800CA2E4->func_80065358(0, 60);
                        Fade(255, 0, 60, 0);
                        D_800CA2E4->func_80065334(0x2C, 0);
                        D_800CA2E4->func_80065F18(0xFF1F2800, 0, FLAG(1));
                        D_800CA2E4->func_800661D8(0x2B00003E);
                        D_800C5640->func_8001CC54(0x698, 3);
                        SET_FLAG(0, 2);
                        D_800CA2E4->func_800643F4(0x2E);
                    }
                    else if (D_800CA2E4->func_80064AE0() == 0x25)
                    {
                        func_8008C564();
                        D_800C5640->func_8001CC90(FLAG(0x12), 5);
                        D_800CA2E4->func_80065358(0, 60);
                        D_800CA2E4->func_80065334(0x38, 0);
                        D_800CA2E4->func_80065358(0, 60);
                        Fade(255, 0, 60, 0);
                        D_800CA2E4->func_80065334(0x2C, 0);
                        D_800CA2E4->func_80065F18(0xFF1F2800, 0, FLAG(1));
                        D_800CA2E4->func_800661D8(0x2B00003E);
                        SET_FLAG(0, 2);
                        D_800CA2E4->func_800643F4(0x2E);
                    }
                }
            }
        }

        /* Hatch of the tank */
        if (IsStepStart())
        {
            D_800DE2D4 = 0;
            D_800DE2D0 = 0;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 0x2E)
            {
                if (D_800DE2D0 == 0)
                {
                    D_800CA2E4->func_80065F18(0xFF1F2800, 0, FLAG(1));
                    D_800DE2D0 = 1;
                    if (GET_FLAG(1) == 0)
                    {
                        s32 no = D_800CA2E4->func_8006ADEC();
                        s32 state = 1;
                        if (no >= 0)
                        {
                            state = no >= 3;
                        }
                        SET_FLAG(2, state);
                    }
                }
                if (D_800DE2D0 == 1)
                {
                    if (GET_FLAG(1) == 1)
                    {
                        D_800DE2D4++;
                    }
                    if (GET_FLAG(2) < 2)
                    {
                        if (D_800CA2E4->func_800650BC(3, 0, 1))
                        {
                            if (D_800DE2D4 == 0)
                            {
                                D_800CA2E4->func_80063B0C(60, 0, 3);
                                D_800CA2E4->func_8005FAD0(1, 60);
                                D_800CA2E4->func_800669C0(0, 0x26, 0, 45, 60);
                                D_800CA2E4->func_80066BD0(4, -1);
                                SET_FLAG(1, 1);
                            }
                            s32 type = GET_FLAG(2) != 0;
                            if (D_800DE2D4 > 60)
                            {
                                s32 item = D_800CA2E4->func_80061F14(0x12, type, 0);
                                if (item == 1)
                                {
                                    if (D_800CA2E4->func_800653E8(0x26, 1, 1))
                                    {
                                        SET_FLAG(2, 1);
                                    }
                                }
                                else if (item == 2)
                                {
                                    if (D_800CA2E4->func_800653E8(0x14, 1, 1))
                                    {
                                        SET_FLAG(2, 2);
                                    }
                                }
                            }
                        }
                    }
                    else
                    {
                        if (D_800CA2E4->func_8006515C(3, 0))
                        {
                            D_800CA2E4->func_800617B8(D_800DE0B0, -1);
                        }
                    }
                }
            }
            else
            {
                if (D_800CA2E4->func_8006515C(3, 0))
                {
                    D_800CA2E4->func_800617B8(D_800DE0B4, -1);
                }
            }
        }

        if (IsStepStart())
        {
            if (GET_FLAG(3) == 1)
            {
                D_800CA2E4->func_8006697C(2, -1, 0x1000, 0x80);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 0x2E)
            {
                if (GET_FLAG(3) == 0)
                {
                    if (D_800CA2E4->func_80063A8C() == 11)
                    {
                        D_800CA2E4->func_80067688(0x14, -1, -1, -1);
                        if (D_800CA2E4->func_80064AE0() == 0x14)
                        {
                            D_800CA2E4->func_8006A574();
                            D_800CA2E4->func_80065334(0x3A, 0);
                            D_800CA2E4->func_80062E08(0, 0x3F, -0x400);
                            D_800CA2E4->func_80063B0C(40, 0, 3);
                            D_800C5640->func_8001CC90(FLAG(0x10), 0);
                            D_800CA2E4->func_800661D8(0x2B00003C);
                            D_800CA2E4->func_8006622C(2, D_800DE0B8, 0, 0, 0);
                            D_800CA2E4->func_800643F4(0x2F);
                            SET_FLAG(3, 1);
                            for (i = 0; i < 5; i++)
                            {
                                D_800C5640->func_8001CC90(FLAG(5 + i), 1);
                            }
                            D_800CA2E4->func_8006697C(2, -1, 0x1000, 0x80);
                        }
                    }
                }
            }
        }

        if (IsStepStart())
        {
            D_800DE2D8 = 0;
        }
        if (IsStepMain())
        {
            if (GET_FLAG(3) == 1)
            {
                D_800DE2D8++;
            }
            if (D_800DE2D8 > 30)
            {
                if (GET_FLAG(0x15) == 0)
                {
                    D_800CA2E4->func_80061F14(0x17, 0, 0);
                    SET_FLAG(0x15, 1);
                }
            }
        }

        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 0x2F)
            {
                if (D_800CA2E4->func_800650BC(1, 0, 1))
                {
                    if (D_800CA2E4->func_800617B8(D_800DE0BC, -1) == 0)
                    {
                        D_800CA2E4->func_8006A5A0();
                        D_800CA2E4->func_8006A108(7, 0);
                        D_800CA2E4->func_80065334(0x2D, 1);
                        SET_FLAG(4, 1);
                        D_800CA2E4->func_800643F4(0x32);
                        func_800DB274(D_800CA2E4, 6);
                        D_800CA2E4->func_80064D8C(D_800DE0C0);
                        D_800CA2E4->func_80064C1C(0x21, 2, 13);
                    }
                }
            }
            else
            {
                if (D_800CA2E4->func_800650BC(1, 0, 1))
                {
                    D_800CA2E4->func_800617B8(D_800DE0C4, -1);
                }
            }
        }

        if (IsStepStart())
        {
            D_800DE2DA = 0;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 0x31)
            {
                if (++D_800DE2DA == 120)
                {
                    Fade(0, 255, 60, -1);
                }
                if (D_800DE2DA == 180)
                {
                    D_800CA2E4->func_80061954(60, -1, 1);
                    D_800CA2E4->func_800643F4(0x45);
                    func_800DB274(D_800CA2E4, 7);
                    D_800CA2E4->func_80064C1C(0x22, 0, 0);
                }
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F7C(5, 0, 1))
        {
            D_800CA2E4->func_80065280(1);
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800DE2DC = ((rand() & 0x3F) + 120) * 30;
    }
    if (IsStepMain())
    {
        if (--D_800DE2DC < 0)
        {
            D_800DE2DC = ((rand() & 0x3F) + 120) * 30;
            s32 no = rand() % 3;
            if (no < 2)
            {
                if (D_800CA2E4->func_8006692C() == 0)
                {
                    D_800CA2E4->func_8006697C(0, 120, 0x1000, 0x40);
                }
            }
        }
    }

    /* Items */
    {
        s32 flag = FLAG(0x14);
        Vec3 pos = { 696, -455, 5460 };
        if (IsDiscLeft())
        {
            if (IsStepStart())
            {
                if (D_800C5640->func_8001CD64(flag) == 0)
                {
                    PLACE_ITEM_ROT(0x74, pos, 0, 0, -220, flag);
                }
            }
            if (IsStepMain())
            {
                if (D_800C5640->func_8001CD64(flag) == 0)
                {
                    if (D_800CA2E4->func_8006501C(7, 0))
                    {
                        if (D_800CA2E4->func_800653E8(0x74, 1, 0))
                        {
                            D_800C5640->func_8001CE18(flag, 1);
                        }
                    }
                }
            }
        }
    }
    {
        s32 flag = FLAG(0xC);
        Vec3 pos = { -760, -440, -2400 };
        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(0x44, pos, flag);
            }
        }
        if (IsStepMain())
        {
            if (GET_FLAG(9) == 10)
            {
                D_800C5640->func_8001CE18(flag, 1);
            }
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(14, 0))
                {
                    if (D_800CA2E4->func_800653E8(0x44, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }
    {
        s32 flag = FLAG(0xD);
        Vec3 pos = { 940, -320, 3811 };
        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM_ROT(0x45, pos, 0, 0, -220, flag);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(9, 0))
                {
                    if (D_800CA2E4->func_800653E8(0x45, 1, 0))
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
        if (IsContainerExamined())
        {
            if (GET_FLAG(0x15) == 0)
            {
                D_800CA2E4->func_800617B8(D_800DE0C8, -1);
            }
            else
            {
                D_800CA2E4->func_800617B8(D_800DE0CC, -1);
            }
        }
    }

    /* Doors */
    if (IsStepStart())
    {
        if (D_800CA2E4->func_800643C8() != 0x2D)
        {
            D_800CA2E4->func_80065ECC(FLAG(0x12));
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800643C8() == 0x2D)
        {
            if (D_800CA2E4->func_8006ADEC() < 5)
            {
                if (IsGuardGone())
                {
                    D_800CA2E4->func_80065E7C(FLAG(0x12));
                }
                else
                {
                    D_800CA2E4->func_80065ECC(FLAG(0x12));
                }
                if (D_800CA2E4->func_80064F28(0x11, 0) == 1)
                {
                    if (D_800CA2E4->func_80065E14(FLAG(0x12)))
                    {
                        D_800CA2E4->func_80065AD4(D_800DE0D0, 50);
                    }
                }
            }
            else
            {
                D_800CA2E4->func_80065ECC(FLAG(0x12));
            }
        }
        if (D_800CA2E4->func_80065E14(FLAG(0xB)))
        {
            if (D_800CA2E4->func_8006515C(0, 0))
            {
                D_800CA2E4->func_80064050(0xC0);
                D_800CA2E4->func_800617B8(D_800DE0D4, -1);
            }
        }
        if (D_800CA2E4->func_80064F28(0x12, 0))
        {
            D_800CA2E4->func_80064D8C(D_800DE0D8);
            D_800CA2E4->func_80064CD0(D_800CA2E4->func_8006BC58(), 1, 13, 0, 0, 3, 0);
        }
    }

    if (IsStepStart())
    {
        D_800DE2DE = 60;
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800643C8() == 0x2D)
        {
            if (GET_FLAG(0x13) == 0)
            {
                D_800CA2E4->func_8005FAD0(1, 120);
                D_800CA2E4->func_80063B0C(120, 0, 3);
                SET_FLAG(0x13, 1);
            }
            if (GET_FLAG(0x13) == 1)
            {
                if (--D_800DE2DE < 0)
                {
                    s16 pos[3] = { 0, -640, 7100 };
                    D_800CA2E4->func_80065E7C(FLAG(0xB));
                    SET_FLAG(0x13, 2);
                }
            }
        }
    }
    return result;
}

inline void func_800DB274(Scenario* scenario, s16 n)
{
    scenario->unk10 = n;
}

} // extern "C"
