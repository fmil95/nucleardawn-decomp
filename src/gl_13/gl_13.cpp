#include "gl_13/gl_13.h"

MessageInfo D_800E4860[] = {
    { 0xD00, D_800E3BC8 },
    { 0xC00, D_800E3BFC },
    { 0xE00, D_800E3C1C },
    { 0xF00, D_800E3C58 },
    { 0x1000, D_800E3C90 },
    { 0x1100, D_800E3CEC },
    { 0x1200, D_800E3D54 },
    { 0x1300, D_800E3D80 },
    { 0x1500, D_800E3DB0 },
    { 0x1400, D_800E3DF0 },
    { 0x1800, D_800E3E20 },
    { 0x1900, D_800E3E44 },
    { 0x1A00, D_800E3E5C },
    { 0x900, D_800E3E7C },
    { 0x1B00, D_800E3EA0 },
    { 0x1C00, D_800E3ED8 },
    { 0x1D00, D_800E3F10 },
    { 0x1E00, D_800E3F48 },
    { 0xFF, NULL },
};
const char** D_800E48F8 = D_800E3F64;
const char** D_800E48FC = D_800E3F9C;
const char** D_800E4900 = D_800E3F7C;
const char** D_800E4904 = D_800E35E8;
const char** D_800E4908 = D_800E3620;
const char** D_800E490C = D_800E3F7C;
const char** D_800E4910 = D_800E3654;
const char** D_800E4914 = D_800E3674;
const char** D_800E4918 = D_800E3FD0;
const char** D_800E491C = D_800E4034;
const char** D_800E4920 = D_800E400C;
const char** D_800E4924 = D_800E40A0;
MessageInfo D_800E4928[] = {
    { 0x900, D_800E3950 },
    { 0xA00, D_800E3994 },
    { 0xB00, D_800E39C4 },
    { 0xC00, D_800E3A30 },
    { 0xD00, D_800E3A6C },
    { 0xE00, D_800E3A94 },
    { 0xF00, D_800E3AB8 },
    { 0x1100, D_800E3AD8 },
    { 0x1200, D_800E3B0C },
    { 0x1300, D_800E3B30 },
    { 0x1400, D_800E3B5C },
    { 0xFF, NULL },
};
s32 D_800E4988 = 87; /* item in the drawer */
const char** D_800E498C = D_800E3B8C;
const char** D_800E4990 = (const char**)0x800E129C; /* in another overlay */
const char** D_800E4994 = (const char**)0x800E8540; /* in another overlay */
const char** D_800E4998 = D_800E40F0;
const char** D_800E499C = D_800E40C8;

static s32 D_800E4C48; /* time until the ambassador can be talked to again */
static s16 D_800E4C4C;
static s8 D_800E4C4E;
static s8 D_800E4C4F;
static s8 D_800E4C50; /* 0: closed, 1: aims through the door, 2: ends */
static s16 D_800E4C52; /* time until the train shakes */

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

/* Both soldiers are gone */
inline s32 IsAllGone() { return D_800CA2E4->func_8006376C(2) == 0 && D_800CA2E4->func_8006376C(4) == 0; }
inline s32 IsLocked() { return D_800CA2E4->func_8006515C(6, 0) && D_800CA2E4->func_80065E14(FLAG(3)); }
inline s32 IsCommandIn(s32 from, s32 to) { return D_800CA2E4->func_800643C8() >= from && D_800CA2E4->func_800643C8() < to; }
inline s32 IsAtTable() { return IsAction(29) && D_800CA2E4->unk75 == 3; }
inline s32 IsItemHidden() { return GET_FLAG(2) == 0 && GET_FLAG(1) == 0; }
inline s32 IsEarly() { return D_800CA2E4->func_8006ADEC() < 4 && D_800CA2E4->func_800643C8() < 43; }

inline void Fade(s32 from, s32 to, s32 frames, s32 n)
{
    World* world = D_800C8004;

    func_8004EBD0(&world->fade, from, to, frames, n, func_80037130(world), 8, 2);
}


s32 func_800DD5EC(void)
{
    static const ScriptArea areas[10] = {
        { 0, 0, 0, 33, 0 },
        { 1, 1, 1, 30, 0 },
        { 2, 2, 2, 27, 0 },
        { 3, 3, 3, 24, 0 },
        { 4, 4, 4, 21, 0 },
        { 5, 5, 5, 18, 0 },
        { 6, 6, 6, 15, 0 },
        { 7, 7, 7, 12, 0 },
        { 8, 8, 8, 9, 0 },
        { 3, 3, 3, 6, 0 },
    };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        switch (D_800CA2E4->func_80064424())
        {
        case 0:
        case 2:
        case 3:
        case 5:
        case 6:
            D_800CA2E4->func_8006B218(18, 42, 75, -1);
            break;
        case 1:
        case 4:
            D_800CA2E4->func_8006B218(18, 42, 58, -1);
            break;
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() == 0)
        {
            D_800CA2E4->func_8006B23C(3, 6, 13, 23, 26, -1, -1, -1);
        }
        else if (D_800CA2E4->func_80064424() == 1)
        {
            D_800CA2E4->func_8006B23C(1, 6, 13, 23, 26, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(13, 23, 26, -1, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x5000004;
        D_800CA2E4->unk180 = 0x4000004;
        D_800CA2E4->func_80067208(0x140000, 0);
        D_800CA2E4->func_800664DC(0x140000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 6, 60, 7, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 8, 60, 15, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 15, 60, 26, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 25, 60, 37, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 25, 60, 38, 60);
        D_800CA2E4->func_80066FFC(&areas[5], 2, 60, 45, 60);
        D_800CA2E4->func_80066FFC(&areas[6], 2, 60, 45, 60);
        D_800CA2E4->func_80066FFC(&areas[7], 58, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[8], 52, 60, 53, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647BC(7)) != 2)
        {
            D_800C5640->func_8001CB1C(FLAG(18), 0);
            D_800C5640->func_8001CC90(FLAG(18), 1);
            D_800CA2E4->func_80065F18(0xFF2A3400, 0, FLAG(18));
        }
        D_800CA2E4->func_80065F18(0xFF2A0000, 0, 0);
        D_800CA2E4->func_80065F18(0xFF2A0003, 0, FLAG(3));
        D_800CA2E4->func_80065F18(0xFF2A0004, 0, FLAG(9));
        D_800CA2E4->func_80065F18(0xFF2A0005, 0, FLAG(0));
        D_800CA2E4->func_80065F18(0xFF2A0006, 0, 0);
        D_800CA2E4->func_80065F18(0xFF2A0800, 0, FLAG(11));
        D_800CA2E4->func_80065F18(0xFF2A3100, 0, FLAG(6));
    }
    SetStep(-1);
    if (IsStepStart())
    {
        SET_FLAG(5, 0);
        D_800CA2E4->func_80065C70(23, 0, FLAG(9));
        D_800CA2E4->func_80065C70(24, 0, FLAG(0));
        for (i = 0; i < 6; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
        for (i = 0; i < 5; i++)
        {
            D_800CA2E4->func_80065C70(i + 25, 0, 0);
        }
    }
    func_8009E6A0(D_800E4860);
    func_800E2050();

    SetStep(0);
    if (IsStep())
    {
        s32 bookFlag = FLAG(0);

        if (IsStepMain())
        {
            func_8009E758(1, 2, bookFlag);
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_80065E14(FLAG(0)))
            {
                if (D_800CA2E4->func_8006515C(3, 0))
                {
                    D_800CA2E4->func_80064050(192);
                    D_800CA2E4->func_800617B8(D_800E48F8, -1);
                }
            }
        }
        if (IsStepStart())
        {
            D_800E4C48 = 0;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800650BC(5, 0, 1))
            {
                if (GET_FLAG(8) == 0)
                {
                    s32 answer = D_800CA2E4->func_80061F14(1, 1, 0);

                    if (answer == 1)
                    {
                        SET_FLAG(8, 1);
                        D_800CA2E4->func_80065ECC(FLAG(9));
                    }
                    else if (answer == -2)
                    {
                        SET_FLAG(8, 2);
                    }
                }
                else if (GET_FLAG(8) == 1)
                {
                    D_800CA2E4->func_80061F14(1, -1, 0);
                }
                else
                {
                    D_800CA2E4->func_800617B8(D_800E48FC, -1);
                }
            }
            if (GET_FLAG(8) == 2)
            {
                D_800E4C48 = 60;
                D_800C5640->func_8001CC90(FLAG(18), 0);
                if (D_800CA2E4->func_8006376C(2) == 0)
                {
                    D_800CA2E4->func_80063A48(2, 0);
                }
                if (GetLevel() >= 2)
                {
                    if (D_800CA2E4->func_8006376C(4) == 0)
                    {
                        D_800CA2E4->func_80063A48(4, 0);
                    }
                }
                D_800CA2E4->func_800669C0(0, 2, 0, 45, 60);
                D_800CA2E4->func_80066BD0(4, -1);
                SET_FLAG(8, 3);
            }
            else if (GET_FLAG(8) == 3)
            {
                if (GetLevel() < 2)
                {
                    if (D_800CA2E4->func_8006376C(2) == 0)
                    {
                        if (--D_800E4C48 <= 0)
                        {
                            D_800C5640->func_8001CB1C(FLAG(18), 0);
                            SET_FLAG(8, 0);
                        }
                    }
                }
                else if (IsAllGone())
                {
                    if (--D_800E4C48 <= 0)
                    {
                        D_800C5640->func_8001CB1C(FLAG(18), 0);
                        SET_FLAG(8, 0);
                    }
                }
            }
        }
        if (IsStepMain())
        {
        }
        if (IsStepMain())
        {
            if (GET_FLAG(14) == 0)
            {
                if (D_800CA2E4->func_80063910(D_800CA2E4->func_800647E4(3)) != 0)
                {
                    if (D_800CA2E4->unk75 == 3)
                    {
                        D_800CA2E4->func_80064050(193);
                        Point pos = { 784, -512, 0 };
                        D_800CA2E4->func_80066A9C(pos.x, pos.y, pos.z, 0, 45, 90);
                        D_800CA2E4->func_80066BD0(4, -1);
                        D_800CA2E4->func_8005FAD0(1, 90);
                        D_800CA2E4->func_80063B0C(90, 0, 3);
                        SET_FLAG(14, 1);
                    }
                }
            }
            if (IsLocked())
            {
                D_800CA2E4->func_80064050(192);
                D_800CA2E4->func_800617B8(D_800E4900, -1);
            }
        }
        if (IsStepStart())
        {
            D_800E4C4C = 0;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 3)
            {
                if (GET_FLAG(14) == 1)
                {
                    if (D_800E4C4C++ >= 90)
                    {
                        if (D_800CA2E4->func_80064E64(6, 0))
                        {
                            D_800CA2E4->func_80065ECC(FLAG(3));
                            D_800CA2E4->func_8006A5A0();
                            D_800CA2E4->func_8006A108(0, 0);
                            D_800CA2E4->func_80065334(21, 0);
                            D_800CA2E4->func_80062E08(0, 23, 0);
                            D_800CA2E4->func_800643F4(4);
                            D_800CA2E4->func_800675E8(1);
                        }
                    }
                }
            }
        }
        {
            s32 flag = FLAG(16);
            s32 type = 11;

            if (IsStepStart())
            {
                D_800E4C4E = 0;
            }
            if (IsStepMain())
            {
                if (D_800C5640->func_8001CD64(flag) == 0)
                {
                    if (D_800CA2E4->func_800643C8() >= 4)
                    {
                        if (D_800E4C4E == 0)
                        {
                            D_800CA2E4->func_80065F7C(type, 1, 20, 0, flag, 0);
                            D_800E4C4E = 1;
                        }
                    }
                }
            }
        }
        if (IsStepStart())
        {
            D_800E4C4F = 0;
        }
        if (IsStepMain())
        {
            if (D_800E4C4F == 0)
            {
                if (IsCommandIn(4, 11))
                {
                    D_800CA2E4->func_8006622C(0, D_800E4904, 0, 0, 0);
                    D_800CA2E4->func_8006622C(1, D_800E4908, 0, 0, 0);
                    D_800E4C4F = 1;
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 4)
            {
                if (IsAction(30))
                {
                    D_800CA2E4->func_800643F4(5);
                    D_800CA2E4->func_800673E8(-1);
                }
            }
        }
        if (IsStepStart())
        {
            D_800E4C50 = 0;
        }
        if (IsStepMain())
        {
            const ScriptArea* area = areas;

            if (D_800CA2E4->func_80065E14(FLAG(9)))
            {
                s32 near = D_800CA2E4->func_80064F28(4, 0);

                if (D_800CA2E4->unk260->unk1D0 == 5)
                {
                    if (D_800E4C50 == 0)
                    {
                        if (D_800CA2E4->func_80064F28(4, 0))
                        {
                            D_800E4C50 = 1;
                            D_800CA2E4->func_80065DC8(FLAG(9));
                            D_800CA2E4->func_8005EB9C(&area[3], &area[9], 27);
                        }
                    }
                    else
                    {
                        D_800CA2E4->unk390 = 6;
                    }
                }
                else if (D_800E4C50 == 1)
                {
                    D_800E4C50 = 2;
                    D_800CA2E4->func_80065D78(FLAG(9));
                    D_800CA2E4->func_8005EDE8();
                }
                else if (D_800E4C50 == 2)
                {
                    if (D_800CA2E4->func_800658A8())
                    {
                        D_800E4C50 = 0;
                    }
                }
                else
                {
                    if (near)
                    {
                        D_800CA2E4->unk390 = 2;
                    }
                    if (D_800CA2E4->func_8006515C(4, 0))
                    {
                        D_800CA2E4->func_80064050(192);
                        D_800CA2E4->func_800617B8(D_800E490C, -1);
                    }
                }
            }
        }
    }

    SetStep(1);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (IsCommandIn(11, 18))
            {
                D_800CA2E4->func_8006622C(3, D_800E4910, 0, 0, 0);
                D_800CA2E4->func_8006622C(4, D_800E4914, 0, 0, 0);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 11)
            {
                if (IsAtTable())
                {
                    D_800C5640->func_8001CC90(FLAG(9), 5);
                    D_800CA2E4->func_80065334(26, 0);
                    D_800CA2E4->func_80062E08(0, 94, 0x400);
                    D_800CA2E4->func_800643F4(12);
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 12)
            {
                if (D_800CA2E4->unk75 == 6)
                {
                    D_800CA2E4->func_80062E08(0, 56, 0x800);
                    D_800CA2E4->func_8006A574();
                    D_800C5640->func_8001CC90(FLAG(9), 5);
                    D_800CA2E4->func_80065334(27, 0);
                    D_800CA2E4->func_800643F4(13);
                }
            }
        }
    }

    s16* step = &D_800CA2E4->step;
    *step = -1;
    {
        Vec3 pos = { 512, -156, -2100 };
        s32 flag = FLAG(4);

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(85, pos, flag);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(22, 0))
                {
                    if (D_800CA2E4->func_800653E8(85, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }
    {
        Vec3 pos = { -368, -400, -5720 };
        s32 flag = FLAG(15);

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(83, pos, flag);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(23, 0))
                {
                    if (D_800CA2E4->func_800653E8(83, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(7, 0, 1))
        {
            if (D_800CA2E4->func_800617B8(D_800E4918, -1) == 0)
            {
                if (D_800CA2E4->func_800643C8() < 11)
                {
                    D_800CA2E4->func_80061F14(7, 2, 0);
                }
                else if (D_800CA2E4->func_800643C8() >= 35)
                {
                    D_800CA2E4->func_80061F14(7, 3, 0);
                }
                else
                {
                    D_800CA2E4->func_80061F14(7, 1, 0);
                }
                SET_FLAG(5, 1);
                SET_FLAG(6, 1);
                SET_FLAG(7, 1);
            }
        }
    }
    {
        Vec3 pos = { 1180, -500, 3579 };

        if (IsStepStart())
        {
            if (GET_FLAG(10) == 1)
            {
                Vec3 p;
                p.x = pos.x;
                p.y = pos.y;
                p.z = pos.z;
                SVec rot;
                rot.vx = 495;
                rot.vy = 1980;
                rot.vz = 990;
                D_800CA2E4->func_800660DC(26, 1, &p, &rot, 0, FLAG(17), 5);
            }
        }
        if (IsStepMain())
        {
            if (GET_FLAG(10) == 0)
            {
                if (D_800CA2E4->func_80064EF0(10, 0, 1))
                {
                    D_800CA2E4->func_80067688(26, -1, -1, -1);
                    if (D_800CA2E4->func_80064AE0() == 26)
                    {
                        func_8008C564();
                        D_800CA2E4->func_80061F14(5, 0, 1);
                        SET_FLAG(11, 1);
                        SET_FLAG(10, 1);
                        Vec3 p;
                        p.x = pos.x;
                        p.y = pos.y;
                        p.z = pos.z;
                        SVec rot;
                        rot.vx = 495;
                        rot.vy = 1980;
                        rot.vz = 990;
                        D_800CA2E4->func_800660DC(26, 1, &p, &rot, 0, FLAG(17), 5);
                        Fade(255, 0, 25, 0);
                        D_800CA2E4->func_80063B0C(160, 0, 3);
                        D_800CA2E4->func_8005FAD0(1, 160);
                        Vec3 door;
                        door.Set(864, -400, 4174);
                        D_800CA2E4->func_80066A9C(door.x, door.y, door.z, 0, 90, 160);
                        D_800CA2E4->func_80066BD0(4, -1);
                    }
                    else if (D_800CA2E4->func_80062204())
                    {
                        D_800CA2E4->func_80061F14(5, 1, 0);
                    }
                }
            }
        }
    }
    if (IsStepStart())
    {
        if (GET_FLAG(1) == 0)
        {
            Vec3 pos;
            pos.Set(304, -320, 5648);
            D_800CA2E4->func_80066038(5, 1, &pos, 0, FLAG(1), 4);
        }
    }
    if (IsStepMain())
    {
        if (IsItemHidden() && D_800CA2E4->unk75 == 0)
        {
            if (D_800CA2E4->func_8006676C(7, 2, -1, -1))
            {
                SET_FLAG(2, 1);
                Vec3 pos;
                pos.Set(304, -320, 5648);
                D_800CA2E4->func_80066A9C(pos.x, pos.y, pos.z, 0, 60, 60);
                D_800CA2E4->func_80066BD0(4, -1);
                D_800CA2E4->func_80063B0C(60, 0, 3);
            }
        }
        if (GET_FLAG(1) == 0)
        {
            if (D_800CA2E4->func_8006515C(8, 0))
            {
                if (D_800CA2E4->func_800653E8(5, 1, 0))
                {
                    SET_FLAG(1, 1);
                }
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(11, 0, 1))
        {
            D_800CA2E4->func_80061F14(7, 0, 0);
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (GET_FLAG(11) == 1)
        {
            if (D_800CA2E4->func_800650BC(0, 0, 1))
            {
                D_800CA2E4->func_80064D8C(D_800E491C);
                D_800CA2E4->func_80064CD0(5, 3, 0, 3, 0, 3, 0);
            }
        }
        else if (D_800CA2E4->func_8006515C(0, 0))
        {
            D_800CA2E4->func_800617B8(D_800E4920, -1);
        }
        if (D_800CA2E4->func_800650BC(1, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E4924);
            D_800CA2E4->func_80064CD0(5, 1, 0, 3, 1, 3, 0);
        }
    }
    return result;
}

s32 func_800DF6D8(void)
{
    static const ScriptArea areas[9] = {
        { 0, 0, 0, 24, 0 },
        { 2, 2, 2, 21, 0 },
        { 3, 3, 3, 18, 0 },
        { 4, 4, 4, 15, 0 },
        { 5, 5, 5, 12, 0 },
        { 6, 6, 6, 9, 0 },
        { 7, 7, 7, 6, 0 },
        { 9, 9, 9, 27, 0 },
        { 10, 10, 10, 30, 0 },
    };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        switch (D_800CA2E4->func_80064424())
        {
        case 0:
            D_800CA2E4->func_8006B218(18, 12, -1, -1);
            break;
        case 1:
            D_800CA2E4->func_8006B218(18, 15, -1, -1);
            break;
        case 2:
            D_800CA2E4->func_8006B218(18, 57, -1, -1);
            break;
        case 3:
            D_800CA2E4->func_8006B218(18, 58, -1, -1);
            break;
        case 4:
            D_800CA2E4->func_8006B218(18, 56, -1, -1);
            break;
        case 5:
            D_800CA2E4->func_8006B218(18, 60, -1, -1);
            break;
        case 6:
            D_800CA2E4->func_8006B218(18, 23, -1, -1);
            break;
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            D_800CA2E4->func_8006B23C(13, 23, 24, 26, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(13, 22, 23, 26, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x5000004;
        D_800CA2E4->unk180 = 0x50000C4;
        D_800CA2E4->func_80067208(0x150000, 0);
        D_800CA2E4->func_800664DC(0x150000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 2, 60, 9, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 5, 60, 23, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 5, 60, 22, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 22, 60, 49, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 33, 60, 37, 60);
        D_800CA2E4->func_80066FFC(&areas[5], 42, 60, 45, 60);
        D_800CA2E4->func_80066FFC(&areas[6], 30, 45, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[7], 48, 60, 60, 60);
        D_800CA2E4->func_80066FFC(&areas[8], 5, 60, 22, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065F18(0xFF1A0000, 0, 0);
        for (i = 0; i < 4; i++)
        {
            D_800CA2E4->func_80065F18(i + 0xFF1A0002, 0, 0);
        }
        D_800CA2E4->func_80065F18(0xFF1A0400, 0, FLAG(0));
        D_800CA2E4->func_80065F18(0xFF1A0401, 0, 0);
        D_800CA2E4->func_80065F18(0xFF1A2F00, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        for (i = 0; i < 6; i++)
        {
            D_800CA2E4->func_80065C70(i + 16, 0, 0);
        }
        for (i = 0; i < 9; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E4928);
    func_800E15C4();

    SetStep(0);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (GET_FLAG(7) == 0)
            {
                if (D_800CA2E4->unk76 == 3)
                {
                    D_800CA2E4->func_8005A920(0, 17, -400, 30, 64);
                    D_800CA2E4->func_8005FAD0(1, 84);
                    D_800CA2E4->func_80063B0C(64, 0, 3);
                    D_800CA2E4->func_80064050(605);
                    D_800CA2E4->func_8006A6F8(120);
                    SET_FLAG(7, 1);
                    D_800CA2E4->func_8006A574();
                    D_800CA2E4->func_8006A5CC(120);
                }
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F7C(16, 0, 1))
        {
            D_800CA2E4->func_80065280(4);
        }
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800E4C52 = ((rand() & 63) + 120) * 30;
    }
    if (IsStepMain())
    {
        if (--D_800E4C52 < 0)
        {
            D_800E4C52 = ((rand() & 63) + 120) * 30;
            s32 n = rand() % 3;
            if (n < 2)
            {
                D_800CA2E4->func_8006697C(0, 120, 0x1000, 64);
            }
        }
    }
    {
        s32 flag = FLAG(2);
        s32 type = 24;

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                Vec3 pos;
                pos.Set(800, -480, -1424);
                D_800CA2E4->func_80066038(type, 1, &pos, 0, flag, 4);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(7, 0))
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
        s32 flag = FLAG(8);
        s32 type = 84;

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                Vec3 pos;
                pos.Set(976, -320, -3040);
                D_800CA2E4->func_80066038(type, 1, &pos, 0, flag, 4);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(8, 0))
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
        s32 flag = FLAG(6);
        s32 place = 6;

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800C5640->func_8001CB9C(0x698, 0))
                {
                    D_800E4988 = 88;
                }
                D_800CA2E4->func_80065F7C(D_800E4988, 1, 64, 0, flag, 5);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(place, 0))
                {
                    if (D_800CA2E4->func_800653E8(D_800E4988, 1, 0))
                    {
                        if (D_800CA2E4->func_800643C8() < 43)
                        {
                            D_800C5640->func_8001CC54(0x698, 2);
                        }
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }
    if (IsEarly())
    {
        s32 flag = FLAG(5);
        s32 type = 37;
        s32 place = 6;

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                D_800CA2E4->func_80065F7C(type, 1, 64, 0, flag, 5);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(place, 0))
                {
                    if (D_800CA2E4->func_800653E8(type, 1, 0))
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
        if (D_800CA2E4->func_80065E14(FLAG(0)))
        {
            if (D_800CA2E4->func_8006515C(4, 0))
            {
                D_800CA2E4->func_80064050(192);
                D_800CA2E4->func_800617B8(D_800E498C, -1);
            }
        }
        else if (D_800CA2E4->func_80064F28(0, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E4990);
            D_800CA2E4->func_80064CD0(23, 1, 0, 0, 0, 3, 0);
        }
        if (D_800CA2E4->func_80064F28(2, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E4994);
            D_800CA2E4->func_80064CD0(6, 0, 0, 0, 2, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(1, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E4998);
            D_800CA2E4->func_80064CD0(4, 1, 0, 2, 1, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(3, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E499C);
            D_800CA2E4->func_80064CD0(4, 0, 0, 2, 3, 3, 0);
        }
    }
    return result;
}
