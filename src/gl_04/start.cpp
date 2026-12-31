#include "gl_04/start.h"

void func_800DB7C4(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064A50() < 2)
        {
            if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(5)) == 0)
            {
                D_800CA2E4->func_80065F7C(0, 1, 10, 0, D_800CA2E4->func_800647CC(5), 0);
            }
            if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(4)) == 0)
            {
                D_800CA2E4->func_80065F7C(0x3E, 20, 15, 0, D_800CA2E4->func_800647CC(4), 0);
            }
        }
        else if (D_800C5640->func_8001CB9C(0x698, 9))
        {
            if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(4)) == 0)
            {
                D_800CA2E4->func_80065F7C(0x3E, 5, 15, 0, D_800CA2E4->func_800647CC(4), 0);
            }
        }
    }
}
