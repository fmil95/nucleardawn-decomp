#include "gl_10/gl_10.h"
#include "gl_09/message.h"
#include "gl_11/place.h"

/* ---- texts of the two floors ---- */

MessageInfo D_800DE3A0[] = {
    { 0x500, D_800DDFF0 },
    { 0x300, D_800DE034 },
    { 0x200, D_800DE078 },
    { 0x400, D_800DE0BC },
    { 0x100, D_800DE0F8 },
    { 0xFF, NULL },
};

const char** D_800DE3D0 = D_800DE120;

MessageInfo D_800DE3D4[] = {
    { 0x400, D_800DDE68 },
    { 0x500, D_800DDEB0 },
    { 0x600, D_800DDEDC },
    { 0x700, D_800DDF08 },
    { 0x800, D_800DDF44 },
    { 0x300, D_800DDFA4 },
    { 0xFF, NULL },
};

const char** D_800DE40C = D_800E84EC;
const char** D_800DE410 = D_800E5468;
const char** D_800DE414 = D_800DE16C;

/* Frames until the train shakes again */
static s16 D_800DE480;
static s16 D_800DE482;

/* ---- script ---- */

inline s32 IsHatchLever() { return D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(4)) == 0 && IsAction(0x13); }

extern "C"
{

Task* func_800DBBD0(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag)
{
    Task* task = NULL;

    switch (kind)
    {
    case 0xFF170000:
        task = func_800BDB74(2, b, a, 2, flag, parent, id);
        break;
    case 0xFF170001:
        task = func_800BDB74(3, b, a, 3, flag, parent, id);
        break;
    case 0xFF170002:
        task = func_800BDB74(4, b, a, 4, flag, parent, id);
        break;
    case 0xFF170003:
        task = func_800BDB74(5, b, a, 5, flag, parent, id);
        break;
    case 0xFF170400:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF170401:
        task = func_800BDB74(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF271600:
        task = func_800B656C(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF271601:
        task = func_800B656C(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF271700:
        task = func_800B6D58(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF271701:
        task = func_800B6D58(1, b, a, 1, flag, parent, id);
        break;
    }
    return task;
}

/* 2nd floor */
s32 func_800DBDE8(void)
{
    static const ScriptArea areas[2] = {
        { 0, 0, 0, 6, 0 },
        { 1, 1, 1, 3, 0 },
    };
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        D_800CA2E4->func_8006B218(0x12, 0x24, 0x3C, -1);
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424())
        {
            D_800CA2E4->func_8006B23C(-1, -1, -1, -1, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(-1, -1, -1, -1, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x15000004;
        D_800CA2E4->unk180 = 0x14000004;
        D_800CA2E4->func_80067208(0xE0000, 0);
        D_800CA2E4->func_800664DC(0xE0000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 8, 60, 3, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 0, 60, 6, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800C5640->func_8001CC90(D_800CA2E4->func_800647CC(0), 0);
        D_800CA2E4->func_80065F18(0xFF271600, 0, D_800CA2E4->func_800647CC(0));
        D_800CA2E4->func_80065F18(0xFF271601, 0, D_800CA2E4->func_800647CC(0));
        D_800CA2E4->func_80065F18(0xFF271700, 0, D_800CA2E4->func_800647CC(0));
        D_800CA2E4->func_80065F18(0xFF271701, 0, D_800CA2E4->func_800647CC(0));
    }

    SetStep(-1);
    if (IsStepStart())
    {
        for (s32 i = 0; i < 3; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800DE3A0);
    func_800DD420();

    SetStep(-1);
    if (IsStepStart())
    {
        D_800DE480 = ((rand() & 0x3F) + 120) * 30;
    }
    if (IsStepMain())
    {
        if (--D_800DE480 < 0)
        {
            D_800DE480 = ((rand() & 0x3F) + 120) * 30;
            s32 n = rand() % 3;
            if (n < 2)
            {
                D_800CA2E4->func_8006697C(0, 120, 0x1000, 0x40);
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(0, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800DE3D0);
            D_800CA2E4->func_80064CD0(0x15, 2, 0, 5, 0, 3, 0);
        }
    }
    return result;
}

/* 1st floor */
s32 func_800DC29C(void)
{
    static const ScriptArea areas[7] = {
        { 0, 0, 0, 21, 0 },
        { 1, 1, 1, 18, 0 },
        { 2, 2, 2, 15, 0 },
        { 3, 3, 3, 12, 0 },
        { 4, 4, 4, 9, 0 },
        { 5, 5, 5, 6, 0 },
        { 6, 6, 6, 3, 0 },
    };
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            if (D_800CA2E4->func_80064424() == 1)
            {
                D_800CA2E4->func_8006B218(0x12, 0x25, 0xF, -1);
            }
            else
            {
                D_800CA2E4->func_8006B218(0x12, 0x25, 0x3C, -1);
            }
            D_800CA2E4->func_8006B23C(0xC, 0x17, 0x1A, -1, -1, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B218(0x12, 0x25, 0x4E, -1);
            D_800CA2E4->func_8006B23C(0x12, 0xC, 0x18, 0x1A, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x15000004;
        D_800CA2E4->unk180 = 0x15000084;
        D_800CA2E4->func_80067208(0xF0000, 0);
        D_800CA2E4->func_800664DC(0xF0000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 0x1B, 60, 0x1F, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 0xB, 60, 0x1B, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 0xB, 60, 0x1B, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 0, 60, 7, 60);
        D_800CA2E4->func_80066FFC(&areas[4], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[5], -1, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[6], 0x2B, 60, 0x30, 60);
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
    }
    if (IsStepMain())
    {
        if (IsHatchLever())
        {
            D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(4), 1);
            D_800CA2E4->func_80064050(0x127);
            D_800CA2E4->func_8006697C(0, 120, 0x1000, 0x40);
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        for (s32 i = 0; i < 4; i++)
        {
            D_800CA2E4->func_80065F18(0xFF170000 + i, 0, 0);
        }
        D_800CA2E4->func_80065F18(0xFF170400, 0, 0);
        D_800CA2E4->func_80065F18(0xFF170401, 0, 0);
    }

    SetStep(-1);
    if (IsStepStart())
    {
        for (s32 i = 0; i < 6; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800DE3D4);
    func_800DCAF8();

    D_800CA2E4->step = -1;
    s32 itemFlag = D_800CA2E4->func_800647CC(0);
    Vec3 itemPos = { -660, -360, -5480 };
    if (IsStepStart())
    {
        if (D_800C5640->func_8001CD64(itemFlag) == 0)
        {
            PlaceItem(0x5B, 1, itemPos.x, itemPos.y, itemPos.z, 0, itemFlag, 4);
        }
    }
    if (IsStepMain())
    {
        if (D_800C5640->func_8001CD64(itemFlag) == 0)
        {
            if (D_800CA2E4->func_8006515C(9, 0))
            {
                if (D_800CA2E4->func_800653E8(0x5B, 1, 0))
                {
                    D_800C5640->func_8001CE18(itemFlag, 1);
                }
            }
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800DE482 = ((rand() & 0x3F) + 120) * 30;
    }
    if (IsStepMain())
    {
        if (--D_800DE482 < 0)
        {
            D_800DE482 = ((rand() & 0x3F) + 120) * 30;
            s32 n = rand() % 3;
            if (n < 2)
            {
                D_800CA2E4->func_8006697C(0, 120, 0x1000, 0x40);
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F28(0, 0))
        {
            D_800CA2E4->func_80064D8C(D_800DE40C);
            D_800CA2E4->func_80064CD0(0xD, 3, 0, 0, 0, 3, 0);
        }
        if (D_800CA2E4->func_80064F28(1, 0))
        {
            D_800CA2E4->func_80064D8C(D_800DE410);
            D_800CA2E4->func_80064CD0(0xB, 0, 0, 0, 1, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(2, 0, 1))
        {
            D_800CA2E4->func_80064D8C(D_800DE414);
            D_800CA2E4->func_80064CD0(0x14, 0, 0, 4, 2, 3, 0);
        }
    }
    return result;
}

} // extern "C"
