#include "gl_24/gl_24.h"
#include "gl_24/camera.h"

s32 D_800E9558 = 0; /* music was playing */
s16 D_800E955C = 0; /* time after the fight */
void* D_800E9560 = NULL; /* keeps the memory of the boss free */

inline s32 IsBossCar() { return D_800CA2E4->func_800643C8() == 0x25 && D_800CA2E4->func_80063C58() == 8; }
inline s32 IsNoBossCar() { return D_800CA2E4->func_800643C8() != 0x25 || D_800CA2E4->func_80063C58() != 8; }
inline s32 IsBossSeen()
{
    return (D_800CA2E4->func_80063A78(18) && (IsAction(3) || IsAction(4) || IsAction(5))) ||
        (D_800CA2E4->func_80063A78(11) && (IsAction(3) || IsAction(4) || IsAction(5)));
}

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

s32 func_800E2F94(void)
{
    s32 result = -1;

    if (D_800CA2E4->event == 100)
    {
        if (IsNoBossCar())
        {
            D_800CA2E4->func_8006B218(0x42, 0x3E, -1, -1);
        }
        else
        {
            D_800CA2E4->func_8006B218(0x46, -1, -1, -1);
        }
        D_800CA2E4->func_8006B230(-1, -1, -1, -1);
        D_800CA2E4->func_8006B27C(D_800CA2E4->func_8006AD3C());
        D_800CA2E4->func_8006B274(0);
        D_800CA2E4->func_8006B23C(0x1F, 0x25, 0x28, 0x2A, -1, -1, -1, -1);
        return 0;
    }

    SetStep(-1);
    if (IsStepStart())
    {
        D_800E9558 = D_800CA2E4->func_8006C398();
        D_800CA2E4->func_8006A5A0();
        D_800CA2E4->func_8006413C(10);
        D_800CA2E4->unk17C = 0x1E000004;
        D_800CA2E4->unk180 = 0x1E000084;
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
        D_800CA2E4->func_80067208(0x1020001, 17);
        D_800CA2E4->func_80067208(0x1020002, 18);
        D_800CA2E4->func_800670CC(0x14);
        D_800CA2E4->func_8005F018(0);
        D_800CA2E4->func_80069A98(-1);
        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(1), 0);
        if (IsBossCar())
        {
            D_800C5640->func_8001CC90(D_800CA2E4->func_800647CC(1), 1);
            D_800C5640->func_8001CC90(D_800CA2E4->func_800647CC(1), 2);
        }
        D_800CA2E4->func_800672E8(0, 0, D_800CA2E4->func_800647CC(1));
        s32 area = D_800CA2E4->func_8006AD3C();
        D_800C5640->func_8001CE18(0x6AC, 0);
        D_800C5640->func_8001CE18(0x6A0, 0);
        D_800C5640->func_8001CE18(0x69F, 0);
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
        D_800CA2E4->func_8006473C(17, 0x2B, 18, 1);
    }
    if (IsEnd())
    {
        D_800CA2E4->func_8006413C(8);
        if (D_800E9558 != 0)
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
    func_800E631C();

    SetStep(3);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800E955C = 0;
            D_800E9560 = malloc3(0x2000);
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_800643C8() == 0x25)
            {
                if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 0)
                {
                    if (D_800CA2E4->func_80063C58() == 8)
                    {
                        D_800CA2E4->func_8006A574();
                        D_800E9558 = 0;
                        D_800CA2E4->func_8005FAD0(1, 150);
                        D_800C5640->func_8001CE18(0x69F, 0);
                        D_800CA2E4->func_80066434(1, 0);
                        D_800C5640->func_8001CE18(0x6A6, 1);
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 1);
                    }
                }
                else if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 1)
                {
                    D_800CA2E4->func_8006622C(0, NULL, 0x13, D_800CA2E4->func_800647E4(0x1F), 0);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 2);
                }
                else if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 2)
                {
                    if (IsBossSeen())
                    {
                        D_800CA2E4->func_800639C0(1);
                        D_800CA2E4->func_800639C0(2);
                        D_800CA2E4->func_800639C0(3);
                        D_800CA2E4->func_800639C0(4);
                        D_800CA2E4->func_800661D8(D_800CA2E4->func_800647E4(0x1F));
                        if (D_800E9560 != NULL)
                        {
                            free3(D_800E9560);
                        }
                        D_800E9560 = NULL;
                        D_800CA2E4->func_80062EF8(0, 9, D_800CA2E4->func_800647E4(0));
                        ShowPath(D_800E8E18, 60, 30, 0, 18, 0x240);
                        Hold(92);
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 3);
                    }
                }
                else if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 3)
                {
                    if (D_800CA2E4->func_800638D4(0) > 0)
                    {
                        const s16* path = D_800E8E1C;
                        s32 angle = D_800C5640->func_8001CD34(0x680);
                        Vec3 pos;

                        pos.x = D_800C5640->func_8001CD34(0x67A);
                        pos.y = D_800C5640->func_8001CD34(0x67C);
                        pos.z = D_800C5640->func_8001CD34(0x67E);
                        D_800CA2E4->func_80066E94(path, 90, 0, 0, angle, &pos, 0);
                        D_800CA2E4->func_80066BD0(0x22, 0x240);
                        Hold(92);
                        D_800CA2E4->func_8006A5A0();
                        D_800CA2E4->func_8006A108(7, 0);
                        D_800E9558 = 0;
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 4);
                    }
                }
                else if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 4)
                {
                    if (++D_800E955C > 90)
                    {
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(0), 5);
                    }
                }
                else if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(0)) == 5)
                {
                    D_800C5640->func_8001CE18(0x6A6, 0);
                    D_800C5640->func_8001CE18(D_800CA2E4->func_800647BC(0x12), 1);
                    D_800CA2E4->func_800643F4(0x26);
                }
            }
        }
        if (IsEnd())
        {
            if (D_800E9560 != NULL)
            {
                free3(D_800E9560);
            }
        }
    }
    func_800DEC24();
    func_800DF910();
    return result;
}

} // extern "C"
