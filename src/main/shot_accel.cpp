#pragma implementation
#include "main/shot_accel.h"
#include "main/enemy.h"
#include "main/camera.h"

inline void DebugPrint(s32 x, s32 color, const char* format, ...);

inline s32 ShotAccel::Update()
{
    Move();
    DrawModel();
    if (alive == 0)
    {
        return 2;
    }
    hitKind = FindHit();
    if (hitKind != -1)
    {
        alive = 0;
    }
    matrix.GetTrans(&last);
    steps++;
    DebugPrint(1, 0xFF, "ShotAccel %d\n", steps);
    return 0;
}

ShotAccel::ShotAccel(Matrix* m, s32 newArea, s32 newWeapon, Collider* newOwner, u32 newModel) :
    Task(D_800CA2E4->unk48, 17, eEnabled)
{
    owner = newOwner;
    area = newArea;
    weapon = newWeapon;

    WeaponInfo* info = &D_800CBE30[(s16)newWeapon];
    range = info->unk06;
    unk20 = info->unk08;
    speed = info->speed;
    matrix.Copy(m);
    matrix.GetTrans(&start);
    matrix.GetTrans(&last);
    Reset();
    if (D_800CA2E4->func_80067B58())
    {
        speed *= 2;
        range *= 3;
    }
    else
    {
        speed *= 4;
        range *= 6;
    }
    hitKind = -1;
    alive = 1;
    model.Load(newModel);
    steps = 0;
    Reset();
}

const s16 D_80019EF4[3] = { 80, 120, 200 }; /* place of the smoke */

s32 ShotAccel::FindHit()
{
    s32 result = -1;
    LineHit hit;
    Vec3 to;
    Vec3 pos;
    Matrix end;

    matrix.GetTrans(&pos);
    end.Copy(&matrix);
    func_80045E88(&end, 0, 0, 200);
    end.GetTrans(&to);
    ColliderBase* target = D_800CB61C->func_8007669C(area, &last, &to, &hit, owner, 1);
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
                s32 no = weapon;
                Vec3 p;

                p = Vec3(pos);
                func_800787B8(&((Collider*)target)->unk30, no, p, area, -1, 0, 0x100);
            }
            alive = 0;
            break;
        case 8:
        case 9:
            {
                s32 no = weapon;
                Vec3 p;

                p = Vec3(pos);
                func_800787B8(&((Collider*)target)->unk30, no, p, area, -1, 0, 0x100);
            }
            alive = 0;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 20:
            alive = 0;
            break;
        }
        result = kind;
    }
    else
    {
        s32 dx = matrix.t[0] - start.x;
        s32 dz = matrix.t[2] - start.z;

        if (dx * dx + dz * dz > range * range)
        {
            result = 20;
        }
    }
    if (target != NULL)
    {
        Vec3 p;

        new Effect(D_800CA2E4->GetObjects(), 0x2A, pri, 17, area, 0, p = pos);
        D_800CA2E4->func_80063F30(!D_800CA2E4->func_80067B58() ? 0x95 : 0x96, area, &pos);
        D_800CC5FC->func_8007AED4(1, 8, 0x1000, 0x40);
    }
    else if (!(steps & 1))
    {
        Matrix m = matrix;
        Vec3 p;

        func_80045E88(&m, D_80019EF4[0], D_80019EF4[1], D_80019EF4[2]);
        m.GetTrans(&pos);
        new Effect(D_800CA2E4->GetObjects(), 0x17, pri, 17, area, 0, p = pos);
    }
    return result;
}

inline void ShotAccel::Reset()
{
    accel = 16;
    maxSpeed = 160;
}

inline ModelData* Resource::GetModel() { return info; }

inline void DebugPrint(s32 x, s32 color, const char* format, ...) {}
