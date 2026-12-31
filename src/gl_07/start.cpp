#include "gl_07/start.h"

static s16 D_800E4D98; /* the guards are awake */
static s16 D_800E4D9A;

#define FLAG(n) D_800CA2E4->func_800647CC(n)
#define GET_FLAG(n) D_800C5640->func_8001CD64(FLAG(n))
#define SET_FLAG(n, value) D_800C5640->func_8001CE18(FLAG(n), value)

inline s32 IsQuiet() { return D_800CA2E4->func_80063C2C() == 0 || D_800CA2E4->func_80063C2C() == 3; }
inline s32 IsHurt() { return D_800CA2E4->func_800638D4(7) > 0 || D_800CA2E4->func_800638D4(8) > 0; }
inline s32 IsAtEnd() { return D_800CA2E4->unk76 == 4 || D_800CA2E4->unk76 == 9; }
inline s32 IsUnhurt() { return D_800CA2E4->func_800638D4(10) == 0 && D_800CA2E4->func_800638D4(11) == 0; }

void func_800E2440(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (IsQuiet())
        {
            D_800E4D98 = 0;
        }
        else
        {
            D_800E4D98 = 1;
        }
    }

    SetStep(2);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_8006393C(2, 1, 1))
            {
                D_800CA2E4->func_80063A48(2, 0);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->unk76 == 4)
            {
                if (D_800E4D98 == 0)
                {
                    if (D_800CA2E4->func_8006393C(0, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(0, 0);
                        if (GET_FLAG(9) == 0)
                        {
                            D_800CA2E4->func_8005A920(0, 28, -400, 60, 60);
                            SET_FLAG(9, 1);
                        }
                    }
                }
            }
            if (D_800CA2E4->func_8006676C(14, 15, -1, -1))
            {
                if (GetLevel() >= 2)
                {
                    if (D_800CA2E4->func_8006393C(1, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(1, 0);
                    }
                }
            }
        }
    }

    SetStep(3);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() < 2)
            {
                if (D_800E4D98 == 1)
                {
                    if (D_800CA2E4->func_8006393C(4, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(4, 0);
                    }
                }
            }
            else
            {
                D_800CA2E4->func_80063A48(4, 0);
            }
        }
    }

    SetStep(4);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (IsAction(36))
            {
                D_800E4D9A = 0;
            }
            else if (IsAction(32))
            {
                D_800E4D9A = 1;
            }
            if (D_800CA2E4->func_800643C8() < 43)
            {
                if (D_800E4D98 == 1)
                {
                    if (GetLevel() >= 2)
                    {
                        if (D_800CA2E4->func_8006676C(10, 9, -1, -1))
                        {
                            if (IsHurt())
                            {
                                if (D_800CA2E4->func_8006393C(6, 1, 1))
                                {
                                    D_800CA2E4->func_80063A48(6, 0);
                                }
                            }
                        }
                    }
                    if (D_800CA2E4->unk76 == 5)
                    {
                        if (D_800CA2E4->func_8006393C(7, 1, 1))
                        {
                            D_800CA2E4->func_80063A48(7, 0);
                        }
                        if (D_800CA2E4->func_8006393C(8, 1, 1))
                        {
                            D_800CA2E4->func_80063A48(8, 0);
                        }
                    }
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
                D_800CA2E4->func_800637D4(10, 0);
                D_800CA2E4->func_800637D4(11, 0);
            }
        }
        if (IsStepMain())
        {
            if (IsAtEnd())
            {
                if (IsUnhurt())
                {
                    if (D_800CA2E4->func_8006393C(10, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(10, 0);
                    }
                    if (D_800CA2E4->func_8006393C(11, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(11, 0);
                    }
                }
            }
        }
    }
}

void func_800E2B74(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064424() >= 2)
        {
            if (GET_FLAG(11) == 0)
            {
                D_800CA2E4->func_80065F7C(3, 1, 2, 0, FLAG(11), 0);
            }
        }
    }

    SetStep(2);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (D_800CA2E4->func_8006676C(29, 28, -1, -1))
            {
                if (D_800CA2E4->func_8006393C(3, 1, 1))
                {
                    D_800CA2E4->func_80063A48(3, 0);
                }
            }
        }
    }

    SetStep(3);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (D_800CA2E4->func_8006676C(29, 28, -1, -1))
            {
                if (D_800CA2E4->func_8006393C(5, 1, 1))
                {
                    D_800CA2E4->func_80063A48(5, 0);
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
                if (D_800CA2E4->func_8006393C(9, 1, 1))
                {
                    D_800CA2E4->func_80063A48(9, 0);
                }
            }
        }
    }
}
