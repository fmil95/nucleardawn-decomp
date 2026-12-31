#include "main/bullet.h"
#include "main/enemy.h"
#include <libgte.h>

Bullet::Bullet(Matrix m, s32 newArea, s32 newWeapon, Collider* newOwner, u32 newModel) :
    Task(D_800CA2E4->unk48, 15, 2)
{
    owner = newOwner;
    area = newArea;
    weapon = newWeapon;
    matrix.Copy(&m);

    WeaponInfo* info = &D_800CBE30[(s16)newWeapon];
    range = info->unk06;
    unk20 = info->unk08;
    speed = info->speed;
    if (D_800CA2E4->func_80067B58())
    {
        speed *= 2;
        range *= 2;
    }
    else
    {
        speed *= 4;
        range *= 4;
    }
    hitKind = -1;
    alive = 1;
    model.Load(newModel);

    Vec3 from;
    Vec3 to;
    LineHit hit;
    Vec3 start; /* never set */
    Matrix end;

    maxSteps = -1;
    matrix.GetTrans(&from);
#ifdef PLATFORM_PC
    start = from;
#endif
    end.Copy(&matrix);
    func_80045E88(&end, 0, range, 0);
    to.Set(end.t[0], end.t[1], end.t[2]);
    if (D_800CB61C->func_8007669C(area, &from, &to, &hit, NULL, 0) != NULL)
    {
        const Vec3* p = &hit.pos;
        Vec3* v = &from;

        v->x = p->x;
        v->y = p->y;
        v->z = p->z;
        s32 dx = start.x - v->x;
        s32 dy = start.y - v->y;
        s32 dz = start.z - v->z;
        maxSteps = SquareRoot0(dx * dx + dy * dy + dz * dz);
    }
    if (maxSteps == -1)
    {
        maxSteps = range;
    }
    if (maxSteps == 0)
    {
        maxSteps = 1;
    }
    if (speed == 0)
    {
        speed = 1;
    }
    maxSteps = maxSteps / speed;
    steps = 0;
    drawn = 0;
    Reset();
}

void Bullet::func_800C24B8()
{
    Vec3 pos;

    matrix.GetTrans(&pos);
    pri = 0;
    model.Draw(&D_800C8004->objects, D_800CA2E4->func_80059BC0(area, pri, &matrix, model.GetModel()->radius, 0, 1) + 10);
}

inline void Hit(Bullet* self, HitInfo* target, s32 weapon, const Vec3& pos)
{
    Vec3 p;

    p = Vec3(pos);
    func_800787B8(target, weapon, p, self->area, -1, 0, 0x100);
}

s16 Bullet::func_800C256C()
{
    Vec3 pos;
    Cylinder cylinder;

    matrix.GetTrans(&pos);
    cylinder.pos.Set(&pos);
    Collider* target = D_800CB61C->func_80076704(area, &cylinder, speed, speed, owner);
    if (target != NULL)
    {
        s32 kind = target->kind;

        switch (kind)
        {
        case 0:
        case 1:
        case 2:
        case 3:
            Hit(this, &target->unk30, weapon, cylinder.pos);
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
        do
        {
            return 20;
        } while (0);
    }
    steps++;
    return -1;
}

void Bullet::DrawTrail()
{
}

void Bullet::Move()
{
    func_80045E88(&matrix, 0, speed, 0);
}

s32 Bullet::Update()
{
    Move();
    func_800C24B8();
    if (alive == 0)
    {
        return 2;
    }
    hitKind = func_800C256C();
    if (hitKind != -1)
    {
        alive = 0;
    }
    return 0;
}

void Bullet::Reset()
{
}

Bullet::~Bullet()
{
}

ModelData* Resource::GetModel()
{
    return info;
}
