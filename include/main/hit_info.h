#ifndef MAIN_HIT_INFO_H
#define MAIN_HIT_INFO_H

/* Included by game.h */

/* Attack a collider was hit with */
struct HitInfo
{
    s8 wasHit;
    s8 range;     /* 4: normal */
    s16 weapon;
    s16 damage;
    s16 angle;    /* where it came from */
    Vec3 place;   /* of the attacker */
    s32 part;     /* that was hit, -1: any */
    Vec3* pos;    /* of the collider */
    s16* area;

    HitInfo();    /* func_80078CA4 */
    void SetOwner(Vec3* newPos, s16* newArea)
    {
        pos = newPos;
        area = newArea;
    }
    s32 GetRange() { return range; }
    s32 GetDamage() { return damage; }
};

extern "C"
{
s16 func_800787B8(HitInfo* hit, s32 weapon, Vec3 pos, s32 area, s32 part, s32 isDeadly, s32 scale); /* damage */
Vec3 func_80078B7C(HitInfo* hit, s32 area, Vec3 pos, s32 owner);
void func_80078C98(HitInfo* hit); /* clear */
}

#endif /* MAIN_HIT_INFO_H */
