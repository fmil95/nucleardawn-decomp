#include "gl_15/gl_15.h"

#define FLAG(n) D_800CA2E4->func_800647CC(n)
#define FLAG2(n) D_800CA2E4->func_800647BC(n)
#define GET_FLAG(n) D_800C5640->func_8001CD64(FLAG(n))
#define GET_FLAG2(n) D_800C5640->func_8001CD64(FLAG2(n))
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

#define PLACE_ITEM_ROT(type, from, rot, flag) \
    { \
        Vec3 p; \
        SVec r; \
        p.x = from.x; \
        p.y = from.y; \
        p.z = from.z; \
        r.SetAngles(rot[0], rot[1], rot[2]); \
        D_800CA2E4->func_800660DC(type, 1, &p, &r, 0, flag, 4); \
    }

/* The item is taken from the place `no` */
#define TAKE_ITEM(type, no, flag) \
    if (IsStepMain())   \
    {                   \
        if (D_800C5640->func_8001CD64(flag) == 0)   \
        {                                           \
            if (D_800CA2E4->func_8006515C(no, 0))   \
            {                                       \
                if (D_800CA2E4->func_800653E8(type, 1, 0))   \
                {                                            \
                    D_800C5640->func_8001CE18(flag, 1); \
                } \
            } \
        } \
    }

/* A door that is locked with the terminal */
#define EXAMINE_LOCKED(door, no, text) \
    if (IsStepMain())   \
    {                   \
        if (D_800CA2E4->func_80065E14(FLAG(door)))   \
        {                                            \
            if (D_800CA2E4->func_8006515C(no, 0))   \
            {                                       \
                D_800CA2E4->func_80064050(192); \
                D_800CA2E4->func_800617B8(text, -1); \
            } \
        } \
    }

inline s32 IsAction2(s32 a, s32 b) { return IsAction(a) || IsAction(b); }
inline s32 IsAction3(s32 a, s32 b, s32 c) { return IsAction(a) || IsAction(b) || IsAction(c); }
inline s32 IsAction4(s32 a, s32 b, s32 c, s32 d) { return IsAction(a) || IsAction(b) || IsAction(c) || IsAction(d); }

inline void FadeScreen(s32 from, s32 to, s32 frames, s32 n)
{
    World* world = D_800C8004;

    func_8004EBD0(&world->fade, from, to, frames, n, func_80037130(world), 8, 2);
}

static s32 D_800E9F38; /* time without ammunition */
static s16 D_800E9F3C; /* time since the boss was beaten */
static s16 D_800E9F3E;
static s16 D_800E9F40; /* time until the next quake */
static s32 D_800E9F44; /* time until the lock can be picked again */

MessageInfo D_800E9840[] = {
    { 0x900, D_800E8D94 },
    { 0xA00, D_800E8DD0 },
    { 0xB00, D_800E8E0C },
    { 0xF00, D_800E8E58 },
    { 0xC00, D_800E8EB0 },
    { 0x1100, D_800E8EE0 },
    { 0x300, D_800E8F14 },
    { 0x1500, D_800E8F30 },
    { 0x1600, D_800E8F68 },
    { 0xFF, NULL },
};
const char** D_800E9890 = D_800E8FC4;
const char** D_800E9894 = D_800E8FEC;
const char** D_800E9898 = D_800E8F14;
const char** D_800E989C = D_800E9014;
const char** D_800E98A0 = D_800E87E4;
const char** D_800E98A4 = D_800E8F90;
const char** D_800E98A8 = D_800E87B0;
const char** D_800E98AC = D_800E9048;
const char** D_800E98B0 = D_800E9048;
const char** D_800E98B4 = D_800E9048;
const char** D_800E98B8 = D_800E9088;
const char** D_800E98BC = D_800E90BC;
const char** D_800E98C0 = D_800E9108;

inline s32 HasFlag(Player* player, s32 flag) { return player->unk1D4 & flag; }
inline s32 IsFree(Player* player) { return !HasFlag(player, 0x1000) && !HasFlag(player, 0x800); }

/* A weapon without ammunition (or that the player does not have) */
inline s32 IsEmpty(s32 weapon, const s16* data)
{
    return D_800CA2E4->func_80064A68(weapon) == -1 ||
           (D_800CA2E4->func_80064A68(weapon) == 0 && D_800CA2E4->func_80064A68(data[1]) <= 0 &&
            !(D_800C74E4.unk03 & 0x20));
}
inline s32 IsBillyStart() { return GET_FLAG(20) == 0 && GET_FLAG2(22) == 1 && D_800CA2E4->func_800643C8() == 41; }
inline s32 IsBillyEnd() { return GET_FLAG(19) == 0 && D_800CA2E4->func_800643C8() == 41 && GET_FLAG(20) == 1; }
inline s32 IsStageWithoutKey(s32 n) { return D_800CA2E4->func_800643C8() == n && D_800CA2E4->func_80065E14(FLAG(0)) == 0; }
inline s32 GetRoom() { return D_800CA2E4->unk75; }

s32 func_800DCFDC(void)
{
    static const ScriptArea areas[8] = {
        { 0, 0, 0, 27, 0 },
        { 1, 1, 1, 24, 0 },
        { 2, 2, 2, 21, 0 },
        { 3, 3, 3, 18, 0 },
        { 4, 4, 4, 15, 0 },
        { 5, 5, 5, 12, 0 },
        { 6, 6, 6, 9, 0 },
        { 8, 8, 8, 6, 0 },
    };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        if (D_800CA2E4->func_800643C8() == 38)
        {
            D_800CA2E4->func_8006B218(18, 72, -1, -1);
        }
        else if (D_800CA2E4->func_80064424() == 0)
        {
            D_800CA2E4->func_8006B218(18, 46, 15, -1);
        }
        else if (D_800CA2E4->func_80064424() == 6)
        {
            D_800CA2E4->func_8006B218(18, 46, 58, -1);
        }
        else
        {
            D_800CA2E4->func_8006B218(18, 46, 57, -1);
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() == 0)
        {
            D_800CA2E4->func_8006B23C(12, 23, 26, -1, -1, -1, -1, -1);
        }
        else if (D_800CA2E4->func_80064424() < 3)
        {
            D_800CA2E4->func_8006B23C(12, 23, 26, -1, -1, -1, -1, -1);
        }
        else if (D_800CA2E4->func_80064424() == 3)
        {
            D_800CA2E4->func_8006B23C(7, 21, 14, 24, 26, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(22, 14, 24, 26, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x09000004;
        D_800CA2E4->unk180 = 0x08000004;
        D_800CA2E4->func_80067208(0x180000, 0);
        D_800CA2E4->func_800664DC(0x180000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 6, 60, 7, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 7, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 25, 60, 45, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 39, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 25, 60, 68, 60);
        D_800CA2E4->func_80066FFC(&areas[6], 81, 60, 65, 60);
        if (D_800CA2E4->func_800643C8() == 38)
        {
            D_800CA2E4->func_80066FFC(&areas[5], 25, 60, 45, 60);
        }
        else
        {
            D_800CA2E4->func_80066FFC(&areas[7], 53, 60, 64, 60);
        }
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        for (i = 0; i < 3; i++)
        {
            D_800CA2E4->func_80065ECC(FLAG(10 + i));
        }
        D_800CA2E4->func_80065F18(0xFF2C0000, 0, FLAG(0));
        for (i = 0; i < 3; i++)
        {
            D_800CA2E4->func_80065F18(0xFF2C0001 + i, 0, FLAG(10 + i));
        }
        D_800CA2E4->func_80065F18(0xFF2C0902, 0, 0);
        D_800CA2E4->func_80065F18(0xFF2C0903, 0, 0);
        D_800CA2E4->func_80065F18(0xFF2C0906, 0, 0);
        D_800CA2E4->func_80065F18(0xFF2C090A, 0, 0);
        D_800CA2E4->func_80065F18(0xFF2C0F00, 0, 0);
        if (D_800CA2E4->func_800643C8() != 38)
        {
            D_800CA2E4->func_80065F18(0xFF2C3400, 0, 0);
        }
    }
    SetStep(-1);
    if (IsStepStart())
    {
        for (i = 0; i < 7; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E9840);
    func_800E6C9C();

    SetStep(0);
    if (IsStep())
    {
        s32 door = FLAG(0);

        if (IsStepMain())
        {
            if (D_800CA2E4->func_80065E14(door))
            {
                if (D_800CA2E4->func_80064EF0(4, 0, 1))
                {
                    D_800CA2E4->func_80067688(25, -1, -1, -1);
                    if (D_800CA2E4->func_80064AE0() == 25)
                    {
                        if (D_800CA2E4->func_80061F14(3, 0, 0) == 1)
                        {
                            D_800CA2E4->func_80065ECC(door);
                            func_8008C564();
                        }
                    }
                    else if (D_800CA2E4->func_80062204())
                    {
                        D_800CA2E4->func_800617B8(D_800E9890, -1);
                    }
                }
            }
            else if (D_800CA2E4->func_8006515C(4, 0))
            {
                D_800CA2E4->func_800617B8(D_800E9894, -1);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_8006515C(2, 0))
            {
                D_800CA2E4->func_800617B8(D_800E9898, -1);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_80065E14(FLAG(0)))
            {
                if (D_800CA2E4->func_8006515C(1, 0))
                {
                    D_800CA2E4->func_80064050(192);
                    D_800CA2E4->func_800617B8(D_800E989C, -1);
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 5)
            {
                if (D_800CA2E4->func_80065E14(FLAG(0)) == 0)
                {
                    if (IsAction3(14, 15, 16))
                    {
                        D_800CA2E4->func_8006A5A0();
                        D_800CA2E4->func_80064050(153);
                        D_800CA2E4->func_8005FAD0(1, 60);
                        Vec3 pos;
                        pos.Set(-100, -600, 5400);
                        D_800CA2E4->func_80066A9C(pos.x, pos.y, pos.z, 0, 60, 60);
                        D_800CA2E4->func_800669B8(0x400);
                        D_800CA2E4->func_80066BD0(4, -1);
                        D_800CA2E4->func_80063B0C(60, 0, 3);
                        D_800CA2E4->func_800675E8(2);
                        D_800CA2E4->func_800643F4(6);
                    }
                }
            }
        }
        if (IsStepMain())
        {
            if (IsStageWithoutKey(6))
            {
                if (IsAction3(88, 8, 10))
                {
                    D_800CA2E4->func_8006A5A0();
                    D_800CA2E4->func_8006A108(1, 0);
                    D_800CA2E4->func_80065334(22, 0);
                    func_8008C618(42);
                    D_800CA2E4->func_80062E08(0, 4, 0);
                    D_800CA2E4->func_800643F4(7);
                }
            }
        }
        if (IsEnd())
        {
            if (D_800CA2E4->func_800643C8() == 6)
            {
                D_800CA2E4->func_8006A574();
            }
        }
    }

    SetStep(3);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 38)
            {
                if (GET_FLAG(7) == 0)
                {
                    if (IsAction2(27, 32))
                    {
                        D_800CA2E4->func_80064050(0x1F0);
                        D_800CA2E4->func_800669C0(0, 17, 0, 90, 60);
                        D_800CA2E4->func_80066BD0(4, -1);
                        D_800CA2E4->func_8005FAD0(1, 60);
                        D_800CA2E4->func_80063B0C(60, 0, 3);
                        D_800CA2E4->func_80065E7C(FLAG(10));
                        D_800CA2E4->func_80065E7C(FLAG(11));
                        D_800CA2E4->func_80065E7C(FLAG(12));
                        SET_FLAG(7, 1);
                        D_800CA2E4->func_800643F4(39);
                    }
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 39)
            {
                if ((GetRoom() ^ 5) == 0)
                {
                    if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647C4(0x0C000004, 24)) != 0)
                    {
                        if (D_800C5640->func_8001CB9C(0x698, 9) == 0)
                        {
                            D_800CA2E4->func_80061954(48, 5, 0);
                        }
                    }
                    else
                    {
                        if (D_800C5640->func_8001CB9C(0x698, 9) == 0)
                        {
                            D_800CA2E4->func_80061954(47, 5, 0);
                        }
                        D_800CA2E4->func_8006622C(1, NULL, 0, 0x0800001C, 0);
                    }
                    D_800CA2E4->func_800643F4(40);
                }
            }
        }
        if (IsStepStart())
        {
            D_800E9F38 = 0;
            SET_FLAG(14, 1);
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 40)
            {
                if (GET_FLAG(15) == 0)
                {
                    if (D_800C5640->func_8001CB9C(0x698, 9))
                    {
                        D_800CA2E4->func_8006A574();
                    }
                    D_800CA2E4->func_80062EF8(7, 0, D_800CA2E4->func_800647E4(7));
                    SET_FLAG(15, 1);
                    D_800CA2E4->func_8005FAD0(1, 120);
                    D_800CA2E4->func_80063B0C(120, 0, 3);
                }
                else
                {
                    if (GetLevel() == 0)
                    {
                        if (GET_FLAG(14) == 1)
                        {
                            static const s16 weapons[15][2] = {
                                { 44, 59 }, { 45, 59 }, { 48, 59 }, { 46, 59 }, { 47, 59 },
                                { 49, 60 }, { 50, 60 }, { 51, 60 }, { 52, 60 }, { 53, 61 },
                                { 56, 61 }, { 55, 61 }, { 58, 61 }, { 54, 62 }, { 57, 62 },
                            };
                            static const s16 bombs[2] = { 3, 2 };
                            s32 item = -1;
                            s32 num = 0;
                            s32 empty = 0; /* weapons, then bombs */

                            if (IsFree(D_800CA2E4->unk260))
                            {
                                s32 j = 0;

                                do
                                {
                                    if (IsEmpty(weapons[j][0], weapons[j]))
                                    {
                                        empty++;
                                    }
                                } while (++j < 15);
                                if (empty == 15)
                                {
                                    empty = 0;
                                    for (s32 j = 0; j < 2; j++)
                                    {
                                        if (D_800CA2E4->func_80064A68(bombs[j]) <= 0)
                                        {
                                            empty++;
                                        }
                                        if (empty == 2)
                                        {
                                            if (++D_800E9F38 > 90)
                                            {
                                                D_800E9F38 = 90;
                                            }
                                            if (D_800E9F38 >= 90)
                                            {
                                                item = 3;
                                                num = 1;
                                            }
                                        }
                                    }
                                }
                            }
                            if (item != -1)
                            {
                                s32 place;

                                switch (D_800CA2E4->unk76)
                                {
                                case 2:
                                case 4:
                                    place = 65;
                                    break;
                                case 5:
                                default:
                                    place = 23;
                                    break;
                                }
                                D_800E9F38 = 0;
                                SET_FLAG(14, 0);
                                D_800CA2E4->func_80065F7C(item, num, place, 0, FLAG(14), 0);
                            }
                        }
                    }
                    if (D_800CA2E4->func_800638D4(7) > 0)
                    {
                        D_800C5640->func_8001CE18(FLAG2(22), 1);
                        D_800CA2E4->func_8006A5A0();
                        if (D_800CA2E4->func_8006ADEC() == 0)
                        {
                            if (D_800C5640->func_8001CB9C(0x698, 1))
                            {
                                FadeScreen(0, 255, 120, 0);
                                D_800CA2E4->func_80063B0C(120, 0, 3);
                            }
                            else
                            {
                                FadeScreen(0, 255, 120, 0);
                                D_800CA2E4->func_80063B0C(120, 0, 3);
                                D_800C5640->func_8001CC54(0x698, 0);
                            }
                        }
                        else
                        {
                            SET_FLAG(20, 1);
                            for (i = 0; i < 3; i++)
                            {
                                D_800CA2E4->func_80065ECC(FLAG(10 + i));
                            }
                        }
                        D_800CA2E4->func_8006A108(0, 0);
                        D_800CA2E4->func_800643F4(41);
                        func_800E05B4(D_800CA2E4, 4);
                    }
                }
            }
        }
        if (IsStepStart())
        {
            D_800E9F3C = 0;
        }
        if (IsStepMain())
        {
            if (IsBillyStart())
            {
                if (++D_800E9F3C == 121)
                {
                    for (i = 0; i < 3; i++)
                    {
                        D_800CA2E4->func_80065ECC(FLAG(10 + i));
                    }
                    D_800CA2E4->func_800661D8(0x0800001C);
                    D_800CA2E4->func_80062E08(0, 64, 0x800);
                    if (D_800C5640->func_8001CB9C(0x698, 1))
                    {
                        D_800CA2E4->func_80065358(0, 60);
                        D_800CA2E4->func_80065334(49, 0);
                    }
                    else
                    {
                        D_800CA2E4->func_8006622C(3, D_800E98A0, 0, 0, 0);
                        FadeScreen(255, 0, 120, 0);
                        D_800CA2E4->func_80063B0C(120, 0, 3);
                    }
                    SET_FLAG(20, 1);
                }
            }
        }
        if (IsStepStart())
        {
            D_800E9F3E = 0;
        }
        if (IsStepMain())
        {
            if (IsBillyEnd())
            {
                if (D_800E9F3E == 30)
                {
                    if (IsAction3(18, 22, 17))
                    {
                        D_800CA2E4->func_800673E8(-1);
                        SET_FLAG(19, 1);
                    }
                }
                else
                {
                    D_800E9F3E++;
                }
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_8006515C(13, 0))
        {
            if (D_800CA2E4->func_800643C8() == 40)
            {
                D_800CA2E4->func_800617B8(D_800E98A8, -1);
            }
            else
            {
                D_800CA2E4->func_800617B8(D_800E98A4, -1);
            }
        }
    }
    EXAMINE_LOCKED(10, 18, D_800E98AC)
    EXAMINE_LOCKED(11, 19, D_800E98B0)
    EXAMINE_LOCKED(12, 20, D_800E98B4)
    if (IsStepMain())
    {
        if (D_800CA2E4->func_8006501C(8, 0))
        {
            D_800CA2E4->func_800617B8(D_800E98B8, -1);
        }
    }
    if (IsStepMain())
    {
        if (GET_FLAG(3) == 0)
        {
            if (D_800CA2E4->func_80064F28(6, 0))
            {
                D_800CA2E4->func_80067688(11, -1, -1, -1);
                s32 item = D_800CA2E4->func_80064AE0();
                if (item != -1)
                {
                    if (item == 11)
                    {
                        if (D_800CA2E4->func_80061F14(34, 1, 0) == 1)
                        {
                            func_8008C564();
                            func_8008C798(12, 1);
                            SET_FLAG(3, 1);
                        }
                    }
                    else
                    {
                        D_800CA2E4->func_80061F14(34, 2, 0);
                    }
                }
            }
        }
        if (GET_FLAG(3) == 0)
        {
            if (D_800CA2E4->func_800650BC(6, 0, 1))
            {
                D_800CA2E4->func_80061F14(34, 0, 0);
            }
        }
        else if (D_800CA2E4->func_8006515C(6, 0))
        {
            D_800CA2E4->func_800617B8(D_800E98BC, -1);
        }
    }
    if (IsStepStart())
    {
        if (GET_FLAG(5) == 0)
        {
            D_800CA2E4->func_80065F7C(25, 1, 41, 0, FLAG(5), 0);
        }
    }
    {
        Vec3 pos = { 200, -520, -5000 };
        s16 rot[3] = { 1024, 0, 0 };
        s32 flag = FLAG(1);

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM_ROT(78, pos, rot, flag);
            }
        }
        TAKE_ITEM(78, 16, flag);
    }
    {
        Vec3 pos = { -128, -408, -2720 };
        s32 flag = FLAG(2);

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(79, pos, flag);
            }
        }
        TAKE_ITEM(79, 14, flag);
    }
    if (IsStepStart())
    {
        if (GET_FLAG(8) == 0)
        {
            D_800CA2E4->func_80065F7C(80, 1, 6, 0, FLAG(8), 0);
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(0, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E98C0);
            D_800CA2E4->func_80064CD0(9, 1, 0, 3, 0, 3, 0);
        }
    }
    return result;
}

MessageInfo D_800E98C4[] = {
    { 0x600, D_800E8A08 },
    { 0x700, D_800E8A2C },
    { 0x800, D_800E8A4C },
    { 0x900, D_800E8A84 },
    { 0xA00, D_800E8ABC },
    { 0xB00, D_800E8AF0 },
    { 0xC00, D_800E8B2C },
    { 0xD00, D_800E8B2C },
    { 0x1600, D_800E8BA0 },
    { 0xE00, D_800E8BDC },
    { 0xF00, D_800E8C18 },
    { 0x1000, D_800E8C50 },
    { 0x1100, D_800E8C8C },
    { 0x1200, D_800E8CC8 },
    { 0x1300, D_800E8CEC },
    { 0x1400, D_800E8D18 },
    { 0x1500, D_800E8D3C },
    { 0xFF, NULL },
};
const char** D_800E9954 = D_800E8D5C;
const char** D_800E9958 = D_800E8D74;
const char** D_800E995C = (const char**)0x800E85B0; /* in another overlay */
const char** D_800E9960 = (const char**)0x800E4C1C; /* in another overlay */
const char** D_800E9964 = D_800E9154;

inline s32 IsReturn() { return D_800CA2E4->func_800643C8() == 38 && GET_FLAG(10) == 0; }

s32 func_800DF0D0(void)
{
    static const ScriptArea areas[11] = {
        { 0, 0, 0, 36, 0 },
        { 1, 1, 1, 33, 0 },
        { 2, 2, 2, 30, 0 },
        { 3, 3, 3, 27, 0 },
        { 4, 4, 4, 24, 0 },
        { 5, 5, 5, 21, 0 },
        { 6, 6, 6, 18, 0 },
        { 7, 7, 7, 15, 0 },
        { 8, 8, 8, 12, 0 },
        { 9, 9, 9, 9, 0 },
        { 10, 10, 10, 6, 0 },
    };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        switch (D_800CA2E4->func_80064424())
        {
        case 0:
        case 5:
            D_800CA2E4->func_8006B218(18, 47, 56, -1);
            break;
        case 1:
            D_800CA2E4->func_8006B218(18, 47, 58, -1);
            break;
        case 3:
            D_800CA2E4->func_8006B218(18, 47, 61, -1);
            break;
        case 4:
            D_800CA2E4->func_8006B218(18, 47, 57, -1);
            break;
        case 2:
        case 6:
            D_800CA2E4->func_8006B218(18, 47, 60, -1);
            break;
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            D_800CA2E4->func_8006B23C(11, 22, 23, 26, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(11, 22, 24, 26, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x09000004;
        D_800CA2E4->unk180 = 0x090000C4;
        D_800CA2E4->func_80067208(0x190000, 0);
        D_800CA2E4->func_800664DC(0x190000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 2, 60, 6, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 8, 75, 28, 75);
        D_800CA2E4->func_80066FFC(&areas[2], 16, 60, 28, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 16, 60, 40, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 32, 60, 36, 60);
        D_800CA2E4->func_80066FFC(&areas[5], 19, 60, 57, 60);
        D_800CA2E4->func_80066FFC(&areas[6], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[7], 23, 60, 63, 60);
        D_800CA2E4->func_80066FFC(&areas[8], 45, 60, 48, 60);
        D_800CA2E4->func_80066FFC(&areas[9], 45, 60, 43, 60);
        D_800CA2E4->func_80066FFC(&areas[10], 42, 45, -1, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        if (GET_FLAG2(7) != 2)
        {
            D_800C5640->func_8001CB1C(FLAG(9), 0);
            D_800C5640->func_8001CC90(FLAG(9), 1);
            D_800CA2E4->func_80065F18(0xFF1C3400, 0, FLAG(9));
        }
        for (i = 0; i < 6; i++)
        {
            D_800CA2E4->func_80065F18(0xFF1C0000 + i, 0, 0);
        }
        D_800CA2E4->func_80065F18(0xFF1C0400, 0, 0);
        D_800CA2E4->func_80065F18(0xFF1C0401, 0, FLAG(0));
    }

    SetStep(5);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() == 2)
            {
                D_800CA2E4->func_80065F18(0xFF1C1100, 0, FLAG(7));
            }
        }
    }
    SetStep(6);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() == 2)
            {
                D_800CA2E4->func_80065F18(0xFF1C1101, 0, FLAG(8));
            }
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065C70(32, 0, FLAG(0));
        for (i = 0; i < 6; i++)
        {
            if (i != 4)
            {
                D_800CA2E4->func_80065C70(33 + i, 0, 0);
            }
        }
        for (i = 0; i < 8; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E98C4);
    func_800E6128();

    SetStep(0);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_800643C8() == 5)
            {
                D_800CA2E4->func_8006A574();
            }
        }
    }
    SetStep(3);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (IsReturn())
            {
                D_800CA2E4->func_8006A574();
                SET_FLAG(10, 1);
            }
        }
    }
    SetStep(4);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 42)
            {
                D_800CA2E4->func_8006A574();
            }
            if (D_800CA2E4->func_800643C8() == 41)
            {
                if (GET_FLAG2(22) == 1)
                {
                    if (IsAction4(9, 10, 12, 15))
                    {
                        D_800CA2E4->func_800643F4(42);
                        D_800CA2E4->func_800673E8(-1);
                    }
                }
            }
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800E9F40 = ((rand() & 63) + 120) * 30;
    }
    if (IsStepMain())
    {
        D_800E9F40--;
        if (D_800E9F40 < 0)
        {
            D_800E9F40 = ((rand() & 63) + 120) * 30;
            s32 n = rand() % 3;
            if (n < 2)
            {
                D_800CA2E4->func_8006697C(0, 120, 0x1000, 64);
            }
        }
    }
    {
        Vec3 pos = { 900, -392, -1016 };
        s32 flag = FLAG(3);

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(75, pos, flag);
            }
        }
        TAKE_ITEM(75, 25, flag);
    }
    {
        Vec3 pos = { 1040, -340, 1040 };
        s32 flag = FLAG(4);

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(76, pos, flag);
            }
        }
        TAKE_ITEM(76, 23, flag);
    }
    {
        Vec3 pos = { 660, -632, -4840 };
        s16 rot[3] = { 0, 0, -1024 };
        s32 flag = FLAG(5);

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM_ROT(77, pos, rot, flag);
            }
        }
        TAKE_ITEM(77, 24, flag);
    }
    {
        s32 door = FLAG(0);

        if (IsStepStart())
        {
            D_800E9F44 = 0;
        }
        if (IsEnd())
        {
            /* nothing */
        }
        if (IsStepMain())
        {
            if (GET_FLAG(6) == 0)
            {
                s32 opened = func_8009E758(7, 4, door);

                if (opened == -1)
                {
                    SET_FLAG(6, 2);
                }
                else if (opened == 1)
                {
                    SET_FLAG(6, 1);
                }
            }
            else if (GET_FLAG(6) == 1)
            {
                func_8009E758(7, 4, door);
            }
            else if (D_800CA2E4->func_800650BC(4, 0, 1))
            {
                D_800CA2E4->func_800617B8(D_800E9954, -1);
            }
            if (GET_FLAG(6) == 2)
            {
                D_800E9F44 = 60;
                D_800C5640->func_8001CC90(FLAG(9), 0);
                if (D_800CA2E4->func_8006376C(25) == 0)
                {
                    D_800CA2E4->func_80063A48(25, 0);
                    D_800CA2E4->func_8005A920(0, 31, -600, 90, 45);
                }
                SET_FLAG(6, 3);
            }
            else if (GET_FLAG(6) == 3)
            {
                if (D_800CA2E4->func_8006376C(25) == 0)
                {
                    if (--D_800E9F44 <= 0)
                    {
                        D_800C5640->func_8001CB1C(FLAG(9), 0);
                        SET_FLAG(6, 0);
                    }
                }
            }
        }
    }
    if (IsStepMain())
    {
        if (GET_FLAG(0) == 0)
        {
            if (D_800CA2E4->func_8006515C(3, 0))
            {
                D_800CA2E4->func_80064050(192);
                D_800CA2E4->func_800617B8(D_800E9958, -1);
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F28(0, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E995C);
            D_800CA2E4->func_80064CD0(6, 3, 0, 0, 0, 3, 0);
        }
        if (D_800CA2E4->func_80064F28(2, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E9960);
            if (D_800CA2E4->func_800675A0() == 2)
            {
                D_800CA2E4->func_800675E8(3);
                D_800CA2E4->unk394 = 3;
            }
            D_800CA2E4->func_80064CD0(2, 0, 0, 0, 2, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(1, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800E9964);
            if (D_800CA2E4->func_800643C8() == 38)
            {
                if (D_800C5640->func_8001CB9C(0x698, 9))
                {
                    D_800CA2E4->func_8006A5A0();
                    D_800CA2E4->func_8006A108(5, 0);
                }
            }
            D_800CA2E4->func_80064CD0(8, 0, 0, 2, 1, 3, 0);
        }
    }
    return result;
}

inline void func_800E05B4(Scenario* scenario, s16 n) { scenario->unk10 = n; }
