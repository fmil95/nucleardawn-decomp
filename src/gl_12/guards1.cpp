#include "gl_12/guards1.h"


void func_800DFEE0(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (GetLevel() < 2)
        {
            if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 0)
            {
                D_800CA2E4->func_80065F7C(0, 1, 3, 0, D_800CA2E4->func_800647CC(0), 0);
            }
        }
    }

    SetStep(3);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(7)) == 1)
            {
                if (D_800CA2E4->func_8006393C(10, 1, 1))
                {
                    D_800CA2E4->func_80063A48(10, 0);
                }
            }
        }
    }
}
