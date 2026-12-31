#include "gl_18/start.h"

#define FLAG(n) D_800CA2E4->func_800647CC(n)
#define GET_FLAG(n) D_800C5640->func_8001CD64(FLAG(n))

inline s32 IsNear() { return IsAction(20) || IsAction(19) || IsAction(18); }
inline s32 IsAtDoor() { return IsAction(4) || IsAction(18); }

void func_800E4B3C(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (GetLevel() < 2)
        {
            if (GET_FLAG(1) == 0)
            {
                D_800CA2E4->func_80065F7C(0, 1, 6, 0, FLAG(1), 0);
            }
        }
    }
}

void func_800E4BEC(void)
{
    SetStep(2);
    if (IsStep())
    {
    }
}

void func_800E4C18(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (GetLevel() < 2)
        {
            if (GET_FLAG(0) == 0)
            {
                D_800CA2E4->func_80065F7C(59, 15, 25, 0, FLAG(0), 0);
            }
        }
    }

    SetStep(2);
    if (IsStep())
    {
        if (IsStepMain())
        {
            switch (GetLevel())
            {
            case 0:
            case 1:
                if (IsAction(18))
                {
                    if (D_800CA2E4->func_8006393C(0, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(0, 0);
                    }
                }
                if (D_800CA2E4->func_800638D4(0) > 0)
                {
                    if (IsNear())
                    {
                        if (D_800CA2E4->func_8006393C(1, 1, 1))
                        {
                            D_800CA2E4->func_80063A48(1, 0);
                        }
                    }
                }
                break;
            case 2:
            case 3:
                if (IsAction(18))
                {
                    if (D_800CA2E4->func_8006393C(0, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(0, 0);
                    }
                    if (D_800CA2E4->func_8006393C(1, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(1, 0);
                    }
                }
                break;
            }
        }
    }
}

void func_800E4ECC(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (GET_FLAG(1) == 0)
        {
            D_800CA2E4->func_80065F7C(59, 10, 27, 0, FLAG(1), 0);
        }
    }

    SetStep(2);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (IsAtDoor())
            {
                if (D_800CA2E4->func_8006393C(0, 1, 1))
                {
                    D_800CA2E4->func_80063A48(0, 0);
                }
                if (D_800CA2E4->func_8006393C(1, 1, 1))
                {
                    D_800CA2E4->func_80063A48(1, 0);
                }
                if (D_800CA2E4->func_8006393C(2, 1, 1))
                {
                    D_800CA2E4->func_80063A48(2, 0);
                }
            }
        }
    }
}
