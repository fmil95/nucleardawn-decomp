#include "gl_04/gl_04.h"
#include "gl_05/place.h"
#include "gl_20/place.h"

/* ---- enemies ---- */

s16 D_800DBC98[2] = { 0x7FFF, 0x7FFF };

EnemyInfo D_800DBC9C[] = {
    {
        0xFFFF, 0xFFFF, { { 0, 0, 0x800, 3, 2 }, 3 },
        0, 0, 0, D_800DBC98,
        { 341, 400, 2000, 56, 48, -1, 0, 0 }, 0,
    },
};

/* ---- script ---- */

MessageInfo D_800DBCD0[] = {
    { 0x600, D_800DBAD4 },
    { 0x800, D_800DBB08 },
    { 0x900, D_800DBB48 },
    { 0xA00, D_800DBB7C },
    { 0xB00, D_800DBBB0 },
    { 0xFF, NULL },
};

s32 D_800DBD00 = 0x76;
const char** D_800DBD04 = D_800E3650;
const char** D_800DBD08 = D_800DBBF8;
const char** D_800DBD0C = D_800E0D08;
const char** D_800DBD10 = D_800DBC30;
const char** D_800DBD14 = D_800DBC60;


/* After the escape from the train started, before event 9 */
inline s32 IsEscapeStart()
{
    return D_800CA2E4->func_8006ADEC() == 0 && D_800CA2E4->func_800643C8() >= 0x39 && D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(9)) == 0 &&
           D_800C5640->func_8001CD64(D_800CA2E4->func_800647C4(0xD000084, 4)) != 3;
}

inline s32 IsEscapeAction()
{
    return D_800CA2E4->func_8006ADEC() == 0 && D_800CA2E4->func_800643C8() >= 0x39 && D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(8)) == 0 &&
           D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 2 && (IsAction(11) || IsAction(12));
}

inline s32 IsBossLeft()
{
    return D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 2 && D_800CA2E4->func_8006ADEC() == 0 && D_800CA2E4->func_80064A68(0x36) < 0 &&
           D_800CA2E4->func_80064A68(0x39) < 0 && D_800CA2E4->func_80064A50() != 2;
}

inline s32 IsBossClear()
{
    return D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 2 && D_800CA2E4->func_8006ADEC() == 0 && D_800CA2E4->func_800643C8() >= 0x39 &&
           D_800CA2E4->func_80064A68(0x36) < 0 && D_800CA2E4->func_80064A68(0x39) < 0;
}

inline s32 IsCommandRange(s32 first, s32 last)
{
    return D_800CA2E4->func_800643C8() >= first && D_800CA2E4->func_800643C8() < last;
}

static s16 D_800DBD80;

extern "C"
{

s32 func_800D8BCC(EnemyParam* param)
{
    EnemyInfo* info = &D_800DBC9C[param->no];
    EnemyHead head;

    head.stat = info->stat;
    param->stat = head.stat;
    (*func_80058D04(param))->unk16 = info->unk00;
    switch (param->stat.type)
    {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
    case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
    case 24: case 26: case 27: case 28:
        break;
    default:
        func_800D8CD4(1, "EnemyCreate Error %d\n", param->stat.type);
        break;
    }
    return 0;
}

void func_800D8CD4(s32 level, const char* format, ...)
{
}

Task* func_800D8CE8(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag)
{
    Task* task = NULL;

    switch (kind)
    {
    case 0xFF110400:
        task = func_800BDB74(0, b, a, 0, flag, parent, id);
        break;
    case 0xFF110401:
        task = func_800DB740(1, b, a, 1, flag, parent, id);
        break;
    case 0xFF110900:
        task = func_800BA2FC(15, b, a, 15, flag, parent, id);
        break;
    case 0xFF110901:
        task = func_800BA2FC(16, b, a, 16, flag, parent, id);
        break;
    case 0xFF112F00:
        task = func_800B9628(9, b, a, 9, flag, parent, id);
        break;
    }
    return task;
}

s32 func_800D8E14(void)
{
    static const ScriptArea areas[3] = {
        { 0, 0, 0, 9, 0 },
        { 1, 1, 1, 6, 0 },
        { 2, 2, 2, 3, 0 },
    };
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        D_800CA2E4->func_8006B218(0x12, 0x19, -1, -1);
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        D_800CA2E4->func_8006B23C(-1, -1, -1, -1, -1, -1, -1, -1);
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x29000004;
        D_800CA2E4->unk180 = 0x29000024;
        D_800CA2E4->func_80067208(0x30000, 0);
        D_800CA2E4->func_800664DC(0x30000);
        D_800CA2E4->func_800670CC(0);
        for (s32 i = 0; i < 3; i++)
        {
            D_800CA2E4->func_80066FFC(&areas[i], -1, 60, -1, 60);
        }
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        s32 no = 1;
        if (D_800CA2E4->func_800643C8() >= 0x39)
        {
            no = 2;
        }
        D_800CA2E4->func_800672E8(no, 0, 0);
    }

    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800C5640->func_8001CB9C(0x698, 6))
        {
            D_800CA2E4->func_80065E7C(D_800CA2E4->func_800647CC(7));
        }
        else
        {
            D_800CA2E4->func_80065ECC(D_800CA2E4->func_800647CC(7));
        }
        D_800CA2E4->func_80065F18(0xFF110400, 0, D_800CA2E4->func_800647CC(7));
        if (D_800CA2E4->func_800643C8() >= 0x39)
        {
            D_800CA2E4->func_80065ECC(D_800CA2E4->func_800647CC(1));
        }
        else
        {
            D_800CA2E4->func_80065E7C(D_800CA2E4->func_800647CC(1));
        }
        D_800CA2E4->func_80065F18(0xFF110401, 0, D_800CA2E4->func_800647CC(1));
        D_800CA2E4->func_80065F18(0xFF112F00, 0, 0);
        for (s32 i = 0; i < 2; i++)
        {
            D_800CA2E4->func_80065F18(0xFF110900 + i, 0, 0);
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065C70(0x6B, 0, D_800CA2E4->func_800647CC(1));
        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(6), 1);
        D_800CA2E4->func_80065C70(0x6C, 0, D_800CA2E4->func_800647CC(6));
        for (s32 i = 0; i < 3; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800DBCD0);
    func_800DB7C4();

    SetStep(6);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (!D_800C5640->func_8001CB9C(0x698, 11))
            {
                if (IsEscapeStart())
                {
                    s32 flag = D_800CA2E4->func_800647CC(9);
                    if (D_800C5640->func_8001CD64(flag) == 0)
                    {
                        D_800CA2E4->func_80065F7C(0x35, 0, 5, 0, flag, 0);
                    }
                }
            }
        }
        if (IsStepStart())
        {
            D_800DBD80 = 0;
        }
        if (IsStepMain())
        {
            if (IsEscapeAction())
            {
                D_800CA2E4->func_800673E8(-1);
                D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(8), 1);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 0x39)
            {
                if (D_800CA2E4->func_800650BC(3, 0, 1))
                {
                    if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 0)
                    {
                        if (D_800CA2E4->func_80061F14(0x19, 0, 0) == 1)
                        {
                            D_800C5640->func_8001CC54(0x698, 6);
                            D_800CA2E4->func_80065E7C(D_800CA2E4->func_800647CC(7));
                            D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 2);
                            D_800CA2E4->func_800643F4(0x3A);
                        }
                        else
                        {
                            D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 1);
                        }
                    }
                    else if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 1)
                    {
                        if (D_800CA2E4->func_80061F14(0x19, 1, 0) == 1)
                        {
                            D_800C5640->func_8001CC54(0x698, 6);
                            D_800CA2E4->func_80065E7C(D_800CA2E4->func_800647CC(7));
                            D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 2);
                            D_800CA2E4->func_800643F4(0x3A);
                        }
                    }
                    else
                    {
                        D_800CA2E4->func_80061F14(0x19, 2, 0);
                    }
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 0x3A)
            {
                D_800CA2E4->func_80065358(0x3C, 0x3C);
                D_800CA2E4->func_80065334(0x43, 0x100);
                D_800CA2E4->func_800643F4(0x3B);
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F7C(4, 0, 1))
        {
            D_800CA2E4->func_80065280(8);
        }
    }

    D_800CA2E4->step = -1;
    s32 itemFlag = D_800CA2E4->func_800647CC(2);
    Vec3 itemPos = { 0, -1064, -2440 };
    if (IsStepStart())
    {
        if (D_800C5640->func_8001CD64(itemFlag) == 0)
        {
            if (D_800CA2E4->func_8006ADEC() < 2)
            {
                D_800DBD00 = 99;
            }
            PlaceItem(D_800DBD00, 1, itemPos.x, itemPos.y, itemPos.z, 0, itemFlag, 4);
        }
    }
    if (IsStepMain())
    {
        if (D_800C5640->func_8001CD64(itemFlag) == 0)
        {
            if (D_800CA2E4->func_8006515C(1, 0))
            {
                if (D_800CA2E4->func_8006ADEC() < 2)
                {
                    D_800DBD00 = 99;
                }
                if (D_800CA2E4->func_800653E8(D_800DBD00, 1, 0))
                {
                    D_800C5640->func_8001CE18(itemFlag, 1);
                }
            }
        }
    }
    if (IsStepStart())
    {
        if (!D_800C5640->func_8001CB9C(0x698, 11))
        {
            s32 flag = D_800CA2E4->func_800647CC(3);
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                D_800CA2E4->func_80065F7C(0x3F, 0, 14, 0, flag, 0);
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F28(0, 0))
        {
            D_800CA2E4->func_80064D8C(D_800DBD04);
            D_800CA2E4->func_80064CD0(0x28, 0, 0, 0, 0, 3, 0);
        }
        if (D_800CA2E4->func_80065E14(D_800CA2E4->func_800647CC(7)))
        {
            if (D_800CA2E4->func_80064F28(5, 0) == 1)
            {
                D_800CA2E4->func_80065AD4(D_800DBD08, 60);
            }
        }
        if (D_800CA2E4->func_800643C8() >= 0x39)
        {
            if (IsBossLeft())
            {
            D_800CA2E4->func_80065E7C(D_800CA2E4->func_800647CC(1));
            }
            else
            {
            D_800CA2E4->func_80065ECC(D_800CA2E4->func_800647CC(1));
            }
        }
        else
        {
            D_800CA2E4->func_80065E7C(D_800CA2E4->func_800647CC(1));
        }
        if (D_800CA2E4->func_80064F28(7, 0))
        {
            if (IsCommandRange(0x39, 0x3C))
            {
                D_800CA2E4->func_800643F4(0x3C);
                D_800CA2E4->func_80064D8C(D_800DBD0C);
                D_800CA2E4->func_80064CD0(D_800CA2E4->func_8006BC58(), 0, 0, 0, 7, 3, 0);
            }
        }
        if (D_800CA2E4->func_80065E14(D_800CA2E4->func_800647CC(1)))
        {
            if (D_800CA2E4->func_80064F28(2, 0) == 1)
            {
                if (IsBossClear())
                {
                    D_800CA2E4->func_80065AD4(D_800DBD10, 60);
                }
                else
                {
                    D_800CA2E4->func_80065AD4(D_800DBD14, 60);
                }
            }
        }
    }
    return result;
}

} // extern "C"
