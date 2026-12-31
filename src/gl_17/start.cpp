#include "gl_17/start.h"

void func_800DD90C(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        switch (D_800CA2E4->func_80064A50())
        {
        case 0:
        case 1:
            if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(14)) == 0)
            {
                D_800CA2E4->func_80065F7C(0, 1, 2, 0, D_800CA2E4->func_800647CC(14), 0);
            }
            if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(17)) == 0)
            {
                D_800CA2E4->func_80065F7C(0x3D, 40, 12, 0, D_800CA2E4->func_800647CC(17), 0);
            }
            break;
        case 2:
        case 3:
            if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(14)) == 0)
            {
                D_800CA2E4->func_80065F7C(0, 1, 2, 0, D_800CA2E4->func_800647CC(14), 0);
            }
            if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(17)) == 0)
            {
                D_800CA2E4->func_80065F7C(0x3D, 30, 26, 0, D_800CA2E4->func_800647CC(17), 0);
            }
            break;
        }
    }
}
