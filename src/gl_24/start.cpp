#include "gl_24/start.h"

/* Sends group n to an area */
inline void Order(s32 n, s32 area)
{
    if (D_800CA2E4->func_8006393C(n, 1, 1))
    {
        D_800CA2E4->func_80063A48(n, area);
    }
}

void func_800E631C(void)
{
    SetStep(3);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_80063C58() == 8)
            {
                Order(1, 9);
                Order(2, 9);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800638D4(1) > 0)
            {
                Order(4, 10);
            }
        }
    }
}
