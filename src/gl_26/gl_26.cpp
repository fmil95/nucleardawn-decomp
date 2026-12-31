#include "gl_26/gl_26.h"

s32 D_800E9BD8 = 0; /* music was playing */
s16 D_800E9BDC = 0; /* time after the fight */

inline s32 IsBossRoom() { return D_800CA2E4->func_800643C8() == 0x2C && D_800CA2E4->func_80063C58() == 8; }
inline s32 IsNoBossRoom() { return D_800CA2E4->func_800643C8() != 0x2C || D_800CA2E4->func_80063C58() != 8; }
inline s32 IsBossSeen() { return D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(7)) == 1 && D_800CA2E4->func_80063A78(10); }
inline s32 IsChange(s32 from, s32 to) { return D_800CA2E4->unk24 == from && D_800CA2E4->func_800643C8() == to; }

inline void ShowPath(const s16* path, s32 time, s32 start, s32 end, s32 area, s32 angle)
{
    D_800CA2E4->func_80066DA0(path, time, start, end, area, 0);
    D_800CA2E4->func_80066BD0(0x22, angle);
}

inline void Hold(s32 time)
{
    D_800CA2E4->func_80063B0C(time, 0, 3);
    D_800CA2E4->func_8005FAD0(1, time);
}

extern "C"
{

s32 func_800E2E00(void)
{
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        if (IsNoBossRoom())
        {
            D_800CA2E4->func_8006B218(0x42, 0x3E, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B218(0x47, -1, -1, -1);
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(D_800CA2E4->func_8006AD3C());
        D_800CA2E4->func_8006B274(0);
        D_800CA2E4->func_8006B23C(0x22, 0x26, 0x28, 0x2A, -1, -1, -1, -1);
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800E9BD8 = D_800CA2E4->func_8006C398();
        D_800CA2E4->func_8006A5A0();
        D_800CA2E4->func_8006413C(16);
        D_800CA2E4->unk17C = 0x20000004;
        D_800CA2E4->unk180 = 0x20000084;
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
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(1), 0);
        if (IsBossRoom())
        {
            D_800C5640->func_8001CC90(D_800CA2E4->func_800647CC(1), 1);
            D_800C5640->func_8001CC90(D_800CA2E4->func_800647CC(1), 2);
        }
        D_800CA2E4->func_800672E8(0, 0, D_800CA2E4->func_800647CC(1));
        s32 area = D_800CA2E4->func_8006AD3C();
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
    if (IsEnd())
    {
        D_800CA2E4->func_8006413C(8);
        if (D_800E9BD8 != 0)
        {
            D_800CA2E4->func_8006A574();
        }
        else
        {
            D_800CA2E4->func_8006A5A0();
        }
        if (IsChange(0x2B, 0x2D))
        {
            D_800CA2E4->func_8006A108(2, 0);
            D_800CA2E4->func_8006A5A0();
        }
        if (IsChange(2, 0x2D))
        {
            D_800CA2E4->func_8006A574();
        }
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800CA2E4->func_80065CD4(0, 0, 0);
    }
    func_800E6FF8();

    SetStep(5);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800E9BDC = 0;
            if (D_800CA2E4->func_800643C8() == 0x2C)
            {
                if (D_800CA2E4->func_80063C58() == 8)
                {
                    D_800E9BD8 = 0;
                    D_800C5640->func_8001CE18(0x6A6, 1);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 1);
                }
            }
        }
        if (IsStepMain())
        {
            if (IsBossRoom())
            {
                if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 1)
                {
                    D_800CA2E4->func_80061954(0x36, 3, 1);
                    D_800CA2E4->func_8006A574();
                    D_800CA2E4->func_8005FAD0(1, 150);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 2);
                }
                else if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 2)
                {
                    if (IsBossSeen())
                    {
                        D_800CA2E4->func_80063A48(0, 0);
                        ShowPath(D_800E95A8, 60, 30, 0, 9, 0x240);
                        Hold(92);
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 3);
                    }
                }
                else if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 3)
                {
                    if (D_800CA2E4->func_800638D4(0) > 0)
                    {
                        const s16* path = D_800E95AC;
                        s32 angle = D_800C5640->func_8001CD34(0x688);
                        Vec3 pos;

                        pos.x = D_800C5640->func_8001CD34(0x682);
                        pos.y = D_800C5640->func_8001CD34(0x684);
                        pos.z = D_800C5640->func_8001CD34(0x686);
                        D_800CA2E4->func_80066E94(path, 90, 1, 0, angle, &pos, 0);
                        D_800CA2E4->func_80066BD0(0x22, 0x240);
                        Hold(93);
                        D_800CA2E4->func_8006A5A0();
                        D_800CA2E4->func_8006A108(13, 0);
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 4);
                    }
                }
                else if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 4)
                {
                    if (++D_800E9BDC > 90)
                    {
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 5);
                    }
                }
                else if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 5)
                {
                    D_800C5640->func_8001CE18(0x6A6, 0);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647BC(0x14), 1);
                    D_800CA2E4->func_800643F4(0x2D);
                }
            }
        }
    }
    func_800DEC24();
    func_800DF910();
    return result;
}

} // extern "C"
