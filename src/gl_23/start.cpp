#include "gl_23/start.h"

/* An order can be given: gives it */
inline void Order(s32 n, s32 order)
{
    if (D_800CA2E4->func_8006393C(n, 1, 1))
    {
        D_800CA2E4->func_80063A48(n, order);
    }
}

inline s32 IsFrontHalf() { return IsAction(30) || IsAction(31) || IsAction(32); }
inline s32 IsBackHalf() { return IsAction(21) || IsAction(22) || IsAction(23); }

void func_800E8484(void)
{
    SetStep(2);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_800638D4(0) == 0)
            {
                Order(1, 4);
                Order(2, 4);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800638D4(0) == 0)
            {
                if (D_800CA2E4->func_80063A78(4))
                {
                    Order(3, 5);
                }
                if (D_800CA2E4->func_80063A78(4))
                {
                    if (IsFrontHalf())
                    {
                        if (D_800CA2E4->func_800638D4(1) > 0)
                        {
                            Order(4, 4);
                        }
                        if (D_800CA2E4->func_80064A50() >= 2)
                        {
                            if (D_800CA2E4->func_800638D4(2) > 0)
                            {
                                Order(5, 4);
                            }
                        }
                    }
                    if (IsBackHalf())
                    {
                        if (D_800CA2E4->func_800638D4(3) > 0)
                        {
                            Order(6, 5);
                        }
                    }
                }
            }
        }
    }
}
