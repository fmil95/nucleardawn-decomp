#include "gl_24/boss.h"
#include "menu.h"
#include <rand.h>

Place D_800E9178[12][2] = {
    { { -1, 0, 0, 0 }, { -1, 0, 0, 0 } },
    { { 10, 0, 8, 4 }, { 17, 0, 8, 4 } },
    { { 10, 9, 17, 10 }, { 17, 9, 17, 13 } },
    { { 10, 18, 26, 22 }, { 17, 18, 26, 22 } },
    { { 10, 27, 35, 34 }, { 17, 27, 35, 31 } },
    { { 10, 36, 44, 40 }, { 17, 36, 44, 40 } },
    { { 11, 0, 8, 4 }, { 18, 0, 8, 4 } },
    { { 11, 9, 17, 13 }, { 18, 9, 17, 13 } },
    { { 11, 18, 26, 22 }, { 18, 18, 26, 22 } },
    { { 11, 27, 35, 31 }, { 18, 27, 35, 31 } },
    { { 11, 36, 44, 40 }, { 18, 36, 44, 40 } },
    { { -1, 0, 0, 0 }, { -1, 0, 0, 0 } },
};

Place D_800E9238[2][2] = {
    { { 10, 0, 0, 10 }, { 17, 0, 0, 0 } },
    { { 11, 0, 0, 37 }, { 18, 0, 0, 37 } },
};

s16 D_800E9258[8] = { 0, 4, 4, 4, 3, 3, 3, 0 };

MotionSet D_800E9268[35] = {
    { 0x8004, { -1, -1, -1 } },
    { 0x8005, { -1, -1, -1 } },
    { 0x8006, { -1, -1, -1 } },
    { 0x8007, { -1, -1, -1 } },
    { 0x8008, { -1, -1, -1 } },
    { 0x9, { 170, -1, -1 } },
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
    { 0x61, { 449, -1, -1 } },
    { 0xFF, { -1, -1, -1 } },
};

s16 D_800E9380[12] = { 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 166, 0 };

Boss::Boss(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    wait = 0;
    mode = 0;
    state = DECIDE;
    muzzle.Identity();
    nearRange = GetWeaponRange(1) * 2;
    flameRange = GetWeaponRange(45) * 3 / 4;
    middleRange = GetWeaponRange(45) * 5 / 6;
    farRange = GetWeaponRange(46);
    flame = new Flame();
    action = NONE;
    body = NULL;
    func_80056724(D_800E9268);
    func_80056624(D_800E9380);
    switch (GetLevel())
    {
    case 0:
        delay = 30;
        turnSpeed = unk1DE;
        break;
    case 1:
        delay = 20;
        turnSpeed = unk1DE * 5 / 4;
        break;
    case 2:
    case 3:
        delay = 10;
        turnSpeed = unk1DE * 3 / 2;
        break;
    }
}

inline void Stand(Boss* boss)
{
    if (boss->mode & 1)
    {
        boss->func_8005423C(0x32, -1);
    }
    else
    {
        boss->func_8005423C(0x30, -1);
    }
}

s32 Boss::Think(s32 no, Command* cmd)
{
    s32 result = no;
    s32 newZone = zone;
    s32 next;
    s32 side;
    s32 row;
    s32 level;
    s32 turn;
    Place way;

    if (unk230 < nearRange)
    {
        newZone = 0;
    }
    else if (unk230 <= flameRange)
    {
        newZone = 1;
    }
    else if (unk230 <= middleRange)
    {
        if (newZone < 2)
        {
            newZone = 1;
        }
        else
        {
            newZone = 2;
        }
    }
    else if (unk230 < farRange)
    {
        newZone = 2;
    }
    else
    {
        row = GetRow(D_800CA2E4->unk260->collider.unk1A, D_800CA2E4->unk260->sector);
        newZone = 3;
        if (row == -1)
        {
            newZone = 4;
        }
    }

    wait = CountDown(wait);
    canShoot = CanShoot();
    if (result == 0x100 || result == 1)
    {
        wait = 0;
        state = HIT;
    }
    else if (result == 5 && canShoot && unk230 < flameRange)
    {
        wait = 0;
    }
    else if (result == 9 && canShoot && unk230 < flameRange)
    {
        wait = 0;
    }
    else if (newZone != zone)
    {
        wait = 0;
    }
    waveAngle += 2;
    wave = rcos((waveAngle >> 1) & 0xFFF) * 2;
    if (wait < 0 || (cmd->state == 0 && wait != 0))
    {
        return result;
    }

    next = state;
    action = NONE;
    s32 damage = func_800A8500();
    wait = 1200;
    switch (state)
    {
    case DECIDE:
        action = STAND;
        switch (newZone)
        {
        case 0:
            if (damage & 0x10)
            {
                action = STAND;
                wait = 150;
            }
            else if (D_800CA2E4->func_80063BD0(&collider))
            {
                next = WALK;
                action = EVADE;
                wait = 150;
            }
            else if (canShoot)
            {
                next = SHOOT;
                action = FLAME;
            }
            break;
        case 1:
            if (damage & 0x10)
            {
                action = APPROACH;
                next = WALK;
                wait = 150;
            }
            else if (canShoot)
            {
                if (abs(unk234) < 35)
                {
                    next = SHOOT;
                    action = FLAME;
                }
                else
                {
                    action = STAND;
                }
            }
            else if (wave > 0)
            {
                action = STAND;
            }
            else
            {
                action = MOVE;
                next = WALK;
                wait = 150;
            }
            break;
        case 2:
            if (canShoot)
            {
                if (abs(unk234) < 35)
                {
                    next = SHOOT;
                    action = FLAME;
                }
                else
                {
                    action = STAND;
                }
            }
            else if (GetSide(D_800CA2E4->unk260->collider.unk1A) == GetSide(collider.unk1A))
            {
                turn = GetTurn();
                if (turn == 0)
                {
                    action = FIREBALL;
                    next = SHOOT;
                }
                else
                {
                    Stand(this);
                    result = 12;
                    SetCommand(1, turn, 0, NULL);
                    action = NONE;
                }
            }
            else
            {
                if (wave > 0)
                {
                    action = APPROACH;
                    next = WALK;
                    wait = 150;
                }
                else
                {
                    action = MOVE;
                    next = WALK;
                    wait = 150;
                }
            }
            break;
        case 3:
            if (wave > 0)
            {
                action = APPROACH;
                next = WALK;
                wait = 150;
            }
            else
            {
                action = MOVE;
                next = WALK;
                wait = 150;
            }
            break;
        case 4:
            action = MOVE;
            next = WALK;
            wait = 150;
            break;
        }
        break;
    case WALK:
        if (no == 9)
        {
            if (cmd->state >= 0)
            {
                next = DECIDE;
                if (cmd->state >= 3)
                {
                    if (cmd->state == 3)
                    {
                        action = STOP;
                        wait = 150;
                    }
                }
                action = STAND;
            }
            else
            {
                next = DECIDE;
                action = STAND;
            }
        }
        else if (no == 11)
        {
            if (cmd->state == 1)
            {
                next = REST;
                action = NONE;
            }
        }
        else
        {
            next = DECIDE;
            action = STAND;
        }
        break;
    case SHOOT:
        if (cmd->state == 1)
        {
            next = REST;
            action = NONE;
        }
        break;
    case HIT:
        next = DECIDE;
        flame->SetOff();
        action = STAND;
        unk26 = 0x900;
        mode |= 2;
        break;
    case REST:
        Stand(this);
        next = DECIDE;
        level = GetLevel();
        switch (level)
        {
        case 0:
            wait = -30;
            break;
        case 1:
            wait = -15;
            break;
        case 2:
        case 3:
            wait = -5;
            break;
        }
        result = 0;
        action = NONE;
        unk200 = 0;
        break;
    }

    switch (action)
    {
    case NONE:
        break;
    case APPROACH:
    case MOVE:
        side = GetSide(D_800CA2E4->unk260->collider.unk1A);
        row = GetRow(D_800CA2E4->unk260->collider.unk1A, D_800CA2E4->unk260->sector);
        if (row != -1)
        {
            if (collider.GetOwner() == D_800CA2E4->unk260->collider.unk1A)
            {
                result = 9;
                SetCommand(10, 0, 0, NULL);
            }
            else if (side == GetSide(collider.GetOwner()))
            {
                way = GetWay(D_800E9178[row][side].area, D_800E9178[row][side].sector);
                if (way.area == collider.GetOwner())
                {
                    result = 9;
                    goal.time = way.sector;
                    goal.dir = 0x7FFF;
                    SetCommand(1, 0, 0, &goal);
                }
                else
                {
                    result = 11;
                    SetCommand(1, way.sector, way.area, NULL);
                }
            }
            else if (row == GetRow(collider.GetOwner(), sector))
            {
                if (IsBackArea(D_800CA2E4->unk260->collider.unk1A))
                {
                    row--;
                }
                else
                {
                    row++;
                }
                result = 11;
                SetCommand(1, D_800E9178[row][side].sector, D_800E9178[row][side].area, NULL);
            }
            else if (action == APPROACH)
            {
                s32 mySide = GetSide(collider.GetOwner());
                way = GetWay(D_800E9178[row][mySide].area, D_800E9178[row][mySide].sector);
                if (way.area == collider.GetOwner())
                {
                    result = 9;
                    goal.time = way.sector;
                    goal.dir = 0x7FFF;
                    SetCommand(1, 0, 0, &goal);
                }
                else
                {
                    result = 11;
                    SetCommand(1, way.sector, way.area, NULL);
                }
            }
            else
            {
                row = GetRow(collider.GetOwner(), sector);
                result = 11;
                SetCommand(1, D_800E9178[row][side].sector, D_800E9178[row][side].area, NULL);
            }
        }
        else
        {
            row = GetRow(collider.GetOwner(), sector);
            if (side != GetSide(collider.GetOwner()) && row != -1)
            {
                result = 11;
                SetCommand(1, D_800E9178[row][side].sector, D_800E9178[row][side].area, NULL);
            }
            else
            {
                s32 back = IsBackArea(D_800CA2E4->unk260->collider.unk1A);
                way = GetWay(D_800E9238[back][side].area, D_800E9238[back][side].sector);
                if (way.area == collider.unk1A)
                {
                    result = 9;
                    goal.time = way.sector;
                    goal.dir = 0x7FFF;
                    SetCommand(1, 0, 0, &goal);
                }
                else
                {
                    result = 11;
                    SetCommand(1, way.sector, way.area, NULL);
                }
            }
        }
        mode &= ~1;
        break;
    case STAND:
        Stand(this);
        result = 12;
        SetCommand(0, 0, 0, NULL);
        break;
    case EVADE:
        flame->SetOff();
        side = GetSide(collider.GetOwner());
        row = GetRow(collider.GetOwner(), sector);
        if (D_800CA2E4->unk260->collider.unk1A == collider.GetOwner() && row != -1)
        {
            result = 11;
            side = side == 0;
            SetCommand(1, D_800E9178[row][side].sector, D_800E9178[row][side].area, NULL);
            mode &= ~1;
        }
        else
        {
            row = IsBackArea(D_800CA2E4->unk260->collider.unk1A) == 0;
            way = GetWay(D_800E9238[row][side].area, D_800E9238[row][side].sector);
            if (collider.unk1A == way.area)
            {
                result = 9;
                goal.time = way.sector;
                goal.dir = 0x7FFF;
                SetCommand(1, 0, 0, &goal);
            }
            else
            {
                result = 11;
                SetCommand(1, way.sector, way.area, NULL);
            }
        }
        mode &= ~1;
        break;
    case STOP:
        result = 11;
        SetCommand(0, 0, 0, NULL);
        mode &= ~1;
        break;
    case FLAME:
    {
        Vec3* p = &pos;
        Vec3 player = GetPlayerPos();
        if (player.y - p->y > 100)
        {
            mode |= 1;
        }
        if (mode & 1)
        {
            SetCommand(0x3244, delay, 120, NULL);
        }
        else
        {
            SetCommand(0x3040, delay, 120, NULL);
        }
        result = 13;
        mode &= ~2;
        break;
    }
    case FIREBALL:
        turn = 0x324A;
        result = 13;
        SetCommand(turn, delay, 4, NULL);
        mode |= 1;
        break;
    }
    state = next;
    zone = newZone;
    return result;
}

s32 Boss::func_800A4F30(s32 no)
{
    HitInfo* info = &collider.unk30;
    s32 result = no;
    s32 kind;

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
    kind = func_800547B8();
    if (kind == -2)
    {
        switch (GetWeaponInfo(unk23C)->unk20)
        {
        case 9:
            unk1B4 = 0;
            break;
        case 7:
            if (unk200 == 0)
            {
                switch (GetLevel())
                {
                case 0:
                    break;
                case 1:
                    unk200 = 5;
                    break;
                case 2:
                    unk200 = 10;
                    break;
                }
            }
            if (unk23A > 0)
            {
                func_800A7EC0(5);
            }
            break;
        }
    }
    if (result == 13 || result == 0xD00)
    {
        s32 angle = unk23E - rot.vy;
        unk200 = -1;
        s32 turn = func_800A8598(angle) < 0 ? -func_800A8598(angle) : func_800A8598(angle);
        if (turn < 0x400)
        {
            unk23A = 0;
        }
    }
    if (unk23A > 0)
    {
        func_800A8264(unk23C);
        unk1B4 -= unk23A;
        if (unk1B4 < 0)
        {
            result = 0x300;
            command.unk02 = func_800A493C(info);
            unk200 = -1;
        }
        else if (kind > 0)
        {
            result = 0x100;
            command.unk02 = kind;
        }
    }
    func_80078C98(info);
    return result;
}

inline s16 GetSectorRow(s16 sector) { return sector / 3; }

inline void SetTrans(Matrix* m, const ShortPos* pos)
{
    s32 x = pos->GetX();
    s16 y = pos->GetY();
    s16 z = pos->GetZ();

    m->t[0] = x;
    m->t[1] = y;
    m->t[2] = z;
}

inline void PlaceMatrix(Matrix* m, s32 x, s32 y, s32 z, const ShortPos* from)
{
    ShortPos pos = *from;

    SetTrans(m, &pos);
    func_80045694(m, x, y, z);
}

/* Throws a fireball along a part of an area */
inline void Throw(Boss* boss, s16 area, s16 sector, s32 size)
{
    s16 angle = boss->func_800A8598(boss->rot.vy);
    ShortPos* start = D_800CA2E4->func_800646FC(area, sector);

    PlaceMatrix(&boss->muzzle, 0, (Abs(angle) >= 0x400) << 11, 0, start);
    new Fireball(boss->muzzle, boss->collider.GetOwner(), &boss->collider, 20, 280, size);
}

inline void TurnBy(SVec* rot, s32 angle, s32 speed)
{
    s32 y = rot->vy;

    if (angle >= 0)
    {
        if (angle > 0)
        {
            y += speed;
        }
    }
    else
    {
        y -= speed;
    }
    rot->vy = y;
}

inline void AimMatrix(Matrix* m, const MATRIX& from, SVec* rot)
{
    m->Copy((Matrix*)&from);
    func_80045694(m, -0xC0, rot->vy, 0);
}

/* Points the flame thrower to the front */
inline void AimMuzzle(Boss* boss)
{
    AimMatrix(&boss->muzzle, boss->func_80054530(1, 45, 0), &boss->rot);
}

/* Turns to the player at the most by the speed */
inline void Turn(Boss* boss, s16 speed)
{
    s32 angle = Abs(boss->unk234);

    if (angle >= speed / 2)
    {
        if (angle < speed)
        {
            boss->rot.AddY(boss->unk234);
            AimMuzzle(boss);
            boss->flame->SetMatrix(&boss->muzzle);
        }
        else
        {
            TurnBy(&boss->rot, boss->unk234, speed);
            AimMuzzle(boss);
            boss->flame->SetMatrix(&boss->muzzle);
        }
    }
}

inline Player* GetPlayer() { return D_800CA2E4->unk260; }

inline void Hit(HitInfo* target, s32 weapon, const Vec3& pos, s32 area, s32 power)
{
    func_800787B8(target, weapon, pos, area, power, 0, 0x100);
}

/* Attack */
s32 Boss::func_800A6F30(s32 no, Command* cmd)
{
    if (no != unk1EC)
    {
        func_8005423C(cmd->no >> 8, -1);
        cmd->state = 0;
        unk294 = 0;
    }
    if ((cmd->no & 0xFF) != 0x4A)
    {
        Vec3 target;
        Vec3 p;

        switch (unk294)
        {
        case 0:
            if (--cmd->unk02 <= 0)
            {
                unk294 = 1;
            }
            break;
        case 1:
            if (cmd->unk04 > 0)
            {
                func_8005423C((u8)cmd->no, -1);
                unk294 = 2;
            }
            else
            {
                func_8005423C((u8)(cmd->no >> 8), -1);
                unk294 = 3;
                cmd->state = 1;
            }
        case 2:
            if (func_80056CAC(0) == 1)
            {
                AimMuzzle(this);
                flame->Start(collider.unk1A, &muzzle);
                flame->SetOn();
                unk294 = 3;
                func_80056688(0x1C0);
            }
            break;
        case 3:
            cmd->unk04--;
            Turn(this, turnSpeed);
            target = GetPlayerPos();
            target = AimPoint(&collider.unk30, D_800CA2E4->unk260->collider.unk1A, target, collider.unk1A);
            p = Vec3(target);
            if (flame->IsHit(&p))
            {
                HitInfo* hit = &GetPlayer()->collider.unk30;

                Hit(hit, 45, GetPlayerPos(), D_800CA2E4->unk260->collider.unk1A, unk24);
            }
            if (cmd->unk04 <= 0)
            {
                func_8005423C(cmd->no >> 8, -1);
                flame->SetOff();
                unk294 = 4;
                func_80056644();
                cmd->state = 1;
            }
            break;
        default:
            cmd->state = 1;
            break;
        }
    }
    else
    {
        switch (unk294)
        {
        case 0:
            if (--cmd->unk02 <= 0)
            {
                unk294 = 1;
                func_800566C4(0x1C1, 0);
            }
            break;
        case 1:
            func_8005423C((u8)cmd->no, -1);
            unk294 = 2;
        case 2:
            if (func_80056CAC(0) != 1)
            {
                break;
            }
            func_800566C4(0x1BF, 0);
            {
                s16 row = GetSectorRow(GetSector(this));
                Throw(this, collider.GetOwner(), row * 3 + 1, 100);
            }
            unk294 = 3;
        case 3:
            cmd->unk04 -= cmd->unk04 > 0;
            if (cmd->unk04 != 0)
            {
                func_800A7CF0(-1);
                s16 area = collider.unk1A;
                s16 row = GetSectorRow(GetSector(this));
                s32 first = (s16)(row * 3);
                s16 to;
                if (cmd->unk04 != 3)
                {
                    if (cmd->unk04 == 2)
                    {
                        to = first + 2;
                    }
                    else
                    {
                        to = first + 1;
                    }
                }
                else
                {
                    to = first;
                }
                Throw(this, area, to, 50);
            }
            if (func_80056DB8(1))
            {
                if (cmd->unk04 >= 2)
                {
                    unk294 = 1;
                    cmd->unk04--;
                }
                else
                {
                    func_8005423C(cmd->no >> 8, -1);
                    unk294 = 3;
                    cmd->state = 1;
                }
            }
            break;
        default:
            cmd->state = 1;
            break;
        }
    }
    return no;
}

/* For the script */
inline void SavePos(Vec3* pos)
{
    D_800C5640->func_8001CDEC(0x67A, pos->x);
    D_800C5640->func_8001CDEC(0x67C, pos->y);
    D_800C5640->func_8001CDEC(0x67E, pos->z);
}

/* Death */
s32 Boss::func_800A7314(s32 no, Command* cmd)
{
    if (no != unk1EC)
    {
        cmd->unk02 = 10;
        unk26C = 2;
    }
    switch (unk26C)
    {
    case 2:
        ResetMotion(0x61);
        D_800CA2E4->func_80063500(param->unk00);
        SavePos(&pos);
        D_800C5640->func_8001CDEC(0x680, collider.unk1A);
        unk26C++;
        break;
    case 3:
        if (cmd->unk02 <= 0)
        {
            unk26C++;
        }
        cmd->unk02--;
        break;
    case 4:
        func_800566C4(0x1C3, 0);
        func_8005423C(0x50, -1);
        unk3C = 0;
        Explode(1);
        unk250 = 0;
        unk26C++;
        break;
    case 5:
        switch (rand() & 3)
        {
        case 0:
        case 1:
            D_800C8978->func_80040210(5);
            break;
        case 2:
            D_800C8978->func_80040210(2);
            break;
        }
        if (unk250 > 60)
        {
            unk26C++;
        }
        unk250++;
        break;
    case 6:
        if (IsDamageEnd())
        {
            unk26C++;
        }
        break;
    default:
        collider.Disable();
        func_80056FA8(unk184, 1);
        no = 0x400;
        cmd->state = 1;
        break;
    }
    return no;
}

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
                D_800CA2E4->func_80066038(item & 0xFF, (item >> 8) & 0x7F, &pos, collider.unk1A, 0, 0);
            }
        }
        cmd->state = 0;
        unk270 = 1;
        cmd->unk02 = 100;
    }
    else
    {
        no = 0x600;
        if (body != NULL)
        {
            body->brightness = cmd->unk02;
        }
        cmd->unk02 -= cmd->unk02 > 0;
        if (cmd->unk02 == 0)
        {
            delete body;
            body = NULL;
        }
        cmd->state = 1;
    }
    return no;
}

inline Boss::~Boss()
{
    if (flame != NULL)
    {
        flame->Stop();
    }
    delete body;
}

inline s32 Boss::func_800A455C() { return 0; }

/* Sound of a hit */
inline s32 Boss::func_800A8264(s32 weapon)
{
    switch (weapon)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        func_800566C4(0x211, 0);
        func_800566C4(0x1C2, 0);
        break;
    case 11:
    case 12:
        func_800566C4(0x1C2, 0);
        func_800566C4(0x1E, 0);
        break;
    default:
        func_800566C4(0x1C2, 0);
        break;
    }
}

inline s32 Boss::GetFirstRow(s32 area)
{
    s32 row = 0;

    switch (area)
    {
    case 10:
    case 17:
        row = 1;
        break;
    case 11:
    case 18:
        row = 6;
        break;
    case 8:
    case 9:
    case 12:
        row = 0;
        break;
    }
    return row;
}

inline s32 Boss::GetSide(s32 area)
{
    s32 side = 0;

    if (area < 8)
    {
    }
    else if (area < 13)
    {
    }
    else if (area < 19)
    {
        side = area >= 17;
    }
    return side;
}

/* Angle to turn by to face along the arena, 0: already does */
inline s32 Boss::GetTurn()
{
    s16 angle = func_800A8598(rot.vy);
    s16 target = func_800A8598(playerAngle);

    s16 turn;

    if (Abs(target) <= 0x400)
    {
        turn = func_800A8598(-angle);
    }
    else
    {
        turn = func_800A8598(0x800 - angle);
    }
    if (Abs(turn) < 34)
    {
        return 0;
    }
    return turn;
}

inline s32 Boss::CanShoot()
{
    WeaponInfo* weapon = &D_800CBE30[45];

    if (unk232 > 0 && unk1B4 > 0 && (unk234 < 0 ? -unk234 : unk234) < weapon->unk08 &&
        unk230 < (weapon->unk06 + weapon->unk0A) * collider.unk30.GetRange())
    {
        return 1;
    }
    return 0;
}

/* The far half of the arena */
inline s32 Boss::IsBackArea(s32 area)
{
    s32 result = 0;

    switch (area)
    {
    case 11:
    case 12:
    case 18:
        result = 1;
        break;
    }
    return result;
}

s32 Boss::GetRow(s32 area, s32 sector)
{
    s32 row = GetFirstRow(area);
    s32 side = GetSide(area);

    while (D_800E9178[row][side].area == area)
    {
        if (sector >= D_800E9178[row][side].firstSector && sector <= D_800E9178[row][side].lastSector)
        {
            break;
        }
        row++;
    }
    if (D_800E9178[row][side].area == area)
    {
        return row;
    }
    return -1;
}

Place Boss::GetWay(s32 area, s32 to)
{
    Place way;

    way.area = collider.GetOwner();
    way.firstSector = 0;
    way.lastSector = 0;
    way.sector = GetSector(this);
    if (area == collider.GetOwner())
    {
        way.sector = to;
    }
    else
    {
        s32 side = GetSide(area);
        s32 row = GetRow(area, to);
        s32 mySide = GetSide(collider.unk1A);
        s32 myRow = GetRow(collider.unk1A, sector);

        if (row == -1)
        {
            row = GetRow(D_800E9238[IsBackArea(area)][side].area, D_800E9238[IsBackArea(area)][side].sector);
        }
        if (myRow == row)
        {
            way.area = area;
            way.sector = D_800E9178[myRow][side].sector;
        }
        else
        {
            if (row < myRow)
            {
                way.area = D_800E9178[myRow - 1][mySide].area;
                way.sector = D_800E9178[myRow - 1][mySide].sector;
            }
            else
            {
                way.area = D_800E9178[myRow + 1][mySide].area;
                way.sector = D_800E9178[myRow + 1][mySide].sector;
            }
        }
    }
    return way;
}

void Boss::Explode(s32)
{
    Vec3 p;

    p.x = unk48->GetBone(0)->model->local.t[0];
    p.y = unk48->GetBone(0)->model->local.t[1];
    p.z = unk48->GetBone(0)->model->local.t[2];
    func_800566C4(0x1C4, 0);
    new Effect(D_800CA374, 0x27, unk40, 0x91, collider.GetOwner(), 0, p);
    body = new FadingBody(D_800C8004, 0x7FFF, 6);
    body->func_800A8E68(&unk48->list.bones[1].model, 0);
    body->func_800A8E68(&unk48->list.bones[5].model, 1);
    body->func_800A8E68(&unk48->list.bones[6].model, 2);
    body->func_800A8E68(&unk44->list.bones[1].model, 3);
    body->func_800A8E68(&unk44->list.bones[3].model, 4);
    body->func_800A8E68(&unk44->list.bones[4].model, 5);
    body->brightness = 100;
    s32 n = ((BodyInfo*)unk184)->unk30;
    body->pri = n;
}

/* The compiled code differs in the order of a few instructions */
INCLUDE_ASM("../asm/gl_24/nonmatchings/gl_24/boss", func_800A6F30__4BossiP7Command);

INCLUDE_ASM("../asm/gl_24/nonmatchings/gl_24/boss", func_800A7314__4BossiP7Command);
