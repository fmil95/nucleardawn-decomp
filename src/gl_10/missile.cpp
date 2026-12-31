#include "gl_10/missile.h"

Vec3 D_800DE178 = { 80, 0, 1520 };

/* Guard that joins on the higher levels */
inline void PlaceEnemy(Vec3* pos, s32 no)
{
    if (D_800CA2E4->func_800638D4(no) == 0)
    {
        func_800C4550(pos, 30, no);
    }
}

void func_800DCAF8(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        Vec3 itemPos = D_800DE178;
        if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(1)) == 0)
        {
            Vec3 p;
            p.x = itemPos.x;
            p.y = itemPos.y;
            p.z = itemPos.z;
            D_800CA2E4->func_80066038(0x3B, 15, &p, 0, D_800CA2E4->func_800647CC(1), 0);
        }
    }
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064424() >= 3)
        {
            if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(3)) == 0)
            {
                D_800CA2E4->func_80065F7C(2, 2, 0x27, 0, D_800CA2E4->func_800647CC(3), 0);
            }
        }
    }

    SetStep(1);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_8006393C(0, 1, 1))
            {
                D_800CA2E4->func_80063A48(0, 0);
            }
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(1, 0);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800638D4(0) > 0)
            {
                if (IsAction(0x15))
                {
                    if (D_800CA2E4->func_8006393C(1, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(1, 0);
                        D_800CA2E4->func_8005A920(0, 0x1B, -400, 60, 100);
                    }
                }
            }
        }
    }

    SetStep(2);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(2, 0);
            }
        }
        if (IsStepMain())
        {
            if (IsAction(0x13))
            {
                if (D_800CA2E4->func_8006393C(2, 1, 1))
                {
                    D_800CA2E4->func_80063A48(2, 0);
                }
            }
        }
    }

    SetStep(3);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (D_800CA2E4->func_8006676C(0x12, 0x13, -1, -1))
            {
                switch (D_800CA2E4->func_80064A50())
                {
                case 0:
                case 1:
                    if (D_800CA2E4->func_8006393C(3, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(3, 0);
                    }
                    break;
                case 2:
                    if (D_800CA2E4->func_8006393C(4, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(4, 0);
                    }
                    if (D_800CA2E4->func_8006393C(3, 2, 1))
                    {
                        D_800CA2E4->func_80063A48(3, 0);
                    }
                    break;
                case 3:
                    if (D_800CA2E4->func_8006393C(4, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(4, 0);
                    }
                    if (D_800CA2E4->func_8006393C(3, 3, 1))
                    {
                        D_800CA2E4->func_80063A48(3, 0);
                    }
                    break;
                }
            }
        }
    }

    SetStep(5);
    if (IsStep())
    {
        if (IsStepStart())
        {
            Vec3 pos;

            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(5, 0);
            }
            if (D_800CA2E4->func_8006393C(5, 1, 1))
            {
                D_800CA2E4->func_80063A48(5, 0);
            }
            if (GetLevel() >= 2)
            {
                pos.Set(-60, 0, 4022);
                PlaceEnemy(&pos, 8);
            }
            pos.Set(566, 0, 1889);
            PlaceEnemy(&pos, 9);
            pos.Set(964, 0, 0);
            PlaceEnemy(&pos, 10);
            pos.Set(637, 0, -474);
            PlaceEnemy(&pos, 11);
        }
    }

    SetStep(6);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(6, 0);
            }
            if (D_800CA2E4->func_8006393C(6, 1, 1))
            {
                D_800CA2E4->func_80063A48(6, 0);
            }
        }
        if (IsStepMain())
        {
            if (GetLevel() >= 2)
            {
                if (IsAction(0x15))
                {
                    if (D_800CA2E4->func_8006393C(7, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(7, 0);
                    }
                }
            }
        }
    }
}
