#include "gl_27/helicopter.h"
#include "gl_20/flash.h"
#include "menu.h"
#include "main/gte_turn.h"
#include <inline_c.h>

extern "C"
{
void func_800702C4(FlyVec* v);                 /* normalize */
void func_80039FC0(s32 voice, s32 left, s32 right);
}

inline Skeleton* GetPlayerBody() { return D_800CA2E4->unk260->unk44; }

inline void Create(Ref<Model>& model) { model = new Model; }

void SetVolume(Voice* voice, MATRIX* m, s32 far, s32 near, s32 min);

Helicopter::Helicopter(Task* parent, s32 id, EnemyParam* param, EnemyState* state) : Task(parent, id, 2), no(param->unk00)
{
    maxEnergy = state->energy;
    energy = state->energy;
    time = 0;
    collider.unk30.range = 2;
    BoxCollider* box = &collider;
    box->unk14 = param->unk00;
    box->SetBox(param->stat.unk00[0], 400, -400);
    box->SetKind(param->stat.unk00[4]);
    box->unk19 = param->GetWeapon();
    box->flags |= 0x21;
    D_800CB61C->func_80076C94(box);
    CreateModels(D_800CB61C->models[param->stat.unk00[0]]);
    motion = NewPatrol();
    D_800CA2E4->func_80063E4C(0x1A6, &voice, 0, (Vec3*)models[0]->local.t, 0);
    func_80039FC0(voice.no, 0x1000, 0x1000);
    D_800CA2E4->func_800636E8(no);
}

Helicopter::~Helicopter()
{
    D_800CA2E4->func_80063E08(&voice);
    delete motion;
}

s32 Helicopter::Update()
{
    SetVolume(&voice, &models[0]->unk0C, 12000, 3000, 0x400);
    s32 damage = collider.unk30.damage;
    BoxCollider* box = &collider;
    if (damage > 0 && energy != 0 && !(flags >> 4 & 1))
    {
        delete motion;
        FlyMotion* next = NULL;
        if (energy < damage)
        {
            if (energy != 0)
            {
                D_800CA2E4->func_80063500(no);
                box->Disable();
            }
            energy = 0;

            FlyVec p;
            FlyVec r;
            p.Set(-400, -1000, 10000);
            r.vx = -0x71;
            r.vy = -0x155;
            r.vz = 0;
            FlyMotion* crash = new Crash(NULL, 120);
            next = new MoveTo(crash, &p, &r, 180);
        }
        else
        {
            energy -= damage;
        }
        motion = new Hit(next, 30);
        func_80078C98(&collider.unk30);
    }

    FlyMotion* next = motion->Step(this);
    Move();
    if (next == NULL)
    {
        next = motion->TakeNext();
        delete motion;
        if (next == NULL)
        {
            s32 end = 18000;

            if (GetLevel() == 2)
            {
                end = 5400;
            }
            if (time < end)
            {
                next = NewPatrol();
            }
            else
            {
                FlyVec p;
                FlyVec r;
                p.Set(-400, -1000, 10000);
                if (rot.vy < 0)
                {
                    r.vx = -0x71;
                    r.vy = 0x800;
                    r.vz = -0xAA;
                }
                else
                {
                    r.vx = -0x71;
                    r.vy = -0x800;
                    r.vz = 0xAA;
                }
                FlyMotion* attack = new Attack(NULL);
                next = new MoveTo(attack, &p, &r, 180);
                flags |= 0x10;
                collider.Disable();
                time = 0;
            }
        }
    }
    motion = next;

    if ((time & 3) == 0 && rand() < ((maxEnergy - energy) << 15) / maxEnergy)
    {
        Vec3 p;
        Matrix* m = &models[0]->local;
        p.Set(m->t[0], m->t[1] - 200, m->t[2]);
        new Effect(D_800CA374, 0x34, 0, 0x91, 0, 0, p);
    }
    if ((flags >> 4 & 1) && time == 90)
    {
        D_800CA2E4->func_800635D0(no);
        D_800CA2E4->func_800635D0(no);
    }
    time++;
    return flags >> 2 & 2;
}

FlyMotion* Helicopter::NewPatrol()
{
    FlyVec p;
    FlyVec r;
    FlyVec min;
    FlyVec max;

    if (pos.X() > 0)
    {
        p.Set(-600, -1400, pos.Z() + 800);
        r.vx = -0x5B;
        r.vy = 0x71;
        r.vz = 0x5B;
        min.vx = 400;
        min.vy = -1620;
        min.vz = -400;
        max.vx = 2000;
        max.vy = -1580;
        max.vz = 200;
    }
    else
    {
        p.Set(1200, -1600, pos.Z() + 800);
        r.vx = -0x5B;
        r.vy = -0x71;
        r.vz = -0x5B;
        min.vx = -700;
        min.vy = -1420;
        min.vz = -400;
        max.vx = -400;
        max.vy = -1380;
        max.vz = 0;
    }
    if (max.vz < p.vz)
    {
        p.vz = min.vz;
    }
    FlyMotion* move = new MoveTo(NULL, &p, &r, 60);
    return new Patrol(move, &min, &max, 900);
}

void Helicopter::Move()
{
    pos.Add(&motion->move);
    rot.Add(&motion->turn);
    func_80045694(&models[0]->local, rot.vx + Sin(time * 32) / 128, rot.vy, rot.vz + Cos(time * 32) / 128);
    GetLocal(models[0])->SetTrans(pos.vx + Cos(time * 48) / 32, pos.vy + Sin(time * 32) / 32, pos.vz + Cos(time * 16) / 64);
    func_80045694(&models[1]->local, 0, time * 320, 0);
    GetLocal(models[1])->SetTrans(0, -100, 240);
    func_80045694(&models[2]->local, 0, -time * 320, 0);
    GetLocal(models[2])->SetTrans(0, -100, 240);

    FlyVec p;
    p.SetTrans(GetLocal(models[0]));
    collider.SetPos(&p);
    collider.SetTurn(rot.vy);
}

void Helicopter::CreateModels(Model* parent)
{
    Create(models[0]);
    Create(models[1]);
    Create(models[2]);
    models[0]->func_8004F2E0(parent);
    models[1]->func_8004F2E0(models[0]);
    models[2]->func_8004F2E0(models[0]);

    Ref<ModelNode> node;
    node = new ModelNode;
    node->model = models[0];
    D_800C8004->nodes.Add(&node->link);
    GetObjects()->func_80032024(&objects[0]);
    GetObjects()->func_80032024(&objects[1]);
    GetObjects()->func_80032024(&objects[2]);
    GetObjects()->func_80032024(&objects[3]);
    GetObjects()->func_80032024(&objects[4]);
    GetObjects()->func_80032024(&objects[5]);
    objects[0].node = node;
    objects[1].node = node;
    objects[2].node = node;
    objects[3].node = node;
    objects[4].node = node;
    objects[5].node = node;
    objects[0].model = models[0];
    objects[1].model = models[0];
    objects[2].model = models[0];
    objects[3].model = models[0];
    objects[4].model = models[1];
    objects[5].model = models[2];
    objects[0].resource.func_80031C04(D_800C7664, 0x14530001);
    objects[1].resource.func_80031C04(D_800C7664, 0x14530002);
    objects[2].resource.func_80031C04(D_800C7664, 0x14530003);
    objects[3].resource.func_80031C04(D_800C7664, 0x14530004);
    objects[4].resource.func_80031C04(D_800C7664, 0x14530007);
    objects[5].resource.func_80031C04(D_800C7664, 0x1453000A);
    pos.Set(1200, -1600, -600);
    rot.Set(-0x5B, -0x71, -0x5B);
}

/* Nothing but the player was in the way */
inline s32 IsFree(LineHit* hit) { return hit->unk24 == NULL || hit->unk24->GetType() == 4; }

/* Time the player has to aim before it evades */
inline s32 GetWait()
{
    if (GetLevel() == 2)
    {
        return 20;
    }
    if (GetLevel() == 1)
    {
        return 30;
    }
    return 48;
}

inline Patrol::Patrol(FlyMotion* next, FlyVec* newMin, FlyVec* newMax, s32 newTime) : FlyMotion(next)
{
    min = *newMin;
    max = *newMax;
    speed = 1;
    gunWait = 0;
    evadeWait = 0;
    lostTime = 60;
    time = newTime;
    dir.Set(0, 0, 0);
}

FlyMotion* Patrol::Step(Helicopter* heli)
{
    FlyVec p;

    p.SetTrans(GetLocal(GetPlayerBody()->list.bones[0].model));
    if (p.GetX() * heli->models[0]->local.t[0] >= 0)
    {
        lostTime = 60;
    }
    else if (lostTime > 0)
    {
        lostTime--;
    }
    else
    {
        return NULL;
    }

    Matrix* m = &heli->models[0]->local;
    if (m->m[0][0] * (p.GetX() - m->t[0]) + m->m[1][0] * (p.GetY() - m->t[1]) + m->m[2][0] * (p.GetZ() - m->t[2]) < 0)
    {
        dir.vx += heli->models[0]->local.m[0][0] / speed;
        dir.vz += heli->models[0]->local.m[2][0] / speed;
        turn.vy = -2;
    }
    else
    {
        dir.vx -= heli->models[0]->local.m[0][0] / speed;
        dir.vz -= heli->models[0]->local.m[2][0] / speed;
        turn.vy = 2;
    }

    s32 inside = 1;
    if (heli->pos.X() < min.vx)
    {
        dir.vx += 0x2000 / speed;
        inside = 0;
    }
    else if (heli->pos.X() > max.vx)
    {
        dir.vx -= 0x2000 / speed;
        inside = 0;
    }
    if (heli->pos.Y() < min.vy)
    {
        dir.vy += 0x2000 / speed;
        inside = 0;
    }
    else if (heli->pos.Y() > max.vy)
    {
        dir.vy -= 0x2000 / speed;
        inside = 0;
    }
    if (heli->pos.Z() < min.vz)
    {
        dir.vz += 0x2000 / speed;
    }
    else if (heli->pos.Z() > max.vz)
    {
        dir.vz -= 0x2000 / speed;
    }
    else if (inside)
    {
        MATRIX* view = &heli->models[0]->unk0C;
        s32 x = view->m[0][2];
        s32 z = view->m[2][2];
        s32 length = SquareRoot12((x * x + z * z) >> 12);

        if (length != 0)
        {
            x = (x << 12) / length;
            z = (z << 12) / length;

            Bone* bones = GetPlayerBody()->list.bones;
            MATRIX* own = &heli->models[0]->unk0C;
            MATRIX* other = &bones[0].model->unk0C;
            s32 dx = other->t[0] - own->t[0];
            s32 dz = other->t[2] - own->t[2];
            s32 distance = SquareRoot12((dx * dx + dz * dz) >> 12);

            if (distance != 0 && (dx * x + dz * z) / distance > Cos(56))
            {
                Vec3 from;
                Vec3 to;
                Matrix* m = GetLocal(heli->models[0]);

                s32 px = m->t[0];
                s32 py = m->t[1];
                s32 pz = m->t[2];
                from.x = px;
                from.y = py;
                from.z = pz;

                Matrix* target = GetLocal(bones[0].model);
                s32 x = target->t[0];
                s32 y = target->t[1] - 64;
                s32 z = target->t[2];
                to.x = x;
                to.y = y;
                to.z = z;

                LineHit hit;
                D_800CB61C->func_8007669C(0, &from, &to, &hit, &heli->collider, 0);
                if (IsFree(&hit))
                {
                    if (gunWait <= 0)
                    {
                        gunWait = 90;
                        speed = 1;
                        return new Gun(this, 60);
                    }
                    gunWait -= 2;
                }
            }
        }
    }
    if (gunWait < 8)
    {
        gunWait++;
    }
    else if (gunWait > 8)
    {
        gunWait--;
    }
    func_800702C4(&dir);

    s32 limit = GetWait();
    if (D_800CA2E4->func_80063BD0(&heli->collider))
    {
        if (evadeWait <= 0)
        {
            speed = 1;
            evadeWait = limit;
            return new Evade(this, 24, 64);
        }
        evadeWait--;
    }
    else if (evadeWait < limit)
    {
        evadeWait++;
    }
    if (speed < 16)
    {
        speed += 2;
    }
    move.Set(dir.vx * speed >> 12, dir.vy * speed >> 12, dir.vz * speed >> 12);
    if (time <= 0)
    {
        return NULL;
    }
    time--;
    return this;
}

inline Evade::Evade(FlyMotion* next, s16 newSpeed, s16 newTime) : FlyMotion(next)
{
    speed = 1;
    maxSpeed = newSpeed;
    time = newTime;
    dir.Set(0, 0, 0);
}

FlyMotion* Evade::Step(Helicopter* heli)
{
    Matrix* m = &GetPlayerBody()->list.bones[0].model->local;
    Matrix33 side;
    s32 angle = 0x555;

    if (m->m[0][0] * (heli->pos.X() - m->t[0]) + m->m[1][0] * (heli->pos.Y() - m->t[1]) + m->m[2][0] * (heli->pos.Z() - m->t[2]) < 0)
    {
        angle = -0x555;
    }
    gte_SetRotMatrix(m);
    func_8002FF50(angle, (MATRIX*)&side);
    dir.vx += side.m[0][2] / 4;
    dir.vz += side.m[2][2] / 4;
    func_800702C4(&dir);
    move.Set(dir.vx * speed >> 12, dir.vy * speed >> 12, dir.vz * speed >> 12);
    if (time == 0)
    {
        return NULL;
    }
    if (speed > time * 2)
    {
        speed -= 2;
    }
    else if (speed < maxSpeed)
    {
        speed += 8;
    }
    else
    {
        speed = maxSpeed;
    }
    time--;
    return this;
}

inline FlyMotion::~FlyMotion() { delete next; }

/* For the derived classes. The original has no copy of it (config/inline_order.txt) */
inline MoveTo::MoveTo(FlyMotion* next, s16 newTime) : FlyMotion(next)
{
    time = newTime;
    left = newTime;
}

inline MoveTo::MoveTo(FlyMotion* next, FlyVec* newPos, FlyVec* newRot, s32 newTime) : FlyMotion(next)
{
    time = newTime;
    left = newTime;
    pos.Copy(newPos);
    rot.Copy(newRot);
}

FlyMotion* MoveTo::Step(Helicopter* heli)
{
    if (left <= 0)
    {
        move.Set(pos.X() - heli->pos.X(), pos.vy - heli->pos.Y(), pos.vz - heli->pos.Z());
        turn.Set(rot.X() - heli->rot.X(), rot.vy - heli->rot.Y(), rot.vz - heli->rot.Z());
        return NULL;
    }
    if (left < time)
    {
        s32 t = -Cos((left << 11) / time) / 2 + 0x800;

        move.Set(pos.vx + (t * posWay.vx >> 12) - heli->pos.X(), pos.vy + (t * posWay.vy >> 12) - heli->pos.Y(), pos.vz + (t * posWay.vz >> 12) - heli->pos.Z());
        turn.Set(rot.vx + (t * rotWay.vx >> 12) - heli->rot.X(), rot.vy + (t * rotWay.vy >> 12) - heli->rot.Y(), rot.vz + (t * rotWay.vz >> 12) - heli->rot.Z());
    }
    else
    {
        posWay.Sub(&heli->pos, &pos);
        rotWay.Sub(&heli->rot, &rot);
        move.Set(0, 0, 0);
        turn.Set(0, 0, 0);
    }
    left--;
    return this;
}

Gun::Gun(FlyMotion* next, s16 newTime) : FlyMotion(next)
{
    time = newTime;
    glow = new GlowNode;
    glow->flags &= ~1;
    D_800C8004->nodes.AddGlow(&glow->link);
    glow->range = 0x2255;
    Create(glow->model);
    glow->model->local.Identity();
    glow->model->unk08 &= ~1;
}

FlyMotion* Gun::Step(Helicopter* heli)
{
    if ((time & 3) == 0)
    {
        new Flash(heli, 0, &muzzles[0], 0);
        new Flash(heli, 0, &muzzles[1], 0);
        D_800CA2E4->func_80064020(0x1A9, 0x800);
    }
    if (glow->flags & 1)
    {
        s32 size = (time & 3) + 1;

        glow->color.Set(size << 10, size * 0x380, size * 0x380);
    }
    else
    {
        glow->flags |= 1;
        glow->model->func_8004F2E0(heli->models[0]);
        glow->model->local.SetTrans(0, 0, 400);
        glow->model->unk08 |= 1;
        glow->color.Set(0x1000, 0xE00, 0xE00);
    }

    Vec3 from;
    Vec3 to;
    Bone* bones = GetPlayerBody()->list.bones;
    Matrix* m = GetLocal(heli->models[0]);
    from.Set(m->t[0], m->t[1], m->t[2]);
    Matrix* target = GetLocal(bones[0].model);
    s32 x = target->t[0];
    s32 y = target->t[1] - 16;
    s32 z = target->t[2];
    to.x = x;
    to.y = y;
    to.z = z;
    if (from.x < to.x)
    {
        to.x += (time - 15) * 2;
    }
    else
    {
        to.x -= (time - 15) * 2;
    }

    LineHit hit;
    D_800CB61C->func_8007669C(0, &from, &to, &hit, &heli->collider, 1);
    ColliderBase* other = hit.unk24;
    if (other != NULL)
    {
        if (other->kind == 0)
        {
            Vec3 p = *(Vec3*)heli->models[0]->local.t;

            func_800787B8(&other->unk30, 0x23, p, 0, -1, 0, 0x100);
        }
        if ((time & 3) == 0)
        {
            Vec3 p = hit.pos;

            new Effect(D_800CA374, 0x35, 0, 0x91, 0, 0, p);
        }
    }

    muzzles[0].Set(180, 202, 856);
    muzzles[1].Set(-180, 202, 856);
    Matrix* base = GetLocal(heli->models[0]);
    gte_SetRotMatrix(base);
    gte_SetTransMatrix(base);
    gte_ldlvl(&muzzles[0]);
    gte_rtirtr();
    gte_stlvnl(&muzzles[0]);
    gte_ldlvl(&muzzles[1]);
    gte_rtirtr();
    gte_stlvnl(&muzzles[1]);

    if (time <= 0)
    {
        if (D_800CA2E4->func_80063BD0(&heli->collider))
        {
            FlyVec p;
            FlyVec r;

            if (heli->pos.X() > 0)
            {
                p.Set(-600, -1400, -200);
                r.vx = -0x5B;
                r.vy = 0x71;
                r.vz = 0x5B;
            }
            else
            {
                p.Set(1200, -1600, -600);
                r.vx = -0x5B;
                r.vy = -0x71;
                r.vz = -0x5B;
            }
            FlyMotion* second = new MoveTo(NULL, &p, &r, 60);
            p.Set(0, -2000, 4000);
            r.vx = -0xE3;
            r.vy = 0;
            r.vz = 0;
            delete next;
            next = new MoveTo(second, &p, &r, 60);
        }
        return NULL;
    }
    time--;
    return this;
}

inline Hit::Hit(FlyMotion* next, s16 time) : MoveTo(next, time) {}

FlyMotion* Hit::Step(Helicopter* heli)
{
    if (time <= left)
    {
        if (heli->pos.X() < 0)
        {
            pos.Set(-1200, heli->pos.Y() + 200, heli->pos.Z() - 3200);
            rot.Set(-0x71, 0, -0x155);
        }
        else
        {
            pos.Set(1600, heli->pos.Y() + 200, heli->pos.Z() - 3200);
            rot.Set(-0x71, 0, 0x155);
        }
        posWay.Sub(&heli->pos, &pos);
        rotWay.Sub(&heli->rot, &rot);
        startPos.Copy(&heli->pos);
        startRot.Copy(&heli->rot);
        startPos.vz = pos.vz + 200;
    }

    s32 t = 0x1000 - Cos((left << 10) / time);
    move.Set(pos.vx + (t * posWay.vx >> 12) - heli->pos.X(), pos.vy + (t * posWay.vy >> 12) - heli->pos.Y(), pos.vz + (t * posWay.vz >> 12) - heli->pos.Z());
    t = 0x1000 - Cos((left << 10) / time);
    turn.Set(Sin(t) >> 9, 0, Sin(t) >> 8);
    if (left <= 0)
    {
        turn.Set(startRot.X() - heli->rot.X(), startRot.vy - heli->rot.Y(), startRot.vz - heli->rot.Z());
        return NULL;
    }
    left--;
    return this;
}

inline Crash::Crash(FlyMotion* next, s16 time) : MoveTo(next, time) {}

FlyMotion* Crash::Step(Helicopter* heli)
{
    if (time <= left)
    {
        pos.Set(0, -600, 4000);
        rot.Set(-0x5B, -0x555, -0x2AA);
        posWay.Sub(&heli->pos, &pos);
        rotWay.Sub(&heli->rot, &rot);
    }

    s32 t = -Cos((left << 11) / time) / 2 + 0x800;
    move.Set(pos.vx + (t * posWay.vx >> 12) - heli->pos.X(), pos.vy + (t * posWay.vy >> 12) - heli->pos.Y(), pos.vz + (t * posWay.vz >> 12) - heli->pos.Z());
    turn.Set(rot.vx + (t * rotWay.vx >> 12) - heli->rot.X(), rot.vy + (t * rotWay.vy >> 12) - heli->rot.Y(), rot.vz + (t * rotWay.vz >> 12) - heli->rot.Z());
    if ((left & 15) == 0)
    {
        new Effect(heli->GetParent(), 0x30, 0, heli->GetId(), 0, 0, *(Vec3*)heli->models[0]->local.t);
        D_800C8978->func_80040210(6);
    }
    if (left < 19)
    {
        heli->flags |= 8;
    }
    else
    {
        left--;
    }
    return this;
}

inline Attack::Attack(FlyMotion* next) : FlyMotion(next) { time = 0; }

FlyMotion* Attack::Step(Helicopter* heli)
{
    if (time == 10)
    {
        new Missile(heli->GetParent(), 0, heli->models[0], 560, 120, 380, 190, -400, 3100, 60);
    }
    else if (time == 20)
    {
        new Missile(heli->GetParent(), 0, heli->models[0], -560, 120, 380, -190, -400, 3100, 60);
    }
    else if (time == 30)
    {
        new Missile(heli->GetParent(), 0, heli->models[0], 400, 120, 380, -190, -400, 3100, 60);
    }
    else if (time == 40)
    {
        new Missile(heli->GetParent(), 0, heli->models[0], -400, 120, 380, 0, -330, 3390, 60);
    }
    time++;
    return this;
}

Missile::Missile(Task* parent, s32 id, Model* base, s32 x, s32 y, s32 z, s32 goalX, s32 goalY, s32 goalZ, s32 newTime) : Task(parent, id, 2)
{
    time = newTime;
    left = newTime;
    Create(model);
    model->func_8004F2E0(::GetParent(base));
    model->local.Copy(&base->local);
    func_80045E88(&model->local, x, y, z);
    model->local.ResetRot();
    func_8004602C(&model->local, 0x800);
    goal.Set(goalX, goalY, goalZ);
    Matrix* m = &model->local;
    way.Set(m->t[0] - goalX, m->t[1] - goalY, m->t[2] - goalZ);
    object.AddTo(GetObjects());
    object.model = model;
    object.resource.func_80031C04(D_800C7664, 0x1453000F);
}

s32 Missile::Update()
{
    if (left == time - 2)
    {
        D_800CA2E4->func_80063E4C(0x1A9, &voice, 0, (Vec3*)model->local.t, 0);
        SetVolume(&voice, &model->unk0C, 12000, 3000, 0x400);
    }

    s32 t = Sin((left << 10) / time);
    model->local.SetTrans(goal.vx + (t * way.vx >> 12), goal.vy + (t * way.vy >> 12), goal.vz + (t * way.vz >> 12));
    if ((left & 1) == 0)
    {
        new Effect(GetParent(), 0x31, 0, GetId(), 0, 0, *(Vec3*)model->local.t);
    }
    if (--left == 0)
    {
        new Effect(GetParent(), 0x30, 0, GetId(), 0, 0, *(Vec3*)model->local.t);
        return 2;
    }
    return 0;
}

void SetVolume(Voice* voice, MATRIX* m, s32 far, s32 near, s32 min)
{
    s32 x = m->t[0];
    s32 y = m->t[1];
    s32 z = m->t[2];
    s32 distance = SquareRoot12((x * x + y * y + z * z) >> 12);
    s32 volume;

    if (distance < near)
    {
        volume = 0x1000;
    }
    else if (distance > far)
    {
        volume = 0;
    }
    else
    {
        volume = ((far + near - distance) << 12) / (far - near);
    }
    volume = volume * (0x1000 - min) >> 12;
    distance = SquareRoot12((x * x + z * z) >> 12);
    if (distance > 0)
    {
        s32 side = (x << 12) / distance;
        s32 left = 0x1000 - side;
        s32 right = side;

        left = left * volume >> 12;
        right = right * volume >> 12;
        left = left * volume >> 12;
        right = right * volume >> 12;
        left += min;
        right += min;

        func_80039FC0(voice->no, (s16)left, (s16)right);
    }
    else
    {
        func_80039FC0(voice->no, 0x1000, 0x1000);
    }
}

/* The compiled code uses other registers */
INCLUDE_ASM("../asm/gl_27/nonmatchings/gl_27/helicopter", SetVolume__FP5VoiceP6MATRIXiii);
