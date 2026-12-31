#include "gl_26/boss.h"
#include <rand.h>

s16 D_800E99B8[16] = { 13, 14, 23, 26, 32, 26, 25, 24, 12, 13, 14, 23, 21, 30, 21, 12 };
s16 D_800E99D8[16] = { 7, 7, 8, 8, 7, 8, 8, 8, 7, 7, 7, 8, 8, 7, 8, 7 };
s16 D_800E99F8[16] = { 6, 6, 5, 5, 6, 5, 5, 5, 6, 6, 6, 5, 5, 6, 6, 6 };

FloorPos D_800E9A18[2][6] = {
    { { 0, 0 }, { 25, 100 }, { 55, 220 }, { 90, 360 }, { 130, 520 }, { 190, 700 } },
    { { 0, 0 }, { -25, 100 }, { -55, 220 }, { -90, 360 }, { -130, 520 }, { -190, 700 } },
};

FloorPos D_800E9A48[9] = { { 0, 0 }, { -200, -200 }, { 0, 200 }, { -200, 0 }, { 0, -200 }, { -200, 200 }, { 200, 0 }, { 200, -200 }, { 200, 200 } };
FloorPos D_800E9A6C[9] = { { 400, 200 }, { 400, -400 }, { -400, 400 }, { -400, 0 }, { 400, -400 }, { 200, 400 }, { -200, 400 }, { -400, -200 }, { -400, 200 } };
s16 D_800E9A90[6] = { 24, 38, 52, 66, 4096, 4096 };

MotionSet D_800E9A9C[36] = {
    { 0x8001, { -1, -1, -1 } },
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
    { 0x61, { 471, -1, -1 } },
    { 0xFF, { -1, -1, -1 } },
};

s16 D_800E9BBC[14] = { 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 171, 0, 0, 0 };

Boss::Boss(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    wait = 0;
    action = NONE;
    state = DECIDE;
    place = 0;
    hands[0].Identity();
    hands[1].Identity();
    nearRange = GetWeaponRange(32) * 2 / 3;
    middleRange = GetWeaponRange(31) / 2;
    farRange = GetWeaponRange(31) * 3 / 4;
    switch (GetLevel())
    {
    case 0:
        shots = 2;
        delay = 20;
        break;
    case 1:
        shots = 3;
        delay = 15;
        break;
    case 2:
    case 3:
        shots = 6;
        delay = 10;
        break;
    default:
        shots = 2;
        delay = 20;
        break;
    }
    anger = 1;
    rockTime = 0;
    glowTime[1] = 0;
    glowTime[0] = 0;
    glows[0] = new Glow;
    glows[1] = new Glow;
    func_80056624(D_800E9BBC);
    func_80056724(D_800E9A9C);
}

inline s32 IsBetween(s32 n, s32 first, s32 end) { return first <= n && n < end; }

/* Part of the hall where the player is */
inline s32 GetPlayerPlace()
{
    Player* player = D_800CA2E4->unk260;

    if (player->collider.unk1A == 8)
    {
        return 0;
    }
    else if (player->collider.unk1A == 9)
    {
        if (IsBetween(player->sector, 0, 15))
        {
            return 1;
        }
        else if (IsBetween(player->sector, 15, 30))
        {
            return 2;
        }
        return 3;
    }
    return 4;
}

inline s32 IsFacing(Boss* boss) { return ABS(boss->unk234) < 56; }

/* Angle to look along the hall */
inline s32 GetTurn(Boss* boss)
{
    s32 turn = boss->func_800A8598(boss->rot.vy);
    s32 player = boss->func_800A8598(boss->playerAngle);

    if (ABS(player) <= 0x400)
    {
        turn = boss->func_800A8598(-turn);
    }
    else
    {
        turn = boss->func_800A8598(0x800 - turn);
    }
    return turn;
}

s32 Boss::Think(s32 no, Command* cmd)
{
    s32 result = no;
    s32 dist;

    if (unk230 < nearRange)
    {
        dist = NEAR;
    }
    else if (unk230 < middleRange)
    {
        dist = MIDDLE;
    }
    else if (unk230 < farRange)
    {
        dist = FAR;
    }
    else
    {
        dist = OUTSIDE;
    }
    s32 n = wait;
    wait = n <= 0 ? ((u32)n >> 31) + n : n - 1;
    if (result == 0x100 || result == 1)
    {
        wait = 0;
        state = HIT;
    }
    else if (dist != zone)
    {
        wait = 0;
    }
    DrawGlows();
    UpdateRocks();
    if (wait < 0 || (cmd->state == 0 && wait != 0))
    {
        return result;
    }

    s32 next = state;
    action = NONE;
    wait = 1200;
    s32 sight = func_800A8500();
    s32 room = GetPlayerPlace();

    switch (state)
    {
    case DECIDE:
        switch (dist)
        {
        case NEAR:
            if (!(sight & 0x50))
            {
                if (unk230 < 201)
                {
                    next = REST;
                    action = STRIKE;
                    anger = 2;
                }
                else
                {
                    switch (room)
                    {
                    case 1:
                        if (CanShoot(9))
                        {
                            action = STRIKE;
                            next = REST;
                        }
                        else if (IsFacing(this))
                        {
                            action = SHOOT_NEAR;
                            next = REST;
                        }
                        else
                        {
                            action = TURN;
                        }
                        break;
                    case 0:
                    case 2:
                    case 3:
                        if (D_800CA2E4->func_80063BD0(&collider))
                        {
                            if (IsFacing(this))
                            {
                                action = SHOOT_NEAR;
                                next = REST;
                            }
                            else
                            {
                                action = TURN;
                            }
                        }
                        else if (IsFacing(this))
                        {
                            action = SHOOT_NEAR;
                            next = REST;
                        }
                        else
                        {
                            action = GO_BACK;
                        }
                        break;
                    default:
                        action = GO_BACK;
                        break;
                    }
                }
            }
            else
            {
                action = GO_BACK;
            }
            break;
        case MIDDLE:
            if (sector != D_800E99B8[place])
            {
                switch (room)
                {
                case 2:
                case 3:
                    if (IsFacing(this))
                    {
                        action = SHOOT_NEAR;
                        next = REST;
                    }
                    else
                    {
                        action = TURN;
                    }
                    break;
                default:
                    action = WALK;
                    break;
                }
            }
            else if (!(sight & 0x10) || GetLevel() >= 2)
            {
                if (CanShoot(D_800E99D8[place]))
                {
                    next = REST;
                    action = D_800E99D8[place];
                    place++;
                    place %= 16;
                }
                else
                {
                    action = LOOK;
                }
            }
            else
            {
                action = LOOK;
            }
            break;
        case FAR:
            if (sector == D_800E99B8[place])
            {
                if (!(sight & 0x10))
                {
                    if (CanShoot(D_800E99F8[place]))
                    {
                        next = REST;
                        action = D_800E99F8[place];
                        place++;
                        place %= 16;
                    }
                    else
                    {
                        action = LOOK;
                    }
                }
                else
                {
                    action = LOOK;
                }
            }
            else
            {
                action = WALK;
            }
            break;
        case OUTSIDE:
            if (sector != D_800E99B8[place])
            {
                action = WALK;
            }
            else if (CanShoot(SHOOT_UP))
            {
                next = REST;
                action = SHOOT_UP;
                place++;
                place %= 16;
            }
            else
            {
                action = LOOK;
            }
            break;
        }
        break;
    case ANGRY:
        switch (dist)
        {
        case NEAR:
            if (sight & 0x50)
            {
                action = GO_BACK;
            }
            else if (unk230 < 201)
            {
                action = STRIKE;
                next = REST;
            }
            else if (room == 1)
            {
                if (CanShoot(9))
                {
                    action = STRIKE;
                    next = REST;
                }
                else if (IsFacing(this))
                {
                    action = SHOOT_NEAR2;
                    next = REST;
                }
                else
                {
                    action = TURN;
                }
            }
            else if (IsFacing(this))
            {
                action = SHOOT_NEAR2;
                next = REST;
            }
            else
            {
                action = TURN;
            }
            break;
        case MIDDLE:
        case FAR:
        case OUTSIDE:
            if (CanShoot(SHOOT_UP))
            {
                action = SHOOT_UP;
                next = REST;
            }
            else
            {
                action = LOOK;
            }
            break;
        }
        break;
    case HIT:
        next = ANGRY;
        unk200 = -1;
        action = LOOK;
        wait = 0;
        unk26 = 0x900;
        anger = 2;
        break;
    case REST:
        func_8005423C(0x30, -1);
        next = DECIDE;
        result = 0;
        wait = -delay / anger;
        anger = 1;
        unk200 = 0;
        action = NONE;
        unk26 = 0x300;
        break;
    }

    switch (action)
    {
    case NONE:
        break;
    case WALK:
        if (no != 9)
        {
            result = 9;
            goal.time = D_800E99B8[place];
            goal.dir = 0x7FFF;
            SetCommand(1, 0, 0, &goal);
        }
        else if (cmd->state == 1)
        {
            func_8005423C(0x30, -1);
            result = 0;
        }
        break;
    case GO_BACK:
        if (sector == 10)
        {
            func_8005423C(0x30, -1);
            result = 12;
            SetCommand(0, 0, 0, NULL);
        }
        else if (no != 9)
        {
            result = 9;
            goal.time = 10;
            goal.dir = 0x7FFF;
            SetCommand(1, 0, 0, &goal);
        }
        else if (cmd->state == 1)
        {
            func_8005423C(0x30, -1);
            result = 0;
        }
        break;
    case TURN:
        func_8005423C(0x30, -1);
        result = 12;
        SetCommand(0, 0, 0, NULL);
        break;
    case LOOK:
    {
        func_8005423C(0x30, -1);
        s32 turn = GetTurn(this);
        result = 12;
        SetCommand(1, turn, 0, NULL);
        break;
    }
    case SHOOT_UP:
        result = 13;
        SetCommand(5, 15, 30, NULL);
        break;
    case SHOOT_BOTH:
        result = 13;
        SetCommand(6, 15, 1, NULL);
        break;
    case SHOOT_FAN:
        result = 13;
        SetCommand(7, 15, 6, NULL);
        break;
    case SHOOT_AT:
        result = 13;
        SetCommand(8, 15, shots, NULL);
        break;
    case SHOOT_NEAR:
        if (GetLevel() < 2)
        {
            SetCommand(8, 15, 1, NULL);
        }
        else
        {
            SetCommand(8, 15, 2, NULL);
        }
        result = 13;
        break;
    case SHOOT_NEAR2:
        if (GetLevel() < 2)
        {
            SetCommand(8, 15, 2, NULL);
        }
        else
        {
            SetCommand(8, 15, 3, NULL);
        }
        result = 13;
        break;
    case STRIKE:
        result = 13;
        SetCommand(9, 15 / anger, 30, NULL);
        break;
    }
    s32 older = lastState;
    s32 last = state;
    state = next;
    zone = dist;
    olderState = older;
    lastState = last;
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
            switch (GetLevel())
            {
            case 0:
                unk200 = 0;
            case 1:
                unk200 = 5;
            case 2:
                unk200 = 10;
                break;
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
        if (unk23E - rot.vy < 0x400)
        {
            unk200 = -1;
        }
    }
    else if (unk200 < 0)
    {
        unk200 = 0;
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

s32 Boss::func_800A6B14(s32 no, Command* cmd)
{
    if (no != unk1EC)
    {
        unk264 = 0;
    }
    switch (unk264)
    {
    case 0:
        unk3C = 0;
        if (cmd->unk02 > 0)
        {
            func_8005423C(cmd->unk02, -1);
            cmd->state = 0;
            unk200 = -1;
            cmd->unk04 = 1;
        }
        else
        {
            cmd->state = 1;
            no = 1;
            if (GetLevel() != 0)
            {
                unk200 = unk202;
            }
        }
        unk264++;
        break;
    case 1:
        if (cmd->unk04 > 0)
        {
            func_800A7EC0(5);
            cmd->unk04--;
        }
        if (IsDamageEnd())
        {
            cmd->state = 1;
            no = 1;
            unk200 = unk202;
        }
        break;
    default:
        cmd->state = 1;
        no = 1;
        break;
    }
    return no;
}

inline void SavePos(Vec3* pos)
{
    D_800C5640->func_8001CDEC(0x682, pos->x);
    D_800C5640->func_8001CDEC(0x684, pos->y);
    D_800C5640->func_8001CDEC(0x686, pos->z);
}

s32 Boss::func_800A7314(s32 no, Command* cmd)
{
    DrawGlows();
    UpdateRocks();
    if (no != unk1EC)
    {
        collider.Disable();
        unk26C = 0;
        D_800CA2E4->func_80063500(param->unk00);
        SavePos(&pos);
        D_800C5640->func_8001CDEC(0x688, collider.GetOwner());
    }
    switch (unk26C)
    {
    case 0:
    {
        func_800566C4(0x1D9, 0);
        func_8005423C(0x50, -1);
        rot.vy = 0x800;
        unk3C = 0;
        if (unk1E8 != NULL)
        {
            D_800CA2E4->func_80065AD4(unk1E8, 120);
        }
        unk26C = 1;
        unk250 = 0;
        unk254 = 0;
        rockKind = 1;
        break;
    }
    case 1:
        func_800A7EC0(1);
        if (IsDamageEnd())
        {
            unk26C = 0xFF;
        }
        if (D_800E9A90[unk254] - 15 == unk250)
        {
            glowTime[0] = 1;
            glowTime[1] = 1;
        }
        if (D_800E9A90[unk254] == unk250)
        {
            unk254++;
            hands[0].Copy((Matrix*)&func_80054530(0, 31, 0));
            new Shot(&hands[0], collider.GetOwner(), &collider, 2, NULL, -1);
            hands[1].Copy((Matrix*)&func_80054530(1, 31, 0));
            new Shot(&hands[1], collider.GetOwner(), &collider, 2, NULL, -1);
            new Effect(GetParent(), 0x25, unk40, 0, collider.GetOwner(), &hands[0]);
            new Effect(GetParent(), 0x25, unk40, 0, collider.GetOwner(), &hands[1]);
            rockTime = 1;
        }
        unk250++;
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
    }
    else
    {
        no = 0x600;
        cmd->state = 1;
    }
    return no;
}

s32 Boss::ShootUp(s32 no, Command* cmd)
{
    switch (unk294)
    {
    case 0:
        func_8005423C(0x32, -1);
        unk294 = 1;
        rockKind = 0;
        func_800566C4(0x1D7, 0);
        break;
    case 1:
        if (cmd->unk02 <= 0)
        {
            unk294 = 2;
            func_8005423C(0x4A, -1);
        }
        if (cmd->unk02 == 15)
        {
            glowTime[0] = 1;
            glowTime[1] = 1;
        }
        cmd->unk02--;
        break;
    case 2:
        if (func_80056CAC(0) == 1)
        {
            hands[0].Copy((Matrix*)&func_80054530(0, 31, 0));
            new Shot(&hands[0], collider.GetOwner(), &collider, 2, NULL, 25);
            hands[1].Copy((Matrix*)&func_80054530(1, 31, 0));
            new Shot(&hands[1], collider.GetOwner(), &collider, 2, NULL, 25);
            rockTime = 1;
            new Effect(GetParent(), 0x25, unk40, 0, collider.GetOwner(), &hands[0]);
            new Effect(GetParent(), 0x25, unk40, 0, collider.GetOwner(), &hands[1]);
        }
        if (func_80056DB8(1))
        {
            unk294 = 0xFF;
            cmd->state = 1;
        }
        break;
    default:
        cmd->state = 1;
        break;
    }
    return no;
}

inline Player* GetPlayer() { return D_800CA2E4->unk260; }
inline s32 GetPlayerArea() { return D_800CA2E4->unk260->collider.unk1A; }

s32 Boss::ShootBoth(s32 no, Command* cmd)
{
    Vec3 p;

    switch (unk294)
    {
    case 0:
        func_8005423C(0x30, -1);
        unk294 = 1;
    case 1:
        if (cmd->unk02 <= 0)
        {
            unk294 = 2;
            func_8005423C(0x40, -1);
        }
        if (cmd->unk02 == 15)
        {
            glowTime[0] = 1;
            glowTime[1] = 1;
        }
        cmd->unk02--;
        break;
    case 2:
        if (func_80056CAC(0) == 1)
        {
            p = func_80056B2C(0, 31, 0);
            p = AimPoint(&collider.unk30, collider.GetOwner(), p, D_800CA2E4->unk260->collider.unk1A);
            hands[0].SetTrans(Vec3(p));
            func_80045694(&hands[0], 0x400, 0x800, 0);
            new Shot(&hands[0], D_800CA2E4->unk260->collider.unk1A, &collider, 0, NULL, -1);
            new Effect(GetParent(), 0x25, unk40, 0, GetPlayerArea(), &hands[1]);
            p = func_80056B2C(1, 31, 0);
            p = AimPoint(&collider.unk30, collider.GetOwner(), p, D_800CA2E4->unk260->collider.unk1A);
            hands[1].SetTrans(Vec3(p));
            func_80045694(&hands[1], 0x400, 0x800, 0);
            new Shot(&hands[1], D_800CA2E4->unk260->collider.unk1A, &collider, 0, NULL, -1);
            new Effect(GetParent(), 0x25, unk40, 0, GetPlayerArea(), &hands[0]);
        }
        if (func_80056DB8(1))
        {
            unk294 = 0xFF;
            cmd->state = 1;
        }
        break;
    default:
        cmd->state = 1;
        break;
    }
    return no;
}

inline void AddAngle(SVec* rot, s32 n) { rot->vy += n; }

s32 Boss::ShootFan(s32 no, Command* cmd)
{
    Vec3 p;

    switch (unk294)
    {
    case 0:
        if (pos.x >= 0)
        {
            AddAngle(&rot, -227);
            hand = 1;
        }
        else
        {
            AddAngle(&rot, 227);
            hand = 0;
        }
        func_8005423C(0x30, -1);
        unk294 = 1;
    case 1:
        if (cmd->unk02 <= 0)
        {
            unk294 = 2;
            if (hand == 0)
            {
                func_8005423C(0x42, -1);
            }
            else
            {
                func_8005423C(0x43, -1);
            }
        }
        if (cmd->unk02 == 15)
        {
            glowTime[hand] = 1;
        }
        if (cmd->unk02 == 0 && cmd->unk04 >= 2)
        {
            glowTime[hand == 0] = 1;
        }
        cmd->unk02--;
        break;
    case 2:
        if (func_80056CAC(0) == 1)
        {
            p = func_80056B2C(hand, 31, 0);
            p = AimPoint(&collider.unk30, collider.GetOwner(), p, D_800CA2E4->unk260->collider.unk1A);
            hands[hand].SetTrans(Vec3(p));
            func_80045694(&hands[hand], 0x400, rot.GetY(), 0);
            new Shot(&hands[hand], D_800CA2E4->unk260->collider.unk1A, &collider, 0, NULL, -1);
            new Effect(GetParent(), 0x25, unk40, 0, GetPlayerArea(), &hands[hand]);
            hand = hand == 0;
            if (pos.x >= 0)
            {
                AddAngle(&rot, 91);
            }
            else
            {
                AddAngle(&rot, -91);
            }
        }
        if (func_80056DB8(1))
        {
            if (--cmd->unk04 > 0)
            {
                cmd->unk02 = 0;
                unk294 = 1;
            }
            else
            {
                unk294 = 0xFF;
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

s32 Boss::ShootAt(s32 no, Command* cmd)
{
    Vec3 p;

    switch (unk294)
    {
    case 0:
        playerPos = GetPlayerPos();
        playerArea = D_800CA2E4->unk260->collider.unk1A;
        if (pos.x >= 0)
        {
            side = 0;
            hand = 0;
        }
        else
        {
            side = 1;
            hand = 1;
        }
        func_8005423C(0x30, -1);
        unk294 = 1;
    case 1:
        if (cmd->unk02 <= 0)
        {
            unk294 = 2;
            if (hand == 0)
            {
                func_8005423C(0x42, -1);
            }
            else
            {
                func_8005423C(0x43, -1);
            }
        }
        if (cmd->unk02 == 15)
        {
            glowTime[hand] = 1;
        }
        if (cmd->unk02 == 0 && cmd->unk04 >= 2)
        {
            glowTime[hand == 0] = 1;
        }
        cmd->unk02--;
        break;
    case 2:
        if (func_80056CAC(0) == 1)
        {
            p = func_80056B2C(hand, 31, 0);
            p = AimPoint(&collider.unk30, collider.GetOwner(), p, D_800CA2E4->unk260->collider.unk1A);
            hands[hand].SetTrans(Vec3(p));
            func_80045694(&hands[hand], 0x400, rot.vy, 0);
            if (GetLevel() < 2)
            {
                goals[hand].x = GetPlayerPos().x + D_800E9A18[side][cmd->unk04 - 1].x;
                goals[hand].y = GetPlayerPos().y;
                goals[hand].z = GetPlayerPos().z + D_800E9A18[side][cmd->unk04 - 1].z;
            }
            else
            {
                goals[hand].x = GetPlayerPos().x;
                goals[hand].y = GetPlayerPos().y;
                goals[hand].z = GetPlayerPos().z;
            }
            new Shot(&hands[hand], D_800CA2E4->unk260->collider.unk1A, &collider, 1, &goals[hand], -1);
            new Effect(GetParent(), 0x25, unk40, 0, playerArea, &hands[hand]);
            hand = hand == 0;
        }
        if (func_80056DB8(1))
        {
            if (--cmd->unk04 > 0)
            {
                unk294 = 1;
                cmd->unk02 = 0;
            }
            else
            {
                unk294 = 0xFF;
                cmd->state = 1;
            }
        }
        break;
    }
    return no;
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

s32 Boss::Strike(s32 no, Command* cmd)
{
    switch (unk294)
    {
    case 0:
        func_8005423C(0x33, -1);
        unk294 = 1;
        unk3C = 0;
    case 1:
        if (cmd->unk02 <= 0)
        {
            unk294 = 2;
            func_8005423C(0x34, -1);
        }
        if (unk230 < 201)
        {
            unk294 = 3;
        }
        cmd->unk02--;
        break;
    case 2:
    {
        if (cmd->unk04 <= 0 || unk230 < 201)
        {
            unk294 = 3;
        }
        s32 angle = func_800A8598(unk234);
        if (ABS(angle) < unk1DE * 2)
        {
            AddAngle(&rot, angle);
        }
        else
        {
            TurnBy(&rot, angle, unk1DE * 2);
        }
        cmd->unk04--;
        break;
    }
    case 3:
        func_8005423C(0x41, -1);
        func_800566C4(0x1D7, 0);
        unk294 = 4;
    case 4:
        if (func_80056CAC(0) == 1 && unk230 < 201)
        {
            func_800787B8(&D_800CA2E4->unk260->collider.unk30, 32, Vec3(pos), collider.unk1A, -1, 0, 0x100);
        }
        if (func_80056DB8(1))
        {
            unk294 = 0xFF;
            cmd->state = 1;
        }
        break;
    default:
        cmd->state = 1;
        break;
    }
    return no;
}

void Boss::DrawGlows()
{
    Vec3 p;

    if (glowTime[0] > 0)
    {
        p = func_80056B2C(0, 31, 0);
        glows[0]->Draw(&p, collider.unk1A, glowTime[0] * 300);
        if (++glowTime[0] >= 15)
        {
            glowTime[0] = 0;
        }
    }
    if (glowTime[1] > 0)
    {
        p = func_80056B2C(1, 31, 0);
        glows[1]->Draw(&p, collider.unk1A, glowTime[1] * 300);
        if (++glowTime[1] >= 15)
        {
            glowTime[1] = 0;
        }
    }
}

void Boss::UpdateRocks()
{
    Vec3 p[9];
    s32 i;

    if (rockTime > 0)
    {
        rockTime++;
    }
    switch (rockKind)
    {
    case 0:
        if (rockTime == 25)
        {
            func_800566C4(0x1D3, 0);
        }
        if (rockTime >= 30)
        {
            func_800566C4(0x1D2, 0);
            s32 n = rand() % 9;
            for (i = 0; i < 4; i++, n++)
            {
                n %= 9;
                p[i].x = GetPlayerPos().x + D_800E9A48[n + i].x + rand() * 80 / 0x4000 - 80;
                p[i].y = GetPlayerPos().y;
                p[i].z = GetPlayerPos().z + D_800E9A48[i * 2].z + rand() * 80 / 0x4000 - 80;
                p[i + 4].x = GetPlayerPos().x + D_800E9A6C[n + i].x + rand() * 80 / 0x4000 - 80;
                p[i + 4].y = GetPlayerPos().y;
                p[i + 4].z = GetPlayerPos().z + D_800E9A6C[i * 2].z + rand() * 80 / 0x4000 - 80;
            }
            for (i = 0; i < 4; i++)
            {
                new Rock(&p[i], GetPlayerArea(), rand() & 0xF, Rock::BIG);
                new Rock(&p[i + 4], GetPlayerArea(), rand() & 0xF, Rock::MISSED);
            }
            for (i = 0; i < 9; i++)
            {
                p[i].x = GetPlayerPos().x + D_800E9A6C[n + i].x + rand() * 80 / 0x4000 - 80;
                p[i].y = GetPlayerPos().y;
                p[i].z = GetPlayerPos().z + D_800E9A6C[i * 2].z + rand() * 80 / 0x4000 - 80;
                if (p[i].x >= 0)
                {
                    p[i].x += 400;
                }
                else
                {
                    p[i].x -= 400;
                }
            }
            for (i = 0; i < 9; i++)
            {
                new Rock(&p[i], GetPlayer()->collider.unk1A, rand() & 0xF, Rock::LOUD);
            }
            rockTime = 0;
        }
        break;
    case 1:
        if (rockTime == 25)
        {
            func_800566C4(0x1D3, 0);
        }
        if (rockTime >= 10)
        {
            func_800566C4(0x1D2, 0);
            for (i = 0; i < 9; i++)
            {
                p[i].x = GetPos()->x + D_800E9A48[i].x + rand() * 20 / 0x4000 - 20;
                p[i].y = GetPos()->y;
                p[i].z = GetPos()->z + D_800E9A48[i].z + rand() * 20 / 0x4000 - 20;
            }
            for (i = 0; i < 9; i++)
            {
                Vec3* q = &p[i];
                new Rock(&p[i], collider.GetOwner(), rand() & 0x1E, Rock::SMALL);
            }
            for (i = 0; i < 9; i++)
            {
                p[i].x = GetPos()->x + D_800E9A6C[i].x + rand() * 20 / 0x4000 - 20;
                p[i].y = GetPos()->y;
                p[i].z = GetPos()->z + D_800E9A6C[i].z + rand() * 20 / 0x4000 - 20;
                if (p[i].x >= 0)
                {
                    p[i].x += 400;
                }
                else
                {
                    p[i].x -= 400;
                }
            }
            for (i = 0; i < 9; i++)
            {
                new Rock(&p[i], GetPlayer()->collider.unk1A, rand() & 0x1E, Rock::LOUD);
            }
            rockTime = 0;
        }
        break;
    }
}

s32 Boss::CanShoot(s32 action)
{
    s32 result = 0;
    s16 own = func_800A8598(rot.vy);
    s16 player = func_800A8598(playerAngle);

    WeaponInfo* info;
    s16 turn;

    switch (action)
    {
    case SHOOT_UP:
    case SHOOT_BOTH:
    case SHOOT_FAN:
    case SHOOT_AT:
        info = &D_800CBE30[31];
        if (ABS(player) <= 0x400)
        {
            turn = func_800A8598(-own);
        }
        else
        {
            turn = func_800A8598(0x800 - own);
        }
        if (ABS(turn) < info->unk08)
        {
            result = 1;
        }
        break;
    case SHOOT_NEAR:
        info = &D_800CBE30[32];
        turn = unk234;
        if (ABS(turn) < info->unk08)
        {
            result = 1;
        }
        break;
    }
    return result;
}

inline Boss::~Boss()
{
    delete glows[0];
    delete glows[1];
}

inline s32 Boss::func_800A455C() { return 0; }

inline s32 Boss::func_800A6F30(s32 no, Command* cmd)
{
    s32 result = no;

    if (result != unk1EC)
    {
        unk294 = 0;
        if (GetLevel() >= 2)
        {
            unk200 = -1;
        }
    }
    switch (cmd->no)
    {
    case 5:
        result = ShootUp(no, cmd);
        break;
    case 6:
        result = ShootBoth(no, cmd);
        break;
    case 7:
        result = ShootFan(no, cmd);
        break;
    case 8:
        result = ShootAt(no, cmd);
        break;
    case 9:
        result = Strike(no, cmd);
        break;
    }
    return result;
}

inline s32 Boss::func_800A7CF0(s32) {}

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
        func_800566C4(0x1D8, 0);
        break;
    case 11:
    case 12:
        func_800566C4(0x1D8, 0);
        func_800566C4(0x1E, 0);
        break;
    default:
        func_800566C4(0x1D8, 0);
        break;
    }
}

/* The compiled code has one redundant instruction */
INCLUDE_ASM("../asm/gl_26/nonmatchings/gl_26/boss", func_800A7314__4BossiP7Command);
