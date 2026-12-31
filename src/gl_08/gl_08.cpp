#include "gl_08/gl_08.h"

MessageInfo D_800E7BD0[] = {
    { 0x600, D_800E76B4 },
    { 0x400, D_800E76F0 },
    { 0x500, D_800E772C },
    { 0x200, D_800E7768 },
    { 0x300, D_800E77A4 },
    { 0x900, D_800E77E0 },
    { 0xFF, NULL },
};
s32 D_800E7C08 = 105; /* item on the shelf */
const char** D_800E7C0C = D_800E7804;
const char** D_800E7C10 = D_800E784C;
MessageInfo D_800E7C14[] = {
    { 0xC00, D_800E7588 },
    { 0xD00, D_800E75A8 },
    { 0xF00, D_800E75C8 },
    { 0xFF, NULL },
};
const char** D_800E7C34 = D_800E75F8;
s16 D_800E7C38[] = { 10, 11, 12, -1 };
const char** D_800E7C40 = D_800E4CC8;
const char** D_800E7C44 = D_800E7640;
const char** D_800E7C48 = D_800E7664;
const char** D_800E7C4C = D_800E767C;
const char** D_800E7C50 = D_800E4488;
const char** D_800E7C54 = D_800E7664;
const char** D_800E7C58 = D_800E84C8;
const char** D_800E7C5C = D_800E7894;

static s16 D_800E80D0; /* time until the next quake */
static s8 D_800E80D2;  /* the camera is above the roof */
static s8 D_800E80D3;
static s8 D_800E80D4;
static s16 D_800E80D6;
static s16 D_800E80D8;
static Voice* D_800E80DC; /* alarm */
static s8 D_800E80E0;
static s16 D_800E80E2;

#define FLAG(n) D_800CA2E4->func_800647CC(n)
#define GET_FLAG(n) D_800C5640->func_8001CD64(FLAG(n))
#define SET_FLAG(n, value) D_800C5640->func_8001CE18(FLAG(n), value)

/* Flag of the door to the next car */
#define DOOR_FLAG D_800CA2E4->func_800647C4(0x1A000084, 2)

struct ShortVec3
{
    s16 x;
    s16 y;
    s16 z;
};

inline void Fade(s32 from, s32 to, s32 frames, s32 n, s32 kind)
{
    World* world = D_800C8004;

    func_8004EBD0(&world->fade, from, to, frames, n, func_80037130(world), 8, kind);
}

inline s32 GetPart() { return D_800CA2E4->unk76; }

/* The player is in the part with the beams */
inline s32 IsAtBeams() { return GetPart() == 5 || GetPart() == 6; }
inline s32 IsAwayFromBeams() { return GetPart() != 5 && GetPart() != 6; }

inline s32 IsAtRope()
{
    return D_800CA2E4->func_800650BC(4, 0, 1) || D_800CA2E4->func_800650BC(5, 0, 1) ||
           D_800CA2E4->func_800650BC(6, 0, 1) || D_800CA2E4->func_800650BC(7, 0, 1);
}
inline s32 IsLeaving() { return D_800CA2E4->func_80064DD0(0, 0) || D_800CA2E4->func_80064DD0(1, 0); }
inline s32 IsSolved() { return D_800C5640->func_8001CB9C(0x698, 9) && D_800CA2E4->func_800643C8() >= 34; }
inline s32 IsUnlocked()
{
    return D_800C5640->func_8001CD64(D_800CA2E4->func_800647C4(0x0E000004, 0)) == 1 &&
           D_800C5640->func_8001CD64(D_800CA2E4->func_800647C4(0x0E000004, 1)) == 0;
}
inline s32 IsAlarmOff() { return GET_FLAG(6) == 1 || GET_FLAG(7) == 1; }

inline void SetItem()
{
    if (D_800C5640->func_8001CB9C(0x698, 9))
    {
        D_800E7C08 = 104;
    }
}

s32 func_800DDD58(void)
{
    static const ScriptArea areas[5] = {
        { 1, 1, 1, 18, 0 },
        { 3, 3, 3, 15, 0 },
        { 4, 4, 4, 12, 0 },
        { 5, 5, 5, 9, 0 },
        { 6, 6, 6, 6, 0 },
    };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        D_800CA2E4->func_8006B218(18, 32, 78, -1);
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            D_800CA2E4->func_8006B23C(18, 12, 23, 26, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(18, -1, -1, -1, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x0F000004;
        D_800CA2E4->unk180 = 0x0E000004;
        D_800CA2E4->func_80067208(0xA0000, 0);
        D_800CA2E4->func_800664DC(0xA0000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 0, 60, 15, 60);
        D_800CA2E4->func_80066FFC(&areas[1], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 20, 60, 21, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 19, 60, 23, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 23, 60, 30, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        for (i = 0; i < 2; i++)
        {
            D_800CA2E4->func_80065F18(0xFF250000 + i, 0, 0);
        }
    }
    SetStep(-1);
    if (IsStepStart())
    {
        if (GET_FLAG(0) == 0)
        {
            SET_FLAG(1, 1);
            SET_FLAG(0, 1);
        }
        D_800CA2E4->func_80065C70(85, 0, FLAG(1));
        for (i = 0; i < 5; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E7BD0);
    func_800E4750();

    SetStep(-1);
    if (IsStepStart())
    {
        D_800E80D0 = ((rand() & 63) + 120) * 30;
    }
    if (IsStepMain())
    {
        if (--D_800E80D0 < 0)
        {
            D_800E80D0 = ((rand() & 63) + 120) * 30;
            s32 n = rand() % 3;
            if (n < 2)
            {
                D_800CA2E4->func_8006697C(0, 120, 0x1000, 64);
            }
        }
    }
    {
        s32 flag = FLAG(4);
        Vec3 pos = { 856, -492, -2280 };

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                SetItem();
                PlaceItem(D_800E7C08, 1, pos.x, pos.y, pos.z, 0, flag, 4);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006501C(7, 0))
                {
                    SetItem();
                    if (D_800CA2E4->func_800653E8(D_800E7C08, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(1, 0, 1))
        {
            if (GET_FLAG(1) == 1)
            {
                if (D_800CA2E4->func_80061F14(24, 0, 0) == 1)
                {
                    SET_FLAG(1, 0);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647C4(0x0F000084, 1), 1);
                }
            }
            else
            {
                D_800CA2E4->func_80061F14(24, 1, 0);
            }
        }
    }
    if (IsStepStart())
    {
        if (GET_FLAG(2) == 0)
        {
            Vec3 pos;
            SVec rot;

            rot.vx = 0;
            rot.vy = -990;
            rot.vz = 0;
            pos.Set(-885, -480, -5075);
            D_800CA2E4->func_800660DC(49, 0, &pos, &rot, 0, FLAG(2), 4);
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_8006515C(8, 0))
        {
            if (GET_FLAG(2) == 0)
            {
                if (D_800CA2E4->func_800653E8(49, 0, 1))
                {
                    SET_FLAG(2, 1);
                }
            }
            else
            {
                D_800CA2E4->func_800617B8(D_800E7C0C, -1);
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(0, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E7C10);
            D_800CA2E4->func_80064CD0(15, 1, 0, 3, 0, 3, 0);
        }
    }
    return result;
}

s32 func_800DE6E4(void)
{
    /* by number of the area */
    static const ScriptArea areas[9] = {
        { 1, 1, 1, 35, 0 },
        { 1, 1, 1, 35, 0 },
        { 2, 2, 2, 29, 0 },
        { 3, 3, 3, 23, 0 },
        { 4, 4, 4, 20, 0 },
        { 5, 5, 5, 17, 0 },
        { 6, 6, 6, 14, 0 },
        { 7, 7, 7, 11, 0 },
        { 8, 8, 8, 8, 0 },
    };
    /* the same areas with the wall open */
    static const ScriptArea openAreas[3] = {
        { 1, 1, 1, 32, 0 },
        { 1, 1, 1, 32, 0 },
        { 2, 2, 2, 26, 0 },
    };
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        switch (D_800CA2E4->func_80064424())
        {
        case 0:
        case 1:
        case 3:
        case 4:
            D_800CA2E4->func_8006B218(18, 33, -1, -1);
            break;
        case 2:
            D_800CA2E4->func_8006B218(18, 33, 82, -1);
            break;
        case 5:
            D_800CA2E4->func_8006B218(18, 33, 13, -1);
            break;
        case 6:
            D_800CA2E4->func_8006B218(18, 33, 78, -1);
            break;
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        switch (D_800CA2E4->func_80064424())
        {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            D_800CA2E4->func_8006B23C(-1, -1, -1, -1, -1, -1, -1, -1);
            break;
        case 5:
            D_800CA2E4->func_8006B23C(16, 23, 26, -1, -1, -1, -1, -1);
            break;
        case 6:
            D_800CA2E4->func_8006B23C(18, -1, -1, -1, -1, -1, -1, -1);
            break;
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_8006413C(10);
        D_800CA2E4->unk17C = 0x0F000004;
        D_800CA2E4->unk180 = 0x0F000084;
        D_800CA2E4->func_80067208(0xB0000, 0);
        D_800CA2E4->func_80067208(0x12C0001, 1);
        D_800CA2E4->func_800664DC(0xB0000);
        D_800E80D2 = 0;
        D_800E80D3 = 0;
        D_800E80D4 = -1;
        D_800CA2E4->func_800670CC(0);
        if (GET_FLAG(3) == 0)
        {
            D_800CA2E4->func_80066FFC(&areas[1], -1, 60, -1, 60);
            D_800CA2E4->func_80066FFC(&areas[2], 29, 60, -1, 60);
        }
        else
        {
            D_800CA2E4->func_80066FFC(&openAreas[1], -1, 60, -1, 60);
            D_800CA2E4->func_80066FFC(&openAreas[2], -1, 60, -1, 60);
        }
        D_800CA2E4->func_80066FFC(&areas[5], 34, 60, 56, 60);
        D_800CA2E4->func_80066FFC(&areas[6], 34, 60, 56, 60);
        D_800CA2E4->func_80066FFC(&areas[7], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[8], 4, 60, 61, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        if (GET_FLAG(21) == 0)
        {
            D_800C5640->func_8001CB1C(FLAG(19), 1);
        }
        else
        {
            D_800C5640->func_8001CC90(FLAG(19), 1);
        }
        D_800C5640->func_8001CC90(FLAG(19), 2);
        D_800C5640->func_8001CC90(FLAG(19), 3);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, FLAG(19));
        if (IsSolved())
        {
            D_800C5640->func_8001CC90(FLAG(2), 1);
            D_800C5640->func_8001CC90(DOOR_FLAG, 1);
        }
    }
    if (IsStepMain())
    {
        if (D_800E80D4 == 1)
        {
            D_800CA2E4->func_80066F7C(1, 0);
            D_800CA2E4->func_80066F7C(2, 0);
            D_800CA2E4->func_80066F7C(3, 0);
            D_800CA2E4->func_80066F7C(4, 0);
            D_800CA2E4->func_80066FFC(&openAreas[1], -1, 60, -1, 60);
            D_800CA2E4->func_80066FFC(&openAreas[2], -1, 60, -1, 60);
            D_800CA2E4->func_80066534(1);
            D_800CA2E4->func_8005E5F0();
            D_800CA2E4->func_80066580();
            D_800E80D4 = -1;
        }
    }
    if (IsEnd())
    {
        D_800CA2E4->func_8006413C(8);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        if (IsUnlocked())
        {
            D_800CA2E4->func_80065ECC(FLAG(2));
            D_800C5640->func_8001CB1C(FLAG(11), 0);
            D_800C5640->func_8001CB1C(FLAG(11), 1);
        }
        else
        {
            D_800CA2E4->func_80065E7C(FLAG(2));
            D_800C5640->func_8001CB1C(FLAG(11), 0);
            D_800C5640->func_8001CC90(FLAG(11), 1);
        }
        D_800CA2E4->func_80065F18(0xFF150000, 0, FLAG(2));
        D_800CA2E4->func_80065F18(0xFF150001, 0, 0);
        D_800CA2E4->func_80065F18(0xFF150002, 0, 0);
        D_800CA2E4->func_80065F18(0xFF150400, 0, DOOR_FLAG);
        D_800CA2E4->func_80065F18(0xFF150401, 0, D_800CA2E4->func_800647C4(0x0D000084, 6));
        D_800CA2E4->func_80065F18(0xFF151A00, 0, FLAG(0));
        D_800CA2E4->func_80065F18(0xFF152500, 0, FLAG(3));
        D_800CA2E4->func_80065F18(0xFF153000, 0, FLAG(4));
        D_800CA2E4->func_80065F18(0xFF152300, 0, FLAG(14));
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065C70(81, 0, FLAG(6));
        if (GET_FLAG(17) == 0)
        {
            SET_FLAG(18, 1);
        }
        D_800CA2E4->func_80065CD4(0, 0, FLAG(17));
        D_800CA2E4->func_80065CD4(1, 0, FLAG(18));
        D_800CA2E4->func_80065CD4(2, 0, 0);
        D_800CA2E4->func_80065CD4(3, 0, 0);
        D_800CA2E4->func_80065CD4(4, 0, 0);
    }
    func_8009E6A0(D_800E7C14);
    func_800E4444();

    SetStep(2);
    if (IsStep())
    {
        Vec3 view; /* place of the camera or of the player */

        if (IsStepStart())
        {
            if (D_800CA2E4->func_800643C8() == 31)
            {
                D_800CA2E4->func_8006A574();
                if (GET_FLAG(22) == 0)
                {
                    D_800CA2E4->func_80065334(1, 0);
                    SET_FLAG(22, 1);
                }
            }
            if (GET_FLAG(21) == 0)
            {
                D_800CA2E4->func_80065F7C(35, 1, 72, 0, FLAG(21), 4);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_80063A78(0) == 0)
            {
                D_800CA2E4->func_800644F0(&D_800CA2E4->unk260->pos, D_800CA2E4->unk260->collider.unk1A, &view, 0);
            }
            else
            {
                view = D_800CA2E4->unk260->pos;
            }
        }
        if (IsStepMain())
        {
            Vec3 pos = D_800CA2E4->unk260->pos;

            if (pos.y < -1000)
            {
                if (D_800CA2E4->func_800650BC(10, 0, 1))
                {
                    SET_FLAG(20, 1);
                    D_800CA2E4->func_80063B0C(60, 0, 3);
                    Vec3 p;
                    p.Set(2048, -2600, 16000);
                    D_800CA2E4->func_80066A9C(p.x, p.y, p.z, 0, 40, 60);
                    D_800CA2E4->func_80066BD0(4, -1);
                }
            }
            if (GET_FLAG(20) != 0)
            {
                if (GET_FLAG(20) == 1)
                {
                    D_800E80D6 = 60;
                    SET_FLAG(20, 2);
                }
                if (GET_FLAG(20) == 2)
                {
                    if (--D_800E80D6 < 0)
                    {
                        D_800CA2E4->func_800617B8(D_800E7C34, -1);
                        SET_FLAG(20, 0);
                    }
                }
            }
        }
        if (IsStepStart())
        {
            if (GET_FLAG(15) == 0)
            {
                D_800CA2E4->func_80065F7C(29, 1, 82, 0, FLAG(15), 0);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 31)
            {
                Vec3 pos = D_800CA2E4->unk260->pos;

                if (D_800CA2E4->func_80064F28(10, 0))
                {
                    if (pos.y < -1000)
                    {
                        D_800CA2E4->func_80067688(30, -1, -1, -1);
                        if (D_800CA2E4->func_80064AE0() == 30)
                        {
                            func_8008C564();
                            D_800CA2E4->func_80065334(39, 0);
                            D_800C8000->func_80036A54();
                            D_800CA2E4->func_8005A6C4(9, 9, D_800E7C38, 0);
                            MovePlayer(D_800CA2E4, 0xC00, 10, (Vec3*)D_800E7C38, 0);
                            SET_FLAG(4, 1);
                            D_800CA2E4->func_800643F4(32);
                        }
                    }
                }
            }
        }
        if (IsStepStart())
        {
            D_800E80D8 = 0;
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CB9C(0x698, 9) == 0)
            {
                if (GET_FLAG(3) == 0)
                {
                    if (IsAtRope())
                    {
                        if (D_800CA2E4->func_80061F14(11, 0, 0) == 1)
                        {
                            if (D_800CA2E4->func_800653E8(35, 1, 0))
                            {
                                SET_FLAG(21, 1);
                                SET_FLAG(12, 1);
                                SET_FLAG(17, 1);
                                SET_FLAG(18, 0);
                                SET_FLAG(6, 1);
                                Fade(255, 0, 150, 0, 1);
                                D_800CA2E4->func_80063B0C(150, 0, 3);
                                D_800E80D4 = 1;
                                SET_FLAG(3, 1);
                                D_800CA2E4->func_8006A5A0();
                                D_800CA2E4->func_8006A108(1, 0);
                                D_800CA2E4->func_800643F4(35);
                            }
                        }
                    }
                }
            }
            else
            {
                if (GET_FLAG(3) == 0)
                {
                    if (IsAtRope())
                    {
                        if (D_800CA2E4->func_80061F14(11, 0, 0) == 1)
                        {
                            if (D_800CA2E4->func_800653E8(35, 1, 0))
                            {
                                D_800CA2E4->func_8006A5A0();
                                SET_FLAG(21, 1);
                                SET_FLAG(12, 1);
                                SET_FLAG(17, 1);
                                SET_FLAG(18, 0);
                                SET_FLAG(3, 1);
                                SET_FLAG(6, 1);
                                D_800CA2E4->func_80065ECC(DOOR_FLAG);
                                D_800CA2E4->func_80065C70(84, 0, FLAG(13));
                                SET_FLAG(13, 1);
                                D_800CA2E4->func_8005FAD0(1, -1);
                                D_800CA2E4->func_80063B0C(-1, 0, 3);
                                func_8008C618(35);
                            }
                        }
                    }
                }
                if (D_800CA2E4->func_800643C8() < 34)
                {
                    if (GET_FLAG(3) == 1)
                    {
                        if (D_800E80D8 == 30)
                        {
                            Fade(0, 255, 120, -1, 1);
                            D_800CA2E4->func_80063B0C(-1, 80, 3);
                        }
                        if (D_800E80D8 == 60)
                        {
                            D_800CA2E4->func_800669C0(0, 77, 0, 45, -1);
                            D_800CA2E4->func_80066BD0(4, -1);
                        }
                        if (D_800E80D8 > 150)
                        {
                            D_800CA2E4->func_80065358(90, 90);
                            D_800CA2E4->func_80065334(19, 0);
                            D_800CA2E4->func_800643F4(33);
                            D_800CA2E4->func_80064D8C(D_800E7C40);
                            D_800CA2E4->func_800675E8(24);
                            D_800CA2E4->func_80064C1C(45, 0, 0);
                        }
                        D_800E80D8++;
                    }
                }
            }
        }
        if (IsStepMain())
        {
            if (view.y < -800)
            {
                D_800E80D2 = 1;
            }
            else
            {
                D_800E80D2 = 0;
            }
            if (D_800E80D2 != D_800E80D3)
            {
                if (D_800E80D2 == 1)
                {
                    D_800CA2E4->func_80066F7C(1, 0);
                    D_800CA2E4->func_80066F7C(2, 0);
                    D_800CA2E4->func_80066FFC(&areas[3], -1, 60, -1, 60);
                    D_800CA2E4->func_80066FFC(&areas[4], -1, 60, -1, 60);
                }
                else
                {
                    D_800CA2E4->func_80066F7C(3, 0);
                    D_800CA2E4->func_80066F7C(4, 0);
                    if (GET_FLAG(3) == 0)
                    {
                        D_800CA2E4->func_80066FFC(&areas[1], -1, 60, -1, 60);
                        D_800CA2E4->func_80066FFC(&areas[2], -1, 60, -1, 60);
                    }
                    else
                    {
                        D_800CA2E4->func_80066FFC(&openAreas[1], -1, 60, -1, 60);
                        D_800CA2E4->func_80066FFC(&openAreas[2], -1, 60, -1, 60);
                    }
                }
                D_800E80D3 = D_800E80D2;
                D_800CA2E4->func_80066534(1);
                D_800CA2E4->func_8005E5F0();
                D_800CA2E4->func_80066580();
            }
        }
        if (IsStepMain())
        {
            if (GET_FLAG(3) == 0)
            {
                if (view.y > 128)
                {
                    func_800787B8(&D_800CA2E4->unk260->collider.unk30, 47, Vec3(view), 0, -1, 0, 0x100);
                }
            }
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800E80E0 = 0;
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800643C8() == 32)
        {
            if (D_800E80E0 == 0)
            {
                SET_FLAG(12, 1);
                D_800CA2E4->func_80065C70(83, 0, FLAG(12));
                D_800E80E0 = 1;
            }
        }
        else if (D_800CA2E4->func_800643C8() == 35)
        {
            if (D_800E80E0 == 1)
            {
                SET_FLAG(12, 0);
                D_800C5640->func_8001CC90(FLAG(2), 1);
                D_800C5640->func_8001CC90(DOOR_FLAG, 1);
                D_800E80E0 = 2;
                D_800C5640->func_8001CC90(FLAG(19), 1);
                D_800E80E2 = 0;
            }
            if (D_800E80E0 == 2)
            {
                if (++D_800E80E2 == 31)
                {
                    D_800CA2E4->func_80064050(0x259);
                    D_800E80E0 = 3;
                }
            }
        }
    }
    if (IsStepStart())
    {
        SET_FLAG(7, 0);
        new Lasers(D_800CA2E4->GetObjects(), 17, FLAG(7));
        SET_FLAG(9, 0);
        func_800932FC(D_800CA2E4->GetObjects(), 17, 0xFFFF0B00, 0, 0, FLAG(9));
        SET_FLAG(8, 0);
        D_800CA2E4->func_80065C70(80, 0, FLAG(8));
        SET_FLAG(10, 0);
        func_800932FC(D_800CA2E4->GetObjects(), 17, 0xFFFF0A01, 0, 0, FLAG(10));
        D_800E80DC = new Voice;
    }
    if (IsEnd())
    {
        delete D_800E80DC;
    }
    if (IsStepMain())
    {
        if (GET_FLAG(9) == 0)
        {
            if (IsAtBeams())
            {
                D_800CA2E4->func_80067688(31, -1, -1, -1);
                if (D_800CA2E4->func_80064AE0() == 31)
                {
                    if (GET_FLAG(6) == 0)
                    {
                        SET_FLAG(7, 1);
                    }
                    SET_FLAG(9, 1);
                }
            }
            if (GET_FLAG(6) == 0)
            {
                if (IsLeaving())
                {
                    SET_FLAG(8, 1);
                    SET_FLAG(10, 1);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647C4(0x0E000004, 0), 0);
                    if (D_800E80DC->no == -1)
                    {
                        D_800CA2E4->func_80063FF8(196, D_800E80DC);
                    }
                    D_800CA2E4->func_80065E7C(FLAG(2));
                    D_800C5640->func_8001CB1C(FLAG(11), 0);
                    D_800C5640->func_8001CC90(FLAG(11), 1);
                }
            }
        }
        else if (IsAwayFromBeams())
        {
            SET_FLAG(9, 0);
        }
        if (GET_FLAG(6) == 0)
        {
            if (D_800CA2E4->func_800650BC(3, 0, 1))
            {
                if (D_800CA2E4->func_800617B8(D_800E7C44, -1) == 0)
                {
                    D_800CA2E4->func_80064050(0x109);
                    SET_FLAG(7, 0);
                    SET_FLAG(6, 1);
                }
            }
        }
        if (GET_FLAG(7) & 2)
        {
            SET_FLAG(7, 0);
            SET_FLAG(9, 0);
            SET_FLAG(8, 1);
            SET_FLAG(10, 1);
            D_800C5640->func_8001CE18(D_800CA2E4->func_800647C4(0x0E000004, 0), 0);
            if (D_800E80DC->no == -1)
            {
                D_800CA2E4->func_80063FF8(196, D_800E80DC);
            }
            D_800CA2E4->func_80065E7C(FLAG(2));
            D_800C5640->func_8001CB1C(FLAG(11), 0);
            D_800C5640->func_8001CC90(FLAG(11), 1);
        }
    }
    if (IsStepStart())
    {
        D_800CA2E4->func_80065C70(82, 0, FLAG(11));
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(2)))
        {
            if (D_800CA2E4->func_80064E64(9, 0))
            {
                D_800C5640->func_8001CC90(FLAG(11), 0);
                func_800787B8(&D_800CA2E4->unk260->collider.unk30, 47, Vec3(D_800CA2E4->unk260->pos), 0, -1, 0, 0x100);
            }
        }
    }
    if (IsStepMain())
    {
        if (IsAwayFromBeams())
        {
            SET_FLAG(7, 0);
            SET_FLAG(8, 0);
            SET_FLAG(9, 0);
            SET_FLAG(10, 0);
            D_800CA2E4->func_80063E08(D_800E80DC);
        }
        else if (GET_FLAG(8) == 1)
        {
            func_800787B8(&D_800CA2E4->unk260->collider.unk30, 48, Vec3(D_800CA2E4->unk260->pos), 0, -1, 0, 0x100);
        }
    }
    if (IsStepMain())
    {
        if (IsAlarmOff())
        {
            D_800C5640->func_8001CC90(FLAG(19), 3);
        }
        else
        {
            D_800C5640->func_8001CB1C(FLAG(19), 3);
        }
        if (GET_FLAG(7) == 1)
        {
            D_800C5640->func_8001CB1C(FLAG(19), 2);
        }
        else
        {
            D_800C5640->func_8001CC90(FLAG(19), 2);
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (GET_FLAG(3) == 1)
        {
            if (D_800CA2E4->func_80064F28(16, 0) == 1)
            {
                if (D_800C5640->func_8001CB9C(0x698, 9) == 0)
                {
                    if (D_800CA2E4->func_80065E14(DOOR_FLAG))
                    {
                        D_800CA2E4->func_80065AD4(D_800E7C48, 60);
                        D_800CA2E4->func_80065ECC(DOOR_FLAG);
                    }
                }
            }
        }
        else if (D_800CA2E4->func_8006515C(16, 0))
        {
            D_800CA2E4->func_80064050(192);
            D_800CA2E4->func_800617B8(D_800E7C4C, -1);
        }
        if (D_800CA2E4->func_80064F28(0, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E7C50);
            D_800CA2E4->func_80064CD0(26, 2, 0, 0, 0, 3, 0);
        }
        if (D_800CA2E4->func_80064F28(14, 0))
        {
            if (D_800CA2E4->func_80065E14(D_800CA2E4->func_800647C4(0x0D000084, 6)))
            {
                D_800CA2E4->func_80065AD4(D_800E7C54, 60);
                D_800CA2E4->func_80065ECC(D_800CA2E4->func_800647C4(0x0D000084, 6));
            }
        }
        if (D_800CA2E4->func_80064F28(2, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E7C58);
            D_800CA2E4->func_80064CD0(13, 2, 0, 0, 2, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(1, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E7C5C);
            D_800CA2E4->func_80064CD0(14, 0, 0, 2, 1, 3, 0);
        }
        if (D_800CA2E4->func_80063A78(1))
        {
            if (D_800CA2E4->func_800650BC(0, 1, 1))
            {
                if (GET_FLAG(0) == 1)
                {
                    SET_FLAG(0, 0);
                }
                else
                {
                    SET_FLAG(0, 1);
                }
                D_800CA2E4->func_8005FAD0(1, 140);
                D_800CA2E4->func_80063B0C(140, 0, 3);
            }
        }
    }
    return result;
}
