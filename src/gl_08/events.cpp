#include "gl_08/events.h"

static s16 D_800E80E8; /* state of the switch and the door */

/* The switch or its surroundings are examined */
inline s32 IsSwitchAction() { return IsAction(52) || IsAction(51) || IsAction(50); }

/* Somebody is left in one of the first two groups */
inline s32 IsGroupLeft() { return D_800CA2E4->func_800638D4(5) > 0 || D_800CA2E4->func_800638D4(6) > 0; }

inline void StartGroup(s32 no)
{
    if (D_800CA2E4->func_8006393C(no, 1, 1))
    {
        D_800CA2E4->func_80063A48(no, 0);
    }
}

void func_800E4444(void)
{
    SetStep(5);
    if (IsStep())
    {
        if (IsStepStart())
        {
            D_800E80E8 = 0;
        }
        if (IsStepMain())
        {
            switch (D_800E80E8)
            {
            case 0:
                if (IsAction(34))
                {
                    D_800E80E8 = 1;
                }
                break;
            case 1:
                if (IsSwitchAction())
                {
                    D_800E80E8 = 2;
                }
                break;
            case 2:
                if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(23)) == 0)
                {
                    if (D_800CA2E4->func_8006393C(10, 1, 1))
                    {
                        D_800CA2E4->func_80063A48(10, 0);
                        D_800CA2E4->func_8005A920(0, 56, -400, 60, 90);
                        D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(23), 1);
                    }
                }
                D_800E80E8 = 3;
                break;
            }
        }
    }

    SetStep(6);
    if (IsStep())
    {
        if (IsStepMain())
        {
            GetLevel();
        }
    }
}

void func_800E4750(void)
{
    SetStep(2);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (D_800CA2E4->unk76 == 5)
            {
                if (D_800CA2E4->func_8006393C(3, 1, 1))
                {
                    D_800CA2E4->func_80063A48(3, 0);
                    if (GetLevel() < 2)
                    {
                        D_800CA2E4->func_8005A920(0, 19, 0, 90, 60);
                        D_800CA2E4->func_8006A5CC(60);
                        D_800CA2E4->func_8006A6F8(60);
                        D_800CA2E4->func_80064050(0x10D);
                    }
                }
            }
            switch (GetLevel())
            {
            case 0:
            case 1:
                if (D_800CA2E4->unk76 == 3)
                {
                    StartGroup(0);
                    StartGroup(1);
                }
                break;
            case 2:
            case 3:
                if (D_800CA2E4->unk76 == 3)
                {
                    StartGroup(5);
                    StartGroup(6);
                    if (D_800C5640->func_8001CD64(D_800CA2E4->func_800647CC(1)) == 1)
                    {
                        if (IsGroupLeft())
                        {
                            StartGroup(7);
                        }
                    }
                }
                break;
            }
        }
    }

    SetStep(3);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(4, 0);
            }
            StartGroup(4);
        }
    }
}

s32 func_800E4AEC(SmokeWork* work)
{
    switch (work->step)
    {
    case 0:
        work->r = 127;
        work->g = 110;
        work->b = 40;
        work->scale = 3000;
        work->alpha = 0;
        work->step++;
        break;
    case 1:
        work->unk6E = 100;
        work->y += 20;
        work->alpha += 4;
        if (work->alpha < 0)
        {
            work->alpha = 90;
        }
        work->scale += 250;
        if (work->scale > 12000)
        {
            work->scale = 12000;
        }
        if (work->y > 0)
        {
            work->y = 0;
            work->speedX = (rand() - 0x3FFF) % 30;
            work->speedZ = (rand() - 0x3FFF) % 30;
            work->step++;
        }
        break;
    case 2:
        work->unk6E = 100;
        work->y -= 2;
        work->x += work->speedX;
        work->z += work->speedZ;
        work->alpha -= 2;
        if (work->alpha < 0)
        {
            return 1;
        }
        work->scale += 400;
        if (work->scale > 25000)
        {
            work->scale = 25000;
        }
        break;
    }
    return 0;
}
