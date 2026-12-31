#include "gl_23/gl_23.h"
#include "gl_23/camera.h"
#include "gl_23/start.h"

s32 D_800E9FE8 = 0; /* music was playing */
s16 D_800E9FEC = 0; /* frames until the enemies are removed */
s16 D_800E9FEE = 0;
s16 D_800E9FF0 = 0; /* frames until the first warning */
s16 D_800E9FF2 = 0; /* frames until the second one */

inline s32 IsBossBeaten() { return D_800C5640->func_8001CB9C(0x698, 9); }
inline s32 IsWaiting() { return D_800CA2E4->func_800643C8() == 25 && D_800CA2E4->func_80063C58() == 5; }
inline s32 IsReturn() { return IsBossBeaten() && IsCommand(25); }

inline void RemoveEnemies()
{
    D_800CA2E4->func_800639C0(1);
    D_800CA2E4->func_800639C0(2);
    D_800CA2E4->func_800639C0(3);
    D_800CA2E4->func_800639C0(4);
    D_800CA2E4->func_800639C0(5);
    D_800CA2E4->func_800639C0(6);
}

inline void ShowPath(const s16* path, s32 time, s32 start, s32 end, s32 area, s32 angle)
{
    D_800CA2E4->func_80066DA0(path, time, start, end, area, 0);
    D_800CA2E4->func_80066BD0(0x22, angle);
}

inline void Fade(World* world, s32 from, s32 to, s32 frames)
{
    func_8004EBD0(&world->fade, from, to, frames, 0, func_80037130(world), 8, 2);
}

inline s32 IsFirstWarning()
{
    return D_800C5640->func_8001CB9C(0x698, 9) && D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(3)) == 0
        && D_800CA2E4->func_800643C8() == 35;
}
inline s32 IsSecondWarning()
{
    return !D_800C5640->func_8001CB9C(0x698, 9) && D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(4)) == 0
        && D_800CA2E4->func_800643C8() == 30;
}

extern "C"
{

s32 func_800E5A3C(void)
{
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        if (IsReturn())
        {
            D_800CA2E4->func_8006B218(0x45, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B218(0x42, 0x3E, -1, -1);
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        if (D_800CA2E4->func_800643C8() < 34)
        {
            D_800CA2E4->func_8006B23C(0x1F, 0x24, 0x28, 0x2A, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(0x1C, 0x1F, 0x28, 0x2A, -1, -1, -1, -1);
        }
        D_800CA2E4->func_8006B27C(D_800CA2E4->func_8006AD3C());
        D_800CA2E4->func_8006B274(0);
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800E9FE8 = D_800CA2E4->func_8006C398();
        D_800CA2E4->func_8006A5A0();
        D_800CA2E4->unk17C = 0x1D000004;
        D_800CA2E4->unk180 = 0x1D000084;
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
        D_800CA2E4->func_80067208(0x1010000, 16);
        D_800CA2E4->func_80067208(0x1010001, 17);
        D_800CA2E4->func_80067208(0x1010002, 18);
        D_800CA2E4->func_80067208(0x1010003, 19);
        D_800CA2E4->func_800670CC(0x14);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 0);
        if (IsWaiting())
        {
            D_800C5640->func_8001CC90(D_800CA2E4->func_800647CC(0), 1);
            D_800C5640->func_8001CC90(D_800CA2E4->func_800647CC(0), 2);
        }
        D_800CA2E4->func_800672E8(0, 0, D_800CA2E4->func_800647CC(0));
        s32 area = D_800CA2E4->func_8006AD3C();
        D_800C5640->func_8001CE18(0x6AC, 0);
        D_800C5640->func_8001CE18(0x6A0, 0);
        D_800C5640->func_8001CE18(0x69F, 0);
        func_800DFBF4();
        D_800CA2E4->func_8006647C(area);
        D_800CA2E4->func_8006473C(12, 1, 11, 0x2b);
        D_800CA2E4->func_8006473C(11, 1, 10, 0x2b);
        D_800CA2E4->func_8006473C(10, 1, 9, 0x2b);
        D_800CA2E4->func_8006473C(9, 1, 8, 0x13);
        D_800CA2E4->func_8006473C(6, 1, 5, 0x2b);
        D_800CA2E4->func_8006473C(5, 1, 4, 0x2b);
        D_800CA2E4->func_8006473C(4, 1, 3, 0x2b);
        D_800CA2E4->func_8006473C(3, 1, 2, 0x2b);
        D_800CA2E4->func_8006473C(2, 1, 1, 0x2b);
        D_800CA2E4->func_8006473C(1, 1, 0, 0x11);
        D_800CA2E4->func_8006473C(16, 0x1f, 17, 1);
        D_800CA2E4->func_8006473C(17, 0x1f, 18, 1);
        D_800CA2E4->func_8006473C(18, 0x1f, 19, 1);
    }
    if (IsEnd())
    {
        if (D_800E9FE8 != 0)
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
        D_800CA2E4->func_80065CD4(0, 0, 0);
    }
    func_800E8484();

    SetStep(2);
    if (IsStep())
    {
        if (!D_800C5640->func_8001CB9C(0x698, 9))
        {
            if (D_800CA2E4->func_800643C8() < 28)
            {
                if (IsStepStart())
                {
                    D_800E9FEC = 0;
                    D_800E9FE8 = 0;
                }
                if (IsStepMain())
                {
                    if (IsWaiting())
                    {
                        D_800CA2E4->func_8006A574();
                        D_800CA2E4->func_80061954(0x23, 3, 1);
                        D_800C5640->func_8001CE18(0x6A6, 1);
                        D_800C5640->func_8001CE18(0x6A0, 0);
                        D_800CA2E4->func_80066434(0, 0);
                        D_800CA2E4->func_8006622C(1, 0, 2, D_800CA2E4->func_800647E4(31), 0);
                        D_800CA2E4->func_80063B0C(150, 0, 3);
                        D_800CA2E4->func_8005FAD0(1, 150);
                        D_800CA2E4->func_800643F4(26);
                    }
                    if (D_800CA2E4->func_800643C8() == 26)
                    {
                        if (D_800CA2E4->func_80064DD0(0, 3))
                        {
                            D_800CA2E4->func_8006A5A0();
                            D_800CA2E4->func_80065334(0x24, 0);
                            D_800C5640->func_8001CE18(0x6A6, 0);
                            Fade(D_800C8004, 255, 0, 90);
                            D_800C5640->func_8001CE18(0x6A0, 1);
                            D_800CA2E4->func_80066434(0, 0);
                            D_800CA2E4->func_80062E08(0x13, 0x22, 0);
                            D_800CA2E4->func_80063B0C(120, 0, 3);
                            D_800CA2E4->func_8005FAD0(1, 120);
                            D_800CA2E4->func_800661D8(D_800CA2E4->func_800647E4(31));
                            D_800E9FEC = 1;
                            D_800CA2E4->func_800643F4(27);
                        }
                    }
                    if (D_800CA2E4->func_800643C8() == 27)
                    {
                        if (D_800E9FEC > 0)
                        {
                            if (--D_800E9FEC == 0)
                            {
                                RemoveEnemies();
                            }
                        }
                    }
                }
            }
        }
        else
        {
            if (D_800CA2E4->func_800643C8() < 31)
            {
                if (IsStepStart())
                {
                    D_800E9FEE = 0;
                }
                if (IsStepMain())
                {
                    if (IsWaiting())
                    {
                        D_800CA2E4->func_8006A574();
                        D_800CA2E4->func_80061954(0x23, 3, 1);
                        D_800C5640->func_8001CE18(0x6A6, 1);
                        D_800CA2E4->func_8006622C(1, 0, 2, D_800CA2E4->func_800647E4(31), 0);
                        D_800C5640->func_8001CE18(0x6A0, 0);
                        D_800CA2E4->func_80066434(0, 0);
                        D_800CA2E4->func_80063B0C(150, 0, 3);
                        D_800CA2E4->func_8005FAD0(1, 150);
                        D_800CA2E4->func_800643F4(29);
                    }
                    if (D_800CA2E4->func_800643C8() == 29)
                    {
                        if (D_800CA2E4->func_80064DD0(0, 3))
                        {
                            RemoveEnemies();
                            D_800CA2E4->func_800661D8(D_800CA2E4->func_800647E4(31));
                            D_800CA2E4->func_80062EF8(0, 3, D_800CA2E4->func_800647E4(0));
                            ShowPath(D_800E99D0[0], 60, 30, 0, 2, 0x240);
                            D_800CA2E4->func_80063B0C(92, 0, 3);
                            D_800CA2E4->func_8005FAD0(1, 92);
                            D_800CA2E4->func_800643F4(30);
                        }
                    }
                    if (D_800CA2E4->func_80063910(D_800CA2E4->func_800647E4(0)) > 0)
                    {
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647BC(14), 1);
                        D_800CA2E4->func_8006A5A0();
                        D_800CA2E4->func_8006A108(9, 0);
                        D_800C5640->func_8001CE18(0x6A6, 0);
                    }
                }
            }
        }
        if (D_800CA2E4->func_800643C8() == 34)
        {
            if (IsStepStart())
            {
            }
            if (IsStepMain())
            {
                D_800CA2E4->func_800643F4(35);
            }
        }

        if (IsStepStart())
        {
            D_800E9FF0 = 0;
        }
        if (IsStepMain())
        {
            if (IsFirstWarning())
            {
                if (D_800E9FF0 >= 150)
                {
                    D_800CA2E4->func_800673E8(-1);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(3), 1);
                }
                else
                {
                    D_800E9FF0++;
                }
            }
        }
        if (IsStepStart())
        {
            D_800E9FF2 = 0;
        }
        if (IsStepMain())
        {
            if (IsSecondWarning())
            {
                if (D_800E9FF2 >= 150)
                {
                    D_800CA2E4->func_800673E8(-1);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(4), 1);
                }
                else
                {
                    D_800E9FF2++;
                }
            }
        }
    }
    func_800DEC24();
    func_800DF910();
    return result;
}

} // extern "C"
