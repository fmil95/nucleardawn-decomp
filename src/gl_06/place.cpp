#include "gl_06/place.h"

/* Sends group n */
inline void Order(s32 n)
{
    if (D_800CA2E4->func_8006393C(n, 1, 1))
    {
        D_800CA2E4->func_80063A48(n, 0);
    }
}

void func_800DF0FC(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(8)) == 0)
        {
            D_800CA2E4->func_80065F7C(0, 1, 6, 0, D_800CA2E4->func_800647CC(8), 0);
        }
    }

    SetStep(6);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_80064A50() > 1)
            {
                Order(8);
                Order(9);
            }
        }
    }
}
