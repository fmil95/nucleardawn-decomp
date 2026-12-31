#include "gl_16/start.h"

#define FLAG(n) D_800CA2E4->func_800647CC(n)
#define GET_FLAG(n) D_800C5640->func_8001CD64(FLAG(n))
#define SET_FLAG(n, value) D_800C5640->func_8001CE18(FLAG(n), value)

static s32 D_800E5B58;

inline s32 CanAppear(s32 a, s32 b) { return D_800CA2E4->func_8006393C(a, 1, 1) && D_800CA2E4->func_8006393C(b, 1, 1); }
inline s32 IsPlaced(s32 a, s32 b) { return D_800CA2E4->func_8006376C(a) && D_800CA2E4->func_8006376C(b); }
inline s32 IsTrap() { return GET_FLAG(2) != 0 && D_800C5640->func_8001CD64(1510) == 0; }
inline s32 IsAtRoom() { return IsAction(17) || IsAction(18) || IsAction(15); }

void func_800E1910(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (GET_FLAG(2) == 0)
        {
            s32 counts[4] = { 15, 15, 15, 15 };

            D_800CA2E4->func_80065F7C(59, counts[GetLevel()], 69, 0, FLAG(2), 2);
        }
        if (GET_FLAG(3) == 0)
        {
            if (GetLevel() < 2)
            {
                D_800CA2E4->func_80065F7C(0, 1, 81, 0, FLAG(3), 2);
            }
            else
            {
                D_800CA2E4->func_80065F7C(60, 25, 81, 0, FLAG(3), 2);
            }
        }
    }

    SetStep(0);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GET_FLAG(2) == 4)
            {
                SET_FLAG(11, 5);
            }
        }
        if (IsStepMain())
        {
            if (IsTrap())
            {
                switch (GET_FLAG(11))
                {
                case 0:
                    D_800CA2E4->func_8005A920(0, 22, -600, 60, 120);
                    D_800CA2E4->func_80063A48(30, 0);
                    D_800CA2E4->func_80064050(0x16F);
                    D_800E5B58 = 0;
                    SET_FLAG(11, 1);
                    break;
                case 1:
                    if (D_800E5B58 == 20)
                    {
                        SET_FLAG(11, 2);
                        D_800CA2E4->func_80063A48(30, 0);
                    }
                    D_800E5B58++;
                    break;
                case 2:
                    if (D_800E5B58 == 60)
                    {
                        SET_FLAG(11, 3);
                        D_800CA2E4->func_80063A48(30, 0);
                    }
                    D_800E5B58++;
                    break;
                case 3:
                    if (D_800E5B58 == 120)
                    {
                        SET_FLAG(11, 4);
                        if (GetLevel() >= 2)
                        {
                            D_800CA2E4->func_80063A48(0, 0);
                        }
                    }
                    D_800E5B58++;
                    break;
                }
            }
            else if (GET_FLAG(11) == 5)
            {
                if (D_800C5640->func_8001CD64(1510) == 0)
                {
                    if (D_800CA2E4->func_8006393C(0, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(0, 0);
                    }
                }
            }
        }
    }

    SetStep(1);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(4, 0);
            }
            if (D_800CA2E4->func_8006393C(4, 1, 1))
            {
                D_800CA2E4->func_80063A48(4, 0);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_8006393C(5, 1, 1))
            {
                D_800CA2E4->func_80063A48(5, 0);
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
                D_800CA2E4->func_800637D4(9, 0);
            }
            if (D_800CA2E4->func_8006393C(9, 1, 1))
            {
                D_800CA2E4->func_80063A48(9, 0);
            }
        }
    }

    SetStep(3);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(11, 0);
            }
            if (D_800CA2E4->func_8006393C(11, 1, 1))
            {
                D_800CA2E4->func_80063A48(11, 0);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_8006393C(12, 1, 1))
            {
                D_800CA2E4->func_80063A48(12, 0);
            }
        }
    }

    SetStep(4);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (IsAction(24))
            {
                if (D_800CA2E4->func_8006393C(15, 1, 1))
                {
                    D_800CA2E4->func_80063A48(15, 0);
                }
                if (GetLevel() >= 2)
                {
                    if (D_800CA2E4->func_8006393C(16, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(16, 0);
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
            if (CanAppear(18, 19))
            {
                D_800CA2E4->func_80063A48(18, 0);
                D_800CA2E4->func_80063A48(19, 0);
            }
            if (GetLevel() >= 2)
            {
                if (D_800CA2E4->func_80063C2C() != 4)
                {
                    if (D_800CA2E4->func_8006393C(20, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(20, 0);
                    }
                }
            }
            SET_FLAG(10, 0);
        }
        if (IsStepMain())
        {
            if (IsAtRoom())
            {
                if (IsPlaced(18, 19))
                {
                    if (GET_FLAG(10) == 0)
                    {
                        D_800CA2E4->func_8005A920(0, 24, -400, 60, 60);
                        SET_FLAG(10, 1);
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
            switch (GetLevel())
            {
            case 0:
            case 1:
                if (IsAction(19))
                {
                    if (D_800CA2E4->func_8006393C(23, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(23, 0);
                    }
                    if (D_800CA2E4->func_8006393C(24, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(24, 0);
                    }
                }
                break;
            case 2:
            case 3:
                if (IsAction(20))
                {
                    if (D_800CA2E4->func_8006393C(23, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(23, 0);
                    }
                    if (D_800CA2E4->func_800638D4(25) > 0)
                    {
                        if (D_800CA2E4->func_8006393C(24, 1, 1))
                        {
                            D_800CA2E4->func_80063A48(24, 0);
                        }
                    }
                }
                if (IsAction(24))
                {
                    if (D_800CA2E4->func_8006393C(25, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(25, 0);
                    }
                }
                if (IsAction(27))
                {
                    if (D_800CA2E4->func_8006393C(26, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(26, 0);
                    }
                }
                break;
            }
        }
    }
}

void func_800E2744(void)
{
    SetStep(0);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(1510) == 0)
            {
                if (GetLevel() > 0)
                {
                    if (D_800CA2E4->func_8006393C(1, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(1, 0);
                    }
                }
                else
                {
                    if (CanAppear(31, 32))
                    {
                        D_800CA2E4->func_80063A48(31, 0);
                        D_800CA2E4->func_80063A48(32, 0);
                    }
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(1510) == 0)
            {
                if (D_800CA2E4->func_8006393C(2, 1, 1))
                {
                    D_800CA2E4->func_80063A48(2, 0);
                }
                if (D_800CA2E4->unk76 == 1)
                {
                    if (GET_FLAG(10) == 0)
                    {
                        if (IsPlaced(31, 32))
                        {
                            D_800CA2E4->func_8005A920(0, 0, -400, 90, 60);
                            SET_FLAG(10, 1);
                        }
                    }
                }
            }
        }
    }

    SetStep(1);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(8, 0);
            }
            if (D_800CA2E4->func_8006393C(8, 1, 1))
            {
                D_800CA2E4->func_80063A48(8, 0);
            }
        }
        if (IsStepMain())
        {
            if (CanAppear(6, 7))
            {
                D_800CA2E4->func_80063A48(6, 0);
                D_800CA2E4->func_80063A48(7, 0);
            }
        }
    }

    SetStep(2);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_8006393C(10, 1, 1))
            {
                D_800CA2E4->func_80063A48(10, 0);
            }
        }
    }

    SetStep(3);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(13, 0);
            }
            if (D_800CA2E4->func_8006393C(13, 1, 1))
            {
                D_800CA2E4->func_80063A48(13, 0);
            }
            if (D_800CA2E4->func_8006393C(14, 1, 1))
            {
                D_800CA2E4->func_80063A48(14, 0);
            }
        }
    }

    SetStep(4);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_8006393C(17, 1, 1))
            {
                D_800CA2E4->func_80063A48(17, 0);
            }
        }
    }

    SetStep(5);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(22, 0);
            }
            if (D_800CA2E4->func_8006393C(22, 1, 1))
            {
                D_800CA2E4->func_80063A48(22, 0);
            }
            if (D_800CA2E4->func_8006393C(21, 1, 1))
            {
                D_800CA2E4->func_80063A48(21, 0);
            }
        }
    }

    SetStep(6);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (CanAppear(27, 28))
            {
                D_800CA2E4->func_80063A48(27, 0);
                D_800CA2E4->func_80063A48(28, 0);
            }
            if (GetLevel() >= 2)
            {
                if (D_800CA2E4->func_8006393C(29, 1, 1))
                {
                    D_800CA2E4->func_80063A48(29, 0);
                }
            }
        }
    }
}
