#include "gl_11/start.h"

#define FLAG(n) D_800CA2E4->func_800647CC(n)
#define GET_FLAG(n) D_800C5640->func_8001CD64(FLAG(n))

static s32 D_800E5F28;

/* number 0 and 1 were beaten */
inline s32 IsLifted() { return D_800CA2E4->func_800638D4(0) > 0 && D_800CA2E4->func_800638D4(1) > 0 && GET_FLAG(1) > 0; }
inline s32 IsAtLift() { return D_800CA2E4->func_800638D4(0) > 0 && D_800CA2E4->func_800638D4(1) > 0 && IsAction(13); }
inline s32 IsAmbush() { return D_800CA2E4->unk76 == 3 && D_800CA2E4->func_80063C2C() == 1; }
inline s32 IsAtDeck() { return IsAction(39) || IsAction(34); }
inline s32 IsShooting(s32 n) { return D_800CA2E4->func_8006676C(42, n, -1, -1); }
inline s32 IsNoticed() { return IsShooting(40) || IsShooting(38) || IsShooting(36); }

void func_800E25B8(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (GET_FLAG(4) == 0)
        {
            Vec3 p;
            SVec r;
            Vec3 pos = { 944, 0, 2184 };

            r.vx = 0;
            r.vy = -990;
            r.vz = 0;
            p.Set(pos.x, pos.y, pos.z);
            D_800CA2E4->func_800660DC(60, 30, &p, &r, 0, FLAG(4), 0);
        }
    }

    SetStep(1);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800E5F28 = 60;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->unk76 == 3)
            {
                if (D_800CA2E4->func_8006393C(0, 1, 1))
                {
                    D_800CA2E4->func_80063A48(0, 0);
                }
                if (D_800CA2E4->func_8006393C(1, 1, 1))
                {
                    D_800CA2E4->func_80063A48(1, 0);
                }
            }
            if (IsLifted())
            {
                if (D_800E5F28 == 0 && D_800CA2E4->func_800643C8() < 20)
                {
                    if (D_800CA2E4->func_8006393C(2, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(2, 0);
                        D_800CA2E4->func_8005A920(0, 28, 0, 60, 60);
                    }
                }
                else
                {
                    D_800E5F28 -= D_800E5F28 > 0;
                }
            }
            if (IsAtLift())
            {
                if (D_800CA2E4->func_8006393C(3, 1, 1))
                {
                    D_800CA2E4->func_80063A48(3, 0);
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
                D_800CA2E4->func_800637D4(7, 0);
                D_800CA2E4->func_800637D4(8, 0);
            }
            if (D_800CA2E4->func_8006393C(7, 1, 1))
            {
                D_800CA2E4->func_80063A48(7, 0);
            }
            if (D_800CA2E4->func_8006393C(8, 1, 1))
            {
                D_800CA2E4->func_80063A48(8, 0);
            }
        }
    }

    SetStep(3);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (IsAction(20))
            {
                if (D_800C5640->func_8001CBD8(FLAG(3), 3) == 0)
                {
                    if (D_800CA2E4->func_8006393C(10, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(10, 0);
                        D_800C5640->func_8001CC90(FLAG(3), 1);
                    }
                }
            }
        }
    }

    SetStep(4);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_80063A48(13, 0);
            }
        }
        if (IsStepMain())
        {
            if (GetLevel() >= 2)
            {
                if (IsAction(14))
                {
                    if (D_800CA2E4->func_8006393C(12, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(12, 0);
                    }
                }
            }
            if (D_800CA2E4->unk76 == 6)
            {
                if (D_800CA2E4->func_8006393C(14, 1, 1))
                {
                    D_800CA2E4->func_80063A48(14, 0);
                }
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
                D_800CA2E4->func_800637D4(16, 0);
            }
            if (D_800CA2E4->func_8006393C(16, 1, 1))
            {
                D_800CA2E4->func_80063A48(16, 0);
            }
            D_800E5F28 = 0;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->unk76 == 4)
            {
                D_800E5F28 = 1;
            }
            if (D_800CA2E4->unk76 == 3)
            {
                if (D_800E5F28 == 0)
                {
                    if (D_800CA2E4->func_8006393C(17, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(17, 0);
                    }
                    if (GetLevel() >= 2)
                    {
                        if (D_800CA2E4->func_8006393C(18, 1, 1))
                        {
                            D_800CA2E4->func_80063A48(18, 0);
                        }
                    }
                }
            }
        }
    }

    SetStep(6);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_8006393C(20, 1, 1))
            {
                D_800CA2E4->func_800637D4(21, 0);
                D_800CA2E4->func_800637D4(22, 0);
                D_800CA2E4->func_800637D4(23, 0);
                D_800CA2E4->func_800637D4(24, 0);
                D_800CA2E4->func_800637D4(25, 0);
            }
        }
        if (IsStepMain())
        {
            if (IsAmbush())
            {
                if (D_800CA2E4->func_8006393C(20, 1, 1))
                {
                    D_800CA2E4->func_80063A48(20, 0);
                    D_800CA2E4->func_8005A920(0, 20, -400, 60, 45);
                    if (D_800CA2E4->func_8006393C(21, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(21, 0);
                    }
                    if (GetLevel() >= 2)
                    {
                        if (D_800CA2E4->func_8006393C(22, 1, 1))
                        {
                            D_800CA2E4->func_80063A48(22, 0);
                        }
                    }
                    if (GetLevel() >= 2)
                    {
                        if (D_800CA2E4->func_8006393C(23, 1, 1))
                        {
                            D_800CA2E4->func_80063A48(23, 0);
                        }
                    }
                }
            }
            if (D_800CA2E4->unk76 == 2)
            {
                if (IsAction(17))
                {
                    if (D_800CA2E4->func_8006376C(20))
                    {
                        if (D_800CA2E4->func_8006393C(24, 1, 1))
                        {
                            D_800CA2E4->func_80063A48(24, 0);
                        }
                        if (GetLevel() >= 2)
                        {
                            if (D_800CA2E4->func_8006393C(25, 1, 1))
                            {
                                D_800CA2E4->func_80063A48(25, 0);
                            }
                        }
                    }
                }
            }
        }
    }
}

void func_800E31C8(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (GET_FLAG(5) == 0)
        {
            D_800CA2E4->func_80065F7C(0, 1, 18, 0, FLAG(5), 2);
        }
    }

    SetStep(1);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_8006393C(4, 1, 1))
            {
                D_800CA2E4->func_80063A48(4, 0);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_8006676C(8, 15, -1, -1))
            {
                if (D_800CA2E4->func_8006393C(5, 1, 1))
                {
                    D_800CA2E4->func_80063A48(5, 0);
                }
            }
            if (IsAtDeck())
            {
                if (D_800CA2E4->func_800638D4(5) > 0)
                {
                    if (D_800CA2E4->func_8006393C(6, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(6, 0);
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
    }

    SetStep(4);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(15, 0);
            }
            if (D_800CA2E4->func_8006393C(15, 1, 1))
            {
                D_800CA2E4->func_80063A48(15, 0);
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
                D_800CA2E4->func_800637D4(19, 0);
            }
            if (D_800CA2E4->func_8006393C(19, 1, 1))
            {
                D_800CA2E4->func_80063A48(19, 0);
            }
        }
    }

    SetStep(6);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                if (D_800CA2E4->func_8006393C(26, 1, 1))
                {
                    D_800CA2E4->func_80063A48(26, 0);
                }
            }
            if (D_800CA2E4->func_8006393C(27, 1, 1))
            {
                D_800CA2E4->func_80063A48(27, 0);
            }
        }
        if (IsStepMain())
        {
            if (GetLevel() >= 2)
            {
                if (D_800CA2E4->unk76 == 4)
                {
                    if (IsNoticed())
                    {
                        if (D_800CA2E4->func_800638D4(27) > 0)
                        {
                            if (D_800CA2E4->func_8006393C(28, 1, 1))
                            {
                                D_800CA2E4->func_80063A48(28, 0);
                            }
                        }
                        if (D_800CA2E4->func_800638D4(26) > 0)
                        {
                            if (D_800CA2E4->func_8006393C(29, 1, 1))
                            {
                                D_800CA2E4->func_80063A48(29, 0);
                            }
                        }
                    }
                }
            }
        }
    }
}
