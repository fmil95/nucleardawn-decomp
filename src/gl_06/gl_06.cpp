#include "gl_06/gl_06.h"
#include "gl_05/place.h"
#include "gl_07/place.h"

MessageInfo D_800E0498[] = {
    { 0x100, D_800E00E4 },
    { 0x200, D_800E0108 },
    { 0xFF, NULL },
};

const char** D_800E04B0 = D_800DFEFC;
const char** D_800E04B4 = D_800E0168;
const char** D_800E04B8 = D_800E0168;
const char** D_800E04BC = D_800E01B8;

MessageInfo D_800E04C0[] = {
    { 0x400, D_800DFFDC },
    { 0x500, D_800E0004 },
    { 0x700, D_800E0024 },
    { 0x800, D_800E0044 },
    { 0x900, D_800E0070 },
    { 0xFF, NULL },
};

const char** D_800E04F0 = D_800DFED8;
const char** D_800E04F4 = D_800E008C;
const char** D_800E04F8 = D_800E3674;
const char** D_800E04FC = D_800E4438;
const char** D_800E0500 = D_800E0208;
const char** D_800E0504 = D_800E0208;
const char** D_800E0508 = D_800E00AC;
const char** D_800E050C = D_800E01DC;

inline s32 IsMissionDone() { return D_800CA2E4->func_800643C8() >= 42 && D_800CA2E4->func_8006ADEC() == 5; }
inline s32 IsBeforeCar4() { return D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(12)) == 0 && D_800CA2E4->func_800643C8() == 43; }
inline s32 IsFirstItem(s32 flag) { return D_800C5640->func_8001CD64(flag) == 0 && D_800C5640->func_8001CD64(D_800CA2E4->func_800647C4(0x50000C4, 6)) == 0; }
inline s32 IsKeyMissing() { return D_800CA2E4->func_800643C8() == 42 && D_800CA2E4->func_80064A68(0x23) < 0; }

extern "C"
{

Task* func_800DCB64(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag)
{
    Task* task = NULL;

    switch (kind)
    {
    case 0xFF130400:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF130401:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF130000:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF130001:
        task = func_800BDB74(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF130002:
        task = func_800BDB74(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF130003:
        task = func_800BDB74(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF131A00:
        task = func_800B7DB0(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF131A01:
        task = func_800B7DB0(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF131A02:
        task = func_800B7DB0(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF131100:
        task = func_800BC44C(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF131101:
        task = func_800BC44C(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF132F00:
        task = func_800B9628(10, b, a, 10, flag, parent, id);
        break;
    case 0xFF230000:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF230001:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF231A00:
        task = func_800B7DB0(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF231A01:
        task = func_800B7DB0(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF231A02:
        task = func_800B7DB0(5, b, a, 5, flag, parent, id);
        break;
    }
    return task;
}

/* Car 3, first part */
s32 func_800DCE64(void)
{
    static const ScriptArea areas[] = {
        { 1, 1, 1, 15, 0 },
        { 2, 2, 2, 12, 0 },
        { 3, 3, 3, 9, 0 },
        { 4, 4, 4, 6, 0 },
        { 6, 6, 6, 3, 0 },
        { 1, 1, 6, 18, 0 },
    };
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        if (D_800CA2E4->func_80064424() < 2)
        {
            D_800CA2E4->func_8006B218(0x12, 0x1C, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B218(0x12, 0x1C, 0x17, -1);
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            D_800CA2E4->func_8006B23C(-1, -1, -1, -1, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(1, 5, 6, 14, 24, 26, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x26000004;
        D_800CA2E4->unk180 = 0x25000004;
        D_800CA2E4->func_80067208(0x60000, 0);
        D_800CA2E4->func_80067208(0x12C0005, 1);
        D_800CA2E4->func_80067208(0x12C0005, 2);
        D_800CA2E4->func_80067208(0x12C0003, 3);
        D_800CA2E4->func_800664DC(0x60000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[1], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 0, 60, 18, 60);
        D_800CA2E4->func_80066FFC(&areas[3], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 26, 60, -1, 60);
        if (IsMissionDone())
        {
            D_800CA2E4->func_80066FFC(&areas[5], -1, 60, -1, 60);
        }
        else
        {
            D_800CA2E4->func_80066FFC(&areas[0], -1, 60, -1, 60);
        }
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }

    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(6)) == 0)
        {
            D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 1);
            D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(1), 1);
            D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(2), 0);
            D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(6), 1);
        }
        D_800CA2E4->func_80065F18(0xFF230000, 0, 0);
        D_800CA2E4->func_80065F18(0xFF230001, 0, 0);
        D_800CA2E4->func_80065F18(0xFF231A00, 0, D_800CA2E4->func_800647CC(0));
        D_800CA2E4->func_80065F18(0xFF231A01, 0, D_800CA2E4->func_800647CC(1));
        D_800CA2E4->func_80065F18(0xFF231A02, 0, D_800CA2E4->func_800647CC(2));
    }

    SetStep(-1);
    if (IsStepStart())
    {
        for (s32 i = 0; i < 6; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E0498);
    func_800DF0FC();

    SetStep(4);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 42)
            {
                if (IsAction(0))
                {
                    s32 file;

                    D_800CA2E4->func_8006A574();
                    switch (D_800CA2E4->func_8006ADEC())
                    {
                    case 3:
                    case 4:
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(3), 1);
                        file = 0x33;
                        D_800CA2E4->func_800643F4(43);
                        break;
                    case 5:
                        file = 0x34;
                        D_800CA2E4->func_800643F4(44);
                        func_800DEBA0(D_800CA2E4, 5);
                        break;
                    default:
                        file = 0x32;
                        D_800CA2E4->func_800643F4(43);
                        break;
                    }
                    D_800CA2E4->func_80061954(file, 12, 0);
                    D_800CA2E4->func_80062E08(0, 0, 0x800);
                    func_8008C618(0x23);
                    if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(3)) == 1)
                    {
                        D_800CA2E4->func_800653E8(0x16, 1, 1);
                    }
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(5)) == 0)
            {
                if (D_800CA2E4->func_800643C8() == 43)
                {
                    switch (D_800CA2E4->func_8006ADEC())
                    {
                    case 0:
                    case 1:
                    case 2:
                        D_800CA2E4->func_8005FAD0(1, 90);
                        D_800CA2E4->func_80063B0C(90, 0, 3);
                        D_800CA2E4->func_80066ADC(60, 90);
                        D_800CA2E4->func_80066BD0(2, -1);
                        D_800CA2E4->func_8006622C(2, NULL, 0, D_800CA2E4->func_800647E4(0x1F), 0);
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 1);
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(1), 0);
                        break;
                    case 3:
                    case 4:
                        D_800CA2E4->func_8006622C(3, D_800E04B0, 0, D_800CA2E4->func_800647E4(0x1F), 0);
                        break;
                    case 5:
                        break;
                    }
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(5), 1);
                }
            }
        }
    }

    D_800CA2E4->step = -1;
    s32 itemFlag = D_800CA2E4->func_800647CC(10);
    Vec3 pos = { -760, 0, 720 };
    if (IsStepStart())
    {
        if (D_800C5640->func_8001CD64(itemFlag) == 0)
        {
            s32 type;

            switch (D_800CA2E4->func_8006ADEC())
            {
            case 0:
            case 1:
            case 2:
                type = 0x73;
                break;
            case 3:
                type = 0x6A;
                break;
            case 4:
                type = 0x6B;
                break;
            case 5:
                type = 0x6C;
                break;
            }
            PlaceItem(type, 1, pos.x, pos.y, pos.z, 0, itemFlag, 0);
        }
    }
    if (IsStepStart())
    {
        if (D_800C5640->func_8001CB9C(0x698, 11) == 0)
        {
            s32 bodyFlag = D_800CA2E4->func_800647CC(9);

            pos.Set(-490, -4, 2170);
            SVec rot;
            rot.vx = 0;
            rot.vy = -990;
            rot.vz = 0;
            if (D_800C5640->func_8001CB9C(0x698, 0) == 0)
            {
                if (D_800C5640->func_8001CD64(bodyFlag) == 0)
                {
                    D_800CA2E4->func_800660DC(0x43, 1, &pos, &rot, 0, bodyFlag, 0);
                }
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 1)
        {
            if (D_800CA2E4->func_80063A78(1))
            {
                if (D_800CA2E4->func_800650BC(0, 1, 1))
                {
                    D_800CA2E4->func_80064D8C(D_800E04B4);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 0);
                    D_800CA2E4->func_80064CD0(0x26, 0, 1, 9, 0, 3, 1);
                }
            }
        }
        if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(1)) == 1)
        {
            if (D_800CA2E4->func_80063A78(2))
            {
                if (D_800CA2E4->func_800650BC(0, 2, 1))
                {
                    D_800CA2E4->func_80064D8C(D_800E04B8);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(1), 0);
                    D_800CA2E4->func_80064CD0(0x26, 0, 2, 9, 0, 3, 2);
                }
            }
        }
        if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(2)) == 1)
        {
            if (D_800CA2E4->func_80063A78(3))
            {
                if (D_800CA2E4->func_800650BC(0, 3, 1))
                {
                    D_800CA2E4->func_80064D8C(D_800E04BC);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(2), 0);
                    D_800CA2E4->func_80064CD0(0x26, 0, 3, 9, 0, 3, 3);
                }
            }
        }
    }
    return result;
}

/* Car 3, second part */
s32 func_800DDB34(void)
{
    static const ScriptArea areas[] = {
        { 0, 0, 0, 29, 0 },
        { 1, 1, 1, 26, 0 },
        { 3, 3, 3, 23, 0 },
        { 4, 4, 4, 20, 0 },
        { 5, 5, 5, 17, 0 },
        { 7, 7, 7, 14, 0 },
        { 8, 8, 8, 11, 0 },
        { 9, 9, 9, 8, 0 },
    };
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        if (D_800CA2E4->func_80064424() < 3)
        {
            D_800CA2E4->func_8006B218(0x12, 0x1D, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B218(0x12, 0x1D, 0x17, -1);
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            D_800CA2E4->func_8006B23C(-1, -1, -1, -1, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(5, 14, 24, 26, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x26000004;
        D_800CA2E4->unk180 = 0x26000084;
        D_800CA2E4->func_80067208(0x70000, 0);
        D_800CA2E4->func_80067208(0x12C0005, 1);
        D_800CA2E4->func_80067208(0x12C0005, 2);
        D_800CA2E4->func_80067208(0x12C0003, 3);
        D_800CA2E4->func_800664DC(0x70000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 8, 60, 15, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 15, 60, 30, 60);
        D_800CA2E4->func_80066FFC(&areas[3], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 28, 60, 41, 60);
        D_800CA2E4->func_80066FFC(&areas[5], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[6], 31, 60, 52, 60);
        D_800CA2E4->func_80066FFC(&areas[7], -1, 60, -1, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    if (IsStepMain())
    {
    }

    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647C4(0x25000004, 6)) == 0)
        {
            D_800C5640->func_8001CE18(D_800CA2E4->func_800647C4(0x25000004, 0), 1);
            D_800C5640->func_8001CE18(D_800CA2E4->func_800647C4(0x25000004, 1), 1);
            D_800C5640->func_8001CE18(D_800CA2E4->func_800647C4(0x25000004, 2), 0);
            D_800C5640->func_8001CE18(D_800CA2E4->func_800647C4(0x25000004, 6), 1);
        }
        D_800CA2E4->func_80065F18(0xFF130400, 0, D_800CA2E4->func_800647CC(4));
        D_800CA2E4->func_80065F18(0xFF130401, 0, 0);
        for (s32 i = 0; i < 4; i++)
        {
            D_800CA2E4->func_80065F18(0xFF130000 + i, 0, 0);
        }
        D_800CA2E4->func_80065F18(0xFF131A00, 0, D_800CA2E4->func_800647C4(0x25000004, 0));
        D_800CA2E4->func_80065F18(0xFF131A01, 0, D_800CA2E4->func_800647C4(0x25000004, 1));
        D_800CA2E4->func_80065F18(0xFF131A02, 0, D_800CA2E4->func_800647C4(0x25000004, 2));
        D_800CA2E4->func_80065F18(0xFF131100, 0, D_800CA2E4->func_800647CC(7));
        D_800CA2E4->func_80065F18(0xFF131101, 0, D_800CA2E4->func_800647CC(8));
        D_800CA2E4->func_80065F18(0xFF132F00, 0, 0);
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065C70(0x71, 0, D_800CA2E4->func_800647CC(4));
        for (s32 i = 0; i < 6; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E04C0);
    func_800DEBA8();

    SetStep(4);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (IsBeforeCar4())
            {
                if (IsAction(0x2D))
                {
                    D_800CA2E4->func_800673E8(-1);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(12), 1);
                }
            }
        }
        if (IsStepStart())
        {
        }
        if (IsStepStart())
        {
            if (D_800CA2E4->func_800643C8() == 43)
            {
                if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647C4(0x1A000084, 6)) == 0)
                {
                    switch (D_800CA2E4->func_8006ADEC())
                    {
                    case 0:
                    case 1:
                    case 2:
                        D_800CA2E4->func_8006622C(0, D_800E04F0, 0, 0, 0);
                        break;
                    }
                }
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F7C(10, 0, 1))
        {
            D_800CA2E4->func_80065280(7);
        }
    }

    D_800CA2E4->step = -1;
    {
        s32 flag = D_800CA2E4->func_800647CC(11);
        Vec3 pos = { -436, -332, 1680 };
        if (D_800C5640->func_8001CB9C(0x698, 11) == 0)
        {
            if (IsStepStart())
            {
                if (D_800C5640->func_8001CD64(flag) == 0)
                {
                    PlaceItem(0x10, 1, pos.x, pos.y, pos.z, 0, flag, 4);
                }
            }
            if (IsStepMain())
            {
                if (D_800C5640->func_8001CD64(flag) == 0)
                {
                    if (D_800CA2E4->func_8006515C(6, 0))
                    {
                        if (D_800CA2E4->func_800653E8(0x10, 1, 0))
                        {
                            D_800C5640->func_8001CE18(flag, 1);
                        }
                    }
                }
            }
        }
    }

    {
        s32 flag = D_800CA2E4->func_800647CC(9);
        Vec3 pos = { -200, 0, 6320 };
        if (IsStepStart())
        {
            if (IsFirstItem(flag))
            {
                PlaceItem(0x72, 1, pos.x, pos.y, pos.z, 0, flag, 0);
            }
        }
    }

    {
        s32 flag = D_800CA2E4->func_800647CC(5);
        Vec3 pos = { -492, -340, 3016 };
        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PlaceItem(0x61, 1, pos.x, pos.y, pos.z, 0, flag, 4);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(11, 0))
                {
                    if (D_800CA2E4->func_800653E8(0x61, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(D_800CA2E4->func_800647CC(4)))
        {
            if (D_800CA2E4->func_8006515C(3, 0))
            {
                D_800CA2E4->func_80064050(0xC0);
                D_800CA2E4->func_800617B8(D_800E04F4, -1);
            }
        }
    }
    s32 flag = D_800CA2E4->func_800647CC(4);
    if (IsStepMain())
    {
        func_8009E758(8, 2, flag);
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F28(0, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E04F8);
            D_800CA2E4->func_80064CD0(0x28, 2, 0, 0, 0, 3, 0);
        }
        if (D_800CA2E4->func_80064F28(1, 0))
        {
            D_800CA2E4->func_80064D8C(D_800E04FC);
            D_800CA2E4->func_80064CD0(0x1A, 0, 0, 0, 1, 3, 0);
        }
        if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647C4(0x25000004, 0)) == 0)
        {
            if (D_800CA2E4->func_80063A78(1))
            {
                if (D_800CA2E4->func_800650BC(0, 1, 1))
                {
                    D_800CA2E4->func_80064D8C(D_800E0500);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647C4(0x25000004, 0), 1);
                    D_800CA2E4->func_80064CD0(0x25, 0, 1, 9, 0, 3, 1);
                }
            }
        }
        if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647C4(0x25000004, 1)) == 0)
        {
            if (D_800CA2E4->func_80063A78(2))
            {
                if (D_800CA2E4->func_800650BC(0, 2, 1))
                {
                    D_800CA2E4->func_80064D8C(D_800E0504);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647C4(0x25000004, 1), 1);
                    D_800CA2E4->func_80064CD0(0x25, 0, 2, 9, 0, 3, 2);
                }
            }
        }
        if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647C4(0x25000004, 2)) == 0)
        {
            if (D_800CA2E4->func_80063A78(3))
            {
                if (D_800CA2E4->func_800650BC(0, 3, 1))
                {
                    if (IsKeyMissing())
                    {
                        D_800CA2E4->func_800617B8(D_800E0508, -1);
                    }
                    else
                    {
                        D_800CA2E4->func_80064D8C(D_800E050C);
                        D_800CA2E4->func_8006A5A0();
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647C4(0x25000004, 2), 1);
                        D_800CA2E4->func_80064CD0(0x25, 0, 3, 9, 0, 3, 3);
                    }
                }
            }
        }
    }
    return result;
}

void func_800DEBA0(Scenario* scenario, s16 n)
{
    scenario->unk10 = n;
}

} // extern "C"
