#include "gl_29/gl_29.h"

s32 D_800E9A00 = 0;
extern s32 D_800E9AC0; /* music was playing */
extern s32 D_800E9AC4; /* time until the next stage */

extern "C"
{

/* Script of the stage */
s32 func_800E25A4(void)
{
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        D_800CA2E4->func_8006B218(0x43, -1, -1, -1);
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(D_800CA2E4->func_8006AD3C());
        D_800CA2E4->func_8006B274(-1);
        D_800CA2E4->func_8006B23C(-1, -1, -1, -1, -1, -1, -1, -1);
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800E9AC0 = D_800CA2E4->func_8006C398();
        D_800CA2E4->func_8006413C(12);
        D_800CA2E4->func_80067208(-1, 0);
        D_800CA2E4->func_80067208(-1, 1);
        D_800CA2E4->func_80067208(-1, 2);
        D_800CA2E4->func_80067208(-1, 3);
        D_800CA2E4->func_80067208(-1, 4);
        D_800CA2E4->func_80067208(-1, 5);
        D_800CA2E4->func_80067208(-1, 6);
        D_800CA2E4->func_80067208(-1, 7);
        D_800CA2E4->func_80067208(-1, 8);
        D_800CA2E4->func_80067208(-1, 9);
        D_800CA2E4->func_80067208(-1, 10);
        D_800CA2E4->func_80067208(-1, 11);
        D_800CA2E4->func_80067208(-1, 12);
        D_800CA2E4->func_80067208(-1, 13);
        D_800CA2E4->func_80067208(-1, 14);
        D_800CA2E4->func_80067208(-1, 15);
        D_800CA2E4->func_8006647C(D_800CA2E4->func_8006AD3C());
        D_800CA2E4->func_800670CC(0x1F);
        D_800E9A00 = 0;
        D_800CA2E4->func_80065B9C(0);
    }
    if (IsEnd())
    {
        D_800CA2E4->func_8006413C(8);
        if (D_800E9AC0)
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
    SetStep(-1);
    if (IsStepStart())
    {
        D_800E9AC4 = 30;
    }
    if (IsStepMain())
    {
        if (D_800E9A00 == 1)
        {
            if (D_800E9AC4 == 30)
            {
                D_800CA2E4->func_8006A574();
            }
            if (--D_800E9AC4 == 0)
            {
                if (D_800C5640->func_8001CD34(0x32000002) >= 5)
                {
                    D_800CA2E4->func_800675E8(5);
                }
                else
                {
                    D_800CA2E4->func_800675E8(8);
                }
                D_800CA2E4->func_80064C1C(10, 1, 0);
            }
        }
    }
    return result;
}

} /* extern "C" */
