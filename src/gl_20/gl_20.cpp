#include "gl_20/gl_20.h"
#include <rand.h>
#include "gl_14/place.h"
#include "main/place_messages.h"
#include "gl_12/place.h"
#include "gl_09/message.h"
#include "gl_07/place.h"
#include "gl_16/place.h"
#include "gl_17/place.h"
#include "gl_18/place.h"

const char** D_800E0F58 = D_800E85DC;
const char** D_800E0F5C = D_8001B654;
const char** D_800E0F60 = D_8001B654;
const char** D_800E0F64 = D_800E12C4;
const char** D_800E0F68 = D_8001B654;
const char** D_800E0F6C = D_8001B66C;
const char** D_800E0F70 = D_800E8560;
const char** D_800E0F74 = D_8001B654;
const char** D_800E0F78 = D_800E4464;
const char** D_800E0F7C = D_8001B654;
const char** D_800E0F80 = D_800E4C40;
const char** D_800E0F84 = D_8001B6AC;
const char** D_800E0F88 = D_8001B654;
const char** D_800E0F8C = D_8001B6AC;
const char** D_800E0F90 = D_800DE04C;
const char** D_800E0F94 = D_8001B6F0;
const char** D_800E0F98 = D_8001B730;
const char** D_800E0F9C = D_8001B754;
const char** D_800E0FA0 = D_8001B754;
const char** D_800E0FA4 = D_8001B778;
const char** D_800E0FA8 = D_800E6B54;
void* D_800E0FAC = NULL;

/* Frames until the next noise */
static s32 D_800E0FB0 = 0;
static s32 D_800E0FB4 = 0;

inline s32 IsFlag(s32 no) { return D_800C5640->func_8001CD64(no); }
inline void SetFlag(s32 no, s32 n) { D_800C5640->func_8001CE18(no, n); }

inline s32 IsWatched()
{
    return (D_800CA2E4->func_800675A0() == 22 || D_800CA2E4->func_800675A0() == 14) && D_800CA2E4->func_800643C8() >= 50;
}

inline s32 IsGunnerReady()
{
    return D_800CA2E4->func_800643C8() != 37 && D_800CA2E4->func_800643C8() != 38 && D_800CA2E4->func_80063A78(18);
}

extern "C"
{

void func_800DEC24(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        SetFlag(0x668, 0);
        SetFlag(0x669, 0);
        SetFlag(0x66A, 0);
        SetFlag(0x66B, 0);
        D_800CA2E4->func_80065C70(0x67, 3, 0x6A7);
        D_800CA2E4->func_80065C70(0x68, 5, 0x6A8);
        D_800CA2E4->func_80065C70(0x69, 8, 0x6A9);
        D_800CA2E4->func_80065C70(0x6A, 10, 0x6AA);
    }
    if (IsStepMain())
    {
        s32 side; /* of the car on which the player stands at a door, -1: none */

        if (IsFlag(0x6A6) == 0)
        {
            SetFlag(0x6A7, 1);
            SetFlag(0x6A8, 1);
            SetFlag(0x6AA, 1);
            if (IsFlag(0x6A4) == 0)
            {
                D_800C5640->func_8001CE18(0x6A9, 0);
            }
            else
            {
                D_800C5640->func_8001CE18(0x6A9, 1);
            }
        }
        else
        {
            SetFlag(0x6A7, 0);
            SetFlag(0x6A8, 0);
            SetFlag(0x6AA, 0);
            SetFlag(0x6A9, 0);
        }

        if (D_800CA2E4->func_80063A78(10))
        {
            side = -1;
            if (D_800CA2E4->func_80064EF0(0, 10, 1))
            {
                side = 0;
            }
            else if (D_800CA2E4->func_80064EF0(2, 10, 1))
            {
                side = 2;
            }
            else if (D_800CA2E4->func_80064EF0(3, 10, 1))
            {
                side = 3;
            }
            if (side != -1)
            {
                    if (D_800CA2E4->func_80062204())
                    {
                        if (IsFlag(0x6A6) == 0)
                        {
                            SetFlag(0x66B, 1);
                            if (D_800CA2E4->func_800643C8() == 1)
                            {
                                D_800CA2E4->func_8006A5A0();
                                D_800CA2E4->func_8006A108(6, 0);
                                D_800CA2E4->func_800643F4(2);
                            }
                            D_800CA2E4->func_80064D8C(D_800E0F58);
                            D_800CA2E4->func_80064CD0(3, 1, 0, 5, side, 0x22, 10);
                        }
                        else
                        {
                            D_800CA2E4->func_800617B8(D_800E0F5C, -1);
                        }
                    }
            }
        }

        if (D_800CA2E4->func_80063A78(8))
        {
            side = -1;
            if (D_800CA2E4->func_80064EF0(1, 8, 1))
            {
                side = 1;
            }
            else if (D_800CA2E4->func_80064EF0(2, 8, 1))
            {
                side = 2;
            }
            else if (D_800CA2E4->func_80064EF0(3, 8, 1))
            {
                side = 3;
            }
            if (side != -1)
            {
                    if (D_800CA2E4->func_80062204())
                    {
                        if (IsFlag(0x6A6) == 0)
                        {
                            if (IsFlag(0x6A4) == 0)
                            {
                                D_800CA2E4->func_800617B8(D_800E0F60, -1);
                            }
                            else
                            {
                                SetFlag(0x66A, 1);
                                D_800CA2E4->func_80064D8C(D_800E0F64);
                                D_800CA2E4->func_80064CD0(0x16, 0, 0, 5, side, 0x22, 8);
                            }
                        }
                        else
                        {
                            D_800CA2E4->func_800617B8(D_800E0F68, -1);
                        }
                    }
                    else if (IsFlag(0x6A4) == 0)
                    {
                        D_800CA2E4->func_80067688(14, -1, -1, -1);
                        if (D_800CA2E4->func_80064AE0() == 14)
                        {
                            D_800CA2E4->func_80064050(0x203);
                            D_800CA2E4->func_80065AD4(D_800E0F6C, 60);
                            SetFlag(0x6A4, 1);
                        }
                    }
            }
        }

        if (D_800CA2E4->func_80063A78(5))
        {
            side = -1;
            if (D_800CA2E4->func_80064EF0(0, 5, 1))
            {
                side = 0;
            }
            else if (D_800CA2E4->func_80064EF0(2, 5, 1))
            {
                side = 2;
            }
            else if (D_800CA2E4->func_80064EF0(3, 5, 1))
            {
                side = 3;
            }
            if (side != -1)
            {
                    if (D_800CA2E4->func_80062204())
                    {
                        if (IsFlag(0x6A6) == 0)
                        {
                            SetFlag(0x669, 1);
                            D_800CA2E4->func_80064D8C(D_800E0F70);
                            D_800CA2E4->func_80064CD0(0xC, 2, 0, 5, side, 0x22, 5);
                        }
                        else
                        {
                            D_800CA2E4->func_800617B8(D_800E0F74, -1);
                        }
                    }
            }
        }

        if (D_800CA2E4->func_80063A78(3))
        {
            side = -1;
            if (D_800CA2E4->func_80064EF0(0, 3, 1))
            {
                side = 0;
            }
            else if (D_800CA2E4->func_80064EF0(2, 3, 1))
            {
                side = 2;
            }
            else if (D_800CA2E4->func_80064EF0(3, 3, 1))
            {
                side = 3;
            }
            if (side != -1)
            {
                    if (D_800CA2E4->func_80062204())
                    {
                        if (IsFlag(0x6A6) == 0)
                        {
                            SetFlag(0x668, 1);
                            D_800CA2E4->func_80064D8C(D_800E0F78);
                            D_800CA2E4->func_80064CD0(0x19, 3, 0, 5, side, 0x22, 3);
                        }
                        else
                        {
                            D_800CA2E4->func_800617B8(D_800E0F7C, -1);
                        }
                    }
            }
        }

        if (D_800CA2E4->func_80063A78(13))
        {
            D_800CA2E4->func_80064F28(0, 13);
            if (D_800CA2E4->func_800650BC(0, 13, 1))
            {
                if (IsFlag(0x5E6) == 0)
                {
                    D_800CA2E4->func_80064D8C(D_800E0F80);
                    if (IsWatched())
                    {
                        D_800CA2E4->func_800675E8(23);
                    }
                    D_800CA2E4->func_80064CD0(2, 3, 0, 0, 0, 3, 13);
                }
                else
                {
                    D_800CA2E4->func_800617B8(D_800E0F84, -1);
                }
            }
        }
        if (D_800CA2E4->func_80063A78(13))
        {
            D_800CA2E4->func_80064F28(1, 13);
            if (D_800CA2E4->func_800650BC(1, 13, 1))
            {
                if (D_800CA2E4->func_80064424() == 0)
                {
                    if (IsFlag(0x5E6) == 0)
                    {
                        D_800CA2E4->func_800617B8(D_800E0F88, -1);
                    }
                    else
                    {
                        D_800CA2E4->func_800617B8(D_800E0F8C, -1);
                    }
                }
                else if (D_800CA2E4->func_800643C8() < 50)
                {
                    D_800CA2E4->func_80064D8C(D_800E0F90);
                    D_800CA2E4->func_80064CD0(0x2B, 0, 0, 0, 1, 3, 13);
                }
                else
                {
                    D_800CA2E4->func_800617B8(D_800E0F94, -1);
                }
            }
        }

        if (IsStepMain())
        {
            if (D_800CA2E4->func_80063A78(12))
            {
                if (D_800CA2E4->func_80064E08(2, 12) == 1)
                {
                    D_800CA2E4->func_800617B8(D_800E0F98, -1);
                }
            }
        }
        if (D_800CA2E4->func_80063A78(8))
        {
            if (D_800CA2E4->func_80064E08(0, 8) == 1)
            {
                D_800CA2E4->func_80065AD4(D_800E0F9C, 60);
            }
        }
        if (D_800CA2E4->func_80063A78(6))
        {
            if (D_800CA2E4->func_80064E08(0, 6) == 1)
            {
                D_800CA2E4->func_80065AD4(D_800E0FA0, 60);
            }
        }
        if (D_800CA2E4->func_80063A78(6))
        {
            if (D_800CA2E4->func_8006501C(0, 6))
            {
                D_800CA2E4->func_800617B8(D_800E0FA4, -1);
            }
        }
        if (IsGunnerReady())
        {
            D_800CA2E4->func_80064F28(1, 18);
            if (D_800CA2E4->func_80064F7C(1, 18, 1))
            {
                D_800CA2E4->func_80064D8C(D_800E0FA8);
                if (D_800CA2E4->func_800675A0() == 18)
                {
                    D_800CA2E4->func_800675E8(19);
                }
                else
                {
                    D_800CA2E4->func_800675E8(11);
                }
                D_800CA2E4->func_80064CD0(0x12, 2, 0, 5, 1, 0x22, 18);
            }
        }
    }

    if (IsStepStart())
    {
        D_800E0FB0 = 0;
        D_800E0FB4 = ((rand() & 0xF) + 4) * 30;
        if (D_800C8000->music != NULL && D_800C8000->music->no != 0x42)
        {
            D_800E0FB4 = -1;
        }
    }
    if (IsStepMain())
    {
        if (D_800E0FB4 >= 0)
        {
            if (++D_800E0FB0 >= D_800E0FB4)
            {
                if (rand() & 1)
                {
                    D_800CA2E4->func_80064050(0x1F6);
                }
                else
                {
                    D_800CA2E4->func_80064050(0x1F7);
                }
                D_800E0FB0 = 0;
                D_800E0FB4 = ((rand() & 0xF) + 4) * 30;
            }
        }
    }
}

} // extern "C"
