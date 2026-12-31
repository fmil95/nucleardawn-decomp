#include "gl_09/start.h"

#define FLAG(n) D_800CA2E4->func_800647CC(n)
#define GET_FLAG(n) D_800C5640->func_8001CD64(FLAG(n))
#define KILLED(n) D_800CA2E4->func_800638D4(n)

static s32 D_800E9288; /* frames since the player is seen */
static s32 D_800E928C; /* the player did not come from the previous car */

inline s32 IsFromFront() { return D_800CA2E4->func_80063C2C() == 2 || D_800CA2E4->func_80063C2C() == 0; }
inline s32 IsFirstGroupDead() { return KILLED(0) > 0 && KILLED(1) > 0 && KILLED(2) > 0; }
inline s32 IsAction3(s32 a, s32 b, s32 c) { return IsAction(a) || IsAction(b) || IsAction(c); }

void func_800E55E8(void)
{
    SetStep(-1);
    if (IsStepStart())
    {
        if (IsFromFront())
        {
            D_800E928C = 0;
        }
        else
        {
            D_800E928C = 1;
        }
    }

    SetStep(1);
    if (IsStep())
    {
        if (IsStepStart())
        {
            START_ENEMY(0);
            START_ENEMY(1);
        }
        if (IsStepMain())
        {
            if (GET_FLAG(8) == 1)
            {
                if (IsAction(25))
                {
                    START_ENEMY(2);
                }
            }
            if (IsFirstGroupDead())
            {
                D_800C5640->func_8001CC90(D_800CA2E4->func_800647BC(25), 0);
            }
        }
    }

    SetStep(2);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (D_800E928C == 0)
            {
                START_ENEMY(4);
                if (GetLevel() >= 2)
                {
                    START_ENEMY(3);
                }
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->func_8006376C(4))
            {
                if (GET_FLAG(13) == 0)
                {
                    if (IsAction3(14, 15, 16))
                    {
                        D_800CA2E4->func_8005A920(0, 24, -200, 60, 90);
                        D_800C5640->func_8001CE18(FLAG(13), 1);
                    }
                }
            }
        }
    }

    SetStep(3);
    if (IsStep())
    {
        if (IsStepStart())
        {
            START_ENEMY(5);
            if (GetLevel() >= 2)
            {
                START_ENEMY(6);
            }
            D_800E9288 = 0;
        }
        if (IsStepMain())
        {
            if (IsAction(42))
            {
                if (D_800CA2E4->func_8006393C(16, 1, 1))
                {
                    if (D_800E9288 == 0)
                    {
                        D_800CA2E4->func_8005A920(0, 39, 0, 80, 90);
                        D_800E9288++;
                    }
                    else if (D_800E9288 < 60)
                    {
                        D_800E9288++;
                    }
                    else
                    {
                        D_800CA2E4->func_80064050(600);
                        D_800CA2E4->func_80063A48(16, 0);
                    }
                }
            }
        }
    }

    SetStep(4);
    if (IsStep())
    {
        if (IsStepStart())
        {
            START_ENEMY(8);
        }
        if (IsStepMain())
        {
            if (D_800E928C == 1)
            {
                if (D_800CA2E4->unk76 == 3)
                {
                    START_ENEMY(7);
                }
                if (GetLevel() >= 2)
                {
                    START_ENEMY(9);
                }
            }
        }
    }

    SetStep(5);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                D_800CA2E4->func_800637D4(10, 0);
            }
            START_ENEMY(10);
        }
    }

    SetStep(6);
    if (IsStep())
    {
        if (IsStepStart())
        {
            if (GetLevel() >= 2)
            {
                START_ENEMY(13);
            }
        }
        if (IsStepMain())
        {
            if (D_800CA2E4->unk76 == 2)
            {
                if (D_800CA2E4->func_8006676C(26, 25, -1, -1))
                {
                    START_ENEMY(12);
                }
                if (D_800CA2E4->func_8006676C(22, 59, -1, -1))
                {
                    START_ENEMY(11);
                    if (GetLevel() >= 2)
                    {
                        if (KILLED(12) == 1)
                        {
                            START_ENEMY2(12, 2);
                        }
                    }
                }
                if (KILLED(11) == 1)
                {
                    START_ENEMY2(11, 2);
                }
                if (GetLevel() >= 2)
                {
                    if (KILLED(12) == 2)
                    {
                        START_ENEMY2(12, 3);
                    }
                }
            }
        }
    }
}

void func_800E61A8(void)
{
    s16* step = &D_800CA2E4->step;
    *step = -1;
    Vec3 gunPos = { -188, -408, -520 };
    if (IsStepStart())
    {
        if (D_800CA2E4->func_80064424() >= 3)
        {
            if (GET_FLAG(23) == 0)
            {
                D_800CA2E4->func_80065F7C(61, 30, 34, 0, FLAG(23), 0);
            }
        }
        if (GET_FLAG(6) == 0)
        {
            D_800CA2E4->func_80065F7C(0, 1, 63, 0, FLAG(6), 0);
        }
        if (GET_FLAG(7) == 0)
        {
            D_800CA2E4->func_80065F7C(59, 15, 64, 0, FLAG(7), 0);
        }
        if (GET_FLAG(8) == 0)
        {
            D_800CA2E4->func_80065F7C(61, 30, 90, 0, FLAG(8), 2);
        }
        if (D_800CA2E4->func_80064424() >= 5)
        {
            if (GET_FLAG(28) == 0)
            {
                Vec3 pos;

                pos.x = gunPos.x;
                pos.y = gunPos.y;
                pos.z = gunPos.z;
                D_800CA2E4->func_80066038(2, 1, &pos, 0, FLAG(28), 4);
            }
        }
    }
    if (IsStepMain())
    {
        if (D_800CA2E4->func_80064424() >= 5)
        {
            if (GET_FLAG(28) == 0)
            {
                if (D_800CA2E4->func_8006515C(30, 0))
                {
                    if (D_800CA2E4->func_800653E8(2, 4, 0))
                    {
                        D_800C5640->func_8001CE18(FLAG(28), 1);
                    }
                }
            }
        }
    }

    SetStep(5);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (IsAction(29))
            {
                if (D_800CA2E4->func_8006393C(17, 1, 1))
                {
                    D_800CA2E4->func_80063A48(17, 0);
                    D_800CA2E4->func_8005A920(0, 9, -400, 60, 200);
                }
            }
        }
    }

    SetStep(6);
    if (IsStep())
    {
        if (IsStepMain())
        {
            if (GET_FLAG(5) != 0)
            {
                START_ENEMY(14);
                START_ENEMY(15);
            }
        }
    }
}
