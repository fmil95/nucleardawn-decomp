#include "gl_20/stage.h"


inline s32 GetCamera() { return D_800CA2E4->unk4C; }

inline s32 IsInside()
{
    return GetCamera() != 32 && GetCamera() != 33 && GetCamera() != 35 && GetCamera() != 34 && GetCamera() != 31 &&
           D_800CC5FC->turnTime == 0;
}

inline s32 IsAtRear(Vec3* pos) { return pos->y >= -255 && pos->z >= 0xA61; }

inline s32 IsRoom(s32 first, s32 last)
{
    return D_800CA2E4->func_80064424() == 1 && D_800CA2E4->func_800643C8() >= first && D_800CA2E4->func_800643C8() < last;
}

extern "C"
{

void func_800DF910(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        const s16* path;
        s32 time;
        s32 out;
        s32 in;
        s32 place = D_800CA2E4->func_80063C58();

        path = NULL;
        out = 0;
        in = 0;
        switch (place)
        {
        case 0:
            path = D_8001B7B0;
            time = 120;
            out = 30;
            in = 30;
            break;
        case 3:
            path = D_8001B790;
            time = 150;
            break;
        case 5:
            path = D_8001B78C;
            time = 150;
            break;
        case 8:
            path = D_8001B788;
            time = 150;
            break;
        case 10:
            path = D_8001B784;
            time = 150;
            break;
        case 11:
            path = D_8001B780;
            time = 150;
            break;
        }
        if (path != NULL)
        {
            s32 total = time + out + in;

            D_800CA2E4->func_80063B0C(total, 0, 3);
            D_800CA2E4->func_8005FAD0(1, total);
            D_800CA2E4->func_80066DA0(path, time, out, in, place, 0);
            D_800CA2E4->func_80066BD0(0x22, -1);
        }
    }
    if (IsStepMain())
    {
        u32 sector = D_800CA2E4->func_80066840();

        if (IsInside())
        {
            if (D_800CA2E4->func_80063A78(0))
            {
                if (IsAtRear(&D_800CA2E4->unk260->pos))
                {
                    D_800CA2E4->func_80066CC4(16, -1);
                }
                else
                {
                    D_800CA2E4->func_80066CC4(20, -1);
                }
            }
            else if (D_800CA2E4->func_80063A78(13))
            {
                if (sector < 6 || sector == 45)
                {
                    D_800CA2E4->func_80066CC4(8, -1);
                }
                else if ((sector >= 39 && sector < 45) || sector == 46)
                {
                    D_800CA2E4->func_80066CC4(10, -1);
                }
                else
                {
                    D_800CA2E4->func_80066CC4(20, -1);
                }
            }
            else
            {
                D_800CA2E4->func_80066CC4(20, -1);
            }
        }
    }
}

/* Lamps of the car */
void func_800DFBF4(void)
{
    if (IsStepStart())
    {
        s32 off = !IsRoom(13, 16);
        s32 on;
        s8 state;

        if (D_800CA2E4->func_80063C58() == 13)
        {
            off = 0;
            on = 1;
        }
        else
        {
            on = 0;
        }
        if (D_800CA2E4->func_800643C8() >= 59)
        {
            if (D_800CA2E4->func_8006ADEC() != 5)
            {
                if (D_800C5640->func_8001CB9C(0x698, 6))
                {
                    state = 1;
                    off = 0;
                    on = 0;
                }
                else
                {
                    state = 0;
                }
                if (D_800CA2E4->func_800643C8() >= 69)
                {
                    if (D_800CA2E4->func_8006ADEC() == 0)
                    {
                        state += 2;
                    }
                    else
                    {
                        state = 2;
                    }
                    off = 0;
                    on = 0;
                }
            }
            else if (D_800CA2E4->func_800643C8() >= 69)
            {
                state = 2;
                off = 0;
                on = 0;
            }
            else
            {
                state = 0;
            }
        }
        else
        {
            state = 0;
        }
        D_800C5640->func_8001CE18(0x851, off);
        D_800C5640->func_8001CE18(0x850, on);
        D_800C5640->func_8001CE18(0x6AC, state);
    }
}

} // extern "C"
