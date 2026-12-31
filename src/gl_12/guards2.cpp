#include "gl_12/guards2.h"

static s32 D_800E1990;

/* Sends group n */
inline void Order(s32 n)
{
    if (D_800CA2E4->func_8006393C(n, 1, 1))
    {
        D_800CA2E4->func_80063A48(n, 0);
    }
}

#define PLACE_GUARD(px, py, pz, no) \
    pos.Set(px, py, pz); \
    if (D_800CA2E4->func_800638D4(no) == 0)   \
    {                                         \
        func_800C4550(&pos, 30, no); \
    }

#define PLACE_LAMP(px, py, pz, angle) \
    pos.Set(px, py, pz); \
    func_800C5534(&pos, angle);

void func_800DF3FC(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(4)) == 0)
        {
            D_800CA2E4->func_80065F7C(59, 15, 52, 0, D_800CA2E4->func_800647CC(4), 0);
        }
    }

    SetStep(1);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800E1990 = 0;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() < 20)
            {
                D_800E1990 -= D_800E1990 > 0;
                if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(1)) == 3)
                {
                    if (IsAction(29))
                    {
                        Order(0);
                        D_800E1990 = 30;
                    }
                    s32 level = D_800CA2E4->func_80064A50();
                    switch (level)
                    {
                    case 0:
                    case 1:
                        if (D_800CA2E4->func_800638D4(0) > 0)
                        {
                            if (IsAction(21))
                            {
                                Order(1);
                            }
                        }
                        break;
                    case 2:
                    case 3:
                        if (D_800E1990 == 1)
                        {
                            Order(1);
                        }
                        if (D_800CA2E4->func_800638D4(0) > 0)
                        {
                            if (IsAction(21))
                            {
                                Order(11);
                            }
                        }
                        break;
                    }
                }
            }
        }
    }

    SetStep(3);
    if (IsStep())
    {
        if (IsStepStart())
        {
            Vec3 pos;

            PLACE_GUARD(-594, 0, -2016, 12)
            PLACE_GUARD(-952, 0, -1185, 13)
            PLACE_GUARD(-577, 0, 959, 14)
            if (GetLevel() >= 2)
            {
                PLACE_GUARD(-972, 0, 1541, 15)
                PLACE_GUARD(-594, 0, -354, 16)
                PLACE_GUARD(-786, 0, -5946, 17)
            }
        }
        if (IsStepMain())
        {
            if (GetLevel() < 2 && IsAction(18))
            {
                if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(13)) == 0)
                {
                    D_800CA2E4->func_80064050(0x25D);
                    D_800CA2E4->func_8005A920(0, 23, 0, 90, 60);
                    D_800CA2E4->func_8006A5CC(60);
                    D_800CA2E4->func_8006A6F8(60);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(13), 1);
                }
            }
        }
    }

    SetStep(4);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (IsAction(25))
            {
                Order(3);
                switch (GetLevel())
                {
                case 0:
                case 1:
                    if (D_800CA2E4->func_800638D4(2) == 1)
                    {
                        if (D_800CA2E4->func_8006393C(2, 2, 1))
                        {
                            D_800CA2E4->func_80063A48(2, 0);
                        }
                    }
                    break;
                case 2:
                case 3:
                    if (D_800CA2E4->func_800638D4(2) == 1)
                    {
                        if (D_800CA2E4->func_8006393C(2, 3, 1))
                        {
                            D_800CA2E4->func_80063A48(2, 0);
                        }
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
            if (GetLevel() >= 2)
            {
                Order(4);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->unk76 == 1)
            {
                if (D_800CA2E4->func_8006393C(5, 1, 1))
                {
                    D_800CA2E4->func_80063A48(5, 0);
                    if (GetLevel() < 2)
                    {
                        D_800CA2E4->func_8005A920(0, 23, -800, 60, 90);
                        D_800CA2E4->func_80066BD0(4, -1);
                    }
                }
            }
            Order(6);
        }
    }

    SetStep(6);
    if (IsStep())
    {
        if (IsStepStart())
        {
            Vec3 pos;

            Order(7);
            Order(8);
            if (GetLevel() >= 2)
            {
                Order(9);
            }
            if (GetLevel() >= 2)
            {
                PLACE_LAMP(-1157, -500, -4921, 0x400)
                PLACE_LAMP(-1173, -500, -3057, 0x400)
                PLACE_LAMP(-1174, -500, -1651, 0x400)
            }
        }
    }
}
