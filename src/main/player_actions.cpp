#pragma implementation "player.h"
#pragma implementation "player_actions.h"
#include "main/player_actions.h"
#include "main/player_tools.h"
#include "main/effect.h"
#include "main/ray_starter.h"
#include "main/shot_accel.h"
#include "main/vibrator.h"
#include "main/player_tables.h"

inline void SetShort(ShortPos* out, s32 x, s32 y, s32 z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

inline void SetPri(s32 pri, FadingBody* body) { body->pri = pri; }
inline void SetPri(s32 pri, Skin* skin) { skin->pri = pri; }

inline void SetShort(ShortPos* out, const Vec3* v) { SetShort(out, v->x, v->y, v->z); }

/* The wall in a direction */
inline s32 FindWall(ColliderBase* body, s32 angle, s32 range, WalkHit* hit)
{
    return func_80076568(D_800CB61C, body, angle, range, hit, 2);
}

inline s32 GetAngle(BoxCollider* body) { return body->angle; }
inline s16 GetArea(BoxCollider* body) { return body->unk1A; }

inline void ClearFlags(ColliderBase* collider, s32 n) { collider->flags &= ~n; }

/* Looks for a thing to use */
inline s32 FindThing(ColliderBase* self, s32 area, Vec3* from, s16 angle, const s16 range, const s16 width, ColliderBase** found)
{
    s32 result = 0;
    FoundList list;
    FoundList* all = &list;

    if (func_80076228(D_800CB61C, area, from, angle, range, width, self, all, 0x10, -1, 0) > 0)
    {
        FoundCollider* first = all->first;

        if (first != NULL)
        {
            if (first->collider->GetType() == 4)
            {
                if (abs(first->angle) <= width >> 1)
                {
                    *found = first->collider;
                    result = 1;
                }
            }
        }
    }
    return result;
}

void MainPlayer::func_80083A04()
{
    s32 last = step;

    switch (last)
    {
    case 0:
        step = 1;
        /* fallthrough */
    case 1:
        step = 2;
        /* fallthrough */
    case 2:
        if (func_80086C74(nextAngle))
        {
            step = 3;
        }
        break;
    case 3:
        collider.AddFlags(0x100);
        action = 0x21;
        step = 4;
        break;
    case 4:
    {
        s32 isMoving = func_80086FEC(nextAngle, 11);

        if (unk1E0 != 0)
        {
            if (time < 4)
            {
                break;
            }
            if (D_800CA40C->func_800694E4(10) && isMoving)
            {
                break;
            }
        }
        ClearFlags(&collider, 0x100);
        action = 0;
        StartMode(this, 3);
        break;
    }
    case 5:
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_80083B88()
{
    PrintState(1, "[PLAYER] Auto %d\n", step);

    s32 last = step;

    switch (last)
    {
    case 0:
        ClearFlags(&collider, 0x80);
        func_80056A6C(sector, unk204);
        moveMode = 1;
        action = 6;
        step = 1;
        /* fallthrough */
    case 1:
        s32 no;

        no = walker->no;
        if (path.count == no)
        {
            moveMode = 0;
            action = 0;
            step = 2;
            nextAngle = unk206;
        }
        else if (obstacle == 20 && hit.unk24->kind == 4)
        {
            moveMode = 0;
            action = 0;
            step = 10;
        }
        break;
    case 2:
        if (func_80086C74(nextAngle))
        {
            collider.AddFlags(0x80);
            StartMode(this, 3);
        }
        break;
    case 10:
        if (time > 30)
        {
            step = 0;
        }
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_80083D4C()
{
    PrintState(1, "LookAt(%d) %d\n", unk1D0, step);

    s32 last = step;

    switch (last)
    {
    case 0:
        step = 1;
        /* fallthrough */
    case 1:
        if (!(state & 0x40000))
        {
            if (!D_800CA40C->func_800694E4(12))
            {
                PopMode(this);
            }
            D_800CA2E4->unk390 = 6;
        }
        else if (time >= 30)
        {
            if (D_800CA2E4->unk75 == D_800CA2E4->unk76 && D_800CA40C->func_800694C0(16))
            {
                D_800CA40C->func_8006958C();
                PopMode(this);
            }
        }
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

inline void MainPlayer::func_80087144()
{
    PrintState(1, "Wait\n");

    s32 last = step;

    if (last == 0)
    {
        D_800CA2E4->unk44 = 2;
        action = 0;
        step = 1;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_80083EAC()
{
    s32 last = step;

    switch (last)
    {
    case 0:
        action = 0x20;
        step = 1;
        break;
    case 1:
        if (unk1E0 == 0)
        {
            step = 2;
        }
        break;
    case 2:
        D_800C5640->func_8001CE18(0x858, 0);
        new Pickup(collider.unk1A, &pos, &rot, 3, 1, 0x858, 0x15);
        state |= 0x1000;
        StartMode(this, 3);
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_80083FF4()
{
    s32 last = step;

    switch (last)
    {
    case 0:
        action = 0x2A;
        step = 1;
        break;
    case 1:
        if (time == 20)
        {
            Matrix m;
            Vec3 place;

            m.Copy(&func_8008794C(&halves[1]->list, 0)->model->local);
            s16 shoulder = m.t[1] - pos.y;
            place.Set(m.t[0], m.t[1], m.t[2]);
            *(Vec3*)m.t = place;
            new ShotHand(&m, shoulder, GetAngle(&collider), GetArea(&collider), 0x33, (Collider*)&collider, 0x2AF80010);
        }
        if (unk1E0 == 0)
        {
            step = 2;
        }
        break;
    case 2:
        StartMode(this, 3);
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

s32 MainPlayer::func_800841E0(s32 no)
{
    s32 result = 0;
    Vec3 from;
    WalkHit found;
    s16 dir = ((GetAngle(&collider) & 0xFFF) + 0x200) & 0x1C00;
    s32 y = D_80017F90[param->unk0A][no].x;
    s16 distance = D_80017F90[param->unk0A][no].y;
    from.Set(&pos);
    from.x += Sin(dir) * distance >> 12;
    from.y += y;
    from.z += Cos(dir) * distance >> 12;
    D_800CB61C->func_800769B0(collider.unk1A, &from, 100, &found);

    s32 isFloor = 0;

    if (found.unk30 != NULL)
    {
        s32 kind = found.unk08 != 0 ? *(u16*)found.unk08 >> 8 & 15 : 0;

        if (kind == 1)
        {
            isFloor = 1;
        }
    }
    if (isFloor)
    {
        Vec3* place = &found.LineHit::pos;

        if (abs(place->y - pos.y) > (y * 15) >> 4)
        {
            routeAngle = dir;
            routePos.Set(place);
            result = 1;
        }
    }
    return result;
}

ColliderBase* MainPlayer::func_800844FC()
{
    BoxCollider* self = &collider;

    if (self->unk1A != 0)
    {
        box = NULL;
        return NULL;
    }

    Vec3 from;
    s16 distance = D_80017FA0[param->unk0A].distance;

    s16 dir = ((GetAngle(self) & 0xFFF) + 0x200) & 0x1C00;

    from.Set(&pos);

    from.x += Sin(dir) * distance >> 12;
    from.z += Cos(dir) * distance >> 12;

    BoxCollider* body = &collider;
    ColliderBase* first = (ColliderBase*)D_800CB61C->boxes->GetFirst();
    s32 size = param->unk0A;
    ColliderBase* thing = func_800723CC(D_800CB61C, first, body->unk1A, &from, D_80017FA0[size].height, D_80017FA0[size].range, body);

    if (thing != NULL)
    {
        PrintState(1, "THERE IS BOX\n");
        box = thing;
        if (thing->Push(&collider.pos, dir, body->top, 0))
        {
            routeAngle = dir;
            routePos = from;
            return thing;
        }
        thing = NULL;
    }
    box = NULL;
    return thing;
}

ColliderBase* MainPlayer::func_800847B0()
{
    ColliderBase* result = NULL;
    Vec3 from;
    ColliderBase* found = NULL;

    from.Set(&pos);

    s32 range = param->unk0A == 1 ? 300 : 600;

    if (func_80086D28(collider.unk1A, &from, rot.vy, range, 0x600, &found))
    {
        if (found->GetType() == 4)
        {
            switch (found->kind)
            {
            case 1:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
                result = found;
                break;
            default:
                result = NULL;
                break;
            }
        }
    }
    return result;
}

s32 MainPlayer::func_800848B0()
{
    s32 result = 0;
    WalkHit found;
    WalkHit* all = &found;
    MotionInfo* info = func_80056EDC(action);

    if (info == NULL)
    {
        return result;
    }
    if (info->speed == 0)
    {
        return 0;
    }

    s32 range = param->unk0A == 1 ? 100 : 200;
    s32 kind = FindWall(&collider, rot.vy + info->GetTurn(), range, all);

    if (kind == 15)
    {
        result = 1;
        unk24A = ((s16*)&all->unk4C)[1];
    }
    else if (kind >= 11 && kind <= 13)
    {
        result = 2;
    }
    return result;
}

extern s16 D_800CD3F0; /* scale of the angle it aims at */

inline ColliderBase* CanSee(s32 area, Vec3* from, Vec3* to, LineHit* hit, ColliderBase* self) { return D_800CB61C->func_8007669C(area, from, to, hit, self, 1); }

s32 MainPlayer::func_80084A14(s32 area, Vec3* from, s16 angle, const s16 distance, s16 width, ColliderBase** target, s16* found)
{
    s32 result = -1;
    FoundList list;
    FoundList* all = &list;
    s16 range = width * D_800CD3F0 >> 12;

    unk2B0 = 0;
    unk2B4 = 0;
    if (range > 0x800)
    {
        range = 0x800;
    }

    BoxCollider* body = &collider;

    if (func_80076228(D_800CB61C, area, from, angle, distance, range, body, all, 0x401C, -1, 0) > 0)
    {
        FoundCollider* item;

        for (item = all->first; item != NULL; item = item->next)
        {
            s32 isTarget = 0;
            s32 type = item->collider->GetType();
            s32 kind = item->collider->kind;

            if (type == 14 || type == 3 || (type == 4 && (kind == 2 || kind == 3)))
            {
                isTarget = 1;
            }
            if (isTarget == 1)
            {
                if (item->unk12 == 1)
                {
                    *found = item->angle;
                    *target = item->collider;
                    result = 1;
                }
                else
                {
                    LineHit hit;
                    Vec3 to = item->pos;

                    if (!(item->collider->flags & 0x20))
                    {
                        to.y = from->y;
                    }
                    ColliderBase* self = &collider;
                    if (CanSee(self->unk1A, from, &to, &hit, self))
                    {
                        if (hit.unk24 == item->collider)
                        {
                            unk2B0 = 0x1000 - (item->angle << 12) / (width / 2);
                            if (unk2B0 > 0x1000)
                            {
                                unk2B0 = 0x2000 - unk2B0;
                            }

                            WeaponInfo* info = gun->info;
                            s16 level = param->unk0A;
                            s32 d = hit.distance - (info->unk06 * 4 >> level);
                            s16 rest = d;
                            s16 scale;

                            if (rest > 0)
                            {
                                s32 ratio;

                                if (info->unk0A != 0)
                                {
                                    ratio = (rest << 12) / (info->unk0A * 4 >> level);
                                }
                                else
                                {
                                    ratio = 0;
                                }
                                scale = 0x1000 - ratio;
                                if (scale > 0x1000)
                                {
                                    scale = 0x1000;
                                }
                            }
                            else
                            {
                                scale = 0x1000;
                            }
                            unk2B4 = scale;
                            result = abs(item->angle) <= width >> 1;
                            *found = item->angle;
                            *target = item->collider;
                        }
                    }
                }
            }
            if (result == 1)
            {
                break;
            }
        }
    }
    return result;
}

extern u8 D_800C74E7; /* flags for tests, 0x10: no damage */

s32 MainPlayer::func_80084DEC()
{
    s32 result = 0;

    if (D_800CA2E4->func_80067460() != 1)
    {
        return result;
    }
    if (state & 0x20000)
    {
        return 0;
    }

    s32 kind = -1;
    HitInfo* hit = &collider.unk30;

    if (unk1D0 == 3 || unk1D0 == 16 || unk1D0 == 5 || unk1D0 == 7 || unk1D0 == 23)
    {
        if (unk1F8 == 0)
        {
            unk254 = hit->damage;
            unk256 = hit->weapon;
            unk258 = hit->angle;
            if (unk254 > 0 && !(state & 1))
            {
                WeaponInfo* info = &D_800CBE30[unk256];

                if (!(D_800C74E7 & 0x10))
                {
                    D_800CA2E4->func_800674C8(-unk254);
                }
                if (D_800CA2E4->func_80067544() <= 0)
                {
                    func_80078C98(&collider.unk30);
                    return -1;
                }
                if (unk254 >= 820)
                {
                    D_800C8978->func_80040210(0);
                }

                s32 damageMotion = unk1D0 == 16 ? 0x1D : func_800547B8();
                s32 wait;

                kind = info->unk20;
                if (kind == 7)
                {
                    wait = 1;
                }
                else
                {
                    wait = D_80017FB4[param->unk06[0]];
                }
                if (damageMotion == -2)
                {
                    switch (kind)
                    {
                    case 9:
                        D_800CA2E4->func_80067570(0);
                        break;
                    case 7:
                        wait = 0;
                        switch (unk256)
                        {
                        case 0x2E:
                            damageLight = 300;
                            break;
                        case 0x34:
                            if (damageLight == 0)
                            {
                                damageMotion = 16;
                                func_800566C4(0xA1, 0);
                            }
                            /* fallthrough */
                        case 0x2D:
                            damageLight += 20;
                            break;
                        }
                        if (unk1D0 != 5 && unk1D0 != 7)
                        {
                            func_80085220(unk256);
                        }
                        break;
                    }
                }
                else
                {
                    switch (unk256)
                    {
                    case 0x2F:
                    case 0x32:
                    case 0x33:
                        damageLight = 150;
                        break;
                    }
                }
                unk1F8 = wait;
                if (unk1D0 == 5 || unk1D0 == 7)
                {
                    func_80085220(unk256);
                    func_80078C98(&collider.unk30);
                    return 0;
                }
                if (damageMotion > 0)
                {
                    unk25A = damageMotion;
                    result = 1;
                }
            }
        }
        else if (unk1F8 > 0)
        {
            unk1F8--;
        }
    }
    if (collider.unk30.damage != 0 && kind != 7)
    {
        Vec3* place = &pos;
        Vec3* from = &hit->place;
        s32 x = abs(from->x - place->x);
        s32 z = abs(from->z - place->z);

        if (x > 1200 || z > 1200)
        {
            Vec3 goal;

            goal.Set(from->x, from->y, from->z);
            if (hit->part == 0x44)
            {
                goal.y -= 200 >> param->unk0A;
            }
            else
            {
                goal.y -= 600 >> param->unk0A;
            }

            new RayStarter(D_800CA374, 0x11, collider.GetOwner(), &pos, collider.GetOwner(), &goal, 0);
        }
    }
    func_80078C98(&collider.unk30);
    return result;
}

inline Vec3* GetBodyPos(MainPlayer* player) { return (Vec3*)func_8008794C(&player->halves[1]->list, 0)->model->local.t; }

void MainPlayer::func_80085220(s32 no)
{
    Vec3 place;
    Vec3 offset;
    s32 size = 100;
    s32 pattern = -1;

    offset.y = -140;
    if (param->unk0A == 1)
    {
        offset.y = -70;
        size = 50;
    }

    Vec3 center = *GetBodyPos(this);
    Vec3 eye;
    s32 angle = func_8008F974(center, eye = Vec3(D_800CC5FC->pos));

    offset.x = size * Sin(angle) >> 12;
    offset.z = size * Cos(angle) >> 12;
    offset.x += (rand() & 0x7F) - 64;
    offset.y += (rand() & 0x7F) - 64;
    offset.z += (rand() & 0x7F) - 64;
    place.x = GetBodyPos(this)->x + offset.x;
    place.y = GetBodyPos(this)->y + offset.y;
    place.z = GetBodyPos(this)->z + offset.z;

    s16 sound = func_800863D4(no, param->unk0A, 0);

    if (sound != -1)
    {
        func_800566C4(sound, 0);
    }
    switch (no)
    {
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
        place.x = GetBodyPos(this)->x + offset.x;
        place.y = GetBodyPos(this)->y + offset.y;
        place.z = GetBodyPos(this)->z + offset.z;
        pattern = 0;
        new Effect(D_800CA374, 28, priOffset, 0x91, collider.GetOwner(), 0, place);
        D_800CC5FC->kick = 0x400;
        break;
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
        place.x = GetBodyPos(this)->x + offset.x;
        place.y = GetBodyPos(this)->y + offset.y;
        place.z = GetBodyPos(this)->z + offset.z;
        pattern = 0;
        new Effect(D_800CA374, 28, priOffset, 0x91, collider.GetOwner(), 0, place);
        D_800CC5FC->kick = 0x400;
        break;
    case 45:
    case 46:
    case 52:
        pattern = 0;
        break;
    case 47:
        place.x = GetBodyPos(this)->x + offset.x;
        place.y = GetBodyPos(this)->y + offset.y;
        place.z = GetBodyPos(this)->z + offset.z;
        pattern = 7;
        new Effect(D_800CA374, 28, priOffset, 0x91, collider.GetOwner(), 0, place);
        D_800CC5FC->kick = 0x400;
        break;
    case 49:
    case 50:
    case 51:
        place.x = GetBodyPos(this)->x + offset.x;
        place.y = GetBodyPos(this)->y + offset.y;
        place.z = GetBodyPos(this)->z + offset.z;
        pattern = 4;
        new Effect(D_800CA374, 28, priOffset, 0x91, collider.GetOwner(), 0, place);
        break;
    }
    if (pattern != -1)
    {
        D_800C8978->func_80040210(pattern);
    }
}

ColliderBase* MainPlayer::func_800857E0()
{
    ColliderBase* result = NULL;
    s32 no = hand == 0 ? 11 : 19;
    s16 range = (D_800CBE30[no].unk06 + D_800CBE30[no].unk0A) * collider.unk30.range;
    s16 width = gun->info->unk08;
    Vec3 from;
    ColliderBase* found;

    from.Set(&pos);

    BoxCollider* body = &collider;

    if (FindThing(body, body->unk1A, &from, rot.vy, range, width, &found))
    {
        s32 isBody = 0;

        if (found->kind == 2)
        {
            s32 isDead = found->flags & 0x10;

            isBody = isDead == 0;
        }
        if (isBody)
        {
            s32 angle = rot.vy;

            if ((s16)abs((s16)func_80093490(angle, found->GetAngle())) < 0x200)
            {
                result = found;
            }
        }
    }
    return result;
}

inline void HitCollider(ColliderBase* target, s32 weaponNo, Vec3& p, Vec3& at, const Vec3& from, s32 area, s32 motion, s32 power)
{
    at = from;
    func_800787B8(&target->unk30, weaponNo, p = at, area, motion, 0, power);
}

void MainPlayer::func_80085A04(ColliderBase* target, s32 area, Vec3* from, s32 weaponNo, s32 isHit)
{
    Matrix* place = NULL;
    Matrix m;

    if (target != NULL)
    {
        place = &m;
        place->Identity();
        ((Vec3*)m.t)->Set(target->GetPos().x, target->GetPos().y, target->GetPos().z);
        if (target->unk1A != area)
        {
            D_800CA2E4->func_80064524(place, target->unk1A, place, area);
        }
        m.t[1] += target->GetHeight() >> 1;
    }
    func_80085DB8(weaponNo, place);

    s32 isSeen = 0;

    if ((state & 0x10000) || (target != NULL && target->GetType() != 4))
    {
        isSeen = 1;
    }
    if (isSeen && target != NULL)
    {
        Vec3 p;
        Vec3 a;
        Vec3 b;

        switch (weaponNo)
        {
        case 10:
            break;
        case 11:
        case 12:
        case 19:
            if (isHit == 1)
            {
                s32 angle = rot.vy;

                if (abs(func_80093490(angle, target->GetAngle())) < 0x100)
                {
                    HitCollider(target, weaponNo, p, a, *from, collider.unk1A, motion, 0x100);
                    D_800CA2E4->func_8006487C(1);
                }
            }
            break;
        default:
            if (isHit == 1)
            {
                if (action == 0x45)
                {
                    weaponNo += 2;
                }

                s32 power = unk27E >> 4;

                if (action == 0x44 || action == 0x45 || action == 0x32)
                {
                    switch (target->unk30.part)
                    {
                    case 3:
                    case 10:
                    case 11:
                    case 50:
                    case 68:
                        break;
                    default:
                        power = power * 3 >> 2;
                        break;
                    }
                }

                HitCollider(target, weaponNo, p, b, *from, collider.unk1A, motion, power);
            }
            D_800CA2E4->func_8006487C(1);
            break;
        }
    }
    D_800CA2E4->func_800648EC(1);
}

inline s32 GetDirection(const Vec3& a, const Vec3& b)
{
    Vec3 from = a;
    Vec3 to = b;

    return func_8008F974(from, to);
}

void MainPlayer::func_80085DB8(s32 weaponNo, Matrix* place)
{
    Matrix* target = place;
    s32 pattern = -1;
    Matrix muzzle1 = func_80054530(1, weaponNo, 0);
    Matrix muzzle0 = func_80054530(0, weaponNo, 0);
    Matrix case1 = func_80054530(1, weaponNo, 1);
    Matrix case0 = func_80054530(0, weaponNo, 1);
    s32 sound = func_800862BC(weaponNo, param->unk0A, 0);

    switch (weaponNo)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 7:
    case 18:
        new Effect(0x21, priOffset, collider.GetOwner(), &muzzle1);
        new Effect(0x38, priOffset, collider.GetOwner(), &case1);
        break;
    case 6:
    {
        s32 isLeft = 0;

        if (action == 0x43 ? halves[1]->frame == 15 : halves[1]->frame == 5)
        {
            isLeft = 1;
        }
        if (isLeft)
        {
            new Effect(0x20, priOffset, collider.GetOwner(), &muzzle0);
            new Effect(0x3B, priOffset, collider.GetOwner(), &case0);
            break;
        }
    }
        /* fallthrough */
    case 4:
    case 5:
    case 17:
        new Effect(0x20, priOffset, collider.GetOwner(), &muzzle1);
        new Effect(0x37, priOffset, collider.GetOwner(), &case1);
        break;
    case 9:
        new Effect(0x22, priOffset, collider.GetOwner(), &muzzle1);
        new Effect(0x38, priOffset, collider.GetOwner(), &case1);
        break;
    case 10:
    {
        D_800CC5FC->func_8007AED4(0, 4, 0x1000, 0x40);
        new Effect(0x23, priOffset, collider.unk1A, &muzzle1);

        Matrix m;
        Vec3 from;
        Vec3 a;
        Vec3 a2;
        Vec3 b;
        Vec3 b2;
        Vec3 b3;
        s16 pitch;
        s16 angle;

        m.Identity();
        func_80080630(&from);
        *(Vec3*)m.t = from;
        if (target != NULL)
        {
            pitch = func_8008F900(a = (a2 = *(Vec3*)m.t), b = (b2 = *(Vec3*)target->t));
            angle = func_8008F974(a = (a2 = *(Vec3*)m.t), b = (b3 = *(Vec3*)target->t));
        }
        else
        {
            pitch = 0;
            angle = rot.vy;
            if (action == 0x43)
            {
                angle += 0x800;
            }
        }
        func_80045F84(&m, pitch, angle, 0);
        if (param->unk0A == 0)
        {
            new ShotAccel(&m, collider.GetOwner(), (s16)weaponNo, (Collider*)&collider, 0x10000);
        }
        else
        {
            new ShotAccel(&m, collider.GetOwner(), (s16)weaponNo, (Collider*)&collider, 0x20000);
        }
        pattern = 2;
        break;
    }
    case 19:
        break;
    }
    if (sound != -1)
    {
        func_800566C4(sound, 0);
    }
    if (pattern != -1)
    {
        D_800C8978->func_80040210(pattern);
    }
}

s16 MainPlayer::func_800862BC(s32 ground, s32 foot, s32 kind)
{
    s16 run1;
    s16 jump0;
    s16 jump1;
    s16 result = -1;
    s16 run0;
    s16 walk1;
    s16 walk0;
    u16 zero = 0; /* matching trick */

    jump1 = -1;
    jump0 = -1;
    run1 = -1;
    run0 = -1;
    walk1 = -1;
    walk0 = -1;

    switch (ground)
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 13:
    case 14:
    case 15:
    case 16:
        walk0 = 0x20E;
        walk1 = 0x20F;
        break;
    case 4:
    case 5:
    case 17:
        walk0 = 0x214;
        walk1 = 0x215;
        run0 = 0x216;
        run1 = 0x217;
        jump0 = 0x34;
        jump1 = 0x35;
        break;
    case 7:
    case 18:
        walk0 = 0x218;
        walk1 = 0x219;
        run0 = 0x21A;
        run1 = 0x21B;
        jump0 = 0x34;
        jump1 = 0x35;
        break;
    case 6:
        walk0 = 0x214;
        walk1 = 0x215;
        run0 = 0x216;
        run1 = 0x217;
        jump0 = 0x34;
        jump1 = 0x35;
        break;
    case 9:
        walk0 = 0x21C;
        walk1 = 0x21D;
        run0 = 0x21E;
        run1 = 0x21F;
        jump0 = 0x34;
        jump1 = 0x35;
        break;
    case 10:
        walk0 = 0x220;
        walk1 = 0x221;
        run0 = 0x222;
        run1 = 0x223;
        jump0 = 0x34;
        jump1 = 0x35;
        break;
    case 11:
    case 19:
        walk0 = 0x1D;
        walk1 = 0x1E;
        break;
    }
    if (kind == zero)
    {
        result = foot == 0 ? walk0 : walk1;
    }
    else if (kind == 1)
    {
        result = foot == 0 ? run0 : run1;
    }
    else if (kind == 2)
    {
        result = foot == 0 ? jump0 : jump1;
    }
    return result;
}

s16 MainPlayer::func_800863D4(s32 no, s32 foot, s32 unused)
{
    s16 cloth1 = -1;
    s16 cloth0 = -1;
    s16 sound1 = -1;
    s16 sound0 = -1;

    switch (no)
    {
    case 0x14:
    case 0x15:
        sound0 = 0x21;
        sound1 = 0x22;
        if (hand == 0)
        {
            cloth0 = 0xA0;
            cloth1 = 0xA1;
        }
        else
        {
            cloth0 = cloth1 = 0x18D;
        }
        break;
    case 0x17:
        sound0 = 0x91;
        sound1 = 0x92;
        if (hand == 0)
        {
            cloth0 = 0xA0;
            cloth1 = 0xA1;
        }
        else
        {
            cloth0 = cloth1 = 0x18D;
        }
        break;
    case 0x16:
    case 0x18:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2B:
    case 0x2C:
        if (hand == 0)
        {
            cloth0 = 0xA0;
            cloth1 = 0xA1;
        }
        else
        {
            cloth0 = cloth1 = 0x18D;
        }
        break;
    case 0x2A:
        sound0 = 0x1AE;
        sound1 = 0x1E5;
        if (hand == 0)
        {
            cloth0 = 0xA0;
            cloth1 = 0xA1;
        }
        else
        {
            cloth0 = cloth1 = 0x18D;
        }
        break;
    case 0x30:
        if (frames & 31)
        {
            break;
        }
        /* fallthrough */
    case 0x2F:
    case 0x31:
    case 0x32:
    case 0x33:
        if (hand == 0)
        {
            cloth0 = 0xA0;
            cloth1 = 0xA1;
        }
        else
        {
            cloth0 = cloth1 = 0x18D;
        }
        break;
    }

    s16 sound;
    s16 cloth;

    if (foot == 0)
    {
        sound = sound0;
        cloth = cloth0;
    }
    else
    {
        sound = sound1;
        cloth = cloth1;
    }

    if (cloth != -1)
    {
        func_800566C4(cloth, 0);
    }
    return sound;
}

s32 MainPlayer::func_80086508()
{
    s16 best = 0x1000;
    s32 i = 0;
    BoxCollider* body = &collider;
    s32 count = D_800CA2E4->func_800646B4(body->unk1A, sector);
    s32 area = body->unk1A;
    ShortPos from;

    SetShort(&from, &pos);

    s16 angle = rot.vy;

    for (; i < count; i++)
    {
        ShortPos to = *D_800CA2E4->func_800646FC(area, D_800CA2E4->func_800645F8(area, sector, i));
        ShortPos start = from;
        s16 left = func_80093490(angle, func_8008F880(start, to));

        if (abs(left) < abs(best))
        {
            best = left;
        }
    }
    return angle + best;
}

inline ColliderBase* GetTarget(TargetMark* mark)
{
    ColliderBase* result = NULL;

    if (mark->target != NULL)
    {
        s32 kind = mark->target->kind;

        if (kind == 2 || kind == 3)
        {
            result = mark->target;
        }
    }
    return result;
}

void TargetMark::func_800866C8()
{
    ColliderBase* other = GetTarget(this);
    Vec3 place;

    if (other != NULL && !(other->flags & 0x40))
    {
        D_800CA2E4->func_80067B58();
        place = pos;
        effect->func_8007855C(0, other->unk1A, &place, 0, 1, size.vx, size.vy, size.vz, 0);
    }
    else
    {
        place.Set(0, 0, 0);
        effect->func_8007855C(0, 0, &place, 0, 0, 0x1000, 0x1000, 0x1000, 0);
    }
}

s32 TargetMark::func_800867E0(ColliderBase* other) { return target == other; }

s32 TargetMark::Update()
{
    func_800866C8();
    target = NULL;
    time++;
    return 0;
}

TargetMark::~TargetMark() { delete effect; }

TargetMark::TargetMark(Task* parent, s32 id) : Task(parent, id, 2)
{
    target = NULL;
    effect = new BodyEffect(-20, 20);
    time = 0;
}

void MainPlayer::func_800868F0() {}

s32 MainPlayer::func_800868F8(ColliderBase* other) { return mark->func_800867E0(other); }

static inline s32 GetNumber(s16 n) { return n; }

s32 MainPlayer::func_8008691C(s32 area, Vec3* from, s16 angle, ColliderBase** target, s16* found)
{
    s32 no = func_8007DA78(gun->kind);
    s16 first = D_800CBE30[no].unk06;
    s16 count = GetNumber(gun->unk1E);
    s16 width = gun->info->unk08;
    s32 range = (first + D_800CBE30[no].unk0A) * collider.unk30.range;

    width *= count;

    if (width > 0x800)
    {
        width = 0x800;
    }
    return func_80084A14(area, from, angle, range, width, target, found);
}


s16 MainPlayer::func_80086A1C(s32 toArea, Vec3* to, s16 part)
{
    Vec3 place;

    if (toArea != collider.unk1A)
    {
        D_800CA2E4->func_800644F0(to, toArea, &place, collider.unk1A);
    }
    else
    {
        place = *to;
    }

    s16 angle = GetDirection(pos, place);
    SVec* r = &rot;
    s16 left = func_80093490(r->vy, angle);
    s32 step = left * part >> 12;

    left -= step;
    r->vy = (r->vy + step) & 0xFFF;
    return left;
}

s32 MainPlayer::func_80086B34(Vec3* to)
{
    s32 count = 0;
    s32 left = to->x - pos.x;

    if (abs(left) <= SPEED)
    {
        pos.x = to->x;
        count = 1;
    }
    else if (left > 0)
    {
        pos.x += SPEED;
    }
    else
    {
        pos.x -= SPEED;
    }
    left = to->y - pos.y;
    if (abs(left) <= SPEED)
    {
        pos.y = to->y;
        count++;
    }
    else if (left > 0)
    {
        pos.y += SPEED;
    }
    else
    {
        pos.y -= SPEED;
    }
    left = to->z - pos.z;
    if (abs(left) <= SPEED)
    {
        pos.z = to->z;
        count++;
    }
    else if (left > 0)
    {
        pos.z += SPEED;
    }
    else
    {
        pos.z -= SPEED;
    }
    return count == 3;
}

s32 MainPlayer::func_80086C74(s16 angle)
{
    SVec* r = &rot;
    s32 isDone = 0;
    s32 left = func_80093490(r->vy, angle);

    if (abs(left) < 32)
    {
        r->vy = angle;
        isDone = 1;
    }
    else
    {
        r->vy += (s16)left >> 3;
    }
    return isDone;
}

void MainPlayer::func_80086D00() { state |= 0x400; }

void MainPlayer::func_80086D14() { state |= 0x200; }

s32 MainPlayer::func_80086D28(s32 area, Vec3* from, s16 angle, const s16 range, const s16 width, ColliderBase** found)
{
    s32 result = 0;
    FoundList list;
    FoundList* all = &list;

    if (func_80076228(D_800CB61C, area, from, angle, range, width, &collider, all, 0x10, -1, 0) > 0)
    {
        FoundCollider* first = all->first;

        if (first != NULL)
        {
            if (first->collider->GetType() == 4)
            {
                if (abs(first->angle) <= width >> 1)
                {
                    *found = first->collider;
                    result = 1;
                }
            }
        }
    }
    return result;
}

s32 MainPlayer::func_80086E3C()
{
    s32 result = 0;

    if (D_800CA2E4->unk1B0 == -1 && param->unk0A == 1 && func_80055950(9) == 0)
    {
        if (obstacle == 0x10 || obstacle == 10)
        {
            moveMode = 3;
            StartMode(this, 0x16);
            action = 9;
            func_8005423C(9, -1);
            unk1E0 = 1;
            result = 1;
        }
    }
    return result;
}

s32 MainPlayer::func_80086F40()
{
    s32 result = 0;
    Touch touch;

    if (func_800718E8(D_800CB61C, &collider, 7, &touch, NULL) != 0)
    {
        PlacedCollider* place = (PlacedCollider*)touch.collider;

        if (place->unk58 == 0)
        {
            routeAngle = place->GetAngle();
            routeStart = place->unk5C;
            route = place->unk60;
            result = 1;
        }
    }
    return result;
}

s32 MainPlayer::func_80086FEC(s16 angle, s16 distance)
{
    if (box != NULL)
    {
        return box->Push(&collider.pos, angle, collider.top, distance);
    }
    return 0;
}

void MainPlayer::func_8008704C()
{
    s32 last = step;

    switch (last)
    {
    case 0:
        action = 0x22;
        step = 1;
        break;
    case 1:
        if (unk1E0 == 0)
        {
            step = 2;
        }
        break;
    case 2:
        D_800CA2E4->func_80064BC4((s32)unk264);
        StartMode(this, 3);
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_800871B4()
{
    s32 last = step;

    switch (last)
    {
    case 0:
        action = unk200;
        step = 1;
        /* fallthrough */
    case 1:
        if (unk1E0 == 0)
        {
            StartMode(this, 3);
        }
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_80087278()
{
    s32 last = step;

    if (last == 0)
    {
        action = 4;
        step = 1;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_800872B4()
{
    s32 last = step;

    switch (last)
    {
    case 0:
        action = 0x28;
        step = 1;
        break;
    case 1:
        if (unk1E0 == 0)
        {
            StartMode(this, 3);
        }
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_80087380()
{
    s32 last = step;

    if (last == 0)
    {
        StartMode(this, 3);
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_80087418()
{
    s32 last = step;

    switch (last)
    {
    case 0:
        action = 4;
        step = 1;
        rot.vy = nextAngle;
        /* fallthrough */
    case 1:
        if (time >= 6)
        {
            D_800CA2E4->unk44 = 2;
            step = 2;
        }
        break;
    case 2:
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_8008748C()
{
    s32 last = step;

    switch (last)
    {
    case 0:
        action = 0x20;
        step = 1;
        break;
    case 1:
        if (unk1E0 == 0)
        {
            step = 2;
        }
        break;
    case 2:
        D_800CA2E4->func_80064BE0(unk24C);
        StartMode(this, 3);
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_80087584()
{
    s32 last = step;

    if (last == 0 && targetTime <= 0 && unk1E0 == 0)
    {
        action = 0;
        StartMode(this, 3);
        moveMode = 0;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

s32 MainPlayer::func_800567F4()
{
    if (skin != NULL)
    {
        SetPri(view->pri, skin);
    }
    if (body != NULL)
    {
        s16 light = damageLight;

        if (param->unk0A == 1)
        {
            light = light >> 1;
        }
        body->brightness = light;
        SetPri(view->pri, body);
    }
    if (damageLight > 0)
    {
        if (damageLight > 100)
        {
            damageLight -= 10;
        }
        else if (damageLight > 30)
        {
            damageLight -= 5;
        }
        else
        {
            damageLight--;
        }
        if (damageLight > 200)
        {
            damageLight = 200;
        }
        if (damageLight < 0)
        {
            damageLight = 0;
        }
    }
    return 0;
}

void MainPlayer::func_80087714(s16 angle, s16 start, s32 newRoute, s16 newArea)
{
    s32 area2 = newArea;

    nextAngle = angle;
    routeStart = start;
    route = newRoute;
    nextArea = area2;
    StartMode(this, 0x10);
}

void MainPlayer::func_80087794(s32 no)
{
    unk1D0 = no;
    step = 0;
    time = 0;
    unk1E0 = 0;
    unk2A4 = 0;
    unk2AC = -1;
    func_80078C98(&collider.unk30);
    unk274 = 0;
    state &= ~0x20000;
    state &= ~0x40000;
}

s32 MainPlayer::func_800877FC() { return unk1D0 == 3 && unk1E0 == 0 && frames >= 11; }

void MainPlayer::func_80087834(s16 n) { D_800CA2E4->func_80067570(n); }

MainPlayer::~MainPlayer()
{
    delete voice2;
    if (skin != NULL)
    {
        skin->flags |= 8;
    }
    delete gun;
    delete body;
}

extern "C" Bone* func_8008794C(BoneList* list, s32 no) { return &list->bones[no]; }

extern "C" void func_8008796C(s32 mask, const char* format, ...) {}
extern "C" void func_80087994(s32 mask, s32 color, const char* format, ...) {}
