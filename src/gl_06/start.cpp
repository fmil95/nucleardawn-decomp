#include "gl_06/start.h"

/* Sends group n */
inline void Order(s32 n)
{
    if (D_800CA2E4->func_8006393C(n, 1, 1))
    {
        D_800CA2E4->func_80063A48(n, 0);
    }
}

inline s32 IsLost() { return D_800CA2E4->func_800638D4(1) > 0 || D_800CA2E4->func_800638D4(2) > 0; }

void func_800DEBA8(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064A50() < 2)
        {
            if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(6)) == 0)
            {
                D_800CA2E4->func_80065F7C(0x3D, 30, 0x1A, 0, D_800CA2E4->func_800647CC(6), 0);
            }
        }
    }

    SetStep(4);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() < 43)
            {
                if (D_800CA2E4->func_8006676C(0x28, -1, -1, -1))
                {
                    Order(1);
                    if (D_800CA2E4->func_800638D4(1) > 0)
                    {
                        Order(2);
                    }
                }
                if (D_800CA2E4->func_8006676C(0x1B, -1, -1, -1))
                {
                    if (IsLost())
                    {
                        Order(0);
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
            Order(4);
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->unk76 == 3)
            {
                if (D_800CA2E4->func_8006393C(3, 1, 1))
                {
                    D_800CA2E4->func_80063A48(3, 0);
                    if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(10)) == 0)
                    {
                        D_800CA2E4->func_8005A920(0, 15, -400, 90, 90);
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(10), 1);
                    }
                }
            }
        }
    }

    SetStep(6);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (D_800CA2E4->func_8006676C(0x1D, 0x1E, -1, -1))
            {
                Order(6);
                if (D_800CA2E4->func_80064A50() > 1)
                {
                    Order(7);
                }
            }
            if (D_800CA2E4->func_80064A50() > 0)
            {
                if (D_800CA2E4->func_8006676C(0x12, -1, -1, -1))
                {
                    Order(5);
                }
            }
        }
    }
}
