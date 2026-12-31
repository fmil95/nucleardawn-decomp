#include "gl_18/boss.h"
#include <rand.h>
#include <libgte.h>

u32 D_800E6F00[6] = { 0x0C02001F, 0x0C020020, 0x0C020021, 0x0C020022, 0x0C020023, 0x0C020024 }; /* not used */
s16 D_800E6F18[12] = { 162, 162, 162, 162, 162, 162, 162, 162, 162, 162, 162, 0 };

MotionSet D_800E6F30[35] = {
    { 0x8004, { -1, -1, -1 } },
    { 0x8005, { -1, -1, -1 } },
    { 0x8006, { -1, -1, -1 } },
    { 0x8007, { -1, -1, -1 } },
    { 0x8008, { -1, -1, -1 } },
    { 0x9, { 116, -1, -1 } },
    { 0x800A, { -1, -1, -1 } },
    { 0x800B, { -1, -1, -1 } },
    { 0x800C, { -1, -1, -1 } },
    { 0x800D, { -1, -1, -1 } },
    { 0x11, { 20, -1, -1 } },
    { 0x12, { 20, -1, -1 } },
    { 0x13, { 20, -1, -1 } },
    { 0x14, { 21, -1, -1 } },
    { 0x16, { 21, -1, -1 } },
    { 0x8023, { -1, -1, -1 } },
    { 0x8024, { -1, -1, -1 } },
    { 0x8025, { -1, -1, -1 } },
    { 0x8026, { -1, -1, -1 } },
    { 0x8027, { -1, -1, -1 } },
    { 0x8028, { -1, -1, -1 } },
    { 0x8033, { -1, -1, -1 } },
    { 0x8035, { -1, -1, -1 } },
    { 0x8047, { -1, -1, -1 } },
    { 0x8048, { -1, -1, -1 } },
    { 0x8049, { -1, -1, -1 } },
    { 0x50, { 20, 21, -1 } },
    { 0x51, { 21, -1, -1 } },
    { 0x52, { 21, -1, -1 } },
    { 0x53, { 21, -1, -1 } },
    { 0x54, { 21, -1, -1 } },
    { 0x55, { 21, -1, -1 } },
    { 0x56, { 21, -1, -1 } },
    { 0x62, { 608, -1, -1 } },
    { 0xFF, { -1, -1, -1 } },
};

inline Vec3 GetPosition(Enemy* enemy) { return enemy->pos; }

inline s32 IsAtPoint(Enemy* enemy)
{
    s32 point = enemy->unk74->unk00;

    return enemy->unk188 == point;
}

inline s32 GetPlayerMotion() { return D_800CA2E4->unk260->motion; }

/* Something is between the boss and the target */
inline s32 IsBlocked(Boss* boss, LineHit* hit, const Vec3& start, const Vec3& end)
{
    Vec3 from;
    Vec3 to;

    from.x = start.x;
    from.y = start.y;
    from.z = start.z;
    to.x = end.x;
    to.y = end.y;
    to.z = end.z;
    if (D_800CB61C->func_8007669C(0, &from, &to, hit, &boss->collider, 1))
    {
        Vec3* p = &hit->pos;

        to.x = p->x;
        to.y = p->y;
        to.z = p->z;
        s32 x = to.x - from.x;
        s32 z = to.z - from.z;
        s16 distance = SquareRoot0(x * x + z * z);

        return distance < boss->unk230;
    }
    return 1;
}

inline void Strike(Boss* boss, Command* cmd)
{
    cmd->no = 0x304A;
    cmd->unk02 = 3;
    cmd->unk04 = 1;
    cmd->state = 0;
    SVec* r = &boss->rot;
    r->vy += 80;
    boss->lastAction = 13;
}

inline void Walk(Boss* boss, Command* cmd)
{
    cmd->no = 1;
    cmd->data = &boss->way;
    cmd->state = 0;
}

Boss::Boss(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    if (GetLevel() == 0)
    {
        unk2D8 = 6000;
    }
    mWaitWork = 10;
    frame = 0;
    mode = eBb_Default;
    ownSector = sector;
    playerSector = D_800CA2E4->unk260->sector;
    mGuru = 1;
    unk2B4 = 0;
    lastAction = 0;
    stayTime = 0;
    frame = 0;
    ringRow = 0;
    ringNo = 0;
    anger = 0;
    patience = 2;
    unk2E0 = 0;
    area = 0;
    blocked = 0;
    mSideAreaTime = 0;
    unk26 = 0x800;
    switch (GetLevel())
    {
    case 0:
        aimTime = 20;
        shots = 2;
        maxAnger = 800;
        break;
    case 1:
        aimTime = 20;
        shots = 2;
        maxAnger = 600;
        break;
    case 2:
    case 3:
        aimTime = 15;
        shots = 3;
        maxAnger = 400;
        patience = 0;
        mode = eBb_Hard;
        break;
    }
    func_80056624(D_800E6F18);
    way.dir = 0x7FFF;
    func_80056724(D_800E6F30);
    nextAction = 0;
}

/* Starts to shoot: 13, 0: the player is out of reach */
s32 Boss::Shoot(Command* cmd)
{
    LineHit hit;
    Vec3 from = pos;
    Vec3 to = GetPlayerPos();
    s32 aimed;

    if (IsBlocked(this, &hit, from, to) == 1)
    {
        blocked++;
        cmd->state = 0;
        mWaitWork = 20;
        return 0;
    }
    blocked--;
    aimed = 0;
    switch (GetLevel())
    {
    case 0:
        if (D_800CA2E4->func_80063BD0(&collider) != 1)
        {
            aimed = rand() & 3;
        }
        else
        {
            aimed = rand() & 1;
        }
        break;
    case 1:
        aimed = rand() & 1;
        break;
    case 2:
    case 3:
        switch (GetPlayerMotion())
        {
        case 3:
        case 7:
        case 8:
        case 10:
        case 11:
            aimed = 1;
            break;
        default:
            if (D_800CA2E4->func_80063BD0(&collider) == 1)
            {
                aimed = 1;
            }
            else
            {
                aimed = rand() & 1;
            }
            break;
        }
        break;
    }
    if (mSideAreaTime != 0)
    {
        cmd->no = 0x3244;
        cmd->unk02 = 15;
        cmd->unk04 = shots * 3;
    }
    else
    {
        if (aimed)
        {
            cmd->no = 0x3040;
        }
        else
        {
            cmd->no = 0x3244;
        }
        cmd->unk02 = aimTime;
        cmd->unk04 = shots;
    }
    switch (GetLevel())
    {
    case 1:
    case 2:
    case 3:
        cmd->unk02 -= rand() & 5;
        break;
    }
    cmd->state = 0;
    return 13;
}

s32 Boss::Think(s32 no, Command* cmd)
{
    frame++;
    if (mode == eBb_Default)
    {
        switch (GetPlayerMotion())
        {
        case 3:
        case 10:
        case 11:
        case 50:
        case 55:
        case 68:
        case 69:
        case 70:
            anger += 2;
            break;
        }
    }
    else if (mode != eBb_Hard)
    {
        if (anger > 0)
        {
            anger--;
        }
    }
    if (CheckSideArea() == 1)
    {
        no = 0;
        mode = eBb_Chase;
        mWaitWork = 10;
        cmd->state = 0;
        mSideAreaTime = 50;
    }
    s32 angle = rot.vy & 0xFFF;
    DebugPrintColor(0x40, 0xFFFF, "Boss plNear[%d] %d : %d\n", playerSector, goal, angle);
    if (no == 1 && cmd->state == 1)
    {
        if (patience >= 0)
        {
            patience--;
        }
        if (rand() & 1)
        {
            mWaitWork = 1;
            no = 0;
        }
        else
        {
            no = 12;
            unk3C = 0;
            cmd->no = 2;
        }
        cmd->state = 0;
    }
    switch (mode)
    {
    case eBb_Default:
    case eBb_Hard:
        DebugPrintColor(0x40, 0xFF, "eBb_Default:Area %d (mGuru %d)%d - %d \n", area, mGuru, goal, blocked);
        switch (no)
        {
        case 5:
            if (cmd->state == 1)
            {
                no = 0;
                mWaitWork = 2;
                cmd->state = 0;
            }
            break;
        case 0:
            if (anger > maxAnger)
            {
                mode = eBb_SideWinder;
                func_800566C4(0x1B2, 0);
                no = 0;
                mWaitWork = 2;
                cmd->state = 0;
            }
            if (mWaitWork < 0)
            {
                way.time = GetNextSector();
                no = 9;
                Walk(this, cmd);
                nextAction = 0;
            }
            else
            {
                mWaitWork--;
            }
            break;
        case 12:
            if (unk232 != -1 && unk232 < 500)
            {
                Strike(this, cmd);
                no = 13;
            }
            else if (cmd->state == 1)
            {
                if (D_800CA2E4->func_80063BD0(&collider) == 1)
                {
                    unk3C = 0;
                    no = 10;
                    if (rand() & 1)
                    {
                        cmd->no = 0;
                    }
                    else
                    {
                        cmd->no = 1;
                    }
                    cmd->unk02 = -1;
                    cmd->state = 0;
                }
                else if (unk232 != -1)
                {
                    if (unk232 < 500)
                    {
                        Strike(this, cmd);
                        no = 13;
                    }
                    else if (patience >= 0)
                    {
                        no = 0;
                        patience--;
                        mWaitWork = 25;
                    }
                    else
                    {
                        no = Shoot(cmd);
                    }
                }
                else
                {
                    no = 0;
                    if (rand() & 1)
                    {
                        mWaitWork = 10;
                    }
                    else
                    {
                        mWaitWork = 35;
                    }
                }
            }
            break;
        case 10:
            unk200 = -1;
            if (cmd->state == 1 || cmd->state == 2)
            {
                no = 0;
                if (patience < 0)
                {
                    no = 12;
                    unk3C = 0;
                    SetCommand(2, 0, 0, NULL);
                }
                else
                {
                    patience--;
                    mWaitWork = 2;
                }
                unk200 = 5;
            }
            break;
        case 9:
            if (nextAction == 13)
            {
                DebugPrintColor(0x40, 0xFF, "eEmMove - eEmAttack [%d]\n", way.time);
            }
            else
            {
                DebugPrintColor(0x40, 0xFF, "eEmMove - eEmWait [%d]\n", way.time);
            }
            if (unk230 < 500 && lastAction != 13)
            {
                no = 12;
                unk3C = 0;
                SetCommand(2, 0, 0, NULL);
            }
            else if (IsAtPoint(this))
            {
                no = 12;
                unk3C = 0;
                cmd->no = 2;
                cmd->state = 0;
                lastAction = 0;
            }
            break;
        case 13:
            if (cmd->state == 1)
            {
                if ((rand() & 1) == 0)
                {
                    nextAction = 13;
                    way.time = GetNextSector();
                    no = 9;
                    Walk(this, cmd);
                }
                else if (lastAction != 13)
                {
                    no = 12;
                    unk3C = 0;
                    SetCommand(2, 0, 0, NULL);
                    lastAction = 0;
                }
                else
                {
                    no = 0;
                    mWaitWork = 8;
                }
            }
            break;
        }
        break;
    case eBb_None:
        DebugPrintColor(0x40, 0xFF, "Debug mWaitWork  %d\n", mWaitWork);
        if (mWaitWork != 0)
        {
            if (mWaitWork == 1)
            {
                func_8005423C(0x60, -1);
                mWaitWork = 0;
            }
            else
            {
                mWaitWork--;
            }
        }
        else if (IsDamageEnd())
        {
            mWaitWork = 200;
        }
        break;
    case eBb_SideWinder:
        if (anger <= 0)
        {
            mode = eBb_Default;
            func_800566C4(0x1B2, 0);
            no = 0;
            mWaitWork = 10;
            cmd->state = 0;
            break;
        }
        DebugPrintColor(0x40, 0xFF00, "SideWinder %d %d Navi(%d)", ringRow, ringNo, goal);
        if (mGuru != 0)
        {
            DebugPrintColor(0x40, 0xFF, " Mode (Left)\n");
        }
        else
        {
            DebugPrintColor(0x40, 0xFF, " Mode (Right)\n");
        }
        switch (no)
        {
        case 0:
            if (mWaitWork < 0)
            {
                way.time = GetNextSector();
                no = 9;
                Walk(this, cmd);
                if (rand() & 1)
                {
                    unk26 = 0x800;
                }
                else
                {
                    unk26 = 0x500;
                }
            }
            else
            {
                mWaitWork--;
            }
            break;
        case 9:
            if (cmd->state == 2)
            {
                no = 0;
                mWaitWork = 2;
                cmd->state = 0;
            }
            if (unk230 < 500 && unk232 != -1)
            {
                unk3C = 0;
                Strike(this, cmd);
                no = 13;
            }
            else if (IsAtPoint(this))
            {
                ResetMotion(0);
                no = 12;
                cmd->no = 2;
                cmd->state = 0;
            }
            break;
        case 12:
            if (cmd->state == 1)
            {
                if (rand() & 1)
                {
                    no = 0;
                    mWaitWork = 20;
                    cmd->state = 0;
                }
                else
                {
                    no = Shoot(cmd);
                }
            }
            break;
        case 13:
            if (cmd->state == 1)
            {
                no = 0;
                mWaitWork = 5;
                cmd->state = 0;
                if (cmd->no == 0x304A)
                {
                    anger = 0;
                }
            }
            break;
        }
        break;
    case eBb_Chase:
        DebugPrintColor(0x40, 0xFF, "eBb_Default \n");
        switch (no)
        {
        case 0:
            if (mWaitWork < 0)
            {
                no = 9;
                way.time = playerSector;
                Walk(this, cmd);
            }
            else
            {
                mWaitWork--;
            }
            break;
        case 9:
            if (cmd->state == 2)
            {
                ResetMotion(0);
                no = 0;
                mWaitWork = 2;
                cmd->state = 0;
            }
            else if (unk230 < 500 && unk232 != -1)
            {
                unk3C = 0;
                Strike(this, cmd);
                no = 13;
            }
            else if (cmd->state == 1)
            {
                ResetMotion(0);
                no = 12;
                cmd->no = 2;
                cmd->state = 0;
            }
            break;
        case 12:
            if (cmd->state == 1)
            {
                no = Shoot(cmd);
            }
            break;
        case 13:
            if (cmd->state == 1)
            {
                no = 0;
                mode = eBb_Hard;
                mWaitWork = 10;
                cmd->state = 0;
            }
            break;
        }
        break;
    case eBb_Strike:
        switch (no)
        {
        case 0:
            if (mWaitWork < 0)
            {
                Strike(this, cmd);
                no = 13;
                cmd->state = 0;
                mWaitWork = 40;
            }
            else
            {
                mWaitWork--;
            }
            break;
        case 12:
            if (cmd->state == 1)
            {
                Strike(this, cmd);
                no = 13;
            }
            else if (mWaitWork < 0)
            {
                Strike(this, cmd);
                no = 13;
            }
            else
            {
                mWaitWork--;
            }
            break;
        case 13:
            if (cmd->state == 1)
            {
                no = 0;
                mWaitWork = 10;
                cmd->state = 0;
            }
            break;
        }
        break;
    }
    return no;
}

/* The player stays at the side of the car too long */
s32 Boss::CheckSideArea()
{
    s8 sides[28] = { 12, 22, 42, 52, 12, 22, 42, 52, 14, 24, 44, 54, 14, 24, 44, 54, 13, 33, 33, 53, 21, 21, 31, 31, 41, 35, 35, -1 };
    s32 result = 0;
    s32 side;

    ownSector = sector;
    playerSector = D_800CA2E4->unk260->sector;
    ownSide = sides[ownSector];
    playerSide = sides[playerSector];
    side = playerSide % 10;
    if (staySide == side)
    {
        stayTime++;
    }
    else
    {
        staySide = side;
        stayTime = 0;
    }
    DebugPrintColor(0x40, 0xFF00, "mSideAreaTime %d\n", mSideAreaTime);
    if (playerSector == 20 || playerSector == 26)
    {
        mSideAreaTime++;
        if (mSideAreaTime > 255)
        {
            result = 1;
        }
    }
    else
    {
        mSideAreaTime = 0;
    }
    return result;
}

/* Next part of the car to go to */
s32 Boss::GetNextSector()
{
    s8 routes[4][11] = {
        { 1, 2, 5, 6, 17, 20, 21, 22, 23, 24, -1 },
        { 9, 10, 13, 14, 18, 25, 26, -1, -1, -1, -1 },
        { 0, 4, 8, 12, 16, -1, -1, -1, -1, -1, -1 },
        { 3, 7, 19, 11, 15, -1, -1, -1, -1, -1, -1 },
    };
    s8 ring[4][5] = {
        { 0, 1, 2, -1, -1 },
        { 3, 7, 19, 11, -1 },
        { 15, 14, 13, -1, -1 },
        { 12, 8, 16, 4, -1 },
    };
    s8 areas[3][10] = {
        { 22, 23, 1, 2, -1, -1, -1, -1, -1, -1 },
        { 5, 6, 16, 17, 18, 19, 9, 17, -1, -1 },
        { 13, 14, 25, 26, -1, -1, -1, -1, -1, -1 },
    };
    s32 next = 1;
    s32 i;
    s32 j;

    if (blocked > 3)
    {
        next = D_800CA2E4->unk260->sector;
        blocked = 0;
        goal = next;
        return next;
    }
    switch (mode)
    {
    case eBb_Default:
        if (stayTime > 255)
        {
            if (playerSide > 0)
            {
                if (playerSide < 3)
                {
                    if (rand() & 1)
                    {
                        next = 15;
                    }
                    else
                    {
                        next = 6;
                    }
                }
                else if (playerSide < 5)
                {
                    if (rand() & 1)
                    {
                        next = 9;
                    }
                    else
                    {
                        next = 14;
                    }
                }
            }
            stayTime = 127;
        }
        else
        {
            for (i = 0; i < 4; i++)
            {
                for (j = 0; j < 11; j++)
                {
                    if (playerSector == routes[i][j])
                    {
                        goto found;
                    }
                }
            }
        found:
            switch (i)
            {
            case 0:
                next = routes[1][rand() % 6];
                break;
            case 1:
                next = routes[0][rand() % 9];
                break;
            case 2:
                next = routes[3][rand() % 4];
                break;
            case 3:
                next = routes[2][rand() % 4];
                break;
            }
        }
        break;
    case eBb_SideWinder:
        switch (mGuru)
        {
        case 0:
            if (ring[ringRow][ringNo + 1] == -1)
            {
                ringNo = 0;
                if (ringRow + 1 == 4)
                {
                    ringRow = 0;
                }
                else
                {
                    ringRow++;
                }
            }
            else
            {
                ringNo++;
            }
            break;
        case 1:
            if (ringNo > 0)
            {
                ringNo--;
            }
            else
            {
                ringNo = 4;
                ringRow--;
                if (ringRow < 0)
                {
                    ringRow = 3;
                }
                while (ring[ringRow][ringNo] == -1)
                {
                    ringNo--;
                }
            }
            break;
        }
        next = ring[ringRow][ringNo];
        break;
    case eBb_Hard:
    case eBb_Chase:
        mGuru++;
        switch (area)
        {
        case 0:
            next = areas[0][rand() % 3];
            if (mGuru > 7)
            {
                area = 1;
                mGuru = 0;
            }
            break;
        case 1:
            next = areas[1][rand() % 7];
            if (mGuru > 10)
            {
                area = 2;
                mGuru = 0;
            }
            break;
        case 2:
            next = areas[2][rand() % 3];
            if (mGuru > 5)
            {
                area = 0;
                mGuru = 0;
            }
            break;
        default:
            mGuru = 0;
            next = 16;
            break;
        }
        if (next == -1)
        {
            mGuru = 0;
            next = 16;
        }
        break;
    }
    if (sector == next)
    {
        if (D_800CA2E4->unk260->sector != next)
        {
            next = D_800CA2E4->unk260->sector;
        }
        else if (next == 16)
        {
            next = 20;
        }
        else
        {
            next = 16;
        }
    }
    goal = next;
    return next;
}

/* Not used: is there a way between two points? */
inline s32 CheckHitRoom(Boss* boss, const Vec3& from, const Vec3& to)
{
    LineHit hit;

    if (D_800CB61C->func_8007669C(0, (Vec3*)&from, (Vec3*)&to, &hit, &boss->collider, 1) == NULL)
    {
        return 1;
    }
    DebugPrint(1, "CheckHitRoom Setting Error!!\n");
    DebugPrint(1, "Pos ( %d %d ) %d %d  \n", from.x, from.z, hit.unk04, hit.unk06);
    DebugPrint(1, "Pos2( %d %d ) %d %d  \n", to.x, to.z, hit.unk04, hit.unk06);
    return 0;
}

void Boss::Fire()
{
    Matrix muzzle = func_80054530(1, 25, 0);
    Vec3* p = &pos;
    Vec3 target = GetPlayerPos();

    s16 angle = ratan2(target.y - p->y, unk230);
    func_80045694(&muzzle, -angle, shootAngle, 0);
    func_8004607C(&muzzle, 0x400);
    shootAngle = rot.vy & 0xFFF;
    switch (GetLevel())
    {
    case 0:
        new SpreadShot(&muzzle, 0, 42, &collider, shootAngle, 1);
        break;
    case 1:
        if (rand() & 3)
        {
            new SpreadShot(&muzzle, 0, 42, &collider, shootAngle, 1);
        }
        else
        {
            func_80045FDC(&muzzle, -170);
            new SpreadShot(&muzzle, 0, 42, &collider, shootAngle, 0);
            func_80045FDC(&muzzle, 341);
            new SpreadShot(&muzzle, 0, 42, &collider, shootAngle, 0);
        }
        break;
    case 2:
    case 3:
        if (rand() & 1)
        {
            new SpreadShot(&muzzle, 0, 42, &collider, shootAngle, 2);
        }
        else
        {
            new SpreadShot(&muzzle, 0, 42, &collider, 0, 2);
            func_80045FDC(&muzzle, -51);
            new SpreadShot(&muzzle, 0, 42, &collider, shootAngle, 2);
            func_80045FDC(&muzzle, 102);
            new SpreadShot(&muzzle, 0, 42, &collider, 0, 1);
        }
        break;
    }
}

inline s32 IsHard() { return GetLevel() == 2 || GetLevel() == 3; }

/* Attack */
s32 Boss::func_800A6F30(s32 no, Command* cmd)
{
    if (no != unk1EC)
    {
        func_8005423C(0x60, -1);
        cmd->state = 0;
        shootStep = 0;
    }
    switch (cmd->no)
    {
    case 0x3040:
    case 0x3244:
        switch (shootStep)
        {
        case 0:
            if (--cmd->unk02 <= 0)
            {
                func_8005423C(cmd->no >> 8, -1);
                shootStep = 1;
                shootAngle = rot.vy;
                cmd->unk02 = 1;
            }
            break;
        case 1:
            if (--cmd->unk02 <= 0)
            {
                func_8005423C(cmd->no & 0xFF, -1);
                shootStep = 2;
            }
            break;
        case 2:
            if (func_80056CAC(0) == 1)
            {
                func_800A7CF0(-1);
                func_800566C4(0x1AC, 0);
                Fire();
            }
            if (func_80056DB8(1))
            {
                if (cmd->unk04 > 1)
                {
                    if (IsHard())
                    {
                        shootStep = 3;
                        pause = rand() & 10;
                        cmd->unk02 = 0;
                    }
                    else
                    {
                        cmd->unk02 = 2;
                        cmd->unk04--;
                        shootStep = 1;
                    }
                }
                else
                {
                    func_8005423C(cmd->no >> 8, -1);
                    shootStep = 3;
                    cmd->state = 1;
                }
            }
            break;
        case 3:
            if (pause < 0)
            {
                shootStep = 1;
                cmd->unk02 = 5;
                cmd->unk04--;
            }
            else
            {
                pause--;
            }
            break;
        default:
            unk2E0 = 0;
            cmd->state = 1;
            break;
        }
        break;
    case 0x304A:
        switch (shootStep)
        {
        case 0:
            if (--cmd->unk02 <= 0)
            {
                shootStep = 1;
            }
            break;
        case 1:
        {
            func_8005423C((u8)cmd->no, -1);
            SVec* r = &rot;
            shootStep = 2;
            r->vy += 100;
            mWaitWork = 0;
        }
            /* fallthrough */
        case 2:
            func_80056E34(1);
            if (mWaitWork > 20)
            {
                if (cmd->unk04 > 1)
                {
                    shootStep = 1;
                    cmd->unk04--;
                }
                else
                {
                    func_8005423C(cmd->no >> 8, -1);
                    shootStep = 3;
                    cmd->unk02 = 8;
                }
            }
            else
            {
                if (mWaitWork > 5)
                {
                    if (unk232 < 700 && unk232 != -1)
                    {
                        HitInfo* target = &D_800CA2E4->unk260->collider.unk30;

                        func_800787B8(target, 40, GetPosition(this), 0, -1, 0, 0x100);
                    }
                }
                mWaitWork++;
            }
            break;
        case 3:
            if (cmd->unk02 < 0)
            {
                shootStep = 4;
                cmd->state = 1;
            }
            else
            {
                cmd->unk02--;
            }
            break;
        default:
            cmd->state = 1;
            break;
        }
        break;
    }
    return no;
}

inline void SavePos(Vec3* pos)
{
    D_800C5640->func_8001CDEC(0x672, pos->x);
    D_800C5640->func_8001CDEC(0x674, pos->y);
    D_800C5640->func_8001CDEC(0x676, pos->z);
}

/* Death */
s32 Boss::func_800A7314(s32 no, Command* cmd)
{
    if (no != unk1EC)
    {
        unk26C = 0;
    }
    switch (unk26C)
    {
    case 0:
        SavePos(&pos);
        D_800C5640->func_8001CDEC(0x678, collider.unk1A);
        D_800CA2E4->func_80063500(param->unk00);
        func_800566C4(0x1B4, 0);
        func_8005423C(0x50, -1);
        unk3C = 0;
        if (cmd->unk02 <= 90)
        {
            if (cmd->unk02 >= 88)
            {
                Vec3* p = &pos;

                p->x = GetPlayerPos().x;
                p->z = GetPlayerPos().z;
                SVec* r = &rot;
                r->vy = GetPlayerRot().vy;
            }
        }
        unk26C++;
        break;
    case 1:
        func_800A7EC0(1);
        if (IsDamageEnd())
        {
            unk26C++;
        }
        break;
    case 2:
        collider.Disable();
        unk250 = 30;
        unk254 = 1;
        unk258 = 1;
        unk26C++;
        break;
    case 3:
        if (unk250 > 0)
        {
            if (--unk254 == 0)
            {
                unk254 = unk258;
                unk258 -= unk258 > 1;
                if (--unk250 & 1)
                {
                    func_80056FA8(unk184, 1);
                }
                else
                {
                    func_80056FA8(unk184, 0);
                }
            }
        }
        else
        {
            unk26C = 4;
        }
        break;
    default:
        no = 0x400;
        func_80056FA8(unk184, 1);
        cmd->state = 1;
        break;
    }
    return no;
}

/* Leaves the item behind */
s32 Boss::func_800A770C(s32 no, Command* cmd)
{
    if (no != unk1EC || unk270 == 0)
    {
        if (item != -1)
        {
            s32 level = 0;
            switch (GetLevel())
            {
            case 0:
                level = 1;
                break;
            case 1:
                level = 2;
                break;
            case 2:
                level = 4;
                break;
            case 3:
                level = 8;
                break;
            }
            if (itemLevels & level)
            {
                s32 count = (item >> 8) & 0x7F;
                Vec3 p;

                p.Set(&pos);
                p.y -= 50;
                D_800CA2E4->func_80066038(item & 0xFF, count, &p, collider.GetOwner(), 0, 0);
            }
        }
        cmd->state = 0;
        unk270 = 1;
    }
    else
    {
        no = 0x600;
        cmd->state = 0;
    }
    return no;
}

/* Hit */
s32 Boss::func_800A6B14(s32 no, Command* cmd)
{
    if (no != unk1EC)
    {
        ResetMotion(0x10);
        cmd->state = 0;
        unk200 = -1;
        hitTime = 3;
        func_800566C4(0x1B3, 0);
        return no;
    }
    if (hitTime > 0)
    {
        func_800A7EC0(3);
        hitTime--;
    }
    if (IsDamageEnd())
    {
        cmd->state = 1;
        unk200 = 20;
        no = 1;
    }
    return no;
}

Boss::~Boss() {}

/* The compiled code differs in the place of one constant */
INCLUDE_ASM("../asm/gl_18/nonmatchings/gl_18/boss", func_800A7314__4BossiP7Command);
