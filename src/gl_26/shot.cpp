#include "gl_26/shot.h"

Shot::Shot(Matrix* m, s16 area, Collider* owner, s32 newKind, Vec3* newTarget, s32 newTime) :
    Bullet(*m, area, 31, owner, 0x1300000)
{
    trail = new Trail(0, this->area);
    kind = newKind;
    matrix.GetTrans(&lastPos);
    time = newTime;

    Vec3 d;
    if (newTarget != NULL)
    {
        Vec3 p = *newTarget;

        p.y -= 40;
        target = p;
        d.x = p.x - lastPos.x;
        d.z = p.z - lastPos.z;
        d.y = ratan2(d.x, d.z);
        d.x = ratan2(SquareRoot0(d.x * d.x + d.z * d.z), p.y - lastPos.y);
        d.z = 0;
        func_80045694(&matrix, d.x, d.y, 0);
        hasTarget = 1;
    }
    else
    {
        target.Set(0, 0, 0);
        hasTarget = 0;
    }
    matrix.GetTrans(&d);
    near = 0;
    D_800CA2E4->func_80063F30(0x1D5, this->area, &d);
}

s32 Shot::Update()
{
    Move();
    func_800C24B8();
    DrawTrail();
    if (alive == 0)
    {
        return 2;
    }

    Vec3 p;
    hitKind = func_800C256C();
    if (hitKind == -1)
    {
        if (hasTarget == 1)
        {
            p.x = target.x - matrix.t[0];
            p.z = target.z - matrix.t[2];
            if (speed >= ABS(p.x) && speed >= ABS(p.z))
            {
                switch (kind)
                {
                case 0:
                case 1:
                    new Effect(GetParent(), 0x28, pri, 0, area, 0, target);
                    D_800CA2E4->func_80063F30(0x1D4, area, &target);
                    alive = 0;
                    break;
                case 2:
                case 3:
                    target.Copy(matrix.t);
                    new Effect(GetParent(), 0x29, pri, 0, area, 0, target);
                    alive = 0;
                    break;
                default:
                    alive = 0;
                    break;
                }
            }
        }
    }
    else
    {
        alive = 0;
    }

    Vec3 d;
    Matrix m;
    Matrix world;
    matrix.GetTrans(&p);
    m.Identity();
    m.SetTrans(&p);
    D_800CB61C->func_80075E7C(&m, &world, area);
    world.GetTrans(&p);
    Vec3* eye = &D_800CC5FC->pos;
    d.x = p.x - eye->x;
    d.y = p.y - eye->y;
    d.z = p.z - eye->z;
    if (abs(d.x) + abs(d.y) + abs(d.z) < 2000 && near == 0)
    {
        near = 1;
        D_800CA2E4->func_80063F30(0x1D6, area, &p);
    }
    time -= time > 0;
    if (time == 0)
    {
        alive = 0;
    }
    return 0;
}

inline void Hit(Shot* shot, HitInfo* target, const Vec3& pos)
{
    Vec3 p;

    p = Vec3(pos);
    func_800787B8(target, shot->weapon, p, shot->area, -1, 0, 0x100);
}

s32 Shot::CheckHit()
{
    Vec3 p;

    matrix.GetTrans(&p);
    ColliderBase* target = D_800CB61C->func_8007669C(area, &lastPos, &p, &hit, owner, 1);
    if (target != NULL)
    {
        s32 kind = target->kind;

        switch (kind)
        {
        case 0:
        case 1:
        case 2:
        case 3:
        {
            HitInfo* info = &target->unk30;
            Hit(this, info, target->GetPos());
        }
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 20:
            alive = 0;
            break;
        }
        return kind;
    }
    if (maxSteps < steps)
    {
        return 20;
    }
    steps++;
    return -1;
}

void Shot::DrawTrail()
{
    trail->func_800C3100(pri, matrix, 0);
    new Burst(&matrix, area, Burst::LIGHT);
    drawn = 1;
}

void Shot::Move()
{
    matrix.GetTrans(&lastPos);
    func_80045E88(&matrix, 0, speed, 0);
}

void Shot::Reset()
{
    steps = 0;
    drawn = 0;
}

Shot::~Shot() { delete trail; }

/* The compiled code loads two parameters earlier */
INCLUDE_ASM("../asm/gl_26/nonmatchings/gl_26/shot", __4ShotP6MatrixsP8CollideriP4Vec3i);
