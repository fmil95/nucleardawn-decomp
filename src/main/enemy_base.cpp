#pragma implementation

#include "main/enemy_base.h"
#include <libgte.h>

/* how likely the player is hit, for each posture */
u8 D_800CEC58[52] = {
    112, 80, 64, 32, 16, 96, 80, 64, 96, 80, 96, 80, 64, 112, 80, 64, 64, 64, 64, 64, 96, 80,
    64, 32, 16, 96, 80, 64, 96, 80, 96, 80, 64, 96, 80, 64, 64, 64, 64, 64, 128, 128, 128, 128,
    128, 128, 128, 128, 128, 128, 0, 0,
};

/* motions of the death: hit from the front, from the back */
s16 D_800CEC8C[64][2] = {
    { 81, 80 },
    { 81, 80 },
    { 84, 84 },
    { 85, 85 },
    { 83, 82 },
    { 83, 82 },
    { 84, 84 },
    { 85, 85 },
    { 86, 86 },
    { 83, 82 },
    { 84, 84 },
    { 85, 85 },
    { 81, 80 },
    { 81, 80 },
    { 84, 84 },
    { 85, 85 },
    { 86, 82 },
    { 83, 82 },
    { 84, 84 },
    { 85, 85 },
    { 86, 82 },
    { 86, 82 },
    { 84, 84 },
    { 85, 85 },
    { 86, 80 },
    { 81, 80 },
    { 81, 80 },
    { 83, 82 },
    { 83, 82 },
    { 83, 82 },
    { 84, 84 },
    { 85, 85 },
    { 86, 82 },
    { 83, 82 },
    { 84, 84 },
    { 85, 85 },
    { 83, 82 },
    { 83, 82 },
    { 83, 82 },
    { 83, 82 },
    { 83, 82 },
    { 83, 82 },
    { 83, 82 },
    { 83, 82 },
    { 83, 82 },
    { 83, 82 },
    { 83, 82 },
    { 83, 82 },
    { 88, 88 },
    { 88, 88 },
    { 88, 88 },
    { 88, 88 },
    { 89, 89 },
    { 89, 89 },
    { 89, 89 },
    { 89, 89 },
    { 90, 90 },
    { 90, 90 },
    { 90, 90 },
    { 90, 90 },
    { 87, 87 },
    { 87, 87 },
    { 87, 87 },
    { 87, 87 },
};

s16 D_800CED8C[4] = { 128, 256, 320, 384 }; /* strength of the shots in each difficulty */
s32 D_800CED94[4] = { 131076000, 65538000, 268439552, 105907792 }; /* volume of the shots */

inline s32 Enemy::func_800A8598(s32 angle)
{
    if (angle > 0x800)
    {
        angle = func_800A8598(angle - 0x1000);
    }
    else if (angle < -0x800)
    {
        angle = func_800A8598(angle + 0x1000);
    }
    return angle;
}


extern "C" u32 func_8008F974(Vec3 from, Vec3 to); /* direction */

inline void SetIdentity(Matrix* m)
{
    m->ResetRot();
    m->t[0] = m->t[1] = m->t[2] = 0;
}

inline Vec3 FromArea(s32 area, Vec3 v)
{
    Matrix m;
    Matrix out;

    SetIdentity(&m);
    m.SetTrans(v.x, v.y, v.z);
    D_800CA2E4->func_80064580(&m, &out, area);
    v.x = out.t[0];
    v.y = out.t[1];
    v.z = out.t[2];
    return v;
}

inline Vec3 GetCameraPos() { return D_800CC5FC->pos; }

inline s32 GetKind(ColliderBase* body) { return body != NULL ? body->kind : -1; }

/* An angle that turns */
inline s32 TurnTo(s32 angle, s32 rest, s32 step)
{
    if (rest >= 0)
    {
        if (rest > 0)
        {
            angle += step;
        }
    }
    else
    {
        angle -= step;
    }
    return angle;
}

inline s32 GetWeapon0(Enemy* e) { return D_800C9BF8[e->param->stat.unk00[3]].no0; }
inline s32 GetWeapon1(Enemy* e) { return D_800C9BF8[e->param->stat.unk00[3]].no1; }
inline s32 IsOnTrain(Enemy* e) { return e->param->unk0A; }
#define IS_SECOND(cmd) (cmd->no == 0x3041 || cmd->no == 0xB041)
inline s32 IsEnd(Enemy* e) { return e->func_80056DB8(1) == 1 && e->func_80056DB8(0) == 1; }
inline s32 IsEnd2(Enemy* e) { return e->func_80056DB8(0) == 1 && e->func_80056DB8(1) == 1; }
inline s32 IsAt(WalkPath* path, s32 no) { return path->count == no; }
inline s32 IsArrived(Enemy* e) { return IsAt(&e->path, e->walker->no); }
inline s32 IsInRange(Enemy* e, s32 weapon)
{
    return e->distance < (D_800CBE30[weapon].unk06 + D_800CBE30[weapon].unk0A) * e->collider.unk30.GetRange();
}
inline s32 GetStep(Enemy* e, s32 speed) { return e->spawn.turnSpeed * speed >> 8; }
inline void Stop(Enemy* e)
{
    e->moveMode = 0;
    e->func_8005423C(0, -1);
}

/* Turns first when it looks in another direction */
inline void StartTurn(Enemy* e, s32 to, s32 area)
{
    e->work2 = 0;
    if (abs(e->func_800A5208(to, area)) > 300)
    {
        e->work1 = 1;
    }
    else
    {
        e->work1 = 0;
    }
}

inline s32 IsAtPlayer(Enemy* e)
{
    Player* player = D_800CA2E4->unk260;
    s32 result = 0;

    if (e->sector == player->sector)
    {
        result = e->collider.unk1A == player->collider.unk1A;
    }
    return result;
}

inline s16* GetRoute(Command* cmd) { return (s16*)cmd->data; }

inline WeaponInfo* GetWeaponInfo(s32 no) { return &D_800CBE30[no]; }

/* A rest that gets smaller */
inline s32 TurnBack(s32 rest, s32 step)
{
    if (rest >= 0)
    {
        if (rest > 0)
        {
            rest -= step;
        }
    }
    else
    {
        rest += step;
    }
    return rest;
}

/* What is in front of it */
inline s32 LookAhead(Enemy* e)
{
    Vec3 p = e->pos;

    p.x = (Sin(e->rot.vy) * 15 >> 9) + p.x;
    p.z = (Cos(e->rot.vy) * 15 >> 9) + p.z;
    return GetKind(D_800CB61C->func_80076704(0, (Cylinder*)&p, -1, 10, (Collider*)&e->collider));
}

inline s32 Scale(const HitInfo* hit, s32 n) { return n * hit->range; }

inline void ClearFlags(ColliderBase* c, s32 n) { c->flags &= ~n; }

Enemy::Enemy(const EnemySpawn* newSpawn, HumanInfo* newInfo, EnemyParam* newParam, Task* parent, u32 id)
    : Human(newInfo, newParam, parent, id)
{
    spawn = *newSpawn;
    action = spawn.action;
    command.no = spawn.no;
    command.unk02 = spawn.param;
    command.unk04 = spawn.unk08;
    command.state = spawn.state;
    command.data = func_800A8470(0, 0);
    seen.unk24 = NULL;
    guard = 0;
    damage = 0;
    damageWeapon = 0;
    damageAngle = 0;
    unk1FE = 0;
    voiceNo = func_80058AD8();
    unk248 = -1;
    sightScale = 0x100;
    unk240 = NULL;
    s32 i;
    for (i = 13; i >= 0; i--)
    {
        (&unk260)[i] = 0;
    }
    for (i = 3; i >= 0; i--)
    {
        (&work0)[i] = 0;
    }
    moveNo = 0;
    isDead = 0;
    spawn.slot = func_80058BAC();
    guardTime = spawn.guardTime;
    switch (GetLevel())
    {
    case 0:
        energy = info->energy * 2 / 3;
        aim = 0x20;
        break;
    case 1:
        energy = info->energy;
        aim = 0x30;
        break;
    case 2:
    case 3:
        energy = info->energy;
        aim = 0x40;
        break;
    }
    if ((action == 5 || action == 0x500) && command.no == 0)
    {
        func_8005423C(command.unk02, 0);
        Human::func_80056240(0);
    }
}

s32 Enemy::func_800A41AC(s16 range, s16 nearRange, s16 maxAngle)
{
    Vec3 target = GetPlayerPos();
    Vec3 from = pos;
    s32 area = D_800CA2E4->unk260->collider.GetOwner();

    if (area != collider.GetOwner())
    {
        target = FromArea(area, target);
        from = FromArea(collider.GetOwner(), from);
    }
    if (target.z != from.z)
    {
        playerAngle = ratan2(target.x - from.x, target.z - from.z);
    }
    else if (from.x >= target.x)
    {
        playerAngle = 0;
    }
    else
    {
        playerAngle = 0x800;
    }
    playerTurn = func_800A8598(playerAngle - rot.vy);
    distance = SquareRoot0((target.x - from.x) * (target.x - from.x) + (target.z - from.z) * (target.z - from.z));
    if (distance < nearRange)
    {
        return distance;
    }
    if (distance < range && abs(playerTurn) < maxAngle * sightScale >> 8)
    {
        return distance;
    }
    if (distance < range / 2 && (func_800A8500() & 2))
    {
        if (D_800CA2E4->unk260->light->IsVisible())
        {
            return distance;
        }
    }
    return -1;
}

inline s32 Mod4(s32 a)
{
    s32 n = a;

    return n % 4;
}

inline void Set(Vec3* to, const Vec3& from) { *to = from; }

s32 Enemy::func_800A455C()
{
    if (Mod4(D_800CA2E4->frame) == spawn.slot)
    {
        Vec3 from = pos;
        Vec3 to;

        Set(&to, GetPlayerPos());
        if (IsOnTrain(this))
        {
            from.y = halves[1]->GetBone(0)->model->local.t[1];
            to.y = GetPlayerMatrix().t[1];
        }
        else
        {
            from.y = halves[1]->GetBone(0)->model->local.t[1] + height * 2 / 3;
            s32 h = D_800CA2E4->unk260->height;
            to.y = GetPlayerMatrix().t[1] + h * 2 / 3;
        }
        BoxCollider* c = &collider;
        to = AimPoint(&collider.unk30, D_800CA2E4->unk260->collider.GetOwner(), to, c->GetOwner());
        D_800CB61C->func_8007669C(c->unk1A, &from, &to, &seen, c, 1);
    }
    return GetKind(seen.unk24);
}

s32 Enemy::func_800A47E4(s32 weapon)
{
    WeaponInfo* w = &D_800CBE30[weapon];
    s32 kind = 0;
    s32 posture;
    s32 no;

    switch (w->unk1C)
    {
    case 0:
    case 3:
        kind = 0;
        break;
    case 1:
    case 4:
        kind = 1;
        break;
    case 2:
    case 5:
        kind = 2;
        break;
    case 6:
        kind = 9;
        break;
    case 7:
        switch (motion)
        {
        case 68:
        case 69:
        case 70:
            kind = 2;
            break;
        default:
            kind = 0;
            break;
        }
        break;
    }
    switch (w->unk20)
    {
    case 0:
    case 1:
        break;
    case 2:
    case 7:
    case 8:
        kind += 4;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 9:
        kind = 8;
        break;
    }
    no = D_800CA2E4->unk260->motion;
    switch (no)
    {
    case 4: case 5: case 12: case 13: case 51: case 52: case 69: case 70: case 71: case 72:
        posture = 1;
        break;
    case 6: case 7: case 8: case 9: case 53: case 73:
        posture = 2;
        break;
    case 3: case 50: case 55: case 68:
        posture = 3;
        break;
    case 10: case 11:
        posture = 4;
        break;
    default:
        posture = 0;
        break;
    }
    return D_800CEC58[kind + posture * 5];
}

s32 Enemy::func_800A493C(HitInfo* hit)
{
    WeaponInfo* w = &D_800CBE30[hit->weapon];
    s16 turn = func_800A8598(hit->angle - rot.vy);
    s16 side = abs(turn);
    s32 isBack = side >= 0x480;
    s32 no;

    switch (w->unk1C)
    {
    case 0:
    case 3:
        no = 0;
        break;
    case 1:
    case 4:
        no = 3;
        break;
    case 6:
        no = 12;
        break;
    case 7:
        switch (hit->part)
        {
        case 68:
        case 69:
        case 70:
            no = 6;
            break;
        default:
            no = 0;
            break;
        }
        break;
    case 2:
    case 5:
        no = 6;
        break;
    default:
        no = -1;
        break;
    }
    if (no > 0)
    {
        switch (w->unk20)
        {
        case 0:
        case 7:
        case 8:
            break;
        case 1:
            no++;
            break;
        case 2:
            no += 2;
            break;
        case 3:
            no = 12;
            break;
        case 4:
            no = 9;
            break;
        case 5:
            no = 10;
            break;
        case 6:
            no = 11;
            break;
        case 9:
            switch (hit->weapon)
            {
            case 11:
                no = 12;
                break;
            case 12:
                no = 13;
                break;
            case 19:
                no = 14;
                break;
            default:
                no = 0;
                break;
            }
            break;
        }
    }
    if (IsOnTrain(this))
    {
        if (abs(pos.x) >= 341) /* falls down */
        {
            isBack = 0;
            no = 15;
            if (pos.x < 0)
            {
                damageAngle = 0x555;
            }
            else
            {
                damageAngle = 0xAAA;
            }
        }
    }
    no = no * 4 + (rand() & 3);
    return D_800CEC8C[no][isBack];
}

void Enemy::func_800A4B98(s32 weapon, s32 mode)
{
    HitInfo* target = NULL;

    if (weapon == 54)
    {
        weapon = GetWeapon0(this);
    }
    if (seen.unk24 != NULL)
    {
        target = &seen.unk24->unk30;
    }
    switch (mode)
    {
    case 1:
        {
            s32 scale = 0x100;
            if (target != NULL)
            {
                Vec3 p = pos;
                s32 area = collider.unk1A;
                s32 pose = motion;
                func_800787B8(target, weapon, p, area, pose, 1, scale);
            }
            break;
        }
    case 2:
        if (target != NULL)
        {
            Vec3 p = pos;
            s32 area = collider.unk1A;
            s32 pose = motion;
            func_800787B8(target, weapon, p, area, pose, 0, D_800CED8C[GetLevel()]);
        }
        break;
    case 0:
        if (obstacle == 0)
        {
            WeaponInfo* t = D_800CBE30;
            WeaponInfo* w = &t[weapon];

            if (ABS(playerTurn) < w->unk08)
            {
                BoxCollider* c = &collider;

                if (distance < (w->unk06 + w->unk0A) * collider.unk30.GetRange())
                {
                    s32 r = rand();
                    s32 rate = func_800A47E4(weapon);

                    if ((r >> 8) + 0x80 < aim + rate)
                    {
                        switch (GetLevel())
                        {
                        case 0:
                            aim = (u8)aim / 2;
                            break;
                        case 1:
                            aim = aim * 3 / 4;
                            break;
                        case 2:
                        case 3:
                            break;
                        }
                        if ((u32)weapon < 54)
                        {
                            if (target != NULL)
                            {
                                Vec3 p = pos;
                                s32 area = collider.unk1A;
                                s32 pose = motion;
                                func_800787B8(target, weapon, p, area, pose, 0, D_800CED8C[GetLevel()]);
                            }
                        }
                    }
                    else
                    {
                        s32 scale = 0x100;
                        if (target != NULL)
                        {
                            Vec3 p = pos;
                            s32 area = c->unk1A;
                            s32 pose = motion;
                            func_800787B8(target, weapon, p, area, pose, 1, scale);
                        }
                        switch (weapon)
                        {
                        case 23:
                        case 26:
                        case 27:
                            aim += spawn.aim * 3 / 2;
                            break;
                        default:
                            aim += spawn.aim;
                            break;
                        }
                        if (aim >= 0x100)
                        {
                            aim = 0xFF;
                        }
                    }
                }
            }
        }
        break;
    }
}

s32 Enemy::func_800A4F30(s32 no)
{
    HitInfo* hit = &collider.unk30;

    if (guard == 0)
    {
        damage = hit->damage;
        damageWeapon = hit->weapon;
        damageAngle = hit->angle;
    }
    else
    {
        damage = 0;
    }
    guard -= guard > 0;
    if (energy >= info->energy)
    {
        energy = info->energy;
        unk1FE = 0;
    }
    s32 kind = func_800547B8();
    if (kind == -2)
    {
        WeaponInfo* w = &D_800CBE30[damageWeapon];

        switch (w->unk20)
        {
        case 9:
            energy = 0;
            break;
        case 7:
            guard = 0;
            func_800A7EC0(5);
            kind = -8;
            break;
        }
    }
    if (damage > 0)
    {
        func_800A7EC0(5);
        func_800A8264(damageWeapon);
        energy -= damage;
        if (energy <= 0)
        {
            no = 0x300;
            command.unk02 = func_800A493C(hit);
            guard = -1;
        }
        else if (kind > 0)
        {
            no = 0x100;
            command.unk02 = kind;
            damageStep = 0;
        }
        else if (kind == -8)
        {
            action = 1;
            command.state = 1;
        }
    }
    func_80078C98(hit);
    return no;
}

s32 Enemy::func_800A510C(s32 weapon)
{
    s32 result = 0;

    switch (weapon)
    {
    case 0:
        weapon = GetWeapon0(this);
        break;
    case 1:
        weapon = GetWeapon1(this);
        break;
    }
    WeaponInfo* w = &D_800CBE30[weapon];
    if (sightDistance > 0 && energy > 0)
    {
        result = 1;
        if (obstacle == 0)
        {
            result = 2;
            if (ABS(playerTurn) < w->unk08)
            {
                if (distance < (w->unk06 + w->unk0A) * collider.unk30.GetRange())
                {
                    result = 3;
                }
            }
        }
    }
    return result;
}

s32 Enemy::func_800A5208(s32 to, s32 area)
{
    Vec3 target;
    Vec3 from = pos;

    if (func_80055150(sector, to, area) >= 2)
    {
        target.Set(path.GetPoint(1));
    }
    else
    {
        target.Set(D_800CA2E4->func_800646FC(area, to));
    }
    BoxCollider* c = &collider;
    if (c->unk1A != area)
    {
        target = FromArea(area, target);
        from = FromArea(c->unk1A, from);
    }
    return func_800A8598(ratan2(target.x - from.x, target.z - from.z) - rot.vy);
}

s32 Enemy::func_80056814()
{
    s32 next = action;

    unk1EE = 0;
    sightDistance = func_800A41AC(spawn.sight, spawn.nearSight, spawn.sightAngle);
    if (isDead)
    {
        obstacle = -1;
        awareness = 0;
    }
    else
    {
        obstacle = func_800A455C();
        awareness = func_800A510C(0);
        if (collider.kind == 2)
        {
            if (awareness >= 3)
            {
                if (action != 5 && action != 0x500)
                {
                    D_800CA2E4->func_80069BB4();
                }
            }
            if (action == 9)
            {
                switch (command.no)
                {
                case 8:
                case 9:
                case 10:
                    D_800CA2E4->func_80069BB4();
                    break;
                }
            }
            switch (motion)
            {
            case 48:
            case 49:
            case 50:
            case 51:
            case 52:
            case 53:
                D_800CA2E4->func_80069BB4();
                break;
            }
            if (awareness >= 3)
            {
                if (action != 5 && action != 0x500)
                {
                    if (unk248 & 1)
                    {
                        func_800566C4(D_800CA2E4->func_80063054()[voiceNo], 0);
                        unk248 &= ~1;
                    }
                }
            }
            else if (awareness == 0)
            {
                if (!(unk248 & 1))
                {
                    unk248 |= 1;
                }
            }
        }
        next = func_800A4F30(action);
    }
    if (next < 0x100)
    {
        next = Think(action, &command);
    }
    switch (next)
    {
    case 0:
        action = func_800A8458(next, &command);
        break;
    case 7:
        action = func_800A8398(next, &command);
        break;
    case 8:
    case 0x800:
        action = func_800A5A2C(next, &command);
        break;
    case 9:
        action = func_800A5BC8(next, &command);
        break;
    case 10:
    case 0xA00:
        action = func_800A682C(next, &command);
        break;
    case 11:
    case 0xB00:
        action = func_800A6A10(next, &command);
        break;
    case 12:
    case 0xC00:
        action = func_800A6CB0(next, &command);
        break;
    case 13:
    case 0xD00:
        action = func_800A6F30(next, &command);
        break;
    case 6:
    case 0x600:
        func_80056BE8(param->unk00, 2, 1);
        break;
    case 1:
    case 0x100:
        action = func_800A6B14(next, &command);
        break;
    case 2:
    case 0x200:
        command.unk04 = 0;
        command.unk02 = 0;
        command.no = 0;
        action = func_800A8390(next, &command);
        break;
    case 3:
    case 0x300:
        action = func_800A7314(next, &command);
        break;
    case 4:
    case 0x400:
        action = func_800A770C(next, &command);
        break;
    case 5:
    case 0x500:
        action = func_800A783C(next, &command);
        break;
    default:
        action = func_800A8388(next, &command);
        break;
    }
    if (guard != 0)
    {
        collider.AddFlags(0x40);
        targetCollider.AddFlags(0x40);
    }
    else
    {
        ClearFlags(&collider, 0x40);
        ClearFlags(&targetCollider, 0x40);
    }
    return unk1EE;
}

s32 Enemy::func_800A5A2C(s32 no, Command* cmd)
{
    if (no != action)
    {
        lookStep = 0;
        moveMode = 0;
        if (cmd->no == 1)
        {
            func_8005423C(50, -1);
        }
        else
        {
            func_8005423C(3, -1);
        }
        cmd->state = 0;
    }
    switch (lookStep)
    {
    case 0:
        if (IsEnd(this))
        {
            lookStep = 1;
        }
        break;
    case 1:
        if (cmd->unk02 == -1)
        {
            cmd->state = 1;
        }
        else if (cmd->unk02 == 0)
        {
            lookStep = 2;
        }
        else
        {
            cmd->unk02--;
        }
        break;
    case 2:
        func_8005423C(cmd->unk04, -1);
        lookStep = 3;
        break;
    case 3:
        if (IsEnd(this))
        {
            cmd->state = 1;
            lookStep = 4;
        }
        break;
    default:
        cmd->state = 1;
        break;
    }
    if (cmd->state == 1)
    {
        return 8;
    }
    return no;
}

s32 Enemy::func_800A5BC8(s32 no, Command* cmd)
{
    if (no != action || moveNo != cmd->no)
    {
        work2 = 0;
        work1 = 0;
        work3 = -1;
    }
    moveNo = cmd->no;
    if (work1 == 1)
    {
        if (work2 == 0)
        {
            if (cmd->unk02 == sector)
            {
                work1 = 0;
                work2 = 0;
                return no;
            }
            func_8005423C(0, -1);
            moveMode = 0;
            s32 rest = abs(func_800A5208(cmd->unk02, collider.unk1A));
            if (rest == 0)
            {
                rest = 1;
            }
            work2 = abs(rest);
        }
        else
        {
            s32 step = spawn.turnSpeed * speed >> 8;

            if (work2 < step + 10)
            {
                work1 = 0;
                work2 = 0;
                moveMode = 1;
                switch (cmd->no)
                {
                case 8:
                case 10:
                    break;
                default:
                    if (cmd->unk02 != sector)
                    {
                        if (GetRoute(cmd)[routeNo + 1] == LIST_END)
                        {
                            cmd->unk02 = GetRoute(cmd)[0];
                            routeNo = 0;
                        }
                        else
                        {
                            cmd->unk02 = GetRoute(cmd)[routeNo + 1];
                            routeNo++;
                        }
                    }
                    break;
                }
                switch (cmd->no)
                {
                case 0:
                case 2:
                case 4:
                case 6:
                    func_80056A6C(sector, cmd->unk02);
                    func_8005423C(4, -1);
                    break;
                case 1:
                case 3:
                case 5:
                case 7:
                    func_80056A6C(sector, cmd->unk02);
                    func_8005423C(6, -1);
                    break;
                case 8:
                    {
                        cmd->unk02 = D_800CA2E4->unk260->sector;
                        s32 area = D_800CA2E4->unk260->collider.GetOwner();
                        cmd->unk04 = area;
                        func_80055150(sector, cmd->unk02, area);
                        func_8005423C(4, -1);
                        break;
                    }
                case 10:
                    {
                        cmd->unk02 = D_800CA2E4->unk260->sector;
                        s32 area = D_800CA2E4->unk260->collider.GetOwner();
                        cmd->unk04 = area;
                        func_80055150(sector, cmd->unk02, area);
                        func_8005423C(6, -1);
                        break;
                    }
                default:
                    func_8005423C(0, -1);
                    cmd->state = -2;
                    break;
                }
            }
            else
            {
                SVec* r = &rot;
                s32 angle = r->vy;

                r->SetY(func_800A5208(cmd->unk02, collider.unk1A) >= 0 ? angle + step : angle - step);
                rot.WrapY();
                work2 -= GetStep(this, speed);
            }
        }
    }
    else
    {
        if (LookAhead(this) == 4)
        {
            Stop(this);
            work3 = 26;
            return no;
        }
        if (work3 == 0)
        {
            moveMode = 1;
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
            work3 = -1;
        }
        else if (work3 > 0)
        {
            work3--;
            return no;
        }
    }
    switch (cmd->no)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        if (no != action || moveNo != cmd->no)
        {
            moveMode = 1;
            if (cmd->no < 2)
            {
                routeNo = 0;
            }
            if (GetRoute(cmd)[0] == LIST_END)
            {
                DebugPrint(4, "cond.ptr Parameter Error! %lx\n", this);
            }
            cmd->unk02 = GetRoute(cmd)[routeNo];
            StartTurn(this, cmd->unk02, collider.unk1A);
            if (work1 == 1)
            {
                return no;
            }
            func_80056A6C(sector, cmd->unk02);
            if (cmd->no == 0 || cmd->no == 2)
            {
                func_8005423C(4, -1);
            }
            else
            {
                func_8005423C(6, -1);
            }
            cmd->state = 0;
        }
        else if (IsArrived(this))
        {
            cmd->unk04 = GetRoute(cmd)[routeNo + 1];
            if (GetRoute(cmd)[routeNo + 1] != LIST_END)
            {
                routeNo++;
                cmd->unk02 = GetRoute(cmd)[routeNo];
                StartTurn(this, cmd->unk02, collider.unk1A);
                if (work1 == 1)
                {
                    return no;
                }
                func_80056A6C(sector, cmd->unk02);
            }
            else
            {
                Stop(this);
                cmd->state = 1;
            }
        }
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        if (no != action || moveNo != cmd->no)
        {
            moveMode = 1;
            if (cmd->no == 4 || cmd->no == 6)
            {
                func_8005423C(4, -1);
            }
            else
            {
                func_8005423C(6, -1);
            }
            if (cmd->no == 4 || cmd->no == 5)
            {
                routeNo = 0;
            }
            cmd->unk02 = GetRoute(cmd)[routeNo];
            StartTurn(this, cmd->unk02, collider.unk1A);
            if (work1 == 1)
            {
                return no;
            }
            cmd->state = 0;
            func_80056A6C(sector, cmd->unk02);
        }
        else if (IsArrived(this))
        {
            cmd->state = 1;
            if (GetRoute(cmd)[routeNo + 1] == LIST_END)
            {
                cmd->unk02 = GetRoute(cmd)[0];
                StartTurn(this, cmd->unk02, collider.unk1A);
                if (work1 == 1)
                {
                    return no;
                }
                func_80056A6C(GetRoute(cmd)[routeNo], cmd->unk02);
                routeNo = 0;
            }
            else
            {
                cmd->unk02 = GetRoute(cmd)[routeNo + 1];
                StartTurn(this, cmd->unk02, collider.unk1A);
                if (work1 == 1)
                {
                    return no;
                }
                func_80056A6C(GetRoute(cmd)[routeNo], cmd->unk02);
                routeNo++;
            }
        }
        break;
    case 8:
    case 9:
    case 10:
        if (no != action || moveNo != cmd->no)
        {
            moveMode = 1;
            if (cmd->no == 8)
            {
                func_8005423C(4, -1);
            }
            else if (cmd->no == 9)
            {
                func_8005423C(51, -1);
            }
            else
            {
                func_8005423C(6, -1);
            }
            cmd->unk02 = D_800CA2E4->unk260->sector;
            cmd->unk04 = D_800CA2E4->unk260->collider.GetOwner();
            StartTurn(this, cmd->unk02, D_800CA2E4->unk260->collider.unk1A);
            if (work1 == 1)
            {
                return no;
            }
            func_80055150(sector, cmd->unk02, D_800CA2E4->unk260->collider.unk1A);
        }
        else if (IsArrived(this))
        {
            cmd->state = 2;
            if (IsAtPlayer(this))
            {
                if (distance < info->height)
                {
                    Stop(this);
                    cmd->state = 1;
                }
                else
                {
                    rot.AddY(playerTurn);
                    cmd->state = 1;
                }
            }
            else if (D_800CA2E4->func_80067B58() == 1)
            {
                if (func_800567C4(sector) >= 0)
                {
                    cmd->state = 3;
                }
                else
                {
                    moveMode = 1;
                    if (cmd->no == 8)
                    {
                        func_8005423C(4, -1);
                    }
                    else
                    {
                        func_8005423C(6, -1);
                    }
                    cmd->unk02 = D_800CA2E4->unk260->sector;
                    cmd->unk04 = D_800CA2E4->unk260->collider.GetOwner();
                    func_80055150(sector, cmd->unk02, D_800CA2E4->unk260->collider.unk1A);
                }
            }
            else
            {
                cmd->state = -2;
            }
        }
        break;
    }
    moveNo = cmd->no;
    if (cmd->state == 1)
    {
        return 9;
    }
    return no;
}

s32 Enemy::func_800A682C(s32 no, Command* cmd)
{
    if (no != action)
    {
        crouchStep = 0;
        if (cmd->no == 0)
        {
            func_8005423C(7, -1);
        }
        else
        {
            func_8005423C(8, -1);
        }
        cmd->state = 0;
        work0 = sector;
    }
    switch (crouchStep)
    {
    case 0:
        moveMode = 0;
        if (IsEnd(this))
        {
            crouchStep = 1;
            cmd->state = 0;
        }
        break;
    case 1:
        if (cmd->unk02 == -1)
        {
            cmd->state = 1;
        }
        else if (cmd->unk02 == 0)
        {
            crouchStep = 2;
        }
        else
        {
            cmd->unk02--;
        }
        break;
    case 2:
        if (cmd->no == 0)
        {
            func_8005423C(8, -1);
        }
        else
        {
            func_8005423C(7, -1);
        }
        crouchStep = 3;
        break;
    case 3:
        if (IsEnd(this))
        {
            if (work0 != sector)
            {
                cmd->state = 2;
            }
            else
            {
                cmd->state = 1;
            }
        }
        crouchStep = 4;
        break;
    }
    if (cmd->state == 1)
    {
        return 10;
    }
    return no;
}

s32 Enemy::func_800A6A10(s32 no, Command* cmd)
{
    if (no != action)
    {
        if (cmd->no == 0)
        {
            cmd->unk04 = func_800567C4(sector);
            cmd->unk02 = func_80056794(sector);
        }
        if (cmd->unk02 >= 0 && cmd->unk04 >= 0 && !func_80055D10(9, cmd->unk04, cmd->unk02))
        {
            moveMode = 3;
            cmd->state = 0;
            guard = -1;
        }
        else
        {
            cmd->state = 2;
        }
    }
    else if (targetTime <= 0)
    {
        Stop(this);
        cmd->state = 1;
        guard = 0;
    }
    if (cmd->state == 1)
    {
        return 11;
    }
    return no;
}

s32 Enemy::func_800A6B14(s32 no, Command* cmd)
{
    if (no != action)
    {
        damageStep = 0;
    }
    switch (damageStep)
    {
    case 0:
        moveMode = 0;
        if (cmd->unk02 > 0)
        {
            func_8005423C(cmd->unk02, -1);
            cmd->state = 0;
            if (GetLevel() >= 2)
            {
                guard = -1;
            }
            cmd->unk04 = 1;
        }
        else
        {
            cmd->state = 1;
            no = 1;
            if (GetLevel() != 0)
            {
                guard = guardTime;
            }
        }
        damageStep++;
        break;
    case 1:
        if (cmd->unk04 > 0)
        {
            func_800A7EC0(5);
            cmd->unk04--;
        }
        if (IsEnd2(this))
        {
            cmd->state = 1;
            no = 1;
            if (GetLevel() != 0)
            {
                guard = guardTime;
            }
        }
        break;
    default:
        cmd->state = 1;
        no = 1;
        break;
    }
    return no;
}

s32 Enemy::func_800A6CB0(s32 no, Command* cmd)
{
    s32 step;

    if (no != action || cmd->no != turnNo)
    {
        moveMode = 0;
        if (cmd->no == 0 || cmd->no == 2)
        {
            step = playerTurn;
            work1 = step;
        }
        else
        {
            step = cmd->unk02;
            work1 = step;
        }
        turnTime = 0;
        if (cmd->no == 2 || cmd->no == 3)
        {
            work3 = GetStep(this, speed * 2);
        }
        else
        {
            work3 = GetStep(this, speed);
        }
        cmd->state = 0;
    }
    else
    {
        turnTime += turnTime < 8;
        if (cmd->no == 0 || cmd->no == 2)
        {
            step = abs(work3) * turnTime / 8;
            if (step >= abs(playerTurn))
            {
                rot.vy = playerAngle;
                cmd->state = 1;
            }
            else
            {
                SVec* r = &rot;

                r->vy = TurnTo(r->vy, playerTurn, step);
                cmd->unk02 = playerTurn;
            }
        }
        else
        {
            step = abs(work3) * turnTime / 8;
            if (step >= abs(work1))
            {
                SVec* r = &rot;

                r->vy += work1;
                work1 = 0;
                cmd->unk02 = 0;
                cmd->state = 1;
            }
            else
            {
                SVec* r = &rot;

                r->vy = TurnTo(r->vy, work1, step);
                work1 = TurnBack(work1, step);
                cmd->unk02 = work1;
            }
        }
    }
    turnNo = cmd->no;
    if (cmd->state == 1)
    {
        return 12;
    }
    return no;
}

s32 Enemy::func_800A6F30(s32 no, Command* cmd)
{
    s32 step;

    if (cmd->no >> 15) /* keep looking at the player */
    {
        step = GetStep(this, speed);
        if (step >= abs(playerTurn))
        {
            rot.vy = playerAngle;
        }
        else
        {
            SVec* r = &rot;

            r->vy = TurnTo(r->vy, playerTurn, step);
        }
    }
    if (no != action || attackNo != cmd->no)
    {
        func_8005423C((cmd->no >> 8) & 0x7F, -1);
        cmd->state = 0;
        attackStep = 0;
    }
    step = attackStep & 7;
    switch (step)
    {
    case 0:
        if (--cmd->unk02 <= 0)
        {
            attackStep = 1;
        }
        break;
    case 1:
        if (cmd->unk04 != 0)
        {
            func_8005423C(cmd->no & 0xFF, -1);
            attackStep = (attackStep & 0xF0) | 2;
        }
        else
        {
            func_8005423C((cmd->no >> 8) & 0x7F, -1);
            attackStep = (attackStep & 0xF0) | 3;
            cmd->state = 1;
        }
    case 2:
        if (func_80056CAC(0) == 1)
        {
            if (!IS_SECOND(cmd))
            {
                func_800A7CF0(GetWeapon0(this));
            }
            else
            {
                func_800A7CF0(GetWeapon1(this));
            }
            if (obstacle == 0)
            {
                if (cmd->unk04 > 0 && attackStep < 0x10)
                {
                    if (!IS_SECOND(cmd))
                    {
                        func_800A4B98(GetWeapon0(this), 0);
                    }
                    else
                    {
                        func_800A4B98(GetWeapon1(this), 2);
                    }
                    attackStep |= 0x10;
                }
                else if (!IS_SECOND(cmd))
                {
                    func_800A4B98(GetWeapon0(this), 1);
                }
            }
        }
        if (func_80056DB8(1))
        {
            if (cmd->unk04 > 0)
            {
                attackStep = (attackStep & 0xF0) | 1;
                cmd->unk04--;
            }
            else if (cmd->unk04 < 0)
            {
                attackStep = (attackStep & 0xF0) | 1;
                cmd->unk04++;
            }
        }
        break;
    default:
        cmd->state = 1;
        break;
    }
    attackNo = cmd->no;
    if (cmd->state == 1)
    {
        return 13;
    }
    return no;
}

s32 Enemy::func_800A7314(s32 no, Command* cmd)
{
    if (no != action)
    {
        isDead = 1;
        deathStep = 0;
        cmd->unk04 = 0;
        cmd->state = 0;
        if (GetLevel() >= 2)
        {
            D_800CA2E4->func_80063500(param->unk00);
        }
    }
    switch (deathStep)
    {
    case 0:
        {
            s32 sound;

            func_8005423C(cmd->unk02, -1);
            moveMode = 0;
            switch (cmd->unk02)
            {
            case 88:
            case 89:
            case 90:
                {
                    Vec3* p = &pos;

                    p->x = GetPlayerPos().x;
                    p->z = GetPlayerPos().z;
                    SVec* r = &rot;
                    r->vy = GetPlayerRot().vy;
                    sound = 0x9E;
                    break;
                }
            case 19:
            case 20:
                rot.vy = damageAngle;
                sound = 0x9E;
                break;
            case 87:
                rot.vy = damageAngle;
                view->func_80056FA8(4);
                sound = 0x1A2;
                break;
            default:
                sound = 0x9E;
                break;
            }
            if (func_80056C38(param->unk00, 3) == 0)
            {
                if (IsOnTrain(this))
                {
                    func_800566C4(sound | 1, 0);
                }
                else
                {
                    func_800566C4(sound, 0);
                }
            }
            if (spawn.lastWords != NULL)
            {
                D_800CA2E4->func_80065AD4(spawn.lastWords, 120);
            }
            deathStep++;
            break;
        }
    case 1:
        if (!(cmd->unk04 & 1))
        {
            func_800A7EC0(1);
        }
        if (cmd->unk04 == 30)
        {
            collider.Disable();
        }
        if (IsEnd2(this))
        {
            if (cmd->unk02 == 87)
            {
                collider.Disable();
                deathStep = -1;
            }
            else
            {
                deathStep++;
            }
        }
        cmd->unk04++;
        break;
    case 2:
        collider.Disable();
        work0 = 30;
        work1 = 1;
        work2 = 1;
        deathStep++;
        break;
    case 3:
        if (work0 > 0)
        {
            if (--work1 == 0)
            {
                work1 = work2;
                work2 -= work2 > 1;
                if (--work0 & 1)
                {
                    view->func_80056FA8(1);
                }
                else
                {
                    view->func_80056FA8(0);
                }
            }
        }
        else
        {
            deathStep = 4;
        }
        break;
    default:
        view->func_80056FA8(1);
        cmd->state = 1;
        if (GetLevel() < 2)
        {
            D_800CA2E4->func_80063500(param->unk00);
        }
        no = 0x400;
        break;
    }
    return no;
}

s32 Enemy::func_800A770C(s32 no, Command* cmd)
{
    if (no != action || itemStep == 0)
    {
        if ((s16)spawn.item != -1)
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
            if (spawn.itemLevels & level)
            {
                D_800CA2E4->func_80066038(spawn.item & 0xFF, (spawn.item >> 8) & 0x7F, &pos, collider.unk1A, 0, 0);
            }
        }
        cmd->state = 0;
        itemStep = 1;
    }
    else
    {
        no = 0x600;
        cmd->state = 1;
    }
    return no;
}

s32 Enemy::func_800A783C(s32 no, Command* cmd)
{
    s32 next = no;

    if (no != action)
    {
        patrolStep = 0;
        work3 = -1;
    }
    switch (patrolStep)
    {
    case 0:
        cmd->state = 0;
        func_8005423C(cmd->unk02, -1);
        if (cmd->no == 0)
        {
            patrolStep = 1;
            moveMode = 0;
        }
        else if (cmd->no == 1 || cmd->no == 2)
        {
            patrolStep = 2;
            routeNo = 0;
            moveMode = 1;
            if (GetRoute(cmd)[0] == LIST_END)
            {
                DebugPrint(4, "cond.ptr Parameter Error! %lx\n", this);
            }
            cmd->unk04 = GetRoute(cmd)[routeNo];
            func_80056A6C(sector, cmd->unk04);
        }
        else
        {
            patrolStep = -1;
        }
        break;
    case 1:
        cmd->unk04 -= cmd->unk04 > 0;
        if (IsEnd(this))
        {
            if (cmd->unk04 <= 0)
            {
                cmd->state = 1;
                patrolStep = -1;
            }
        }
        break;
    case 2:
        if (cmd->no == 2 && next == 0x500 && IsInRange(this, GetWeapon1(this)) && obstacle == 0)
        {
            next = 5;
        }
        if (LookAhead(this) == 4)
        {
            Stop(this);
            work3 = 20;
            return no;
        }
        if (work3 == 0)
        {
            moveMode = 1;
            func_8005423C(cmd->unk02, -1);
            func_80056A6C(sector, cmd->unk04);
            work3 = -1;
        }
        else if (work3 > 0)
        {
            work3--;
            return no;
        }
        if (IsArrived(this))
        {
            if (GetRoute(cmd)[routeNo + 1] != LIST_END)
            {
                routeNo++;
                cmd->unk04 = GetRoute(cmd)[routeNo];
                func_80056A6C(sector, cmd->unk04);
            }
            else
            {
                Stop(this);
                patrolStep = -1;
            }
        }
        break;
    default:
        next = 5;
        cmd->state = 1;
        break;
    }
    return next;
}

s32 Enemy::func_800A7CF0(s32 weapon)
{
    if (weapon != -1)
    {
        Matrix flash = func_80054530(1, weapon, 0);
        Matrix smoke = func_80054530(1, weapon, 1);
        s32 sound = -1;

        switch (weapon)
        {
        case 23:
        case 27:
            sound = 0x8F;
            break;
        case 20:
            sound = 0x1F;
            break;
        case 22:
            new Effect(0x20, priOffset, collider.GetOwner(), &flash);
            new Effect(0x1E, priOffset, collider.GetOwner(), &smoke);
            sound = 0x93;
            break;
        case 24:
        case 25:
        case 30:
            new Effect(0x21, priOffset, collider.GetOwner(), &flash);
            new Effect(0x1E, priOffset, collider.GetOwner(), &smoke);
            sound = 0x8B;
            break;
        case 26:
            new Effect(0x24, priOffset, collider.GetOwner(), &flash);
            new Effect(0x1E, priOffset, collider.GetOwner(), &smoke);
            sound = 0x8D;
            break;
        }
        if (sound > 0)
        {
            if (IsOnTrain(this))
            {
                sound++;
            }
            func_800566C4(sound, (s32)D_800CED94);
        }
    }
}

s32 Enemy::func_800A7EC0(s32 count)
{
    Vec3 dir;
    Vec3 p;
    Vec3 body = *(Vec3*)halves[1]->GetBone(0)->model->local.t;
    Vec3 eye;

    eye = GetCameraPos();
    s32 angle = func_8008F974(body, eye);
    dir.x = Sin(angle) * 25 >> 12;
    dir.z = Cos(angle) * 25 >> 12;
    dir.y = 10;
    if (view->pri >= 0)
    {
        s32 i = 0;
        BoxCollider* c = &collider;

        for (; i < count; i++)
        {
            dir.x += ((rand() >> 12) - 8) * collider.unk30.GetRange();
            dir.y += -(rand() >> 12) * collider.unk30.GetRange();
            dir.z += ((rand() >> 12) - 8) * collider.unk30.GetRange();
            p.x = halves[1]->GetBone(0)->model->local.t[0] + Scale(&collider.unk30, dir.x);
            p.y = halves[1]->GetBone(0)->model->local.t[1] + Scale(&collider.unk30, dir.y);
            p.z = halves[1]->GetBone(0)->model->local.t[2] + Scale(&collider.unk30, dir.z);
            new Effect(D_800CA374, 0x1C, priOffset, 0x91, c->GetOwner(), 0, p);
        }
    }
}

s32 Enemy::func_800A8264(s32 weapon)
{
    switch (weapon)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        if (IsOnTrain(this))
        {
            func_800566C4(0x211, 0);
            func_800566C4(0x9D, 0);
        }
        else
        {
            func_800566C4(0x210, 0);
            func_800566C4(0x9C, 0);
        }
        break;
    case 13:
    case 14:
    case 15:
    case 16:
        func_800566C4(0x210, 0);
        func_800566C4(0x9C, 0);
        break;
    case 11:
    case 12:
        if (IsOnTrain(this))
        {
            func_800566C4(0x9D, 0);
            func_800566C4(0x1E, 0);
        }
        else
        {
            func_800566C4(0x9C, 0);
            func_800566C4(0x1D, 0);
        }
        break;
    case 19:
        func_800566C4(0x9C, 0);
        func_800566C4(0x1D, 0);
        break;
    default:
        if (IsOnTrain(this))
        {
            func_800566C4(0x9D, 0);
        }
        else
        {
            func_800566C4(0x9C, 0);
        }
        break;
    case 17:
    case 18:
        func_800566C4(0x9C, 0);
        break;
    }
}

inline s32 Enemy::func_800A8500()
{
    s32 no = D_800CA2E4->unk260->motion;

    switch (no)
    {
    case 3: case 10: case 11: case 55:
        return 1;
    case 16: case 17: case 18: case 21: case 23: case 24:
        return 8;
    case 19: case 20: case 22: case 91: case 92: case 93: case 94:
        return 0x48;
    case 25: case 26:
        return 0x10;
    case 50:
        return 5;
    case 68: case 69: case 70:
        return 3;
    case 48: case 49: case 51: case 52: case 53:
        return 4;
    case 64: case 65: case 66: case 67: case 71: case 72: case 73: case 74:
        return 2;
    case 80:
        return 0x20;
    default:
        return 0;
    }
}

inline s16* Enemy::func_800A8470(s32 list, s32 no)
{
    s16* p = spawn.data;
    s32 i;

    for (i = 0; i < list; i++)
    {
        while (*p != LIST_END)
        {
            p++;
        }
        p++;
    }
    for (i = 0; i < no; i++)
    {
        if (*p == LIST_END)
        {
            break;
        }
        p++;
    }
    if (*p == LIST_END)
    {
        return NULL;
    }
    return p;
}

inline Enemy::~Enemy()
{
    func_80058B48(spawn.slot);
    if (unk240 != NULL)
    {
        free3(unk240);
    }
}
