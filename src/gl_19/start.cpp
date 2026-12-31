#include "gl_19/start.h"

#define FLAG(n) D_800CA2E4->func_800647CC(n)
#define GET_FLAG(n) D_800C5640->func_8001CD64(FLAG(n))
#define SET_FLAG(n, value) D_800C5640->func_8001CE18(FLAG(n), value)

/* Flag of the ground floor, 2: the player got the way out */
#define CHURCH_FLAG D_800CA2E4->func_800647C4(0x2D000084, 0)

inline s32 IsOther() { return D_800CA2E4->func_800638D4(7) > 0 && D_800CA2E4->unk76 != 6; }
inline s32 IsAtDoor() { return D_800CA2E4->unk76 == 1 && IsAction(5); }
inline s32 GetPart() { return D_800CA2E4->unk76; }
inline s32 IsAtEnd() { return GetPart() == 4 || GetPart() == 3; }

void func_800E253C(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064B68())
        {
            if (GET_FLAG(9) == 0)
            {
                D_800CA2E4->func_80065F7C(59, 15, 27, 0, FLAG(9), 0);
            }
        }
    }
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064B68())
        {
            if (GET_FLAG(10) == 0)
            {
                D_800CA2E4->func_80065F7C(59, 15, 51, 0, FLAG(10), 0);
            }
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        /* nothing to prepare */
    }
    if (IsStepMain())
    {
        if (GET_FLAG(0) < 2)
        {
            if (IsAction(11))
            {
                if (D_800CA2E4->func_8006376C(5) == 0)
                {
                    if (GetLevel() >= 2)
                    {
                        if (D_800CA2E4->func_8006393C(0, 1, 1))
                        {
                            D_800CA2E4->func_80063A48(0, 0);
                        }
                    }
                }
                if (D_800CA2E4->func_8006376C(6) == 0)
                {
                    if (D_800CA2E4->func_8006393C(1, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(1, 0);
                    }
                }
            }
            if (D_800CA2E4->func_80063C2C() == 0)
            {
                if (IsAction(13))
                {
                    if (D_800CA2E4->func_8006376C(0) == 0)
                    {
                        if (GetLevel() >= 2)
                        {
                            if (D_800CA2E4->func_8006393C(5, 1, 1))
                            {
                                D_800CA2E4->func_80063A48(5, 0);
                            }
                        }
                    }
                }
                if (IsAction(9))
                {
                    if (GetLevel() >= 2)
                    {
                        if (D_800CA2E4->func_8006376C(1) == 0)
                        {
                            if (D_800CA2E4->func_8006393C(6, 1, 1))
                            {
                                D_800CA2E4->func_80063A48(6, 0);
                            }
                        }
                    }
                }
            }
            if (D_800CA2E4->func_800638D4(2) > 0)
            {
                if (D_800CA2E4->func_8006393C(4, 1, 1))
                {
                    D_800CA2E4->func_80063A48(4, 0);
                }
            }
            if (D_800CA2E4->func_8006376C(0) + D_800CA2E4->func_8006376C(1) + D_800CA2E4->func_8006376C(4) + D_800CA2E4->func_8006376C(5) < 2)
            {
                if (D_800CA2E4->func_8006676C(28, 23, -1, -1))
                {
                    if (D_800CA2E4->func_8006393C(7, 2, 1))
                    {
                        D_800CA2E4->func_80063A48(7, 0);
                    }
                }
                if (IsOther())
                {
                    switch (GetLevel())
                    {
                    case 0:
                    case 1:
                        if (D_800CA2E4->func_8006393C(7, 2, 1))
                        {
                            D_800CA2E4->func_80063A48(7, 0);
                        }
                        break;
                    case 2:
                        if (D_800CA2E4->func_8006393C(7, 3, 1))
                        {
                            D_800CA2E4->func_80063A48(7, 0);
                        }
                        break;
                    case 3:
                        if (D_800CA2E4->func_8006393C(7, 4, 1))
                        {
                            D_800CA2E4->func_80063A48(7, 0);
                        }
                        break;
                    }
                }
            }
        }
    }
}

void func_800E2A50(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064B68())
        {
            if (GET_FLAG(1) == 0)
            {
                D_800CA2E4->func_80065F7C(60, 30, 9, 0, FLAG(1), 0);
            }
        }
    }
}

void func_800E2AFC(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064B68())
        {
            if (GET_FLAG(2) == 0)
            {
                D_800CA2E4->func_80065F7C(60, 30, 20, 0, FLAG(2), 0);
            }
        }
    }
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064B68())
        {
            if (GET_FLAG(3) == 0)
            {
                D_800CA2E4->func_80065F7C(60, 30, 16, 0, FLAG(3), 0);
            }
        }
    }
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064B68())
        {
            if (GET_FLAG(4) == 0)
            {
                D_800CA2E4->func_80065F7C(0, 1, 25, 0, FLAG(4), 0);
            }
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        SET_FLAG(7, 0);
    }
    if (IsStepMain())
    {
        if (D_800C5640->func_8001CD64(CHURCH_FLAG) < 2)
        {
            switch (GET_FLAG(7))
            {
            case 0:
                if (D_800CA2E4->unk76 == 0)
                {
                    if (D_800CA2E4->func_8006393C(8, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(8, 0);
                    }
                    if (D_800CA2E4->func_8006393C(9, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(9, 0);
                    }
                    if (GetLevel() >= 2)
                    {
                        if (D_800CA2E4->func_8006393C(10, 1, 1))
                        {
                            D_800CA2E4->func_80063A48(10, 0);
                        }
                    }
                    SET_FLAG(7, 1);
                }
                break;
            case 1:
                if (D_800CA2E4->func_8006376C(8) == 0)
                {
                    if (D_800CA2E4->func_8006393C(11, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(11, 0);
                    }
                    if (GetLevel() >= 2)
                    {
                        if (D_800CA2E4->func_8006393C(12, 1, 1))
                        {
                            D_800CA2E4->func_80063A48(12, 0);
                        }
                    }
                    SET_FLAG(7, 2);
                }
                /* fallthrough */
            case 2:
                switch (D_800CA2E4->func_80064A50())
                {
                case 0:
                case 1:
                    if (D_800CA2E4->unk76 != 2)
                    {
                        if (D_800CA2E4->func_8006393C(11, 2, 1))
                        {
                            D_800CA2E4->func_80063A48(11, 0);
                        }
                    }
                    break;
                case 2:
                case 3:
                    if (D_800CA2E4->unk76 != 2)
                    {
                        if (D_800CA2E4->func_8006393C(11, 2, 1))
                        {
                            D_800CA2E4->func_80063A48(11, 0);
                        }
                        if (D_800CA2E4->func_8006393C(12, 2, 1))
                        {
                            D_800CA2E4->func_80063A48(12, 0);
                        }
                    }
                    break;
                }
                break;
            }
        }
    }
}

void func_800E3060(void)
{
    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800C5640->func_8001CD64(CHURCH_FLAG) < 2)
        {
            switch (GetLevel())
            {
            case 0:
            case 1:
                if (D_800CA2E4->func_8006393C(18, 1, 1))
                {
                    D_800CA2E4->func_80063A48(18, 0);
                }
                if (D_800CA2E4->func_8006393C(19, 1, 1))
                {
                    D_800CA2E4->func_80063A48(19, 0);
                }
                if (!IsAtEnd())
                {
                    if (D_800CA2E4->func_8006376C(18) == 0)
                    {
                        if (D_800CA2E4->func_8006393C(17, 1, 1))
                        {
                            D_800CA2E4->func_80063A48(17, 0);
                        }
                    }
                }
                break;
            case 2:
            case 3:
                if (IsAtDoor())
                {
                    if (D_800CA2E4->func_8006393C(13, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(13, 0);
                    }
                    if (D_800CA2E4->func_8006393C(14, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(14, 0);
                    }
                }
                if (IsAction(19))
                {
                    if (D_800C5640->func_8001CBD8(FLAG(9), 3) == 0)
                    {
                        if (D_800CA2E4->func_8006393C(15, 1, 1))
                        {
                            D_800CA2E4->func_80063A48(15, 0);
                            D_800C5640->func_8001CC90(FLAG(9), 1);
                        }
                    }
                }
                if (!IsAtEnd())
                {
                    if (D_800CA2E4->func_8006376C(13) == 0)
                    {
                        if (D_800CA2E4->func_8006393C(16, 1, 1))
                        {
                            D_800CA2E4->func_80063A48(16, 0);
                        }
                    }
                    if (D_800CA2E4->func_8006376C(14) == 0)
                    {
                        if (D_800CA2E4->func_8006393C(17, 1, 1))
                        {
                            D_800CA2E4->func_80063A48(17, 0);
                        }
                    }
                }
                break;
            }
        }
    }
}

void func_800E336C(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064B68())
        {
            if (GET_FLAG(2) == 0)
            {
                D_800CA2E4->func_80065F7C(0, 1, 4, 0, FLAG(2), 0);
            }
        }
    }
}
