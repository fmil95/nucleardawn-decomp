#include "gl_13/start.h"

#define FLAG(n) D_800CA2E4->func_800647CC(n)
#define GET_FLAG(n) D_800C5640->func_8001CD64(FLAG(n))

void func_800E15C4(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (GET_FLAG(4) == 0)
        {
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_80065F7C(61, 40, 60, 0, FLAG(4), 0);
            }
            else
            {
                D_800CA2E4->func_80065F7C(61, 60, 48, 0, FLAG(4), 0);
            }
        }
        if (D_800CA2E4->func_80064424() >= 5)
        {
            if (GET_FLAG(9) == 0)
            {
                D_800CA2E4->func_80065F7C(0, 1, 6, 0, FLAG(9), 0);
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
                D_800CA2E4->func_800637D4(1, 0);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_8006676C(88, 87, -1, -1))
            {
                if (D_800CA2E4->func_8006393C(0, 1, 1))
                {
                    D_800CA2E4->func_80063A48(0, 0);
                }
            }
            if (GetLevel() > 0)
            {
                if (D_800CA2E4->func_800638D4(0) > 0)
                {
                    if (D_800CA2E4->func_8006393C(1, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(1, 0);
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
            if (D_800CA2E4->func_8006393C(5, 1, 1))
            {
                D_800CA2E4->func_80063A48(5, 0);
            }
            if (D_800CA2E4->func_8006393C(7, 1, 1))
            {
                D_800CA2E4->func_80063A48(7, 0);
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
                D_800CA2E4->func_800637D4(8, 0);
            }
            if (D_800CA2E4->func_8006393C(8, 1, 1))
            {
                D_800CA2E4->func_80063A48(8, 0);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_8006393C(9, 1, 1))
            {
                D_800CA2E4->func_80063A48(9, 0);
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
                D_800CA2E4->func_800637D4(11, 0);
            }
            if (D_800CA2E4->func_8006393C(11, 1, 1))
            {
                D_800CA2E4->func_80063A48(11, 0);
            }
        }
        if (IsStepMain())
        {
            if (GetLevel() >= 2)
            {
                if (D_800CA2E4->func_8006393C(13, 1, 1))
                {
                    D_800CA2E4->func_80063A48(13, 0);
                }
            }
            if (D_800CA2E4->func_800638D4(11) > 0)
            {
                if (IsAction(16))
                {
                    if (D_800CA2E4->func_8006393C(12, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(12, 0);
                    }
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
                D_800CA2E4->func_800637D4(16, 0);
            }
            if (D_800CA2E4->func_8006393C(16, 1, 1))
            {
                D_800CA2E4->func_80063A48(16, 0);
            }
            if (GetLevel() >= 2)
            {
                if (D_800CA2E4->func_8006393C(17, 1, 1))
                {
                    D_800CA2E4->func_80063A48(17, 0);
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800638D4(16) > 0)
            {
                if (IsAction(18))
                {
                    if (D_800CA2E4->func_8006393C(18, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(18, 0);
                    }
                }
            }
            if (GetLevel() >= 2)
            {
                if (D_800CA2E4->func_8006393C(19, 1, 1))
                {
                    D_800CA2E4->func_80063A48(19, 0);
                }
            }
        }
    }

    SetStep(5);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (IsAction(17))
            {
                if (D_800CA2E4->func_8006393C(22, 1, 1))
                {
                    D_800CA2E4->func_80063A48(22, 0);
                }
                if (D_800CA2E4->func_8006393C(23, 1, 1))
                {
                    D_800CA2E4->func_80063A48(23, 0);
                }
            }
        }
    }

    SetStep(6);
    if (IsStep())
    {
        if (IsStepStart())
        {
            switch (GetLevel())
            {
            case 0:
            case 1:
                if (D_800CA2E4->func_8006393C(26, 1, 1))
                {
                    D_800CA2E4->func_80063A48(26, 0);
                }
                break;
            case 2:
                D_800CA2E4->func_80063A48(27, 0);
                D_800CA2E4->func_80063A48(28, 0);
                break;
            }
        }
    }
}

void func_800E2050(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (GET_FLAG(13) == 0)
        {
            s32 counts[4] = { 17, 17, 17, 17 };

            D_800CA2E4->func_80065F7C(59, counts[GetLevel()], 92, 0, FLAG(13), 2);
        }
        if (GET_FLAG(12) == 0)
        {
            D_800CA2E4->func_80065F7C(0, 1, 0, 0, FLAG(12), 2);
        }
    }

    SetStep(0);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_8006393C(3, 1, 1))
            {
                D_800CA2E4->func_80063A48(3, 0);
            }
        }
    }

    SetStep(1);
    if (IsStep())
    {
        if (IsStepStart())
        {
        }
        if (IsStepMain())
        {
        }
    }

    SetStep(2);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_8006393C(10, 1, 1))
            {
                D_800CA2E4->func_80063A48(10, 0);
            }
        }
    }

    SetStep(3);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_8006393C(15, 1, 1))
            {
                D_800CA2E4->func_80063A48(15, 0);
            }
        }
        if (IsStepMain())
        {
            if (IsAction(7))
            {
                if (D_800CA2E4->func_8006393C(14, 1, 1))
                {
                    D_800CA2E4->func_80063A48(14, 0);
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
                if (D_800CA2E4->func_8006393C(20, 1, 1))
                {
                    D_800CA2E4->func_80063A48(20, 0);
                }
            }
            if (D_800CA2E4->func_8006393C(21, 1, 1))
            {
                D_800CA2E4->func_80063A48(21, 0);
            }
        }
    }

    SetStep(5);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (IsAction(56))
            {
                if (D_800CA2E4->func_8006393C(24, 1, 1))
                {
                    D_800CA2E4->func_80063A48(24, 0);
                }
                if (D_800CA2E4->func_8006393C(25, 1, 1))
                {
                    D_800CA2E4->func_80063A48(25, 0);
                }
            }
        }
    }
}
