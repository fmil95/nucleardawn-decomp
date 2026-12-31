#include "game.h"
#include "main/hit_info.h"
#include "main/weapon_info.h"
#include "main/enemy.h"
#include "enemy_fx.h"
#include <libgte.h>
#include <libgpu.h>

static inline s32 GetDistance(Vec3 a, const Vec3* b)
{
    return SquareRoot0((a.x - b->x) * (a.x - b->x) + (a.y - b->y) * (a.y - b->y) + (a.z - b->z) * (a.z - b->z));
}

static inline s32 GetDirection(Vec3 a, const Vec3* b)
{
    return ratan2(a.x - b->x, a.z - b->z);
}

/* Something was hit: finds the damage; -1: a stronger attack came before */
s16 func_800787B8(HitInfo* hit, s32 weapon, Vec3 pos, s32 newArea, s32 part, s32 isDeadly, s32 scale)
{
    WeaponInfo* info = &D_800CBE30[weapon];
    s16 damage = 0;
    Vec3 place = pos;
    s16 area = newArea;

    if (*hit->area != area)
    {
        place = func_80078B7C(hit, area, Vec3(place), *hit->area);
    }
    switch (D_800CA2E4->func_80064A50())
    {
    case 0:
        damage = info->damage[0];
        break;
    case 1:
        damage = info->damage[1];
        break;
    case 2:
    case 3:
        damage = info->damage[2];
        break;
    }

    s32 distance = GetDistance(place, hit->pos);

    if (info->unk06 * hit->range < distance)
    {
        if (info->unk0A != 0 && distance < (info->unk06 + info->unk0A) * hit->range)
        {
            damage = damage * ((info->unk06 + info->unk0A) * hit->range - distance) * 2 / (info->unk0A * hit->range) / 3 + damage / 3;
        }
        else
        {
            damage = 0;
        }
    }
    damage = damage * scale >> 8;
    if (damage < 0)
    {
        damage = 0;
    }
    if (isDeadly)
    {
        damage = -1;
    }
    if (hit->wasHit)
    {
        if (info->strength < D_800CBE30[hit->weapon].strength)
        {
            return -1;
        }
        if (info->strength == D_800CBE30[hit->weapon].strength && damage < hit->damage)
        {
            return -1;
        }
    }
    hit->place = place;
    hit->damage = damage;
    hit->weapon = weapon;
    hit->angle = GetDirection(place, hit->pos);
    hit->wasHit = 1;
    if (D_800CBE30[hit->weapon].unk1C == 7)
    {
        hit->part = part;
    }
    else
    {
        hit->part = -1;
    }
    return damage;
}

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/hit_info", func_800787B8);
}

/* Position in another area */
Vec3 func_80078B7C(HitInfo* hit, s32 area, Vec3 pos, s32 newArea)
{
    if (area != newArea)
    {
        Matrix m;
        Matrix world;

        m.Identity();
        m.SetTrans(Vec3(pos));
        D_800CB61C->func_80075E7C(&m, &world, area);
        D_800CB61C->func_80076044(&world, &m, newArea);
        m.GetTrans(&pos);
        return pos;
    }
    return pos;
}

void func_80078C98(HitInfo* hit)
{
    hit->wasHit = 0;
    hit->damage = 0;
}

HitInfo::HitInfo()
{
    func_80078C98(this);
    range = 4;
    part = -1;
    area = NULL;
    pos = NULL;
}
