#include "gl_28/test.h"

static s32 D_800E5200; /* news: step */
static s32 D_800E5204; /* news: frame */
static s32 D_800E5208; /* news: length of the cut */
static s32 D_800E520C; /* news: frame of the cut */
static s8 D_800E5210;  /* news: cut */
static s16 D_800E5212; /* news: frames after the end */
static const char** D_800E5214;
static s32 D_800E5218; /* test: movie */
static s32 D_800E521C; /* test: XA */
static s32 D_800E5220; /* test: music */
static s32 D_800E5224; /* test: menu line */
static s32 D_800E5228; /* test: mute */
static s32 D_800E522C; /* test: step */

CameraCut D_800E5168[] = {
    { 0, 0, 0, 0x78, 0 },
    { 1, 0, 0, 0x2D0, 0 },
    { 2, 0, 0, 0x168, 0 },
    { 3, 0, 0, 0x4B0, 0 },
    { -1, 0, 0, 0, 0 },
};

const char* D_800E5190[] = { "Movie Test", " XA   Test", " BGM  Test", NULL };

inline s32 IsXaStopped(PadManager* pad) { return (pad->pads[0].trigger & 0x40) || D_800CA2E4->func_80063D14() == 1; }

/* Starts the next cut of the camera */
inline void NextCut()
{
    CameraCut* cuts = D_800E5168;
    CameraCut* cut = &cuts[D_800E5210];
    if (cut->path != -1)
    {
        s32 unk01 = cut->unk01;
        s32 start = cut->start;
        s32 end = cut->end;
        s32 length = cut->length;
        const s16* path = D_800E4330[cut->path];
        D_800CA2E4->func_80066DA0(path, length, start, end, unk01, 0);
        D_800CA2E4->func_80066BD0(0x22, 0x240);
        D_800E5208 = start + length + end;
        D_800E520C = 0;
        D_800E5210++;
    }
}

extern "C"
{

s32 func_800E27EC(void)
{
    s32 result = -1;
    PadManager* pad = D_800C7634;

    if (D_800CA2E4->event == 100)
    {
        if (D_800CA2E4->func_80064424() == 7)
        {
            s32 area;

            D_800CA2E4->func_8006B218(0x42, 0x3E, -1, -1);
            D_800CA2E4->func_8006B230(-1, -1, -1, -1);
            switch (D_800CA2E4->func_8006ADEC())
            {
            case 1:
            case 2:
                area = 13;
                D_800CA2E4->func_800675E8(0x1D);
                break;
            case 3:
            case 4:
                area = 13;
                D_800CA2E4->func_800675E8(0x1E);
                break;
            case 5:
                area = 5;
                D_800CA2E4->func_800675E8(0x10);
                break;
            case 0:
            default:
                area = 12;
                D_800CA2E4->func_800675E8(0x1B);
                break;
            }
            D_800CA2E4->func_8006B27C(area);
            D_800CA2E4->func_8006B274(0);
            D_800CA2E4->func_8006B23C(-1, -1, -1, -1, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B218(-1, -1, -1, -1);
            D_800CA2E4->func_8006B230(-1, -1, -1, -1);
            D_800CA2E4->func_8006B27C(-1);
            D_800CA2E4->func_8006B274(0);
            D_800CA2E4->func_8006B23C(-1, -1, -1, -1, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(7);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800CA2E4->unk17C = 0x22000004;
            D_800CA2E4->unk180 = 0x22000044;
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
            s32 area = 12;
            if (D_800CA2E4->func_8006ADEC() == 5)
            {
                area = 5;
            }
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
    }

    SetStep(7);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800CA2E4->func_80065F18(0xFFF11F00, 0, 0);
        }
    }

    SetStep(7);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800CA2E4->func_80065CD4(0, 0, 0);
        }
    }
    func_800E3A90();

    SetStep(7);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800E5200 = 0;
            D_800E5204 = 0;
            D_800E5210 = 0;
            D_800E5208 = 0;
            D_800E520C = 0;
            D_800E5212 = 0;
        }
        if (IsStepMain())
        {
            switch (D_800E5200)
            {
            case 0:
                if (D_800E5204 == 0)
                {
                    WorldTimer* world = (WorldTimer*)D_800C8004;
                    world->Fade(255, 0, 30, 0);

                    s32 track;
                    switch (D_800CA2E4->func_8006ADEC())
                    {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 6:
                        track = 5;
                        break;
                    case 5:
                    default:
                        track = 3;
                        break;
                    }
                    D_800CA2E4->func_80063D84(track, 0);
                }
                if (D_800E5204 == 0x78)
                {
                    switch (D_800CA2E4->func_8006ADEC())
                    {
                    case 0:
                    case 6:
                        D_800E5214 = D_800E46E0;
                        break;
                    case 1:
                    case 2:
                        D_800E5214 = D_800E4A2C;
                        break;
                    case 3:
                    case 4:
                        D_800E5214 = D_800E4D78;
                        break;
                    case 5:
                        D_800E5214 = D_800E50A0;
                        break;
                    }
                    D_800CA2E4->func_800659EC(D_800E5214, 0x870);
                }
                if (D_800E520C++ >= D_800E5208)
                {
                    NextCut();
                }
                if (pad->pads[0].trigger & 0x800)
                {
                    if (D_800E5204 > 0 && D_800E5204 < 0x8E8)
                    {
                        D_800E5204 = 0x8E8;
                    }
                }
                if (D_800E5204 == 0x8E8)
                {
                    WorldTimer* world = (WorldTimer*)D_800C8004;
                    world->Fade(0, 255, 0x78, -1);
                }
                if (D_800E5204 == 0x942)
                {
                    D_800CA2E4->func_80063D4C(0);
                }
                if (D_800E5204 >= 0x960)
                {
                    D_800E5200++;
                }
                D_800E5204++;
                break;
            case 1:
                if (func_8003AD88() == 0)
                {
                    if (D_800E5212++ > 60)
                    {
                        switch (D_800CA2E4->func_8006ADEC())
                        {
                        case 0:
                        case 6:
                            D_800CA2E4->func_80065334(15, 0);
                            break;
                        }
                        D_800CA2E4->func_800643F4(0x46);
                        D_800CA2E4->unk30 = 2;
                    }
                }
                break;
            }
        }
    }

    SetStep(0);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800E522C = 0;
            D_800E5218 = 0;
            D_800E521C = 0;
            D_800E5220 = 0;
            D_800E5228 = 0;
            D_800E5224 = 0;
            D_800CA2E4->func_800670CC(0x14);
        }
        if (IsStepMain())
        {
            PRINT((0x8000, "\n"));
            PRINTC((0x8000, 0xFF, "-------------------\n"));
            PRINT((0x8000, "\n"));
            switch (D_800E522C)
            {
            case 0:
                if (pad->pads[0].trigger & 0x1000)
                {
                    if (--D_800E5224 < 0)
                    {
                        D_800E5224 = 2;
                    }
                }
                if (pad->pads[0].trigger & 0x4000)
                {
                    if (++D_800E5224 >= 3)
                    {
                        D_800E5224 = 0;
                    }
                }
                if (pad->pads[0].trigger & 0x80)
                {
                    switch (D_800E5224)
                    {
                    case 0:
                        D_800E522C = 10;
                        break;
                    case 1:
                        D_800E522C = 20;
                        break;
                    case 2:
                        D_800E522C = 30;
                        break;
                    }
                }
                PRINT((0x8000, "MODE = %s\n", D_800E5190[D_800E5224]));
                break;
            case 10:
                if (pad->pads[0].trigger & 0x1000)
                {
                    if (--D_800E5218 < 0)
                    {
                        D_800E5218 = 75;
                    }
                }
                if (pad->pads[0].trigger & 0x4000)
                {
                    if (++D_800E5218 >= 76)
                    {
                        D_800E5218 = 0;
                    }
                }
                if (pad->pads[0].trigger & 0x80)
                {
                    D_800E522C++;
                }
                if (pad->pads[0].trigger & 0x40)
                {
                    D_800E522C = 0;
                }
                PRINT((0x8000, "MOV NO = %d\n", D_800E5218));
                break;
            case 11:
                D_800CA2E4->func_80065334(D_800E5218, 0x2E);
                D_800E522C = 10;
                break;
            case 20:
                if (pad->pads[0].trigger & 0x1000)
                {
                    if (--D_800E521C < 0)
                    {
                        D_800E521C = 7;
                    }
                }
                if (pad->pads[0].trigger & 0x4000)
                {
                    if (++D_800E521C >= 8)
                    {
                        D_800E521C = 0;
                    }
                }
                if (pad->pads[0].trigger & 0x80)
                {
                    D_800E522C++;
                }
                if (pad->pads[0].trigger & 0x40)
                {
                    D_800E522C = 0;
                }
                PRINT((0x8000, "XA NO = %d\n", D_800E521C));
                break;
            case 21:
                D_800CA2E4->func_80063D84(D_800E521C, 0);
                D_800E522C++;
                /* fallthrough */
            case 22:
                PRINT((0x8000, "XA NO = %d\n", D_800E521C));
                PRINT((0x8000, "NOW PLAYING ***\n"));
                if (IsXaStopped(pad))
                {
                    D_800CA2E4->func_80063D4C(0);
                    D_800E522C = 20;
                }
                break;
            case 30:
                D_800CA2E4->func_8006A574();
                D_800E522C++;
                /* fallthrough */
            case 31:
                if (pad->pads[0].trigger & 0x1000)
                {
                    if (--D_800E5220 < 0)
                    {
                        D_800E5220 = 5;
                    }
                }
                if (pad->pads[0].trigger & 0x4000)
                {
                    if (++D_800E5220 >= 6)
                    {
                        D_800E5220 = 0;
                    }
                }
                if (pad->pads[0].trigger & 0x8000)
                {
                    D_800E5228 = 0;
                }
                if (pad->pads[0].trigger & 0x2000)
                {
                    D_800E5228 = 1;
                }
                if (pad->pads[0].trigger & 0x80)
                {
                    D_800E522C++;
                }
                if (pad->pads[0].trigger & 0x40)
                {
                    D_800CA2E4->func_8006A168(-1, 0);
                    D_800CA2E4->func_8006A5A0();
                    D_800E522C = 0;
                }
                if (D_800E5228 == 1)
                {
                    D_800CA2E4->func_80069BB4();
                }
                PRINT((0x8000, "BGM NO   = %d\n", D_800E5220));
                PRINT((0x8000, "BGM MUTE = %d\n", D_800E5228));
                break;
            case 32:
                D_800CA2E4->func_8006A168(D_800E5220, 3);
                D_800E522C = 31;
                break;
            }
        }
        PRINT((0x8000, "\n"));
        PRINTC((0x8000, 0xFF, "-------------------\n"));
        PRINT((0x8000, "\n"));
    }
    return result;
}

void func_800E3A90(void)
{
}

} // extern "C"
