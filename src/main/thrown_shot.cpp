#include "main/thrown_shot.h"
#include "main/enemy.h"
#include <libgte.h>

inline void TurnXYZ(Matrix* m, SVec* angles)
{
    func_800452A4(m, angles->vx, angles->vy, angles->vz);
}

void ThrownShot::func_800C06E8()
{
    Matrix m;

    TurnXYZ(&m, &rot);
    m.SetTrans(&pos);
    pri = 0;
    func_800460CC(&m, 0x800, 0x800, 0x800);
    model.Draw(&D_800C8004->objects, D_800CA2E4->func_80059BC0(0, pri, &m, model.GetModel()->radius, 0, 1));
}

void ThrownShot::func_800C07C8()
{
    moved += speed;

    s32 t = time;
    if (t < 0)
    {
        pos.y -= t * t >> 4;
    }
    else
    {
        speed++;
        pos.y += t * t >> 4;
    }

    s32 angle = (u16)rot.vy;

    oldPos = pos;
    pos.x = (Sin(angle) * moved >> 12) + start.x;
    pos.z = (Cos(angle) * moved >> 12) + start.z;
}

s32 ThrownShot::func_800C0978()
{
    time++;
    if (time > 200)
    {
    end:
        state = -1;
        return 0;
    }
    else
    {
        if (pos.y >= -19)
        {
            goto end;
        }

        Vec3 player = D_800CA2E4->unk260->pos;
        s32 dx = player.x - pos.x;
        s32 dz = player.z - pos.z;

        if ((s16)SquareRoot0(dx * dx + dz * dz) < 100)
        {
            state = -1;
        }

        LineHit hit;

        if (D_800CB61C->func_8007669C(0, &pos, &oldPos, &hit, owner, 0) != NULL)
        {
            state = -1;
        }
    }
    return 0;
}

s32 ThrownShot::Update()
{
    s32 result = 0;

    func_800C07C8();
    func_800C06E8();
    func_800C0978();
    if (state == -1)
    {
        Vec3 p;

        new Effect(D_800CA374, 16, pri, 0, 0, 6, p = pos);
        D_800C8978->func_80040210(5);
        D_800CA2E4->func_80064050(0x98);
        result = 2;
    }
    return result;
}

ThrownShot::~ThrownShot()
{
    delete trail;
}

ThrownShot::ThrownShot(Vec3* from, SVec* dir, Collider* self, s32 newDistance) :
    Task(D_800CA2E4->unk48, 15, 2)
{
    model.Load(0x2AF80010);
    trail = new Trail(1, 0);
    pos = *from;
    start = *from;
    oldPos = start;
    rot.Copy(dir);
    distance = newDistance;
    state = 0;
    moved = 0;
    time = 0;
    owner = self;
    if (distance < 1800)
    {
        if (distance < 900)
        {
            speed = 13;
        }
        else
        {
            speed = 27;
        }
    }
    else
    {
        speed = 55;
    }
}

inline ModelData* Resource::GetModel()
{
    return info;
}
