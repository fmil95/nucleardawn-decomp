#include "gl_16/gl_16.h"

MessageInfo D_800E5580[] = {
    { 0x900, D_800E48AC },
    { 0xA00, D_800E48E8 },
    { 0xB00, D_800E4924 },
    { 0xC00, D_800E4958 },
    { 0xF00, D_800E4988 },
    { 0x1100, D_800E49B8 },
    { 0x1200, D_800E49DC },
    { 0x1300, D_800E4A00 },
    { 0x1400, D_800E4A4C },
    { 0xFF, NULL },
};
const char** D_800E55D0 = D_800E4BAC;
const char** D_800E55D4 = D_800E4BAC;

static s32 D_800E5B48; /* time until the box is opened */
static s8 D_800E5B4C; /* the camera shows the locked door */
static s16 D_800E5B4E; /* 1: the thing in the tub appears soon, 2: it is there */
static s16 D_800E5B50;
static s16 D_800E5B52; /* time until the next quake */

#define FLAG(n) D_800CA2E4->func_800647CC(n)
#define GET_FLAG(n) D_800C5640->func_8001CD64(FLAG(n))
#define SET_FLAG(n, value) D_800C5640->func_8001CE18(FLAG(n), value)

/* Flag of the upper floor */
#define UPPER_FLAG D_800CA2E4->func_800647C4(0x01000004, 11)

/* An item that is not placed if it was taken before */
#define PLACE_ITEM(type, from, flag) \
    { \
        Vec3 p; \
        p.x = from.x; \
        p.y = from.y; \
        p.z = from.z; \
        D_800CA2E4->func_80066038(type, 1, &p, 0, flag, 4); \
    }

struct ShortVec3
{
    s16 x;
    s16 y;
    s16 z;
};

inline s32 IsClosed() { return D_800CA2E4->func_8006515C(5, 0) && D_800CA2E4->func_80065E14(FLAG(3)); }
inline s32 IsDrained() { return GET_FLAG(1) == 0 && GET_FLAG(0) == 1; }
inline s32 IsAtTub() { return GET_FLAG(1) == 0 && D_800CA2E4->unk75 == 9; }
inline s32 IsTubFull() { return GET_FLAG(0) == 0 && D_800CA2E4->unk75 == 9; }
inline s32 IsMet() { return D_800C5640->func_8001CD64(UPPER_FLAG) == 4 && GET_FLAG(9) == 0; }

s32 func_800DE2F8(void)
{
    static const ScriptArea areas[11] = {
        { 0, 0, 0, 35, 0 },
        { 1, 1, 1, 32, 0 },
        { 2, 2, 2, 29, 0 },
        { 3, 3, 3, 26, 0 },
        { 4, 4, 4, 23, 0 },
        { 5, 5, 5, 20, 0 },
        { 6, 6, 6, 17, 0 },
        { 7, 7, 7, 14, 0 },
        { 8, 8, 8, 11, 0 },
        { 9, 9, 9, 38, 0 },
        { 6, 6, 6, 8, 0 },
    };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        switch (D_800CA2E4->func_80064424())
        {
        case 0:
        case 1:
        case 6:
            D_800CA2E4->func_8006B218(18, 48, 14, -1);
            break;
        case 2:
        case 4:
        case 5:
            D_800CA2E4->func_8006B218(18, 48, 13, -1);
            break;
        case 3:
            D_800CA2E4->func_8006B218(18, 48, 56, -1);
            break;
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            D_800CA2E4->func_8006B23C(9, 10, 12, 23, 26, -1, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B23C(12, 23, 25, 26, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x02000004;
        D_800CA2E4->unk180 = 0x01000004;
        D_800CA2E4->func_80067208(0x1A0000, 0);
        D_800CA2E4->func_800664DC(0x1A0000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 0, 60, 3, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 0, 60, 5, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 0, 60, 18, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 21, 60, 37, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 66, 60, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[5], 22, 60, 37, 60);
        D_800CA2E4->func_80066FFC(&areas[6], 69, 45, -1, 60);
        D_800CA2E4->func_80066FFC(&areas[7], 33, 60, 34, 60);
        D_800CA2E4->func_80066FFC(&areas[8], 38, 60, 65, 60);
        D_800CA2E4->func_80066FFC(&areas[9], 38, 60, 65, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647BC(7)) != 2)
        {
            D_800C5640->func_8001CB1C(FLAG(9), 0);
            D_800C5640->func_8001CC90(FLAG(9), 1);
            D_800CA2E4->func_80065F18(0xFF2D3400, 0, FLAG(9));
        }
        D_800CA2E4->func_80065F18(0xFF2D0000, 0, 0);
        D_800CA2E4->func_80065F18(0xFF2D0001, 0, FLAG(3));
        D_800CA2E4->func_80065F18(0xFF2D0002, 0, FLAG(2));
        D_800CA2E4->func_80065F18(0xFF2D0003, 0, 0);
        D_800CA2E4->func_80065F18(0xFF2D0004, 0, 0);
        D_800CA2E4->func_80065F18(0xFF2D0200, 0, FLAG(0));
        D_800CA2E4->func_80065F18(0xFF2D0F00, 0, 0);
        D_800CA2E4->func_80065F18(0xFF2D0900, 0, 0);
        D_800CA2E4->func_80065F18(0xFF2D0901, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065C70(52, 0, FLAG(2));
        D_800CA2E4->func_80065C70(48, 0, 0);
        D_800CA2E4->func_80065C70(50, 0, 0);
        D_800CA2E4->func_80065C70(51, 0, 0);
        D_800CA2E4->func_80065C70(53, 0, FLAG(4));
        for (i = 0; i < 6; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E5580);
    func_800E2744();

    SetStep(0);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800E5B48 = 0;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_80065E14(FLAG(2)))
            {
                if (D_800CA2E4->func_800650BC(4, 0, 1))
                {
                    if (D_800E5B48 == 0)
                    {
                        s32 answer = D_800CA2E4->func_80061F14(1, 2, 0);
                        switch (answer)
                        {
                        case 1:
                            D_800CA2E4->func_80065ECC(FLAG(2));
                            break;
                        case -2:
                            D_800E5B48 = 150;
                            D_800C5640->func_8001CC90(FLAG(9), 0);
                            if (D_800CA2E4->func_8006376C(3) == 0)
                            {
                                D_800CA2E4->func_80063A48(3, 0);
                            }
                            D_800CA2E4->func_800669C0(0, 22, 0, 45, 30);
                            D_800CA2E4->func_80066BD0(4, -1);
                            break;
                        }
                    }
                    else
                    {
                        D_800CA2E4->func_80061F14(1, 0, 0);
                    }
                }
            }
            else if (D_800CA2E4->func_8006515C(4, 0))
            {
                D_800CA2E4->func_80061F14(1, -1, 0);
            }
            if (D_800E5B48 > 1)
            {
                D_800E5B48--;
            }
            if (D_800E5B48 == 1)
            {
                if (D_800CA2E4->func_8006376C(3) == 0)
                {
                    D_800C5640->func_8001CB1C(FLAG(9), 0);
                    D_800E5B48 = 0;
                }
            }
        }
        if (IsStepMain())
        {
        }
        if (IsStepStart())
        {
            D_800E5B4C = 0;
        }
        if (IsStepMain())
        {
            const ScriptArea* area = areas;
            if (D_800CA2E4->func_80065E14(FLAG(2)))
            {
                s32 isAtDoor = D_800CA2E4->func_80064F28(3, 0);

                if (D_800CA2E4->unk260->unk1D0 == 5)
                {
                    if (D_800E5B4C == 0)
                    {
                        if (D_800CA2E4->func_80064F28(3, 0))
                        {
                            D_800E5B4C = 1;
                            D_800CA2E4->func_80065DC8(FLAG(2));
                            D_800CA2E4->func_8005EB9C(&area[6], &area[10], 24);
                        }
                    }
                    else
                    {
                        D_800CA2E4->unk390 = 6;
                    }
                }
                else if (D_800E5B4C == 1)
                {
                    D_800E5B4C = 2;
                    D_800CA2E4->func_80065D78(FLAG(2));
                    D_800CA2E4->func_8005EDE8();
                }
                else if (D_800E5B4C == 2)
                {
                    if (D_800CA2E4->func_800658A8())
                    {
                        D_800E5B4C = 0;
                    }
                }
                else
                {
                    if (isAtDoor)
                    {
                        D_800CA2E4->unk390 = 2;
                    }
                    if (D_800CA2E4->func_8006515C(3, 0))
                    {
                        D_800CA2E4->func_80064050(192);
                        D_800CA2E4->func_800617B8(D_800E55D0, -1);
                    }
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_80065E14(FLAG(3)))
            {
                if (D_800CA2E4->func_80063910(D_800CA2E4->func_800647E4(2)) > 0)
                {
                    if (D_800CA2E4->unk75 == 6)
                    {
                        D_800CA2E4->func_80065ECC(FLAG(3));
                        ShortVec3 p = { 240, -512, -2048 };
                        D_800CA2E4->func_80066A9C(p.x, p.y, p.z, 0, 45, 60);
                        D_800CA2E4->func_80066BD0(4, -1);
                        D_800CA2E4->func_8005FAD0(1, 60);
                        D_800CA2E4->func_80063B0C(60, 0, 3);
                    }
                }
            }
            if (IsClosed())
            {
                D_800CA2E4->func_80064050(192);
                D_800CA2E4->func_800617B8(D_800E55D4, -1);
            }
        }
        /* "He is... The ambassador is...", "He is alive... I'm glad." */
        static const char* women[] = { "\202\240\202\314\220\154\202\315\201\143\221\345\216\147\202\315\201\143\201\102", "\220\266\202\253\202\304\202\242\202\351\202\314\202\305\202\267\202\313\201\143\202\346\202\251\202\301\202\275\201\102", NULL };
        /* "Papa, are you all right?", "You won't die, will you?" */
        static const char* girl[] = { "\203\160\203\160\201\101\202\276\202\242\202\266\202\345\202\244\202\324\202\276\202\346\202\313\201\110", "\216\200\202\361\202\276\202\350\202\265\202\310\202\242\202\346\202\313\201\102", NULL };
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 7)
            {
                if (D_800CA2E4->unk75 == 4)
                {
                    D_800CA2E4->func_80062E08(0, 30, 0x800);
                    D_800C5640->func_8001CC90(FLAG(3), 5);
                    D_800CA2E4->func_80061954(23, 9, 0);
                    D_800CA2E4->func_8005FAD0(1, -1);
                    D_800CA2E4->func_800639C0(31);
                    D_800CA2E4->func_800639C0(32);
                    D_800CA2E4->func_8006622C(5, women, 0, 0, 0);
                    D_800CA2E4->func_8006622C(6, girl, 0, 0, 0);
                    D_800CA2E4->func_800639C0(1);
                    D_800C5640->func_8001CE18(1510, 1);
                    D_800CA2E4->func_800643F4(8);
                    SET_FLAG(11, 1);
                }
            }
            if (GET_FLAG(11) == 1)
            {
                D_800CA2E4->func_80063B5C(34, 0x600);
                SET_FLAG(11, 2);
            }
            else if (GET_FLAG(11) == 2)
            {
                if (IsAction(34))
                {
                    static const char** place = D_800E4C40;
                    D_800CA2E4->func_80064D8C(place);
                    D_800CA2E4->func_80064CD0(2, 2, 0, 3, 1, 3, 0);
                    SET_FLAG(11, 3);
                }
            }
        }
        if (IsStepStart())
        {
            if (D_800CA2E4->func_800643C8() == 8)
            {
                switch (D_800CA2E4->func_80063C2C())
                {
                case 0:
                    D_800CA2E4->func_8006622C(7, women, 0, 0, 0);
                    D_800CA2E4->func_8006622C(8, girl, 0, 0, 0);
                    break;
                case 1:
                    D_800CA2E4->func_8006622C(9, women, 0, 0, 0);
                    D_800CA2E4->func_8006622C(10, girl, 0, 0, 0);
                    break;
                }
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(2, 0, 1))
        {
            D_800CA2E4->func_80061F14(28, 0, 0);
        }
    }
    if (IsStepStart())
    {
        if (GET_FLAG(4) == 0)
        {
            D_800CA2E4->func_800668D4(0x300);
            D_800CA2E4->func_800668E4(3, 0x400);
            D_800CA2E4->func_800668E4(5, 0x200);
            D_800CA2E4->func_800668E4(8, 0x1600);
            D_800CA2E4->func_800668E4(9, 0);
        }
        else
        {
            D_800CA2E4->func_800668D4(0);
            D_800CA2E4->func_800668E4(3, 0);
            D_800CA2E4->func_800668E4(5, 0);
            D_800CA2E4->func_800668E4(8, 0);
            D_800CA2E4->func_800668E4(9, 0);
        }
    }
    if (IsStepMain())
    {
        if (GET_FLAG(4) == 0)
        {
            if (D_800CA2E4->func_800650BC(16, 0, 1))
            {
                static const char** question = D_800E4A98;
                if (D_800CA2E4->func_800617B8(question, -1) == 0)
                {
                    SET_FLAG(4, 1);
                    D_800CA2E4->func_80064050(0x179);
                    D_800CA2E4->func_800668D4(0);
                    D_800CA2E4->func_800668E4(3, 0);
                    D_800CA2E4->func_800668E4(5, 0);
                    D_800CA2E4->func_800668E4(8, 0);
                    D_800CA2E4->func_800668E4(9, 0);
                }
            }
        }
        else if (D_800CA2E4->func_8006515C(16, 0))
        {
            static const char** text = D_800E4AC0;
            D_800CA2E4->func_800617B8(text, -1);
        }
    }
    if (IsStepStart())
    {
        if (IsDrained())
        {
            D_800E5B4E = 1;
            D_800E5B50 = 0;
        }
        else
        {
            D_800E5B4E = 0;
            D_800E5B50 = 0;
        }
    }
    if (IsStepMain())
    {
        if (GET_FLAG(4) == 1)
        {
            if (IsAtTub())
            {
                if (IsTubFull())
                {
                    if (D_800CA2E4->func_800650BC(6, 0, 1))
                    {
                        static const char** question = D_800E4B20;
                        if (D_800CA2E4->func_800617B8(question, -1) == 0)
                        {
                            D_800E5B4E = 1;
                            D_800E5B50 = 120;
                            D_800CA2E4->func_8005FAD0(1, 200);
                            D_800CA2E4->func_80063B0C(200, 0, 3);
                            D_800CA2E4->func_800669C0(0, 76, 0, 60, 200);
                            D_800CA2E4->func_80066BD0(4, -1);
                            SET_FLAG(0, 1);
                        }
                    }
                }
                else
                {
                    if (D_800CA2E4->func_800650BC(6, 0, 1))
                    {
                        static const char** question = D_800E4B6C;
                        if (D_800CA2E4->func_800617B8(question, -1) == 0)
                        {
                            if (D_800CA2E4->func_800653E8(14, 1, 0))
                            {
                                SET_FLAG(1, 1);
                            }
                        }
                    }
                }
            }
            if (D_800E5B4E == 1)
            {
                if (D_800E5B50 <= 0)
                {
                    Vec3 p;
                    p.Set(976, -16, -6272);
                    D_800CA2E4->func_80066038(14, 1, &p, 0, FLAG(1), 4);
                    D_800E5B4E = 2;
                }
                else
                {
                    D_800E5B50--;
                }
            }
        }
        else if (D_800CA2E4->func_8006515C(6, 0))
        {
            static const char** text = D_800E4B94;
            D_800CA2E4->func_800617B8(text, -1);
        }
    }
    if (IsStepStart())
    {
        if (GET_FLAG(5) == 0)
        {
            D_800CA2E4->func_80065F7C(74, 1, 73, 0, FLAG(5), 6);
        }
    }
    if (IsStepMain())
    {
        if (GET_FLAG(5) == 0)
        {
            if (D_800CA2E4->func_8006515C(7, 0))
            {
                if (D_800CA2E4->func_800653E8(74, 1, 0))
                {
                    SET_FLAG(5, 1);
                }
            }
        }
    }
    {
        Vec3 pos = { 880, -480, 2360 };
        ShortVec3 rot = { 0, 0, -1024 };
        s32 flag = FLAG(7);

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                Vec3 p;
                SVec r;

                p.x = pos.x;
                p.y = pos.y;
                p.z = pos.z;
                s32 x = rot.x;
                s32 y = rot.y;
                s32 z = rot.z;
                r.vx = x;
                r.vy = y;
                r.vz = z;
                D_800CA2E4->func_800660DC(72, 1, &p, &r, 0, flag, 4);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(13, 0))
                {
                    if (D_800CA2E4->func_800653E8(72, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }
    {
        s32 flag = FLAG(8);
        Vec3 pos = { 780, -324, -3215 };

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(73, pos, flag);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(14, 0))
                {
                    if (D_800CA2E4->func_800653E8(73, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(0, 0, 1))
        {
            static const char** place = D_800E4C1C;
            D_800CA2E4->unk260->unk204 = 51;
            D_800CA2E4->func_80064D8C(place);
            D_800CA2E4->func_80064CD0(2, 1, 0, 3, 0, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(1, 0, 1))
        {
            static const char** place = D_800E4C40;
            D_800CA2E4->unk260->unk204 = 47;
            D_800CA2E4->func_80064D8C(place);
            D_800CA2E4->func_80064CD0(2, 2, 0, 3, 1, 3, 0);
        }
    }
    return result;
}

MessageInfo D_800E5610[] = {
    { 0xC00, D_800E45C8 },
    { 0xD00, D_800E45EC },
    { 0xE00, D_800E4624 },
    { 0xF00, D_800E4664 },
    { 0x1000, D_800E46A0 },
    { 0x1100, D_800E46C4 },
    { 0x1300, D_800E46F8 },
    { 0x1400, D_800E4730 },
    { 0x1500, D_800E4764 },
    { 0xFF, NULL },
};

s32 func_800DFD9C(void)
{
    static const ScriptArea areas[12] = {
        { 0, 0, 0, 41, 0 },
        { 1, 1, 1, 38, 0 },
        { 2, 2, 2, 35, 0 },
        { 3, 3, 3, 32, 0 },
        { 4, 4, 4, 29, 0 },
        { 5, 5, 5, 26, 0 },
        { 6, 6, 6, 23, 0 },
        { 7, 7, 7, 20, 0 },
        { 8, 8, 8, 17, 0 },
        { 9, 9, 9, 14, 0 },
        { 10, 10, 10, 11, 0 },
        { 7, 7, 7, 8, 0 },
    };
    s32 result = -1;
    s32 i;

    if (D_800CA2E4->event == 100)
    {
        switch (D_800CA2E4->func_80064424())
        {
        case 0:
            D_800CA2E4->func_8006B218(18, 49, 75, -1);
            break;
        case 1:
        case 3:
            D_800CA2E4->func_8006B218(18, 49, 13, -1);
            break;
        case 2:
            D_800CA2E4->func_8006B218(18, 49, 60, -1);
            break;
        case 4:
            D_800CA2E4->func_8006B218(18, 49, 59, -1);
            break;
        case 5:
            D_800CA2E4->func_8006B218(18, 49, 14, -1);
            break;
        case 6:
            D_800CA2E4->func_8006B218(18, 49, 23, -1);
            break;
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(-1);
        D_800CA2E4->func_8006B274(0);
        if (D_800CA2E4->func_80064424() < 3)
        {
            if (D_800CA2E4->func_800643C8() != 8)
            {
                D_800CA2E4->func_8006B23C(13, 23, 26, -1, -1, -1, -1, -1);
            }
            else
            {
                D_800CA2E4->func_8006B23C(9, 10, 13, 23, 26, -1, -1, -1);
            }
        }
        else
        {
            D_800CA2E4->func_8006B23C(13, 23, 24, 26, -1, -1, -1, -1);
        }
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->unk17C = 0x02000004;
        D_800CA2E4->unk180 = 0x020000C4;
        D_800CA2E4->func_80067208(0x1B0000, 0);
        D_800CA2E4->func_800664DC(0x1B0000);
        D_800CA2E4->func_800670CC(0);
        D_800CA2E4->func_80066FFC(&areas[0], 10, 60, 13, 60);
        D_800CA2E4->func_80066FFC(&areas[1], 14, 60, 31, 60);
        D_800CA2E4->func_80066FFC(&areas[2], 15, 60, 31, 60);
        D_800CA2E4->func_80066FFC(&areas[3], 15, 60, 31, 60);
        D_800CA2E4->func_80066FFC(&areas[4], 15, 60, 33, 60);
        D_800CA2E4->func_80066FFC(&areas[5], 35, 60, 4, 60);
        D_800CA2E4->func_80066FFC(&areas[6], 58, 60, 59, 60);
        D_800CA2E4->func_80066FFC(&areas[7], 52, 60, 57, 60);
        D_800CA2E4->func_80066FFC(&areas[8], 48, 60, 50, 60);
        D_800CA2E4->func_80066FFC(&areas[9], 42, 60, 46, 60);
        D_800CA2E4->func_80066FFC(&areas[10], 66, 45, -1, 60);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800CA2E4->func_800672E8(D_800CA2E4->func_80064424() == 6, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800CA2E4->func_800643C8() != 8)
        {
            D_800CA2E4->func_80065ECC(FLAG(6));
        }
        else
        {
            D_800CA2E4->func_80065E7C(FLAG(6));
        }
        if (D_800CA2E4->func_800643C8() >= 8)
        {
            D_800CA2E4->func_80065ECC(FLAG(7));
        }
        else
        {
            D_800CA2E4->func_80065E7C(FLAG(7));
        }
        if (D_800C5640->func_8001CD64(0x6A6) == 1)
        {
            D_800CA2E4->func_80065E7C(FLAG(7));
        }
        D_800CA2E4->func_80065F18(0xFF1D0000, 0, 0);
        D_800CA2E4->func_80065F18(0xFF1D0001, 0, 0);
        D_800CA2E4->func_80065F18(0xFF1D0002, 0, FLAG(4));
        D_800CA2E4->func_80065F18(0xFF1D0003, 0, FLAG(5));
        D_800CA2E4->func_80065F18(0xFF1D0004, 0, 0);
        D_800CA2E4->func_80065F18(0xFF1D0005, 0, 0);
        D_800CA2E4->func_80065F18(0xFF1D0006, 0, 0);
        D_800CA2E4->func_80065F18(0xFF1D0400, 0, FLAG(6));
        D_800CA2E4->func_80065F18(0xFF1D0401, 0, FLAG(7));
        D_800CA2E4->func_80065F18(0xFF1D2F00, 0, 0);
    }
    SetStep(-1);
    if (IsStepStart())
    {
        if (D_800CA2E4->func_800643C8() < 8)
        {
            D_800CA2E4->func_80065C70(47, 0, 0);
        }
        for (i = 0; i < 5; i++)
        {
            D_800CA2E4->func_80065C70(i + 39, 0, 0);
        }
        D_800CA2E4->func_80065C70(45, 0, 0);
        D_800CA2E4->func_80065C70(46, 0, 0);
        for (i = 0; i < 6; i++)
        {
            D_800CA2E4->func_80065CD4(i, 0, 0);
        }
    }
    func_8009E6A0(D_800E5610);
    func_800E1910();

    SetStep(0);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_800643C8() == 7)
            {
                D_800CA2E4->func_8006A574();
            }
        }
        if (IsStepStart())
        {
            if (D_800CA2E4->func_800643C8() == 8)
            {
                /* "He is alive, isn't he?", "...I'm glad." */
                static const char* women[] = { "\202\240\202\314\220\154\202\315\220\266\202\253\202\304\202\351\202\314\202\305\202\267\202\313\201\110", "\201\143\202\346\202\251\202\301\202\275\201\102", NULL };
                static const char* girl[] = { "\203\160\203\160\201\101\202\276\202\242\202\266\202\345\202\244\202\324\202\276\202\346\202\313\201\110", "\216\200\202\361\202\276\202\350\202\265\202\310\202\242\202\346\202\313\201\102", NULL };
                switch (D_800CA2E4->func_80063C2C())
                {
                case 1:
                    D_800CA2E4->func_8006622C(0, women, 0, 0, 0);
                    D_800CA2E4->func_8006622C(1, girl, 0, 0, 0);
                    break;
                case 2:
                    D_800CA2E4->func_8006622C(2, women, 0, 0, 0);
                    D_800CA2E4->func_8006622C(3, girl, 0, 0, 0);
                    break;
                case 4:
                    D_800CA2E4->func_8006622C(11, women, 0, 0, 0);
                    D_800CA2E4->func_8006622C(12, girl, 0, 0, 0);
                    break;
                }
            }
        }
    }

    SetStep(6);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800CA2E4->func_800643C8() == 50)
            {
                D_800CA2E4->func_8006A574();
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064F7C(8, 0, 1))
        {
            D_800CA2E4->func_80065280(2);
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800E5B52 = ((rand() & 63) + 120) * 30;
    }
    if (IsStepMain())
    {
        if (--D_800E5B52 < 0)
        {
            D_800E5B52 = ((rand() & 63) + 120) * 30;
            s32 n = rand() % 3;
            if (n < 2)
            {
                D_800CA2E4->func_8006697C(0, 120, 0x1000, 64);
            }
        }
    }
    if (IsStepStart())
    {
        if (GET_FLAG(1) == 0)
        {
            D_800CA2E4->func_80065F7C(70, 1, 68, 0, FLAG(1), 4);
        }
    }
    if (IsStepMain())
    {
        if (GET_FLAG(1) == 0)
        {
            if (D_800CA2E4->func_8006515C(9, 0))
            {
                if (D_800CA2E4->func_800653E8(70, 1, 0))
                {
                    SET_FLAG(1, 1);
                }
            }
        }
    }
    {
        s32 flag = FLAG(8);
        Vec3 pos = { 1040, -324, -1100 };

        if (IsStepStart())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                PLACE_ITEM(71, pos, flag);
            }
        }
        if (IsStepMain())
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                if (D_800CA2E4->func_8006515C(18, 0))
                {
                    if (D_800CA2E4->func_800653E8(71, 1, 0))
                    {
                        D_800C5640->func_8001CE18(flag, 1);
                    }
                }
            }
        }
    }
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064424() >= 3)
        {
            D_800CA2E4->func_80065ECC(FLAG(4));
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(4)))
        {
            if (D_800CA2E4->func_80064F28(5, 0))
            {
                static const char** text = D_800E4780;
                D_800CA2E4->func_80065ECC(FLAG(4));
                D_800CA2E4->func_80065AD4(text, 60);
            }
            if (D_800CA2E4->func_8006515C(4, 0))
            {
                static const char** text = D_800E4798;
                D_800CA2E4->func_80064050(192);
                D_800CA2E4->func_800617B8(text, -1);
            }
        }
    }
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064424() >= 3)
        {
            D_800CA2E4->func_80065ECC(FLAG(5));
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80065E14(FLAG(5)))
        {
            if (D_800CA2E4->func_80064F28(7, 0))
            {
                static const char** text = D_800E4780;
                D_800CA2E4->func_80065ECC(FLAG(5));
                D_800CA2E4->func_80065AD4(text, 60);
            }
            if (D_800CA2E4->func_8006515C(6, 0))
            {
                static const char** text = D_800E4798;
                D_800CA2E4->func_80064050(192);
                D_800CA2E4->func_800617B8(text, -1);
            }
        }
    }

    SetStep(-1);
    if (IsStepMain())
    {
        if (D_800CA2E4->func_800650BC(1, 0, 1))
        {
            static const char** place = D_800E4C68;
            D_800CA2E4->func_80064D8C(place);
            D_800CA2E4->func_80064CD0(1, 0, 0, 2, 1, 3, 0);
        }
        if (D_800CA2E4->func_800650BC(2, 0, 1))
        {
            static const char** place = D_800E4C8C;
            D_800CA2E4->func_80064D8C(place);
            D_800CA2E4->func_80064CD0(1, 1, 0, 2, 2, 3, 0);
        }
        if (D_800CA2E4->func_800643C8() != 8)
        {
            if (D_800CA2E4->func_80064F28(0, 0))
            {
                static const char** place = (const char**)0x800E912C; /* in another overlay */
                D_800CA2E4->func_80064D8C(place);
                D_800CA2E4->func_80064CD0(9, 2, 0, 0, 0, 3, 0);
            }
        }
        else if (D_800CA2E4->func_8006515C(11, 0) == 1)
        {
            static const char** text = D_800E47D8;
            D_800CA2E4->func_800617B8(text, -1);
        }
        if (D_800CA2E4->func_800643C8() != 8)
        {
            if (D_800C5640->func_8001CD64(0x6A6) == 0)
            {
                if (D_800CA2E4->func_80064F28(3, 0) == 1)
                {
                    static const char** place = (const char**)0x800E0D8C; /* in another overlay */
                    D_800CA2E4->func_80064D8C(place);
                    if (GET_FLAG(9) == 1)
                    {
                        SET_FLAG(9, 2);
                        D_800CA2E4->func_80064C1C(27, 0, 13);
                    }
                    else
                    {
                        D_800CA2E4->func_80064CD0(D_800CA2E4->func_8006BC58(), 0, 13, 0, 3, 3, 0);
                    }
                }
                else if (D_800CA2E4->func_80065E14(FLAG(7)))
                {
                    if (D_800CA2E4->func_80064F28(10, 0) == 1)
                    {
                        static const char** text = D_800E4840;
                        D_800CA2E4->func_80065AD4(text, 60);
                    }
                }
            }
            else
            {
                if (D_800CA2E4->func_80064F28(3, 0) == 1)
                {
                    static const char** text = D_800E480C;
                    D_800CA2E4->func_80065AD4(text, 60);
                }
            }
        }
        else
        {
            if (D_800C5640->func_8001CD64(UPPER_FLAG) == 3)
            {
                D_800CA2E4->func_8006A108(3, 0);
                D_800CA2E4->func_80062E08(0, 35, 0x800);
                D_800CA2E4->func_80065334(24, 0);
                D_800CA2E4->func_8005FAD0(1, -1);
                D_800CA2E4->func_80065ECC(FLAG(7));
                D_800C5640->func_8001CE18(UPPER_FLAG, 4);
            }
        }
        if (IsMet())
        {
            SET_FLAG(9, 1);
            D_800CA2E4->func_80063B5C(8, 0x800);
            D_800CA2E4->func_800643F4(9);
        }
    }
    return result;
}
