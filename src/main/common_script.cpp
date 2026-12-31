#include "main/common_script.h"
#include "main/card_reader.h"
#include "main/sound_player.h"
#include "main/vibrator.h"

extern "C" s32 rand();


extern "C" void func_800A078C(s32 mask, const char* format, ...);

static s16 D_800D89D8; /* time in the command 16 */
static s16 D_800D89DA; /* time after the choice */
static s32 unused_800D89DC;
static s32 D_800D89E0; /* state of the alarm sound */
static s16 D_800D89E4; /* time until the next vibration */
static s8 D_800D89E6; /* items that were placed, bit by bit */
static s8 D_800D89E7;
static s8 D_800D89E8;
static s8 D_800D89E9;
static s8 D_800D89EA;
static s8 D_800D89EB;

s8 D_800CEA60[8] = { 7, 14, 41, 53, 56, -1, 0, 0 };

inline s32 GetFlag(s32 n) { return D_800C5640->func_8001CD64(D_800CA2E4->func_800647BC(n)); }
inline void SetFlag(s32 n, s32 value) { D_800C5640->func_8001CE18(D_800CA2E4->func_800647BC(n), value); }
/* The item before it was taken and this one was not */
inline s32 IsNext(s32 flag, s32 last) { return GetFlag(flag) == 0 && GetFlag(last) == 1; }

extern "C" void func_8009E298(s32 place, s32 isCalled, s32* talk1, s32* talk2, s32* talk3)
{
    if (isCalled == 0)
    {
        for (s32 i = 0; i < 70; i++)
        {
            if (D_800C85C0[i].place < place && D_800C85C0[i + 1].place >= place)
            {
                *talk1 = D_800C85C0[i].talk1;
                *talk2 = D_800C85C0[i].talk2;
                *talk3 = D_800C85C0[i].talk3;
            }
        }
        if (D_800CA2E4->func_8006ADEC() == 5)
        {
            *talk1 = -1;
        }
        if (place == 33 || place == 34)
        {
            *talk1 = -1;
        }
        if (D_800C5640->func_8001CB9C(0x698, 9) && place == 29)
        {
            *talk1 = 5;
            *talk2 = 26;
        }
        if (place == 16 && D_800C5640->func_8001CD64(D_800CA2E4->func_800647BC(3)))
        {
            *talk1 = 67;
            *talk2 = 44;
        }
        if (*talk1 != -1 && D_800C5640->func_8001CCD4(0x868))
        {
            *talk1 = 46;
        }
        if (*talk3 != -1)
        {
            s8 heard = D_800C5640->func_8001CD64(D_800CA2E4->func_800647BC(26));
            for (s32 i = 0; D_800CEA60[i] != -1; i++)
            {
                if (D_800CEA60[i] >= place)
                {
                    if (heard >> i & 1)
                    {
                        *talk3 = -1;
                    }
                    else
                    {
                        heard |= 1 << i;
                        *talk1 = -1;
                        *talk2 = -1;
                    }
                    break;
                }
            }
            D_800C5640->func_8001CE18(D_800CA2E4->func_800647BC(26), heard);
        }
    }
    else
    {
        *talk1 = -1;
        *talk2 = -1;
        *talk3 = -1;
        switch (place)
        {
        case 20:
            *talk1 = 0;
            break;
        case 22:
            *talk1 = 1;
            break;
        case 29:
            *talk1 = 2;
            break;
        case 30:
            *talk2 = 12;
            break;
        case 35:
            if (D_800C5640->func_8001CB9C(0x698, 9))
            {
                *talk2 = 17;
            }
            break;
        case 36:
            if (!D_800C5640->func_8001CB9C(0x698, 9))
            {
                *talk1 = 8;
            }
            else
            {
                *talk1 = 10;
            }
            break;
        case 41:
            if (!D_800C5640->func_8001CB9C(0x698, 0))
            {
                *talk1 = 13;
            }
            else if (!D_800C5640->func_8001CD64(D_800CA2E4->func_800647C4(0xC000004, 24)))
            {
                *talk1 = 16;
            }
            else
            {
                *talk1 = 19;
            }
            break;
        case 42:
            *talk1 = 4;
            break;
        case 43:
            *talk2 = 18;
            break;
        case 5:
            *talk2 = 7;
            break;
        case 10:
            *talk2 = 5;
            break;
        case 14:
            *talk2 = 14;
            break;
        case 16:
        case 17:
            *talk2 = 6;
            break;
        case 53:
            *talk2 = 15;
            break;
        case 55:
        case 56:
            *talk2 = 9;
            break;
        case 57:
        case 58:
        case 59:
            *talk2 = 11;
            break;
        }
    }
    func_800A078C(1, "COMM(%d) = %d %d %d\n", place, *talk1, *talk2, *talk3);
}

/* The same as MessageInfo, by bytes */
struct PlaceText
{
    s8 area; /* -1: end */
    s8 place;
    const char** text;
};

extern "C" s32 func_8009E6A0(MessageInfo* list)
{
    PlaceText* messages = (PlaceText*)list;
    s32 result = -1;

    if (D_800CA2E4->func_8006746C() == 0)
    {
        while (messages->area != -1)
        {
            if (D_800CA2E4->func_8006515C(messages->place, messages->area))
            {
                result = messages->place;
                D_800CA2E4->func_800617B8(messages->text, -1);
                return result;
            }
            messages++;
        }
    }
    return result;
}

extern "C" s32 func_8009E758(s32 lock, s32 door, s32 flag)
{
    s32 result = 0;

    if (D_800CA2E4->func_80064F28(door, 0))
    {
        if (D_800CA2E4->func_80065E14(flag))
        {
            s32 key = func_80099E7C(lock);
            D_800CA2E4->func_80067688(key, -1, -1, -1);
            s32 item = D_800CA2E4->func_80064AE0();
            if (item != -1)
            {
                if (item == key)
                {
                    D_800CA2E4->func_80065ECC(flag);
                    result = 1;
                }
                else
                {
                    result = -1;
                }
                D_800CA2E4->func_80061F14(0, func_80099E98(lock, item) << 8 | lock, 0);
            }
        }
        if (D_800CA2E4->func_800650BC(door, 0, 1))
        {
            s32 state = D_800CA2E4->func_80065E14(flag) ? lock + 100 : 0;
            D_800CA2E4->func_80061F14(0, state << 8 | lock, 0);
        }
    }
    return result;
}

inline s32 IsWaiting() { return D_800CA2E4->func_800643C8() == 16 && GetFlag(2) == 0 && GetFlag(1) == 1; }
inline s32 IsUndecided() { return D_800CA2E4->func_800643C8() == 16 && GetFlag(3) == 0; }
inline s32 IsLate()
{
    return D_800C5640->func_8001CD64(D_800CA2E4->func_800647C4(0xA000004, 1)) == 1 && GetFlag(2) == 0;
}
inline s32 IsReady() { return (GetFlag(25) & 5) == 5 && (IsAction(1) || IsAction(33) || IsAction(5)); }
inline s32 IsBombState(s32 n) { return D_800CA2E4->func_80067B58() == 0 && GetFlag(7) == n; }
inline s32 AreBombsOff() { return GetFlag(7) == 2 && GetFlag(8) == 1 && GetFlag(9) == 1 && GetFlag(10) == 1; }
inline s32 IsLastBombOff() { return GetFlag(11) == 1 && GetFlag(12) == 1; }
inline s32 IsBombOn() { return GetFlag(7) == 2 || GetFlag(11) == 1; }
inline s32 CanShake() { return D_800CA2E4->func_80067B58() == 0 && D_800CA2E4->func_80064480() < 45; }
inline s32 IsFirst(s32 flag, s32 last) { return GetFlag(flag) == 0 && GetFlag(last) != 0; }

/* Script of the commands that all the stages have */
extern "C" void func_8009E8C4()
{
    SetStep(1);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800D89D8 = 0;
        }
        if (IsStepMain())
        {
            if (IsWaiting())
            {
                if (++D_800D89D8 >= 9000)
                {
                    SetFlag(2, 1);
                }
            }
        }
        if (IsStepMain())
        {
            if (IsUndecided())
            {
                if (IsLate())
                {
                    D_800CA2E4->func_800675E8(4);
                    SetFlag(3, 1);
                }
                else if (GetFlag(2) == 1)
                {
                    D_800C8978->func_80040210(5);
                    D_800C5640->func_8001CC54(0x698, 8);
                    D_800CA2E4->func_80064050(0x231);
                    D_800CA2E4->func_8006697C(0, 90, 0x1000, 64);
                    D_800CA2E4->func_80063AD4(16);
                    D_800CA2E4->func_800675E8(7);
                    SetFlag(3, 2);
                }
            }
        }
        if (IsStepStart())
        {
            D_800D89DA = 0;
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 16)
            {
                if (GetFlag(3) == 1)
                {
                    if (++D_800D89DA > 75)
                    {
                        D_800CA2E4->func_800673E8(-1);
                        D_800CA2E4->func_800643F4(17);
                    }
                }
                else if (GetFlag(3) == 2)
                {
                    if (++D_800D89DA > 120)
                    {
                        D_800CA2E4->func_800673E8(-1);
                        D_800CA2E4->func_800643F4(17);
                    }
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 21)
            {
                if (IsReady())
                {
                    D_800CA2E4->func_800673E8(-1);
                    D_800CA2E4->func_800643F4(22);
                }
            }
        }
    }

    SetStep(2);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (GetFlag(5) == 1)
            {
                D_800CA2E4->func_800673E8(-1);
                SetFlag(5, 2);
                D_800C5640->func_8001CDC0(0x5E0, 5400);
                D_800CA2E4->func_8006A574();
            }
            else if (GetFlag(5) == 2)
            {
                if (GetFlag(6) == 0)
                {
                    if (D_800C5640->func_8001CD04(0x5E0) == 25)
                    {
                        D_800CA2E4->func_80065334(18, 1);
                        D_800CA2E4->unk30 = 5;
                        D_800C5640->func_8001CDC0(0x5E0, 0);
                        SetFlag(5, 3);
                    }
                }
                else
                {
                    D_800C5640->func_8001CDC0(0x5E0, 0);
                    SetFlag(5, 3);
                }
            }
        }
    }

    SetStep(6);
    if (IsStep())
    {
        s32 bombFlag = D_800CA2E4->func_800647BC(7);
        if (IsStepStart())
        {
            D_800D89E0 = 0;
        }
        if (IsStepMain())
        {
            if (IsBombState(2))
            {
                if (D_800D89E0 == 0)
                {
                    D_800CA2E4->func_80065F18(0xFFFF0A00, 0, bombFlag);
                    D_800CA2E4->func_80063FF8(196, (Voice*)D_800C8000->func_80036E4C(3));
                    D_800D89E0 = 1;
                }
            }
            if (IsBombState(3))
            {
                if (D_800D89E0 == 1)
                {
                    D_800CA2E4->func_80063E08((Voice*)D_800C8000->func_80036E4C(3));
                    D_800D89E0 = 2;
                }
            }
        }
        if (IsStepMain())
        {
            s32 time = D_800C5640->func_8001CD04(0x5E0);
            if (GetFlag(7) == 1)
            {
                D_800C5640->func_8001CDC0(0x5E0, 18000);
                SetFlag(7, 2);
            }
            else if (GetFlag(7) == 2)
            {
                if (time <= 0)
                {
                    D_800CA2E4->func_80065334(2, 0);
                    D_800CA2E4->func_800643F4(54);
                    D_800CA2E4->unk30 = 5;
                    SetFlag(7, 3);
                }
            }
            if (AreBombsOff())
            {
                D_800C5640->func_8001CDC0(0x5E0, 0);
                D_800C5640->func_8001CC54(0x698, 4);
                if (time >= 3600 || D_800C5640->func_8001CB9C(0x698, 9) == 1)
                {
                    D_800C5640->func_8001CC54(0x698, 5);
                }
                SetFlag(7, 3);
            }
        }
        if (IsStepStart())
        {
            if (D_800CA2E4->func_800643C8() >= 54)
            {
                if (D_800CA2E4->func_80067B58() == 0)
                {
                    D_800CA2E4->func_8006697C(0, -1, 0x1000, 128);
                }
            }
        }
        if (IsStepMain())
        {
            if (GetFlag(11) == 1)
            {
                if (D_800C5640->func_8001CD04(0x5E0) <= 0)
                {
                    D_800CA2E4->func_80065334(2, 0);
                    D_800CA2E4->func_800643F4(54);
                    D_800CA2E4->unk30 = 5;
                    SetFlag(11, 2);
                }
            }
            if (IsLastBombOff())
            {
                SetFlag(11, 2);
                D_800C5640->func_8001CDC0(0x5E0, 0);
                D_800C5640->func_8001CC54(0x698, 7);
                if (D_800CA2E4->func_8006ADEC() == 0)
                {
                    D_800CA2E4->func_800643F4(62);
                }
                else
                {
                    D_800CA2E4->func_800643F4(64);
                }
                SetFlag(7, 3);
            }
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800D89E4 = ((rand() & 15) + 15) * 30;
    }
    if (IsStepMain())
    {
        if (CanShake())
        {
            if (--D_800D89E4 < 0)
            {
                D_800D89E4 = ((rand() & 15) + 15) * 30;
                if (D_800CA2E4->func_8006692C() == 0)
                {
                    D_800CA2E4->func_8006697C(0, 10, 0x1000, 64);
                }
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->unk34 == 1)
        {
            if (GetFlag(5) == 2)
            {
                D_800CA2E4->func_8006C164(3);
            }
            else if (IsBombOn())
            {
                D_800CA2E4->func_8006C164(5);
            }
            else if (D_800CA2E4->func_800643C8() == 23)
            {
                D_800CA2E4->func_8006C164(0);
            }
        }
    }
    if (IsStepStart())
    {
        D_800D89E6 = 0;
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064480() == 17)
        {
            if (IsFirst(17, 13))
            {
                s32 angle = D_800C5640->func_8001CD34(0x678);
                Vec3 pos;
                pos.Set(D_800C5640->func_8001CD34(0x672), D_800C5640->func_8001CD34(0x674), D_800C5640->func_8001CD34(0x676));
                if (!(D_800D89E6 & 1))
                {
                    if (IsNext(15, 13))
                    {
                        D_800CA2E4->func_80066038(7, 1, &pos, angle, D_800CA2E4->func_800647BC(15), 0);
                        D_800D89E6 |= 1;
                    }
                }
                if (!(D_800D89E6 & 2))
                {
                    if (IsNext(16, 15))
                    {
                        D_800CA2E4->func_80066038(28, 1, &pos, angle, D_800CA2E4->func_800647BC(16), 0);
                        D_800D89E6 |= 2;
                    }
                }
                if (!(D_800D89E6 & 4))
                {
                    if (IsNext(17, 16))
                    {
                        D_800CA2E4->func_80066038(17, 1, &pos, angle, D_800CA2E4->func_800647BC(17), 0);
                        D_800D89E6 |= 4;
                    }
                }
            }
        }
        else
        {
            D_800D89E6 = 0;
        }
    }
    if (IsStepStart())
    {
        D_800D89E7 = 0;
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80067B58() == 1)
        {
            if (IsNext(16, 14))
            {
                s32 angle = D_800C5640->func_8001CD34(0x678);
                Vec3 pos;
                pos.Set(D_800C5640->func_8001CD34(0x672), D_800C5640->func_8001CD34(0x674), D_800C5640->func_8001CD34(0x676));
                if (!(D_800D89E7 & 1))
                {
                    if (IsNext(15, 14))
                    {
                        D_800CA2E4->func_80066038(7, 1, &pos, angle, D_800CA2E4->func_800647BC(15), 0);
                        D_800D89E7 |= 1;
                    }
                }
                if (!(D_800D89E7 & 2))
                {
                    if (GetFlag(16) == 0)
                    {
                        D_800CA2E4->func_80066038(28, 1, &pos, angle, D_800CA2E4->func_800647BC(16), 0);
                        D_800D89E7 |= 2;
                    }
                }
            }
        }
        else
        {
            D_800D89E7 = 0;
        }
    }
    if (IsStepStart())
    {
        D_800D89E8 = 0;
        if (D_800CA2E4->func_80067B58() == 1)
        {
            if (IsNext(19, 18))
            {
                Vec3 pos;
                pos.Set(0, -800, 2600);
                D_800CA2E4->func_80066038(8, 1, &pos, 10, D_800CA2E4->func_800647BC(19), 0);
                D_800D89E8 = 1;
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80067B58() == 1)
        {
            if (D_800D89E8 == 0)
            {
                if (IsNext(19, 18))
                {
                    s32 angle = D_800C5640->func_8001CD34(0x680);
                    Vec3 pos;
                    pos.Set(D_800C5640->func_8001CD34(0x67A), D_800C5640->func_8001CD34(0x67C), D_800C5640->func_8001CD34(0x67E));
                    D_800CA2E4->func_80066038(8, 1, &pos, angle, D_800CA2E4->func_800647BC(19), 0);
                    D_800D89E8 = 1;
                }
            }
        }
        else
        {
            D_800D89E8 = 0;
        }
    }
    if (IsStepStart())
    {
        D_800D89E9 = 0;
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80067B58() == 1)
        {
            if (D_800D89E9 == 0)
            {
                if (IsNext(21, 20))
                {
                    s32 angle = D_800C5640->func_8001CD34(0x688);
                    Vec3 pos;
                    pos.Set(D_800C5640->func_8001CD34(0x682), D_800C5640->func_8001CD34(0x684), D_800C5640->func_8001CD34(0x686));
                    D_800CA2E4->func_80066038(9, 1, &pos, angle, D_800CA2E4->func_800647BC(21), 0);
                    D_800D89E9 = 1;
                }
            }
        }
        else
        {
            D_800D89E9 = 0;
        }
    }
    if (IsStepStart())
    {
        D_800D89EA = 0;
        D_800D89EB = 0;
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064480() == 8)
        {
            if (IsNext(27, 22))
            {
                s32 angle = D_800C5640->func_8001CD34(0x690);
                Vec3 pos;
                pos.Set(D_800C5640->func_8001CD34(0x68A), D_800C5640->func_8001CD34(0x68C), D_800C5640->func_8001CD34(0x68E));
                if (D_800CA2E4->func_80064424() == 3)
                {
                    if (D_800D89EB == 0)
                    {
                        D_800D89EB = 1;
                    }
                }
                if (!(D_800D89EA & 1))
                {
                    if (GetFlag(23) == 0)
                    {
                        D_800CA2E4->func_80066038(6, 1, &pos, angle, D_800CA2E4->func_800647BC(23), 0);
                        D_800D89EA |= 1;
                    }
                }
                if (!(D_800D89EA & 2))
                {
                    if (IsNext(24, 23))
                    {
                        D_800CA2E4->func_80066038(26, 1, &pos, angle, D_800CA2E4->func_800647BC(24), 0);
                        D_800D89EA |= 2;
                    }
                }
                if (D_800C5640->func_8001CB9C(0x698, 9))
                {
                    if (!(D_800D89EA & 4))
                    {
                        if (IsNext(27, 24))
                        {
                            D_800CA2E4->func_80066038(35, 1, &pos, angle, D_800CA2E4->func_800647BC(27), 0);
                            D_800D89EA |= 4;
                        }
                    }
                }
            }
        }
        else
        {
            D_800D89EA = 0;
            D_800D89EB = 0;
        }
    }
}

/* Removed from the final version */
inline void func_800A078C(s32 mask, const char* format, ...) {}
