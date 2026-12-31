#include "gl_21/gl_21.h"

s32 D_800E8478 = 0; /* music was playing */
s16 D_800E847C = 0; /* time of the first scene */
s8 D_800E847E = 0;
u8 D_800E847F = 0;  /* scenes shown */
s8 D_800E8480 = 0;  /* step of the shots, -1: not shown */
s32 D_800E8484 = 0; /* current shot */
s32 D_800E8488 = 0;
s32 D_800E848C = 0;
s32 D_800E8490 = 0;
s32 D_800E8494 = 0;
s8 D_800E8498 = 0;

#ifdef NON_MATCHING
const Shot D_800E7820[4] = {
    { 8, 20, 50, 20 },
    { 9, 0, 20, 75 },
    { 10, 20, 50, 20 },
    { 11, 0, 20, 75 },
};
#else
extern const Shot D_800E7820[4]; /* with the assembly of func_800E5318 */
#endif

#define SCENE_FLAG 0x1B000094

inline s32 GetLength(s32 n) { return D_800E7820[n].start + D_800E7820[n].end + D_800E7820[n].time; }

inline s32 IsSceneStart(s16 flags)
{
    return D_800CA2E4->unk260->unk1D0 == 3 && !(flags & 0x80) && D_800CA2E4->func_80063A78(10) &&
        (IsAction(0x24) || IsAction(0x25) || IsAction(0x26));
}
inline s32 IsLost(s32 n) { return D_800CA2E4->unk260->unk1D0 == 3 && D_800CA2E4->func_800638D4(n) != 0; }
inline s32 IsBossDead() { return D_800CA2E4->func_800643C8() == 10 && D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(4)) == 1; }
inline s32 IsBeforeCall() { return D_800CA2E4->func_800643C8() < 11 && D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(7)) == 0; }
inline s32 IsCall() { return IsAction(9) || IsAction(10) || IsAction(11); }

inline void ShowPath(const s16* path, s32 time, s32 start, s32 end, s32 area, s32 angle)
{
    D_800CA2E4->func_80066DA0(path, time, start, end, area, 0);
    D_800CA2E4->func_80066BD0(0x22, angle);
}

inline void ShowShot(s32 n)
{
    s32 path = D_800E7820[n].path;
    s32 start = D_800E7820[n].start;
    s32 time = D_800E7820[n].time;
    s32 end = D_800E7820[n].end;
    s32 area = 11;
    D_800CA2E4->func_80066DA0(D_8001B780[path], time, start, end, area, 0);
    D_800CA2E4->func_80066BD0(0x22, 0x240);
}

inline void Hold(s32 time)
{
    D_800CA2E4->func_80063B0C(time, 0, 3);
    D_800CA2E4->func_8005FAD0(1, time);
}

extern "C"
{

/* Not matching yet: registers of the arguments of func_80066DA0 */
s32 func_800E5318(void)
{
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        if (D_800CA2E4->func_80063C58() == 13)
        {
            D_800CA2E4->func_8006B218(0x33, 0x3E, -1, -1);
        }
        else if (D_800CA2E4->func_800643C8() == 7)
        {
            D_800CA2E4->func_8006B218(0x37, 0x3E, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B218(0x42, 0x3E, -1, -1);
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(D_800CA2E4->func_8006AD3C());
        D_800CA2E4->func_8006B274(0);
        D_800CA2E4->func_8006B23C(0x1E, 0x20, 0x28, 0x2A, 0x2B, -1, -1, -1);
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800E8478 = D_800CA2E4->func_8006C398();
        if (D_800CA2E4->func_800643C8() == 9)
        {
            D_800CA2E4->func_8006A574();
        }
        else
        {
            D_800CA2E4->func_8006A5A0();
        }
        D_800CA2E4->unk17C = 0x1B000004;
        D_800CA2E4->unk180 = 0x1B000084;
        D_800CA2E4->func_80067208(0x1000000, 0);
        D_800CA2E4->func_80067208(0x1000001, 1);
        D_800CA2E4->func_80067208(0x1000002, 2);
        D_800CA2E4->func_80067208(0x1000003, 3);
        D_800CA2E4->func_80067208(0x1000004, 4);
        D_800CA2E4->func_80067208(0x1000005, 5);
        D_800CA2E4->func_80067208(0x1000006, 6);
        D_800CA2E4->func_80067208(-1, 7);
        D_800CA2E4->func_80067208(0x1000008, 8);
        D_800CA2E4->func_80067208(0x1000009, 9);
        D_800CA2E4->func_80067208(0x100000a, 10);
        D_800CA2E4->func_80067208(0x100000b, 11);
        D_800CA2E4->func_80067208(0x100000c, 12);
        D_800CA2E4->func_80067208(0x100000d, 13);
        D_800CA2E4->func_80067208(0x100000e, 14);
        D_800CA2E4->func_80067208(0x100000f, 15);
        D_800CA2E4->func_800670CC(0x14);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(0, 0, 0);
        s32 area = D_800CA2E4->func_8006AD3C();
        func_800DFBF4();
        D_800CA2E4->func_8006647C(area);
        D_800CA2E4->func_8006473C(12, 1, 11, 0x2B);
        D_800CA2E4->func_8006473C(11, 1, 10, 0x2B);
        D_800CA2E4->func_8006473C(10, 1, 9, 0x2B);
        D_800CA2E4->func_8006473C(9, 1, 8, 0x13);
        D_800CA2E4->func_8006473C(6, 1, 5, 0x2B);
        D_800CA2E4->func_8006473C(5, 1, 4, 0x2B);
        D_800CA2E4->func_8006473C(4, 1, 3, 0x2B);
        D_800CA2E4->func_8006473C(3, 1, 2, 0x2B);
        D_800CA2E4->func_8006473C(2, 1, 1, 0x2B);
        D_800CA2E4->func_8006473C(1, 1, 0, 0x11);
    }
    if (IsEnd())
    {
        if (D_800E8478 != 0)
        {
            D_800CA2E4->func_8006A574();
        }
        else
        {
            D_800CA2E4->func_8006A5A0();
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80063C58() == 13)
        {
            D_800CA2E4->func_80065C70(0x36, 13, 0);
        }
        D_800CA2E4->func_80065C70(0x66, 8, 0);
        D_800CA2E4->func_80065CD4(0, 0, 0);
    }
    func_800E674C();

    SetStep(0);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 0)
            {
                if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 0)
                {
                    D_800CA2E4->func_8006A574();
                    D_800CA2E4->func_80061954(0x14, 5, 1);
                    D_800CA2E4->func_8005FAD0(1, 150);
                    D_800CA2E4->func_800643F4(1);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 1);
                }
            }
        }

        if (IsStepStart())
        {
            D_800E847C = 0;
            D_800E847E = 0;
            D_800E847F = 0;
            D_800E8480 = -1;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 1)
            {
                s16 flags = D_800C5640->func_8001CD34(SCENE_FLAG);

                if (!(flags & 0x100))
                {
                    if (!(flags & 8) && D_800E8480 == -1 && D_800CA2E4->unk260->unk1D0 == 3)
                    {
                        if (D_800CA2E4->func_80064D94(0, 11, 1))
                        {
                            flags |= 8;
                            D_800E8484 = 0;
                            D_800E8480 = 0;
                        }
                        else if (D_800CA2E4->func_80064D94(2, 11, 1))
                        {
                            flags |= 8;
                            D_800E8484 = 2;
                            D_800E8480 = 0;
                        }
                    }
                    if (D_800CA2E4->unk260->unk1D0 == 3)
                    {
                        s32 angle = D_800CA2E4->unk260->rot.vy & 0xFFF;

                        if (angle < 0x200 || angle > 0xE00)
                        {
                            D_800CA2E4->func_80064D94(0, 11, 1);
                        }
                        if (angle > 0x600 && angle < 0xA00)
                        {
                            D_800CA2E4->func_80064D94(2, 11, 1);
                        }
                        if (!D_800CA2E4->func_80063A78(11))
                        {
                            flags |= 0x100;
                        }
                    }
                }

                if (D_800E8480 != -1)
                {
                    switch (D_800E8480)
                    {
                    case 0:
                        D_800E8488 = 0;
                        D_800E8480++;
                        D_800E848C = GetLength(D_800E8484);
                        D_800E8490 = GetLength(D_800E8484 + 1);
                        D_800CA2E4->func_80063B0C(D_800E848C + D_800E8490 + 60, 0, 3);
                        D_800CA2E4->func_8005FAD0(1, D_800E848C + D_800E8490 + 60);
                        ShowShot(D_800E8484);
                        break;
                    case 1:
                        if (++D_800E8488 == D_800E848C - 1)
                        {
                            D_800E8480++;
                            D_800E8484++;
                        }
                        break;
                    case 2:
                        D_800E8488 = 0;
                        D_800E8480++;
                        ShowShot(D_800E8484);
                        break;
                    case 3:
                        if (++D_800E8488 == D_800E8490 - 1)
                        {
                            flags |= 8;
                        }
                        break;
                    }
                }

                if (D_800CA2E4->func_800638D4(0) > 0)
                {
                    if (D_800CA2E4->func_8006393C(2, 1, 1))
                    {
                        if (D_800E847E > 30)
                        {
                            D_800CA2E4->func_80063A48(2, 10);
                        }
                        else
                        {
                            D_800E847E++;
                        }
                    }
                }
                if (IsSceneStart(flags))
                {
                    flags |= 0x80;
                    ShowPath(D_8001B794, 45, 120, 0, 10, 0x240);
                    Hold(167);
                    D_800C5640->func_8001CE18(0x66B, 1);
                }
                if (flags & 0x80)
                {
                    if (D_800E847C == 30)
                    {
                        D_800CA2E4->func_80063A48(0, 10);
                        D_800CA2E4->func_80064050(0x252);
                    }
                    if (D_800E847C == 85)
                    {
                        D_800CA2E4->func_80063A48(1, 10);
                    }
                    if (D_800E847C == 130)
                    {
                        D_800C5640->func_8001CE18(0x66B, 0);
                    }
                    if (D_800E847C <= 140)
                    {
                        D_800E847C++;
                    }
                }
                D_800C5640->func_8001CDEC(SCENE_FLAG, flags);

                if (IsLost(0))
                {
                    if (!(D_800E847F & 1))
                    {
                        D_800E847F |= 1;
                        ShowPath(D_8001B798, 40, 0, 0, 10, 0x400);
                        Hold(42);
                    }
                }
                if (IsLost(2))
                {
                    if (!(D_800E847F & 4))
                    {
                        D_800E847F |= 4;
                        ShowPath(D_8001B79C, 90, 20, 20, 10, -1);
                        Hold(132);
                    }
                }
            }
        }

        if (IsStepStart())
        {
            D_800E8494 = 0;
            if (D_800CA2E4->func_800643C8() == 9)
            {
                if (D_800CA2E4->func_80063C58() == 13)
                {
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 10)
            {
            }
            if (D_800CA2E4->func_800643C8() == 9)
            {
                D_800CA2E4->func_800643F4(10);
                D_800CA2E4->func_800673E8(-1);
            }
            if (IsBossDead())
            {
                if (++D_800E8494 == 60)
                {
                    D_800CA2E4->func_80063B0C(30, 0, 3);
                    World* world = D_800C8004;
                    func_8004EBD0(&world->fade, 0, 255, 30, 0, func_80037130(world), 8, 2);
                }
                if (D_800E8494 > 90)
                {
                    D_800CA2E4->func_8006A5A0();
                    D_800E8478 = 0;
                    D_800CA2E4->func_8006A108(13, 0);
                    World* world = D_800C8004;
                    func_8004EBD0(&world->fade, 255, 0, 60, 0, func_80037130(world), 8, 2);
                    D_800CA2E4->func_80065358(60, 0);
                    D_800CA2E4->func_80065334(0x19, 0);
                    D_800CA2E4->func_800653E8(0x28, 1, 1);
                    D_800C5640->func_8001CE18(0x5E6, 0);
                    D_800C5640->func_8001CE18(0x6A6, 0);
                    D_800CA2E4->func_80062E08(13, 0x16, 0x400);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(4), 2);
                    D_800CA2E4->func_800643F4(11);
                    func_800E6734(D_800CA2E4, 1);
                }
            }
        }

        if (IsStepStart())
        {
            D_800E8498 = 0;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_80063A78(13))
            {
                if (IsBeforeCall())
                {
                    if (IsCall())
                    {
                        D_800CA2E4->func_80066ADC(0x2D, -1);
                        D_800CA2E4->func_80066CC4(0x21, -1);
                        Hold(60);
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(7), 1);
                    }
                }
                else if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(7)) == 1)
                {
                    if (D_800E8498 < 60)
                    {
                        D_800CA388 = 13;
                        D_800CA38C.Set(0, -140, -2000);
                    }
                    else if (D_800E8498 == 60)
                    {
                        D_800CA2E4->func_80066CC4(0x14, 0x400);
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(7), 2);
                    }
                    if (D_800E8498 <= 60)
                    {
                        D_800E8498++;
                    }
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_80063A78(13))
            {
                if (D_800CA2E4->func_80064E64(2, 13))
                {
                    func_800E673C(1, 255, "ON FIRE\n");
                    u8* player = (u8*)D_800CA2E4->unk260;
                    Vec3 pos = *(Vec3*)(player + 0x4C);
                    func_800787B8((HitInfo*)(player + 0xA8), 0x34, pos, 13, -1, 0, 0x100);
                }
            }
        }
    }
    func_800DEC24();
    func_800DF910();
    return result;
}
INCLUDE_ASM("../asm/gl_21/nonmatchings/gl_21/gl_21", func_800E5318);

void func_800E6734(Scenario* scenario, s16 n)
{
    scenario->unk10 = n;
}

void func_800E673C(s32 x, s32 y, const char* format, ...) {}

/* Sends group n, count: how many times it came */
inline void Order(s32 n, s32 count)
{
    if (D_800CA2E4->func_8006393C(n, count, 1))
    {
        D_800CA2E4->func_80063A48(n, 13);
    }
}

inline s32 GetLost(s32 n) { return D_800CA2E4->func_800638D4(n); }
inline s32 IsFirstLost() { return GetLost(3) > 0 || GetLost(9) > 0; }

void func_800E674C(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064A50() < 2)
        {
            if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(5)) == 0)
            {
                D_800CA2E4->func_80065F7C(0x3B, 15, 20, 13, D_800CA2E4->func_800647CC(5), 0);
            }
            if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(6)) == 0)
            {
                D_800CA2E4->func_80065F7C(0x3B, 15, 22, 13, D_800CA2E4->func_800647CC(6), 0);
            }
            if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(8)) == 0)
            {
                D_800CA2E4->func_80065F7C(0x3B, 30, 40, 13, D_800CA2E4->func_800647CC(8), 0);
            }
        }
    }

    SetStep(0);
    if (IsStep())
    {
        if (IsStepStart())
        {
        }
        if (IsStepMain())
        {
            if (!D_800CA2E4->func_80063A78(10)) if (D_800CA2E4->func_80063A78(13))
            {
                Order(3, 1);
                Order(4, 1);
                if (IsFirstLost())
                {
                    Order(5, 1);
                }
                if (GetLost(4) > 0)
                {
                    Order(6, 1);
                }
                if (GetLost(5) > 0)
                {
                    Order(7, 1);
                }
                if (GetLost(6) > 0)
                {
                    Order(8, 1);
                }
                if (D_800CA2E4->func_80064A50() > 0)
                {
                    if (GetLost(7) == 1)
                    {
                        Order(5, 2);
                    }
                    if (GetLost(8) == 1)
                    {
                        Order(6, 2);
                    }
                }
                if (D_800CA2E4->func_80064A50() > 2)
                {
                    if (GetLost(5) == 2)
                    {
                        Order(7, 2);
                    }
                    if (GetLost(6) == 2)
                    {
                        Order(8, 2);
                    }
                }

                s32 lost = GetLost(3) + GetLost(4) + GetLost(5) + GetLost(6) + GetLost(7) + GetLost(8);
                switch (D_800CA2E4->func_80064A50())
                {
                case 0:
                    if (lost >= 6)
                    {
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(4), 1);
                    }
                    break;
                case 1:
                case 2:
                    if (lost >= 8)
                    {
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(4), 1);
                    }
                    break;
                case 3:
                    if (lost >= 10)
                    {
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(4), 1);
                    }
                    break;
                }
            }
        }
    }
}

} // extern "C"
