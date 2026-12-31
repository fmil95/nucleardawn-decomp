#include "gl_15/start.h"

#define FLAG(n) D_800CA2E4->func_800647CC(n)
#define GET_FLAG(n) D_800C5640->func_8001CD64(FLAG(n))

inline s32 GetPlace() { return D_800CA2E4->unk76; }
inline s32 IsStairs()
{
    return D_800CA2E4->func_8006676C(44, 47, -1, -1) || D_800CA2E4->func_8006676C(44, 46, -1, -1);
}
inline s32 IsEnd13() { return D_800CA2E4->func_8006676C(22, -1, -1, -1) && D_800CA2E4->func_800638D4(13) > 0; }

void func_800E6128(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (GetLevel() < 2)
        {
            if (GET_FLAG(1) == 0)
            {
                D_800CA2E4->func_80065F7C(59, 15, 68, 0, FLAG(1), 4);
            }
        }
    }
    if (IsStepMain())
    {
        if (GetLevel() < 2)
        {
            if (GET_FLAG(1) == 0)
            {
                if (D_800CA2E4->func_8006515C(5, 0))
                {
                    if (D_800CA2E4->func_800653E8(59, 15, 0))
                    {
                        D_800C5640->func_8001CE18(FLAG(1), 1);
                    }
                }
            }
        }
    }

    SetStep(0);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() > 0)
            {
                D_800CA2E4->func_800637D4(0, 0);
            }
            START_ENEMY(0);
        }
        if (IsStepMain())
        {
            if (IsStairs())
            {
                START_ENEMY(1);
            }
        }
    }

    SetStep(1);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(4, 0);
            }
            START_ENEMY(4);
        }
        if (IsStepMain())
        {
            if (GetLevel() >= 2)
            {
                if (D_800CA2E4->func_8006676C(19, 55, -1, -1))
                {
                    START_ENEMY(5);
                }
            }
        }
    }

    SetStep(4);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(8, 0);
            }
            START_ENEMY(8);
        }
        if (IsStepMain())
        {
            if (GetLevel() >= 2)
            {
                if (D_800CA2E4->func_8006676C(27, -1, -1, -1))
                {
                    START_ENEMY(9);
                }
            }
            if (GetLevel() >= 2)
            {
                if (GetPlace() == 6)
                {
                    START_ENEMY(10);
                }
            }
        }
    }

    SetStep(5);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                START_ENEMY(13);
            }
        }
        if (IsStepMain())
        {
            switch (GetLevel())
            {
            case 0:
            case 1:
                if (GetPlace() == 2)
                {
                    START_ENEMY(11);
                }
                if (GetPlace() == 8)
                {
                    START_ENEMY(15);
                }
                break;
            case 2:
            case 3:
                if (IsEnd13())
                {
                    START_ENEMY(12);
                    START_ENEMY(14);
                }
                if (D_800CA2E4->func_8006676C(16, -1, -1, -1))
                {
                    START_ENEMY(11);
                }
                if (D_800CA2E4->func_800638D4(11) > 0)
                {
                    if (GetPlace() == 8)
                    {
                        START_ENEMY(15);
                    }
                }
                break;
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
                START_ENEMY(19);
            }
            if (GetLevel() >= 2)
            {
                START_ENEMY(20);
            }
        }
        if (IsStepMain())
        {
            switch (GetLevel())
            {
            case 0:
            case 1:
                if (D_800CA2E4->func_8006676C(22, 21, -1, -1))
                {
                    START_ENEMY(26);
                }
                if (GetPlace() == 2)
                {
                    if (D_800CA2E4->func_800638D4(26) == 1)
                    {
                        if (D_800CA2E4->func_8006393C(26, 2, 1))
                        {
                            D_800CA2E4->func_80063A48(26, 2);
                        }
                    }
                }
                break;
            case 2:
            case 3:
                if (D_800CA2E4->func_8006676C(21, -1, -1, -1))
                {
                    START_ENEMY(21);
                }
                break;
            }
        }
    }
}

void func_800E6C9C(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (GetLevel() < 2)
        {
            if (GET_FLAG(18) == 0)
            {
                D_800CA2E4->func_80065F7C(0, 1, 104, 0, FLAG(18), 2);
            }
        }
        if (D_800CA2E4->func_80064424() >= 5)
        {
            if (GET_FLAG(16) == 0)
            {
                s32 counts[4] = { 18, 18, 18, 18 };

                D_800CA2E4->func_80065F7C(59, counts[GetLevel()], 78, 0, FLAG(16), 0);
            }
        }
    }
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064424() >= 5)
        {
            if (GET_FLAG(17) == 0)
            {
                D_800CA2E4->func_80065F7C(0, 1, 75, 0, FLAG(17), 0);
            }
        }
    }

    SetStep(0);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (D_800CA2E4->func_8006676C(12, 17, -1, -1))
            {
                START_ENEMY(2);
                START_ENEMY(3);
            }
        }
    }

    SetStep(1);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(6, 0);
            }
            START_ENEMY(6);
        }
    }

    SetStep(5);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                START_ENEMY(16);
            }
            START_ENEMY(17);
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800638D4(17))
            {
                if (GetLevel() >= 2)
                {
                    START_ENEMY(18);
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
                D_800CA2E4->func_800637D4(23, 0);
            }
            START_ENEMY(23);
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_80063A48(24, 0);
            }
        }
        if (IsStepMain())
        {
            if (GetPlace() == 2)
            {
                START_ENEMY(22);
            }
        }
    }
}
