#include "gl_27/gl_27.h"
#include "gl_27/camera.h"

s32 D_800E9FF8 = 0;
s16 D_800E9FFC = 0;
s32 D_800EA000 = 0;
s32 D_800EA004 = 0;
s32 D_800EA008 = 0;
s32 D_800EA00C = 0;
s8 D_800EA010 = 0;
s16 D_800EA012 = 0;

/* The main script of the mission: the fight, then the bomb */

inline s32 IsStarted() { return D_800CA2E4->func_800643C8() == 50 && D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(4)) == 0; }

inline void SetPhase(Scenario* scenario, s32 n);

extern "C"
{

s32 func_800E25EC(void)
{
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        if (D_800CA2E4->func_800643C8() < 60)
        {
            D_800CA2E4->func_8006B218(55, 62, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B218(54, -1, -1, -1);
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(D_800CA2E4->func_8006AD3C());
        D_800CA2E4->func_8006B274(0);
        D_800CA2E4->func_8006B23C(29, 42, -1, -1, -1, -1, -1, -1);
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800E9FF8 = D_800CA2E4->func_8006C398();
        D_800CA2E4->unk17C = 0x21000004;
        D_800CA2E4->unk180 = 0x21000084;
        if (D_800CA2E4->func_800643C8() == 50)
        {
            D_800CA2E4->func_8006A5A0();
        }
        else
        {
            D_800CA2E4->func_8006A574();
        }
        D_800CA2E4->func_80067208(0x01000000, 0);
        D_800CA2E4->func_80067208(0x01000001, 1);
        D_800CA2E4->func_80067208(0x01000002, 2);
        D_800CA2E4->func_80067208(0x01000003, 3);
        D_800CA2E4->func_80067208(0x01000004, 4);
        D_800CA2E4->func_80067208(0x01000005, 5);
        D_800CA2E4->func_80067208(0x01000006, 6);
        D_800CA2E4->func_80067208(-1, 7);
        D_800CA2E4->func_80067208(0x01000008, 8);
        D_800CA2E4->func_80067208(0x01000009, 9);
        D_800CA2E4->func_80067208(0x0100000A, 10);
        D_800CA2E4->func_80067208(0x0100000B, 11);
        D_800CA2E4->func_80067208(0x0100000C, 12);
        D_800CA2E4->func_80067208(0x0100000D, 13);
        D_800CA2E4->func_80067208(0x0100000E, 14);
        D_800CA2E4->func_80067208(0x0100000F, 15);
        D_800CA2E4->func_800670CC(20);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_800643C8() < 60, 0, 0);
        s32 area = D_800CA2E4->func_8006AD3C();
        func_800DFBF4();
        D_800CA2E4->func_8006647C(area);
        D_800CA2E4->func_8006473C(12, 1, 11, 43);
        D_800CA2E4->func_8006473C(11, 1, 10, 43);
        D_800CA2E4->func_8006473C(10, 1, 9, 43);
        D_800CA2E4->func_8006473C(9, 1, 8, 19);
        D_800CA2E4->func_8006473C(6, 1, 5, 43);
        D_800CA2E4->func_8006473C(5, 1, 4, 43);
        D_800CA2E4->func_8006473C(4, 1, 3, 43);
        D_800CA2E4->func_8006473C(3, 1, 2, 43);
        D_800CA2E4->func_8006473C(2, 1, 1, 43);
        D_800CA2E4->func_8006473C(1, 1, 0, 17);
    }
    if (IsEnd())
    {
        if (D_800E9FF8 != 0)
        {
            D_800CA2E4->func_8006A574();
        }
        else
        {
            D_800CA2E4->func_8006A5A0();
        }
    }

    do
    {
        SetStep(-1);
    } while (0);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065CD4(0, 0, 0);
        D_800CA2E4->func_80065C70(99, 0, 0);
        D_800CA2E4->func_80065C70(101, 0, 0);
    }
    func_800E8C6C();
    
    SetStep(6);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (IsStarted())
            {
                D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(4), 1);
                D_800CA2E4->func_80065334(59, 0);
            }
        }
        if (IsStepStart())
        {
            if (D_800CA2E4->func_800643C8() == 60)
            {
                World* world = D_800C8004;

                func_8004EBD0(&world->fade, 255, 0, 60, 0, func_80037130(world), 8, 2);
                D_800CA2E4->func_80063B0C(60, 0, 3);
                D_800CA2E4->func_80065334(68, 0x100);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 60)
            {
                if (D_800CA2E4->func_800650BC(0, 0, 1))
                {
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 1);
                    D_800CA2E4->func_80065334(69, 0x100);
                    D_800CA2E4->func_800643F4(61);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647BC(11), 1);
                    D_800C5640->func_8001CDC0(0x5E0, 900);
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 61)
            {
                if (D_800CA2E4->func_80061F14(21, 0, 1) == 1)
                {
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647BC(12), 1);
                }
                else
                {
                    D_800CA2E4->func_8006A5A0();
                    D_800CA2E4->func_8006A6F8(300);
                    D_800CA2E4->func_80061954(2, -1, 0x201);
                    D_800CA2E4->func_800643F4(69);
                    D_800CA2E4->unk30 = 5;
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 64)
            {
                D_800CA2E4->func_8006A5A0();
                D_800CA2E4->func_8006A6F8(300);
                D_800CA2E4->func_80065358(60, 60);
                D_800CA2E4->func_80061954(70, -1, 0x201);
                D_800CA2E4->func_800643F4(69);
                SetPhase(D_800CA2E4, 7);
                D_800CA2E4->func_80064C1C(34, 0, 0);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 62)
            {
                D_800CA2E4->func_80065358(60, 60);
                D_800CA2E4->func_80061954(71, 4, 0);
                D_800CA2E4->func_800643F4(63);
            }
        }
        if (IsStepStart())
        {
            D_800E9FFC = 0;
            D_800EA00C = 0;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 63)
            {
                s32 step = D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(1));

            switch (step)
            {
            case 0:
                if (D_800CA2E4->func_8006393C(0, 1, 1))
                {
                    D_800CA2E4->func_80063A48(0, 0);
                    step++;
                }
                break;
            case 1:
                if (D_800CA2E4->func_800638D4(0) > 0)
                {
                    if (D_800CA2E4->func_800638D4(0) == 2)
                    {
                        D_800E9FFC = 0;
                    }
                    else
                    {
                        D_800E9FFC = 210;
                    }
                    step++;
                }
                break;
            case 2:
                if (--D_800E9FFC <= 0)
                {
                    step++;
                }
                break;
            case 3:
            {
                const s16* path = D_800E9520;

                if (D_800CA2E4->func_800638D4(0) == 2)
                {
                    D_800EA000 = 0;
                    D_800EA004 = 150;
                    D_800EA008 = 180;
                    D_800E9FFC = D_800EA000 + D_800EA008;
                }
                else if (D_800C5640->func_8001CB9C(0x698, 9) == 0)
                {
                    D_800EA000 = 0;
                    D_800EA004 = 0;
                    D_800EA008 = 90;
                    D_800E9FFC = D_800EA000 + D_800EA008;
                }
                else
                {
                    D_800EA000 = 0;
                    D_800EA004 = 0;
                    D_800EA008 = 105;
                    D_800E9FFC = D_800EA000 + D_800EA008 + D_800EA004;
                }
                if (D_800CA2E4->func_800638D4(0) == 2)
                {
                    D_800CA2E4->func_80066DA0(path, 300, D_800EA000, D_800EA004, 0, 0);
                }
                else
                {
                    D_800CA2E4->func_80066DA0(path, D_800EA008, D_800EA000, D_800EA004, 0, 0);
                }
                D_800CA2E4->func_80066BD0(0x22, 0x240);
                step++;
                D_800CA2E4->func_80063B0C(D_800EA000 + D_800EA008 + D_800EA004 + 2, 0, 3);
                D_800CA2E4->func_8005FAD0(1, D_800EA000 + D_800EA008 + D_800EA004 + 2);
                break;
            }
            case 4:
                if (--D_800E9FFC == D_800EA000 + D_800EA008 - 160)
                {
                    D_800CA2E4->func_80062E08(1, 11, 0);
                }
                if (D_800E9FFC <= 0)
                {
                    if (D_800CA2E4->func_800638D4(0) == 2)
                    {
                        step++;
                        D_800CA2E4->unk30 = 1;
                    }
                    else if (D_800C5640->func_8001CB9C(0x698, 9) == 0)
                    {
                        D_800CA2E4->func_800643F4(0x41);
                    }
                    else
                    {
                        D_800CA2E4->func_800643F4(0x42);
                    }
                }
                break;
            }
            D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(1), step);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 65)
            {
                D_800CA2E4->func_8006A5A0();
                D_800CA2E4->func_8006A6F8(900);
                D_800CA2E4->func_80061954(72, -1, 0x201);
                D_800CA2E4->func_800643F4(68);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 66)
            {
                D_800CA2E4->func_80061954(73, 5, 0);
                D_800CA2E4->func_80062E08(0, 11, 0);
                World* world = D_800C8004;

                func_8004EBD0(&world->fade, 255, 0, 120, 0, func_80037130(world), 8, 2);
                D_800CA2E4->func_80063B0C(115, 0, 3);
                D_800CA2E4->func_800643F4(67);
            }
        }
        if (IsStepStart())
        {
            D_800EA010 = 0;
            D_800EA012 = 70;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 67)
            {
                if (D_800EA012 > 0)
                {
                    D_800EA012--;
                }
                if (D_800EA010 == 0 && D_800EA012 <= 0 && D_800CA2E4->func_8006393C(1, 1, 1))
                {
                    D_800CA2E4->func_80063A48(1, 0);
                    D_800EA010 = 1;
                }
                if (D_800CA2E4->func_800638D4(1) > 0)
                {
                    D_800CA2E4->func_8006A6F8(900);
                    D_800CA2E4->func_80065334(74, 0x200);
                    D_800CA2E4->func_800643F4(68);
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 68)
            {
                D_800CA2E4->func_8006A5A0();
                D_800CA2E4->func_8006A6F8(900);
                D_800CA2E4->func_80061954(75, -1, 0x201);
                D_800CA2E4->func_800643F4(69);
                SetPhase(D_800CA2E4, 7);
                D_800CA2E4->func_80064C1C(34, 0, 0);
            }
        }
    }
    func_800DEC24();
    func_800DF910();
    return result;
}

} // extern "C"

inline void SetPhase(Scenario* scenario, s32 n) { scenario->unk10 = n; }

/* The compiled code keeps one -1 in another register */
INCLUDE_ASM("../asm/gl_27/nonmatchings/gl_27/gl_27", func_800E25EC);
