#include "gl_27/stage.h"

s32 D_800EA018 = 0;

inline s32 IsWaiting()
{
    return GetLevel() <= 0 && D_800CA2E4->func_800643C8() == 63 && D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(2)) == 1 && D_800CA2E4->func_80064A68(62) < 1;
}

void func_800E8C6C(void)
{
    SetStep(6);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() < 2)
            {
                if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(3)) == 0)
                {
                    D_800CA2E4->func_80065F7C(62, 5, 1, 0, D_800CA2E4->func_800647CC(3), 0);
                }
            }
            D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(2), 1);
            D_800EA018 = -1;
        }
        if (IsStepMain())
        {
            if (IsWaiting())
            {
                D_800EA018 -= D_800EA018 > 0;
                if (D_800CA2E4->func_80063A78(0) && D_800EA018 == 0)
                {
                    if (IsAction(47))
                    {
                        D_800CA2E4->func_80065F7C(62, 4, 50, 0, D_800CA2E4->func_800647CC(2), 0);
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(2), 0);
                    }
                    else if (IsAction(50))
                    {
                        D_800CA2E4->func_80065F7C(62, 4, 47, 0, D_800CA2E4->func_800647CC(2), 0);
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(2), 0);
                    }
                }
            }
            else
            {
                D_800EA018 = 900;
            }
        }
    }
}
