#include "gl_26/groups.h"

extern const s16 D_800E95B0[];
extern const s16 D_800E95DC[];

const s16* const D_800E95A8 = D_800E95B0;
const s16* const D_800E95AC = D_800E95DC;
const s16 D_800E95B0[] = { 4, 1, 2496, -1292, 1215, 0, 4196, -2932, -3820, 0, 1784, -3610, -7401, 0, -2110, -2624, -8545, 0, 51, -1822, 2341, 60 };
const s16 D_800E95DC[] = { 4, 2, 683, -302, -600, 0, 381, -782, -865, 0, 104, -1092, -880, 0, -335, -858, -689, 0, 0, -592, 0, 59, 0, -109, 27, 59 };

s32 D_800E9BE0 = 0; /* time until the next enemies come */

/* Sends group n to an area */
inline void Order(s32 n, s32 area)
{
    if (D_800CA2E4->func_8006393C(n, 1, 1))
    {
        D_800CA2E4->func_80063A48(n, area);
    }
}

inline s32 IsBeaten(s32 n) { return D_800CA2E4->func_800638D4(n) > 0; }

inline s32 AreBeaten(s32 a, s32 b, s32 c) { return IsBeaten(a) && IsBeaten(b) && IsBeaten(c); }

inline s32 IsNearHall()
{
    return D_800CA2E4->func_80063A78(8) || D_800CA2E4->func_80063A78(9) || D_800CA2E4->func_80063A78(10) ||
        D_800CA2E4->func_80063A78(11) || D_800CA2E4->func_80063A78(12);
}

void func_800E6FF8(void)
{
    SetStep(5);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800E9BE0 = 20;
            D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(2), 0);
        }
        if (IsStepMain())
        {
            if (!D_800CA2E4->func_80063A78(13))
            {
                if (IsNearHall())
                {
                    switch (GetLevel())
                    {
                    case 0:
                    case 1:
                        Order(1, 9);
                        Order(2, 9);
                        Order(3, 9);
                        if (AreBeaten(1, 2, 3))
                        {
                            D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(7), 1);
                        }
                        break;
                    case 2:
                    case 3:
                        Order(1, 9);
                        Order(2, 9);
                        Order(3, 9);
                        if (IsBeaten(1))
                        {
                            Order(4, 10);
                        }
                        if (IsBeaten(2))
                        {
                            Order(5, 10);
                        }
                        if (AreBeaten(3, 4, 5))
                        {
                            D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(7), 1);
                        }
                        break;
                    }
                }
            }
            else
            {
                if (IsAction(12) || IsAction(13) || IsAction(14))
                {
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(2), 1);
                }
                if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(2)))
                {
                    switch (D_800E9BE0)
                    {
                    case 20:
                        Order(6, 13);
                        break;
                    case 10:
                        Order(7, 13);
                        break;
                    case 1:
                        Order(8, 13);
                        break;
                    }
                    D_800E9BE0 -= D_800E9BE0 > 0;
                }
                if (!AreBeaten(6, 7, 8))
                {
                    D_800CA2E4->func_80069BB4();
                }
            }
        }
    }
}
