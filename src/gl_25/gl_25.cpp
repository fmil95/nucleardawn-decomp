#include "gl_25/gl_25.h"

s32 D_800E5620 = 0; /* music was playing */

extern "C"
{

s32 func_800E44D8(void)
{
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        D_800CA2E4->func_8006B218(0x42, 0x3E, -1, -1);
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(D_800CA2E4->func_8006AD3C());
        D_800CA2E4->func_8006B274(0);
        D_800CA2E4->func_8006B23C(0x1F, 0x21, 0x27, 0x28, 0x2A, -1, -1, -1);
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800E5620 = D_800CA2E4->func_8006C398();
        D_800CA2E4->func_8006A5A0();
        D_800CA2E4->unk17C = 0x1F000004;
        D_800CA2E4->unk180 = 0x1F000084;
        D_800CA2E4->func_80067208(0x1000000, 0);
        D_800CA2E4->func_80067208(0x1000001, 1);
        D_800CA2E4->func_80067208(0x1000002, 2);
        D_800CA2E4->func_80067208(0x1000003, 3);
        D_800CA2E4->func_80067208(0x1000004, 4);
        D_800CA2E4->func_80067208(0x1000005, 5);
        D_800CA2E4->func_80067208(0x1000006, 6);
        D_800CA2E4->func_80067208(-1, 7);
        D_800CA2E4->func_80067208(0x1000008, 8);
        D_800CA2E4->func_80067208(0x1000009, 9);
        D_800CA2E4->func_80067208(0x100000a, 10);
        D_800CA2E4->func_80067208(0x100000b, 11);
        D_800CA2E4->func_80067208(0x100000c, 12);
        D_800CA2E4->func_80067208(0x100000d, 13);
        D_800CA2E4->func_80067208(0x100000e, 14);
        D_800CA2E4->func_80067208(0x100000f, 15);
        D_800CA2E4->func_800670CC(0x14);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(0, 0, 0);
        s32 area = D_800CA2E4->func_8006AD3C();
        func_800DFBF4();
        D_800CA2E4->func_8006647C(area);
        D_800CA2E4->func_8006473C(12, 1, 11, 0x2B);
        D_800CA2E4->func_8006473C(11, 1, 10, 0x2B);
        D_800CA2E4->func_8006473C(10, 1, 9, 0x2B);
        D_800CA2E4->func_8006473C(9, 1, 8, 0x13);
        D_800CA2E4->func_8006473C(6, 1, 5, 0x2B);
        D_800CA2E4->func_8006473C(5, 1, 4, 0x2B);
        D_800CA2E4->func_8006473C(4, 1, 3, 0x2B);
        D_800CA2E4->func_8006473C(3, 1, 2, 0x2B);
        D_800CA2E4->func_8006473C(2, 1, 1, 0x2B);
        D_800CA2E4->func_8006473C(1, 1, 0, 0x11);
    }
    if (IsEnd())
    {
        if (D_800E5620 != 0)
        {
            D_800CA2E4->func_8006A574();
        }
        else
        {
            D_800CA2E4->func_8006A5A0();
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065CD4(0, 0, 0);
    }
    func_800E4950();
    func_800DEC24();
    func_800DF910();
    return result;
}

/* An order can be given: gives it */
inline void Order(s32 n, s32 order)
{
    if (D_800CA2E4->func_8006393C(n, 1, 1))
    {
        D_800CA2E4->func_80063A48(n, order);
    }
}

inline s32 IsNoise() { return IsAction(12) || IsAction(13) || IsAction(14); }
inline s32 IsFirstLost() { return D_800CA2E4->func_800638D4(2) > 0 || D_800CA2E4->func_800638D4(3) > 0; }
inline s32 IsSecondLost() { return D_800CA2E4->func_80064A50() >= 2 && D_800CA2E4->func_800638D4(4) > 0; }

void func_800E4950(void)
{
    SetStep(4);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_80063C58() == 8)
            {
                if (D_800CA2E4->func_80064A50() >= 2)
                {
                    Order(3, 10);
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_80063A78(9))
            {
                if (D_800CA2E4->func_80064A50() >= 2)
                {
                    Order(4, 10);
                }
                if (IsNoise())
                {
                    Order(3, 10);
                }
            }
            if (D_800CA2E4->func_80063A78(8))
            {
                if (IsFirstLost())
                {
                    if (D_800CA2E4->func_80064A50() >= 2)
                    {
                        Order(0, 9);
                    }
                }
                if (IsSecondLost())
                {
                    Order(1, 9);
                }
            }
        }
    }
}

} // extern "C"
