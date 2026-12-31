#include "gl_14/start.h"

#define FLAG(n) D_800CA2E4->func_800647CC(n)
#define GET_FLAG(n) D_800C5640->func_8001CD64(FLAG(n))

inline s32 IsAction2(s32 a, s32 b) { return IsAction(a) || IsAction(b); }
inline s32 IsDoorOpen() { return GET_FLAG(5) != 0 || GET_FLAG(6) != 0; }
inline s32 IsPlace03() { return D_800CA2E4->unk76 == 0 || D_800CA2E4->unk76 == 3; }
inline s32 GetPlace() { return D_800CA2E4->unk76; }
inline s32 IsPlace67() { return GetPlace() == 6 || GetPlace() == 7; }

void func_800E549C(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (GET_FLAG(11) == 0)
        {
            D_800CA2E4->func_80065F7C(0, 1, 79, 0, FLAG(11), 2);
        }
        if (GET_FLAG(12) == 0)
        {
            s32 counts[4] = { 17, 17, 17, 17 };

            D_800CA2E4->func_80065F7C(59, counts[GetLevel()], 78, 0, FLAG(12), 2);
        }
    }

    SetStep(0);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (IsDoorOpen())
            {
                START_ENEMY(0);
            }
            D_800CA2E4->func_800637D4(1, 0);
        }
        if (IsStepMain())
        {
            if (GetLevel() > 0)
            {
                START_ENEMY(1);
            }
            if (GET_FLAG(1) != 0)
            {
                if (D_800CA2E4->func_8006676C(28, 61, -1, -1))
                {
                    START_ENEMY(0);
                }
            }
        }
    }

    SetStep(1);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (IsAction(33))
            {
                if (D_800CA2E4->func_8006393C(4, 1, 1))
                {
                    D_800CA2E4->func_80063A48(4, 0);
                    if (GetLevel() >= 2)
                    {
                        START_ENEMY(28);
                    }
                    if (GET_FLAG(14) == 0)
                    {
                        D_800CA2E4->func_8005A920(0, 37, -400, 60, 30);
                        D_800C5640->func_8001CE18(FLAG(14), 1);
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
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(7, 0);
            }
        }
        if (IsStepMain())
        {
            if (IsPlace03())
            {
                START_ENEMY(7);
            }
        }
    }

    SetStep(3);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(9, 0);
            }
            START_ENEMY(9);
            START_ENEMY(10);
        }
    }

    SetStep(4);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(13, 0);
            }
            START_ENEMY(13);
        }
    }

    SetStep(5);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (IsAction(16))
            {
                START_ENEMY(16);
                switch (GetLevel())
                {
                case 0:
                case 1:
                    break;
                case 2:
                case 3:
                    START_ENEMY(17);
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
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(20, 0);
            }
            START_ENEMY(20);
            if (GetLevel() >= 2)
            {
                if (D_800CA2E4->func_80063C2C() != 5)
                {
                    START_ENEMY(22);
                }
            }
        }
        if (IsStepMain())
        {
            if (IsAction(35))
            {
                START_ENEMY(21);
            }
        }
    }
}

void func_800E5F54(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (GET_FLAG(3) == 0)
        {
            D_800CA2E4->func_80065F7C(0, 1, 61, 0, FLAG(3), 2);
        }
        if (GET_FLAG(8) == 0)
        {
            s32 counts[4] = { 14, 14, 14, 14 };

            D_800CA2E4->func_80065F7C(59, counts[GetLevel()], 70, 0, FLAG(8), 2);
        }
    }

    SetStep(0);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (GetLevel() > 0)
            {
                if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647C4(0x050000C4, 2)) != 0)
                {
                    if (IsAction2(49, 64))
                    {
                        START_ENEMY(27);
                    }
                }
            }
        }
    }

    SetStep(1);
    if (IsStep())
    {
        if (IsStepMain())
        {
            START_ENEMY(5);
            START_ENEMY(6);
        }
    }

    SetStep(2);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_80063A48(8, 0);
            }
        }
    }

    SetStep(3);
    if (IsStep())
    {
        if (IsStepStart())
        {
            START_ENEMY(12);
        }
        if (IsStepMain())
        {
            if (IsAction2(20, 62))
            {
                START_ENEMY(11);
                if (GET_FLAG(11) == 0)
                {
                    D_800CA2E4->func_8005A920(0, 49, -400, 90, 60);
                    D_800C5640->func_8001CE18(FLAG(11), 1);
                }
            }
        }
    }

    SetStep(4);
    if (IsStep())
    {
        if (IsStepStart())
        {
            START_ENEMY(14);
        }
    }

    SetStep(5);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_80063C2C() != 1)
            {
                START_ENEMY(18);
                START_ENEMY(19);
            }
        }
    }

    SetStep(6);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (D_800CA2E4->unk76 == 3)
            {
                s32 level = D_800CA2E4->func_80064A50();
                switch (level)
                {
                case 0:
                case 1:
                    START_ENEMY(23);
                    break;
                case 2:
                case 3:
                    START_ENEMY(23);
                    START_ENEMY(24);
                    break;
                }
            }
            if (IsPlace67())
            {
                START_ENEMY(25);
            }
        }
    }
}
