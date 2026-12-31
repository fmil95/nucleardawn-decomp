#include "gl_15/boss.h"

s16 D_800E9A18[12] = { 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 179, 0 }; /* sounds of the steps */

MotionSet D_800E9A30[] =
{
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
    { 0xFF, { -1, -1, -1 } },
};

/* The next sector for each one of the first list */
s8 D_800E9B40[32] =
{
    17, 25, 22, 18, 19, 24, 23, 21, 20, 32, 33, 34, 35, 36, 37, 26,
    28, 27, 29, 30, 31, 21, 49, 48, 44, 43, 47, 46, 45, 51, -1, 0,
};

s8 D_800E9B60[32] =
{
    51, 45, 46, 47, 43, 44, 48, 49, 42, 31, 30, 29, 27, 28, 26, 37,
    36, 35, 34, 33, 32, 20, 21, 23, 24, 19, 18, 22, 25, 17, -1, 0,
};

/* The next sector when there is none */
s8 D_800E9B80[12] =
{
    43, 45, 51, 52, 57, 53, 59, 86, -1, 0, 0, 0,
};

s8 D_800E9B8C[16] =
{
    64, 65, 66, 67, 69, 17, 25, 22, 18, 19, 51, 55, 50, 52, 0, 0,
};

SectorSide D_800E9B9C[] =
{
    { 20, 0 },
    { 24, 1 },
    { 42, 2 },
    { 44, 3 },
    { 54, 0 },
    { 57, 1 },
    { 69, 3 },
};

ThrowPlace D_800E9BB8[] =
{
    { 20, 0, 2000 },
    { 24, 1, 2000 },
    { 44, 2, 2000 },
    { 42, 3, 2000 },
    { 55, 6, 1000 },
    { 57, 6, 1000 },
    { 61, 6, 1000 },
    { 65, 7, 1000 },
    { 67, 4, 1000 },
    { 87, 5, 1000 },
    { 54, 5, 1000 },
    { 52, 5, 1000 },
    { 32, 7, 2000 },
    { 34, 4, 2000 },
    { 42, 5, 2000 },
    { 59, 5, 1000 },
    { 68, 5, 1000 },
};

s8 D_800E9C20[8] = { 46, 51, 52, 56, -1, 0, 0, 0 };

Boss::Boss(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    unk1B4 = unk1B0->energy;
    waitTime = 10;
    frame = 0;
    range = GetWeaponInfo(GetWeapon0())->unk06;
    unk26 = 0x400;
    phase = FOLLOW;
    unk2B6 = 0;
    attackFrame = 0;
    turn = 0;
    atEnd = 0;
    attackKind = SHOOT;
    unk2BC = 0;
    attacks = 0;
    unk2D6 = 0x7FFF;
    repeats = 0;
    switch (GetLevel())
    {
    case 0:
        aimTime = 20;
        shots = 2;
        kickTime = 10;
        guardTime = 4;
        break;
    case 1:
        aimTime = 15;
        shots = 3;
        kickTime = 10;
        guardTime = 6;
        break;
    case 2:
    case 3:
        aimTime = 10;
        shots = 2;
        kickTime = 10;
        guardTime = 10;
        break;
    }
    unk2F8 = 0;
    lastDamage = 0;
    damageTime = 0;
    unk1B4 = unk1B0->energy;
    attackTime = 70;
    collider.AddFlags(0x10);
    if (!D_800C5640->func_8001CB9C(0x698, 9))
    {
        entry = 0;
    }
    else
    {
        entry = -1;
    }
    entry = 0;
    func_80056624(D_800E9A18);
    freezeTime = 0;
    damageCount = 0;
    func_80056724(D_800E9A30);
}

/* Quarter that the player is in */
inline s32 GetSide(s16 angle) { return ((angle >> 9) + 1) >> 1; }

/* Is it a quarter to look to? */
inline s16 IsQuarter(s32 side)
{
    s16 found = 0;

    switch (side)
    {
    case 0:
        found = 1;
        break;
    case 1:
        found = 1;
        break;
    case 2:
        found = 1;
        break;
    }
    return found;
}

s32 Boss::GetLook(Command* cmd)
{
    s32 i = 0;

    while (1)
    {
        if (i >= 6)
        {
            break;
        }
        if (D_800E9B9C[i].sector == sector)
        {
            break;
        }
        i++;
    }
    if (i >= 6)
    {
        return 0;
    }
    s32 side = GetSide(playerAngle);
    if (D_800E9B9C[i].side != side)
    {
        return 0;
    }
    cmd->no = 0;
    if (IsQuarter(side))
    {
        cmd->unk02 = 8;
    }
    else
    {
        cmd->unk02 = 7;
    }
    cmd->unk04 = 1;
    cmd->state = 0;
    unk200 = 20;
    return 5;
}

inline s32 Throw(Boss* boss, Command* cmd)
{
    s32 next = 0;

    if (boss->unk238 != 0)
    {
        boss->waitTime = 5;
        cmd->state = 0;
    }
    else
    {
        next = 5;
        cmd->no = 0;
        cmd->unk02 = 42;
        cmd->unk04 = 1;
        cmd->state = 0;
        boss->unk200 = 15;
        boss->waitTime = 0;
    }
    return next;
}

inline s32 Walk(Boss* boss, Command* cmd)
{
    boss->goal = boss->GetGoal(0);
    cmd->no = 1;
    cmd->data = &boss->goal;
    cmd->state = 0;
    boss->playerSector = D_800CA2E4->unk260->sector;
    boss->waitTime = 5;
    return 9;
}

inline s32 IsOldPos(Boss* boss, const Vec3* p) { return boss->oldPos.x == p->x && boss->oldPos.z == p->z; }

inline void Shoot(Boss* boss)
{
    boss->command.no = 0x3244;
    boss->attackKind = Boss::SHOOT_LOW;
    boss->command.unk02 = boss->aimTime;
    boss->command.unk04 = boss->shots - 2;
    boss->command.data = NULL;
    boss->command.state = 0;
    boss->attacks += 2;
}

inline void TurnBy(SVec* rot, s16 angle, s16 n)
{
    if (angle > 0)
    {
        rot->vy += n;
    }
    else
    {
        rot->vy -= n;
    }
}

s32 Boss::Think(s32 no, Command* cmd)
{
    frame++;
    if (unk200 != 0)
    {
        DebugPrintColor(0x40, 0xFF, "mMuteki %d\n", unk200);
    }
    if (damageTime > 0)
    {
        if (lastDamage != 0)
        {
            damageCount++;
        }
        damageTime--;
    }
    else
    {
        damageCount = 0;
    }
    DebugPrintColor(0x40, 0xFF, "mDamageCount %d %d\n", damageCount, unk232);
    if (no != 5 && no != 13 && damageCount > 15)
    {
        if (unk230 < 2500)
        {
            no = Throw(this, cmd);
        }
        else
        {
            no = 13;
            attackKind = SHOOT;
            unk200 = 15;
            switch (GetLevel())
            {
            case 0:
                repeats = 1;
                break;
            case 1:
                repeats = 2;
                break;
            case 2:
            case 3:
                repeats = rand() % 3 + 1;
                break;
            }
            SetCommand(0x3040, aimTime - 2, repeats, 0);
            damageCount = 0;
        }
    }
    if (no == 5 && cmd->unk02 == 42)
    {
        if (abs(unk234) > 180)
        {
            TurnBy(&rot, unk234, 150);
        }
        else if (abs(unk234) > 45)
        {
            TurnBy(&rot, unk234, 40);
        }
        GetRot()->vy %= 0xFFF;
        if (waitTime == 12)
        {
            if (unk238 == 0)
            {
                Vec3 center;
                Vec3 from;
                ((Matrix*)&unk48->GetBone(0)->model->local)->GetTrans(&center);
                from.Set(&center);
                SVec dir = rot;
                new ThrownShot(&from, &dir, &collider, unk230);
                waitTime++;
            }
        }
        else
        {
            waitTime++;
        }
    }
    if (no == 1 && cmd->state == 1)
    {
        unk2BC = 0;
        attacks = 0;
        waitTime = 3;
        if (GetLevel() == 0)
        {
            if (rand() & 3)
            {
                no = 12;
                attackTime = (rand() & 0xFF) + 100;
                func_8005423C(0x30, -1);
                SetCommand(2, 0, 0, 0);
                repeats = 2;
            }
            else
            {
                no = Throw(this, cmd);
            }
        }
        else if (rand() & 1)
        {
            no = Throw(this, cmd);
        }
        else
        {
            no = 12;
            attackTime = (rand() & 0xFF) + 300;
            func_8005423C(0x30, -1);
            SetCommand(2, 0, 0, 0);
            if (rand() & 1)
            {
                repeats = 2;
            }
            else
            {
                repeats = 3;
            }
        }
    }
    if (attackTime < 140)
    {
        phase = FOLLOW;
        attackTime++;
    }
    else
    {
        phase = ATTACK;
    }
    if (attackTime == 1)
    {
        no = Walk(this, cmd);
    }
    if (no == 9)
    {
        if (IsOldPos(this, &pos))
        {
            if (freezeTime > 30)
            {
                GetRot()->vy += unk234;
                no = 0;
                waitTime = 20;
                unk2B6 = 0;
                freezeTime = 0;
            }
            else
            {
                freezeTime++;
            }
        }
        oldPos.Set(&pos);
    }
    else
    {
        freezeTime = 0;
    }
    DebugPrintColor(0x40, 0xFFFF, "mFreezTimeCount  %d\n", freezeTime);
    switch (entry)
    {
    case 0:
        no = 5;
        unk274 = 0;
        unk3C = 0;
        SetCommand(0, 98, 1, 0);
        entry = 1;
    case 1:
        if (cmd->state != 0)
        {
            no = 0;
            waitTime = 10;
            unk2B6 = 0;
            attacks = 0;
            entry = -1;
        }
        break;
    default:
        switch (phase)
        {
        case FOLLOW:
            no = Follow(no, cmd);
            break;
        case SEARCH:
            no = Search(no, cmd);
            break;
        case ATTACK:
            no = Attack(no, cmd);
            break;
        }
        break;
    }
    DebugPrintColor(0x40, 0xFFFF, "mAttackTime Wait[%d] %d\n", attackTime, waitTime);
    return no;
}

s32 Boss::Follow(s32 no, Command* cmd)
{
    if (unk200 == -1)
    {
        unk200 = 20;
    }
    switch (no)
    {
    case 0:
        if (waitTime < 0)
        {
            no = Walk(this, cmd);
        }
        else
        {
            waitTime--;
        }
        break;
    case 9:
        if (cmd->state == 1)
        {
            no = 0;
            waitTime = 10;
            unk2B6 = 0;
            attacks = 0;
        }
        else if (playerSector != D_800CA2E4->unk260->sector)
        {
            no = 0;
            cmd->state = 0;
            waitTime = 1;
        }
        break;
    case 5:
        if (cmd->state == 1)
        {
            no = 0;
            waitTime = 10;
        }
        break;
    case 12:
        if (cmd->state == 1)
        {
            no = 13;
            Shoot(this);
        }
        break;
    case 13:
        if (unk234 < 0)
        {
            GetRot()->vy += 2;
        }
        else
        {
            GetRot()->vy -= 2;
        }
        if (cmd->state == 1)
        {
            if (--repeats > 0)
            {
                no = 13;
                Shoot(this);
                waitTime = 4;
            }
            else
            {
                no = 0;
                waitTime = 2;
            }
        }
        break;
    }
    return no;
}

inline s32 IsInReach(Boss* boss, s32 weapon)
{
    WeaponInfo* info = boss->GetWeaponInfo(weapon);

    return abs(boss->unk234) < info->unk08 && boss->unk230 < boss->Scale(info->unk06 + info->unk0A);
}

s32 Boss::Search(s32 no, Command* cmd)
{
    DebugPrintColor(0x40, 0xFFFF, "mWaitWork Wait[%d] %d %d\n", waitTime, D_800CA2E4->unk260->sector, playerSector);
    if (unk200 == -1)
    {
        unk200 = 20;
    }
    switch (no)
    {
    case 5:
        if (cmd->state == 1)
        {
            no = 0;
            waitTime = 20;
        }
        break;
    case 0:
        if (waitTime < 0)
        {
            if (playerSector != D_800CA2E4->unk260->sector)
            {
                goal = GetGoal(0);
                cmd->no = 1;
                cmd->data = &goal;
                cmd->state = 0;
                no = 9;
                playerSector = D_800CA2E4->unk260->sector;
                waitTime = 20;
            }
            else
            {
                DebugPrintColor(0x40, 0xFF00, "SelectNextPosition %d %d\n", goal, sector);
                goal = GetGoal(0);
                if (goal == sector)
                {
                    if (abs(unk234) > unk1DE + 10)
                    {
                        TurnBy(&rot, unk234, unk1DE);
                        GetRot()->vy %= 0xFFF;
                    }
                    func_8005423C(0x30, -1);
                    no = 0;
                    unk3C = 0;
                    waitTime = 10;
                }
                else
                {
                    cmd->no = 1;
                    cmd->data = &goal;
                    cmd->state = 0;
                    no = 9;
                    playerSector = D_800CA2E4->unk260->sector;
                    waitTime = 5;
                }
            }
        }
        else
        {
            waitTime--;
        }
        break;
    case 9:
        if (cmd->state == 1)
        {
            no = 0;
            if (atEnd == 1)
            {
                unk3C = 0;
                func_8005423C(0x30, -1);
                no = 12;
                cmd->no = 2;
                cmd->state = 0;
                repeats = 3;
            }
            else
            {
                waitTime = 10;
                unk2B6 = 0;
                attacks = 0;
            }
        }
        else
        {
            if (unk232 < 400 && unk232 != -1)
            {
                unk3C = 0;
                no = Kick();
            }
            if (playerSector != D_800CA2E4->unk260->sector)
            {
                no = 0;
                cmd->state = 0;
                waitTime = 1;
            }
        }
        break;
    case 12:
        if (cmd->state == 1)
        {
            waitTime = 0;
            cmd->unk02 = 0;
            if (unk232 > 0 && unk238 == 0)
            {
                attackStep = 0;
                if (IsInReach(this, 37))
                {
                    no = Kick();
                }
                else
                {
                    no = 13;
                    Shoot(this);
                }
            }
            if (cmd->unk02 == 0)
            {
                if (unk232 != -1)
                {
                    no = Throw(this, cmd);
                    repeats = 0;
                }
                else
                {
                    goal = D_800CA2E4->unk260->sector;
                    cmd->no = 1;
                    cmd->data = &goal;
                    cmd->state = 0;
                    no = 9;
                    playerSector = D_800CA2E4->unk260->sector;
                }
            }
        }
        break;
    case 13:
        if (cmd->state == 1)
        {
            if (repeats > 0)
            {
                cmd->no = 2;
                cmd->state = 0;
                no = 12;
                repeats--;
            }
            else
            {
                no = 0;
                waitTime = 8;
                repeats = 0;
            }
        }
        break;
    }
    return no;
}

/* Throws when it stands at a good place */
inline s32 ThrowAt(Boss* boss, Command* cmd)
{
    s32 next;

    if (boss->unk238 != 0)
    {
        next = 0;
    }
    else
    {
        s32 i = 0;
        s32 count = 17;

        while (1)
        {
            if (i >= count)
            {
                break;
            }
            if (D_800E9BB8[i].sector == boss->sector)
            {
                break;
            }
            i++;
        }
        if (i >= count)
        {
            next = 0;
        }
        else
        {
            s32 side = GetSide(boss->playerAngle);
            if (D_800E9BB8[i].side != side)
            {
                next = 0;
            }
            else
            {
                cmd->no = 0;
                cmd->unk02 = 42;
                cmd->unk04 = 1;
                cmd->state = 0;
                boss->unk200 = 10;
                boss->waitTime = 5;
                next = 5;
            }
        }
    }
    return next;
}

s32 Boss::Attack(s32 no, Command* cmd)
{
    s32 i;

    DebugPrintColor(0x40, 0xFFFF, "AttackCheck %d %d \n", attacks, repeats);
    switch (no)
    {
    case 0:
        if (unk200 == -1)
        {
            unk200 = 15;
        }
        if (IsProvoked())
        {
            func_800566C4(0x1E9, 0);
            no = 5;
            unk274 = 0;
            unk3C = 0;
            SetCommand(0, 97, 1, 0);
        }
        else if (waitTime < 0)
        {
            waitTime = 10;
            cmd->state = 0;
            no = 9;
            if (unk232 < 3000 && unk232 != -1)
            {
                SetCommand(8, unk1DC, 0, 0);
            }
            else
            {
                SetCommand(10, unk1DC, 0, 0);
            }
        }
        else
        {
            waitTime--;
        }
        break;
    case 5:
        if (abs(unk234) > 80)
        {
            TurnBy(&rot, unk234, 50);
            GetRot()->vy %= 0xFFF;
        }
        if (cmd->state == 1)
        {
            no = 12;
            SetCommand(2, 0, 0, 0);
            unk274 = 0;
            repeats = 3;
            attacks = 0;
            unk200 = 0;
        }
        break;
    case 12:
        if (cmd->state == 1)
        {
            no = 13;
            Shoot(this);
            waitTime = 0;
        }
        break;
    case 13:
        if (cmd->state == 1)
        {
            if (attackKind == KICK || attackKind == KICK_LOW)
            {
                no = 0;
                attackTime = 0;
                waitTime = 1;
            }
            else if (repeats > 0)
            {
                no = 12;
                SetCommand(2, 0, 0, 0);
                repeats--;
            }
            else
            {
                no = 0;
                waitTime = 6;
                attacks++;
            }
            attacks = 0;
            unk200 = 3;
        }
        break;
    case 9:
        DebugPrintColor(0x40, 0xFFFF, "eEvWalkApr %d \n", unk232);
        if (unk232 < 3000 && unk232 != -1 && cmd->no == 10)
        {
            SetCommand(8, unk1DC, 0, 0);
        }
        if (cmd->no == 8 && IsProvoked())
        {
            no = 5;
            unk274 = 0;
            unk3C = 0;
            SetCommand(0, 97, 1, 0);
            unk200 = -1;
            break;
        }
        if (unk232 < 450 && unk232 != -1)
        {
            unk3C = 0;
            no = Kick();
        }
        if (cmd->state != 0)
        {
            switch (GetLevel())
            {
            case 0:
                if (rand() & 3)
                {
                    no = ThrowAt(this, cmd);
                }
                else
                {
                    no = GetLook(cmd);
                }
                break;
            case 1:
            case 2:
            case 3:
                if (rand() & 1)
                {
                    no = GetLook(cmd);
                }
                else
                {
                    no = ThrowAt(this, cmd);
                }
                break;
            }
            if (no == 0)
            {
                s32 place = sector;
                waitTime = 1;
                for (i = 0; i < 4; i++)
                {
                    if (D_800E9C20[i] == place)
                    {
                        no = 12;
                        SetCommand(2, 0, 0, 0);
                        repeats = 8;
                        attacks = 0;
                    }
                }
            }
        }
        break;
    }
    return no;
}

s32 Boss::GetGoal(s32 kind)
{
    s32 next = -1;
    s32 i = 0;

    switch (phase)
    {
    case FOLLOW:
    case SEARCH:
    {
        s32 player = D_800CA2E4->unk260->sector;
        if (player >= 18 && player < 49)
        {
            s32 no = player;
            for (; D_800E9B40[i] != -1; i++)
            {
                if (D_800E9B40[i] == no)
                {
                    next = D_800E9B60[i];
                    atEnd = 0;
                    break;
                }
            }
        }
        else
        {
            kind = rand() & 7;
            next = D_800E9B80[kind];
            atEnd = 1;
        }
        if (next == -1)
        {
            kind = rand() & 0xE;
            next = D_800E9B8C[kind];
        }
        break;
    }
    }
    return next;
}

s32 Boss::Turn(Command* cmd)
{
    if (turn == 0)
    {
        if (cmd->unk02 == sector)
        {
            attackFrame = 0;
            turn = 0;
            return 0;
        }
        func_8005423C(0, -1);
        unk3C = 0;
        s32 angle = abs(func_800A5208(cmd->unk02, D_800CA2E4->unk260->collider.unk1A));
        if (angle == 0)
        {
            angle = 1;
        }
        turn = abs(angle);
    }
    else
    {
        s32 speed = unk1DE * unk26 >> 8;
        if (turn < speed + 10)
        {
            attackFrame = 0;
            turn = 0;
            unk3C = 1;
            func_80056A6C(sector, cmd->unk02);
            switch (cmd->no)
            {
            case 0:
            case 2:
            case 4:
            case 6:
            case 8:
                func_8005423C(4, -1);
                break;
            case 1:
            case 3:
            case 5:
            case 7:
            default:
                func_8005423C(6, -1);
                break;
            }
            return 0;
        }
        SVec* r = &rot;
        s32 angle = r->vy;
        r->vy = func_800A5208(cmd->unk02, D_800CA2E4->unk260->collider.unk1A) < 0 ? angle - speed : angle + speed;
        GetRot()->vy %= 0xFFF;
        s32 rate = unk26;
        turn -= unk1DE * rate >> 8;
    }
    return 0;
}

/* Shot or kick */
s32 Boss::func_800A6F30(s32 no, Command* cmd)
{
    if (no != unk1EC)
    {
        func_8005423C(cmd->no >> 8, -1);
        cmd->state = 0;
        attackStep = 0;
        unk200 = guardTime;
    }
    switch (attackStep)
    {
    case 0:
        if (--cmd->unk02 <= 0)
        {
            attackStep = 1;
            attackFrame = 0;
            turn = 0;
        }
        break;
    case 1:
        switch (attackKind)
        {
        case SHOOT:
            func_8005423C(0x40, -1);
            cmd->unk04 = 3;
            break;
        case SHOOT_LOW:
            func_8005423C(0x44, -1);
            cmd->unk04 = 3;
            break;
        case KICK:
            func_8005423C(0x41, -1);
            break;
        case KICK_LOW:
            func_8005423C(0x4A, -1);
            break;
        }
        attackFrame = 0;
        waitTime = 0;
        attackStep = 2;
        attacks++;
    case 2:
        switch (attackKind)
        {
        case SHOOT:
        case SHOOT_LOW:
            if (func_80056CAC(0) == 1)
            {
                Matrix muzzle = func_80054530(1, GetWeapon0(), 0);
                Vec3* p = &pos;
                Vec3 target = GetPlayerPos();
                s16 angle = ratan2(target.y - p->y, unk230);
                func_800452A4(&muzzle, -angle, rot.vy + unk234, 0);
                func_8004607C(&muzzle, 0x400);
                new Effect(this, 32, unk40, 0, 0, &muzzle);
                new Effect(this, 30, unk40, 0, 0, &muzzle);
                waitTime = 0;
                func_800A7CF0(GetWeapon0());
                if (unk238 < 4)
                {
                    if (unk238 >= 0)
                    {
                        func_800A4B98(GetWeapon0(), 0);
                    }
                }
            }
            if ((func_80056DB8(0) & func_80056DB8(1)) || waitTime > 5)
            {
                attackStep = 3;
                waitTime = 10;
            }
            else
            {
                waitTime++;
            }
            break;
        case KICK:
            if (attackFrame == 0)
            {
                func_8005423C(0x41, -1);
                attackFrame = 1;
            }
            if (attackFrame == 6)
            {
                func_800566C4(0x91, 0);
            }
            if (attackFrame >= 6 && attackFrame < 30)
            {
                if (unk232 < 800 && unk232 != -1)
                {
                    func_800A4B98(36, 0);
                }
            }
            if ((func_80056DB8(0) & func_80056DB8(1)) || attackFrame > 30)
            {
                attackStep = 3;
                waitTime = 3;
            }
            else
            {
                attackFrame++;
            }
            break;
        case KICK_LOW:
            if (attackFrame == 0)
            {
                func_8005423C(0x4A, -1);
                attackFrame = 1;
            }
            if (attackFrame == 15)
            {
                func_800566C4(0x91, 0);
            }
            if (attackFrame >= 11 && attackFrame < 30)
            {
                if (unk232 < 800 && unk232 != -1)
                {
                    func_800A4B98(37, 0);
                }
            }
            if ((func_80056DB8(0) & func_80056DB8(1)) || attackFrame > 30)
            {
                attackStep = 3;
                waitTime = 3;
            }
            else
            {
                attackFrame++;
            }
            break;
        default:
            DebugPrintColor(0x40, 0xFF, "DataError!\n");
            break;
        }
        break;
    case 3:
        if (waitTime < 0)
        {
            waitTime = 0;
            attackFrame = 0;
            cmd->state = 1;
        }
        else
        {
            waitTime--;
        }
        break;
    }
    return no;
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
        func_800566C4(0x1EB, 0);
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
        if (unk1E8 != NULL)
        {
            D_800CA2E4->func_80065AD4(unk1E8, 120);
        }
        unk26C++;
        break;
    case 1:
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
    {
        func_80056FA8(unk184, 1);
        cmd->state = 1;
        Vec3* p = &pos;
        D_800C5640->func_8001CDEC(0x68A, p->x);
        D_800C5640->func_8001CDEC(0x68C, p->y);
        D_800C5640->func_8001CDEC(0x68E, p->z);
        D_800C5640->func_8001CDEC(0x690, collider.unk1A);
        no = 0x400;
        D_800CA2E4->func_80063500(param->unk00);
        break;
    }
    }
    return no;
}

s32 Boss::func_800A4F30(s32 no)
{
    HitInfo* info = &collider.unk30;
    WeaponInfo* weapon;
    s32 kind;

    if (info->damage != 0)
    {
        lastDamage = info->damage;
        damageTime = 10;
    }
    if (unk200 == 0)
    {
        unk23A = info->damage;
        unk23C = info->weapon;
        unk23E = info->angle;
    }
    else
    {
        unk23A = 0;
    }
    unk200 -= unk200 > 0;
    if (unk1B4 >= unk1B0->energy)
    {
        unk1B4 = unk1B0->energy;
        unk1FE = 0;
    }
    weapon = GetWeaponInfo(unk23C);
    kind = func_800547B8();
    if (kind == -2)
    {
        switch (weapon->unk20)
        {
        case 7:
            break;
        case 9:
            unk1B4 = 0;
            break;
        }
    }
    if (unk23A > 0)
    {
        func_800A8264(unk23C);
        unk1B4 -= unk23A;
        if (unk1B4 <= 0)
        {
            no = 0x300;
            command.unk02 = func_800A493C(info);
            unk200 = -1;
            func_800A7EC0(8);
        }
        else if (kind > 0)
        {
            no = 0x100;
            command.unk02 = kind;
            func_800A7EC0(8);
            unk200 = GetLevel() == 2 ? guardTime + 10 : guardTime + 5;
        }
        if (weapon->unk20 == 7)
        {
            func_800A7EC0(5);
            unk200 = GetLevel() == 2 ? guardTime + 20 : guardTime + 5;
        }
    }
    func_80078C98(info);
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

/* Muzzle flash */
s32 Boss::func_800A7CF0(s32 weapon)
{
    if (weapon != -1)
    {
        Matrix flash = func_80054530(1, weapon, 0);
        Matrix smoke = func_80054530(1, weapon, 1);
        s32 sound = -1;

        switch (weapon)
        {
        case 1:
            break;
        case 36:
        case 37:
            sound = 0x8F;
            break;
        case 38:
            new Effect(32, unk40, collider.GetOwner(), &flash);
            new Effect(30, unk40, collider.GetOwner(), &smoke);
            if (rand() & 1)
            {
                sound = 0x1EC;
            }
            else
            {
                sound = 0x1ED;
            }
            break;
        }
        if (sound > 0)
        {
            func_800566C4(sound, 0);
        }
    }
}

/* The player hits from the front or the back */
s32 Boss::IsProvoked()
{
    s32 kind = 0;

    if (D_800CA2E4->unk260->unk1D4 & 0x20000)
    {
        if (D_800CA2E4->func_80063BD0(&collider))
        {
            switch (func_800A8500())
            {
            case 2:
                kind = 1;
                break;
            case 3:
                kind = 2;
                break;
            default:
                kind = 0;
                break;
            }
        }
        enraged = kind;
    }
    if (GetLevel() == 0)
    {
        kind = 0;
    }
    return kind;
}

/* Hit */
s32 Boss::func_800A6B14(s32 no, Command* cmd)
{
 s32 next = no;
 if (no != unk1EC)
{
        ResetMotion(0x10);
        cmd->state = 0;
        unk200 = -1;
        hitTime = 3;
        func_800566C4(0x1EA, 0);
 return next;
}
if (IsDamageEnd()) { cmd->state = 1; next = 1; }
return next;
}
Boss::~Boss() {}

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/gl_15/nonmatchings/gl_15/boss", __4BossPiPP9EnemyWorkP10EnemyParamii);
}
