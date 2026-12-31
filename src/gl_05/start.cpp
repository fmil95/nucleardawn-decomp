#include "gl_05/start.h"

void func_800E2694(void)
{
    SetStep(6);
    if (IsStep())
    {
        if (IsStepStart())
        {
        }
    }
}

void func_800E26F8(void)
{
    SetStep(6);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_8006393C(1, 1, 1))
            {
                D_800CA2E4->func_80063A48(1, 0);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->unk76 == 3)
            {
                if (D_800CA2E4->func_8006393C(0, 1, 1))
                {
                    D_800CA2E4->func_80063A48(0, 0);
                }
            }
        }
    }
}
