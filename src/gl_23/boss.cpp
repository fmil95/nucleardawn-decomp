#include "gl_23/boss.h"
#include <rand.h>

u32 D_800E9DC0[6] = { 0x0C02001F, 0x0C020020, 0x0C020021, 0x0C020022, 0x0C020023, 0x0C020024 }; /* not used */

s16 D_800E9DD8[12] = { 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 0 };

MotionSet D_800E9DF0[35] = {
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
    { 0x8061, { -1, -1, -1 } },
    { 0xFF, { -1, -1, -1 } },
};

inline s32 GetSector(Enemy* enemy) { return enemy->sector; }

inline void Wait(Boss* boss)
{
    boss->ResetMotion(0x30);
    boss->SetCommand(2, 0, 0, NULL);
}

/* The player is where the boss is going */
inline s32 IsAtGoal(Boss* boss)
{
    Player* player = D_800CA2E4->unk260;
    return boss->collider.unk1A == player->collider.unk1A && player->sector == boss->goal;
}

s32 Boss::Shoot(Command* cmd)
{
    cmd->no = 0x3040;
    cmd->unk02 = shots;
    cmd->unk04 = 1;
    cmd->state = 0;
    if (IsAtGoal(this))
    {
        cmd->unk02 >>= 2;
        bursts = 5;
    }
    if (mode == eBb_DamageMode)
    {
        cmd->unk02 >>= 2;
    }
    unk2A8 = 13;
    return 13;
}

s32 Boss::Think(s32 no, Command* cmd)
{
    s32 next;

    frame++;
    if (no == 9 && IsStuck() == 1)
    {
        no = 0;
        mWaitWork = 5;
    }
    if (no == 1 && cmd->state == 1)
    {
        mode = eBb_DamageMode;
        no = 0;
        mWaitWork = 1;
        damaged = 1;
    }
    switch (position)
    {
    case ePos_CarNo4_Bef:
        DebugPrintColor(0x40, 0xFFFF, "ePos_CarNo4_Bef ");
        break;
    case ePos_CarNo5_Bef:
        DebugPrintColor(0x40, 0xFFFF, "ePos_CarNo5_Bef ");
        break;
    case ePos_CarNo6_Bef:
        DebugPrintColor(0x40, 0xFFFF, "ePos_CarNo6_Bef ");
        break;
    case ePos_CarNo6_Aft:
        DebugPrintColor(0x40, 0xFFFF, "ePos_CarNo6_Aft ");
        break;
    case ePos_CarNo5_Aft:
        DebugPrintColor(0x40, 0xFFFF, "ePos_CarNo5_Aft ");
        break;
    case ePos_CarNo4_Aft:
        DebugPrintColor(0x40, 0xFFFF, "ePos_CarNo4_Aft ");
        break;
    }
    DebugPrintColor(0x40, 0xFF, "GetCar %d \n ", collider.unk1A + 1);
    DebugPrintColor(0x40, 0xFF, "mWaitWork %d \n ", mWaitWork);

    switch (mode)
    {
    case eBb_DamageMode:
        no = ThinkDamage(no, cmd);
        DebugPrintColor(0x40, 0xFF, "eBb_DamageMode %d \n ", bursts);
        break;
    case eBb_Default:
        DebugPrintColor(0x40, 0xFF, "eBb_Default %d \n ", bursts);
        switch (no)
        {
        case 5:
            if (cmd->state == 1)
            {
                way.time = GetNextSector();
                no = 9;
                cmd->no = 1;
                cmd->data = &way;
                cmd->state = 0;
                surprised = 0;
            }
            else if (mWaitWork < 0)
            {
                way.time = GetNextSector();
                no = 9;
                cmd->no = 1;
                cmd->data = &way;
                cmd->state = 0;
                surprised = 0;
            }
            else
            {
                mWaitWork--;
            }
            break;
        case 0:
            if (mWaitWork < 0)
            {
                if (surprised == 0 && unk232 != -1 && unk232 < 800)
                {
                    Wait(this);
                    no = 12;
                    bursts = 3;
                    surprised = 1;
                }
                else
                {
                    next = GetNextSector();
                    switch (jump)
                    {
                    case NONE:
                    case TURN:
                        way.time = next;
                        no = 9;
                        cmd->no = 1;
                        cmd->data = &way;
                        cmd->state = 0;
                        surprised = 0;
                        break;
                    case JUMP:
                        if (cmd->state == 2)
                        {
                            jumpAgain = 1;
                            SetCommand(1, jumpSector + 1, jumpArea, NULL);
                        }
                        else
                        {
                            SetCommand(1, jumpSector, jumpArea, NULL);
                        }
                        jump = NONE;
                        no = 11;
                        break;
                    }
                }
            }
            else
            {
                mWaitWork--;
            }
            break;
        case 9:
            if (surprised == 0 && unk232 != -1 && unk232 < 800)
            {
                Wait(this);
                no = 12;
                bursts = 2;
                surprised = 1;
            }
            else if (cmd->state != 0)
            {
                if (damaged == 1)
                {
                    no = 0;
                    damaged = 0;
                    mWaitWork = 2;
                }
                else
                {
                    Wait(this);
                    no = 12;
                    if ((rand() & 3) == 0)
                    {
                        bursts = maxBursts;
                    }
                    else
                    {
                        bursts = 0;
                        func_800566C4(0x1E6, 0);
                    }
                }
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
                if (bursts > 0)
                {
                    bursts--;
                    Wait(this);
                    no = 12;
                }
                else if (GetSector(this) != goal)
                {
                    way.time = goal;
                    no = 9;
                    cmd->no = 1;
                    cmd->data = &way;
                    cmd->state = 0;
                }
                else
                {
                    no = 0;
                    mWaitWork = 5;
                    jump = NONE;
                }
            }
            break;
        case 11:
            switch (cmd->state)
            {
            case 2:
                jumpAgain = 1;
                SetCommand(1, jumpSector + 1, jumpArea, NULL);
                no = 11;
                jump = NONE;
                break;
            case 1:
                no = 0;
                mWaitWork = 15;
                jump = NONE;
                break;
            }
            break;
        }
        break;
    case eBb_3:
        switch (no)
        {
        case 5:
            if (cmd->state == 1)
            {
                no = 0;
                mWaitWork = 100;
            }
            break;
        case 0:
            if (mWaitWork < 0)
            {
                no = 5;
                cmd->no = 0;
                cmd->unk02 = 0x41;
                cmd->unk04 = 1;
                cmd->state = 0;
            }
            else
            {
                mWaitWork--;
            }
            break;
        }
        break;
    }
    return no;
}

s32 Boss::ThinkDamage(s32 no, Command* cmd)
{
    switch (no)
    {
    case 0:
        if (mWaitWork < 0)
        {
            func_8005423C(0x30, -1);
            no = 12;
            SetCommand(2, 0, 0, NULL);
            bursts = 1;
        }
        else
        {
            mWaitWork--;
        }
        break;
    case 12:
        if (cmd->state == 1)
        {
            no = Shoot(cmd);
        }
        break;
    case 13:
        if (cmd->state != 0)
        {
            if (bursts > 0)
            {
                bursts--;
                Wait(this);
                no = 12;
            }
            else
            {
                way.time = goal;
                no = 9;
                cmd->no = 1;
                cmd->data = &way;
                cmd->state = 0;
                mode = eBb_Default;
            }
        }
        break;
    }
    return no;
}

/* Follows the route: next part of the area to go to, -1: none */
s32 Boss::GetNextSector()
{
    s16 start[] = { 3, 19, 21, 17, 19, 25, 43, -1 };
    s16 car4Bef[] = { 3, 19, 43, -1 };
    s16 car5Bef[] = { 1, 7, 10, 14, 17, 19, 25, 26, 28, 31, 32, 35, 43, -1 };
    s16 car6Bef[] = { 1, 19, 43, -1 };
    s16 car6Aft[] = { 42, 19, 1, -1 };
    s16 car5Aft[] = { 43, 32, 29, 25, 15, 16, 7, 1, -1 };
    s16 car4Aft[] = { 43, 19, 1, -1 };
    s16 end[] = { 43, 29, 25, 19, 21, 3, -1 };
    s32 next = 0;

    jump = NONE;
    if (mode == eBb_Default)
    {
        switch (position)
        {
        case ePos_Start:
            next = start[routeIndex];
            if (next == -1)
            {
                position = ePos_CarNo4_Bef;
                jumpArea = 3;
                jumpSector = car4Bef[0];
                routeIndex = 1;
                jump = JUMP;
            }
            else
            {
                routeIndex++;
            }
            break;
        case ePos_CarNo4_Bef:
            next = car4Bef[routeIndex];
            if (next == -1)
            {
                position = ePos_CarNo5_Bef;
                jumpArea = 4;
                jumpSector = car5Bef[0];
                routeIndex = 1;
                jump = JUMP;
            }
            else
            {
                routeIndex++;
            }
            break;
        case ePos_CarNo5_Bef:
            next = car5Bef[routeIndex];
            if (next == -1)
            {
                position = ePos_CarNo6_Bef;
                jumpArea = 5;
                jumpSector = car6Bef[0];
                routeIndex = 1;
                jump = JUMP;
            }
            else
            {
                routeIndex++;
            }
            break;
        case ePos_CarNo6_Bef:
            next = car6Bef[routeIndex];
            if (next == -1)
            {
                position = ePos_CarNo6_Aft;
                jumpSector = car6Aft[0];
                routeIndex = 1;
                jump = TURN;
                next = jumpSector;
            }
            else
            {
                routeIndex++;
            }
            break;
        case ePos_CarNo6_Aft:
            next = car6Aft[routeIndex];
            if (next == -1)
            {
                position = ePos_CarNo5_Aft;
                jumpArea = 4;
                jumpSector = car5Aft[0];
                routeIndex = 1;
                jump = JUMP;
            }
            else
            {
                routeIndex++;
            }
            break;
        case ePos_CarNo5_Aft:
            next = car5Aft[routeIndex];
            if (next == -1)
            {
                position = ePos_CarNo4_Aft;
                jumpArea = 3;
                jumpSector = car4Aft[0];
                routeIndex = 1;
                jump = JUMP;
            }
            else
            {
                routeIndex++;
            }
            break;
        case ePos_CarNo4_Aft:
            next = car4Aft[routeIndex];
            if (next == -1)
            {
                position = ePos_End;
                jumpArea = 2;
                jumpSector = end[0];
                routeIndex = 1;
                jump = JUMP;
            }
            else
            {
                routeIndex++;
            }
            break;
        case ePos_End:
            next = end[routeIndex];
            if (next == -1)
            {
                position = ePos_Start;
                jumpArea = 2;
                jumpSector = start[0];
                routeIndex = 1;
                jump = TURN;
                next = jumpSector;
            }
            else
            {
                routeIndex++;
            }
            break;
        }
    }
    if (next != -1)
    {
        goal = next;
    }
    return next;
}

s32 Boss::Fire()
{
    func_800A7CF0(-1);
    SVec* r = &rot;
    r->vy += unk234;
    s16 angle = r->vy;
    Matrix muzzle = func_80054530(1, 42, 0);
    Vec3 p;
    Vec3 unused; /* takes room on the stack */
    muzzle.GetTrans(&p);
    p.y += 60;
    muzzle.SetTrans(&p);
    func_800452A4(&muzzle, 0, angle, 0);
    func_8004607C(&muzzle, 0x400);
    switch (GetLevel())
    {
    case 0:
        if (unk230 > 1500)
        {
            if (rand() & 3)
            {
                s32 spread = (rand() & 0xFF) | 0x100;
                func_80045FDC(&muzzle, -spread);
                new SpreadShot(&muzzle, collider.GetOwner(), 42, &collider, angle, 3);
                func_80045FDC(&muzzle, spread * 2);
                new SpreadShot(&muzzle, collider.GetOwner(), 42, &collider, angle, 3);
            }
            else
            {
                new SpreadShot(&muzzle, collider.GetOwner(), 42, &collider, angle, 0);
            }
        }
        else
        {
            new SpreadShot(&muzzle, collider.GetOwner(), 42, &collider, angle, 0);
        }
        break;
    case 1:
        if (unk230 > 1000)
        {
            if (rand() & 3)
            {
                s32 spread = (rand() & 0xFF) + 0x80;
                func_80045FDC(&muzzle, -spread);
                new SpreadShot(&muzzle, collider.GetOwner(), 42, &collider, angle, 3);
                func_80045FDC(&muzzle, spread * 2);
                new SpreadShot(&muzzle, collider.GetOwner(), 42, &collider, angle, 4);
            }
            else
            {
                new SpreadShot(&muzzle, collider.GetOwner(), 42, &collider, angle, 0);
            }
        }
        else
        {
            new SpreadShot(&muzzle, collider.GetOwner(), 42, &collider, angle, 0);
        }
        break;
    case 2:
    case 3:
        if (unk230 > 1000)
        {
            if (rand() & 3)
            {
                new SpreadShot(&muzzle, collider.GetOwner(), 42, &collider, angle, 0);
                s32 spread = rand() & 0xFF;
                func_80045FDC(&muzzle, -(spread + 0x80));
                new SpreadShot(&muzzle, collider.GetOwner(), 42, &collider, angle, 4);
                func_80045FDC(&muzzle, spread * 2 + ((rand() & 0x7F) + 0xC0) * 2);
                new SpreadShot(&muzzle, collider.GetOwner(), 42, &collider, angle, 4);
            }
            else
            {
                new SpreadShot(&muzzle, collider.GetOwner(), 42, &collider, angle, 0);
            }
        }
        else
        {
            new SpreadShot(&muzzle, collider.GetOwner(), 42, &collider, angle, 2);
        }
        break;
    }
    return 0;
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
        func_800566C4(0x1E8, 0);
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
            func_80056FA8(unk184, 1);
        }
        break;
    default:
        func_80056FA8(unk184, 1);
        SavePos(&pos);
        D_800C5640->func_8001CDEC(0x678, collider.unk1A);
        no = 0x400;
        D_800CA2E4->func_80063500(param->unk00);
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

/* Does not get to another part of the area any more */
s32 Boss::IsStuck()
{
    s32 stuck = 0;

    if (lastSector == GetSector(this))
    {
        stuckTime++;
        if (stuckTime > 50)
        {
            ResetMotion(0x30);
            switch (position)
            {
            case ePos_Start:
            case ePos_CarNo4_Bef:
            case ePos_CarNo5_Bef:
            case ePos_CarNo6_Bef:
                rot.vy = 0;
                break;
            case ePos_CarNo6_Aft:
            case ePos_CarNo5_Aft:
            case ePos_CarNo4_Aft:
            case ePos_End:
                rot.vy = 0x800;
                break;
            }
            stuckTime = 0;
            stuck = 1;
        }
    }
    else
    {
        lastSector = GetSector(this);
        stuckTime = 0;
    }
    return stuck;
}

/* Jump to another area */
s32 Boss::func_800A6A10(s32 no, Command* cmd)
{
    if (no != unk1EC || jumpAgain == 1)
    {
        jumpAgain = 0;
        if (cmd->unk02 >= 0 && cmd->unk04 >= 0 && !func_80055D10(9, cmd->unk04, cmd->unk02))
        {
            unk3C = 3;
            cmd->state = 0;
            unk200 = -1;
        }
        else
        {
            cmd->state = 2;
        }
    }
    else if (unk38 <= 0)
    {
        func_800566C4(0xAA, 0);
        ResetMotion(0);
        cmd->state = 1;
        unk200 = 5;
    }
    if (cmd->state == 1)
    {
        return 11;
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
        func_800566C4(0x1E7, 0);
    }
    else if (IsDamageEnd())
    {
        cmd->state = 1;
        unk200 = 45;
        no = 1;
    }
    return no;
}

/* Attack */
s32 Boss::func_800A6F30(s32 no, Command* cmd)
{
    if (no != unk1EC)
    {
        func_8005423C(cmd->no >> 8, -1);
        cmd->state = 0;
        shootStep = 0;
    }
    switch (shootStep)
    {
    case 0:
        if (--cmd->unk02 <= 0)
        {
            shootStep = 1;
        }
        break;
    case 1:
        func_8005423C(cmd->no & 0xFF, -1);
        shootStep = 2;
        /* fallthrough */
    case 2:
        if (func_80056CAC(0) == 1)
        {
            Fire();
        }
        if (func_80056DB8(1))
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
                cmd->state = 1;
            }
        }
        break;
    default:
        cmd->state = 1;
        break;
    }
    return no;
}

Boss::~Boss() {}

Boss::Boss(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    mWaitWork = 92;
    frame = 0;
    mode = eBb_Default;
    stuckTime = 0;
    unk2A8 = 0;
    unk2E0 = 0;
    routeIndex = 0;
    jumpAgain = 0;
    bursts = 0;
    damaged = 0;
    surprised = 0;
    jumpSector = 2;
    position = ePos_Start;
    way.dir = 0x7FFF;
    lastSector = GetSector(this);
    switch (GetLevel())
    {
    case 0:
        shots = 10;
        maxBursts = 2;
        break;
    case 1:
        shots = 10;
        maxBursts = 3;
        break;
    case 2:
    case 3:
        shots = 8;
        maxBursts = 3;
        break;
    }
    func_80056624(D_800E9DD8);
    func_80056724(D_800E9DF0);
}
