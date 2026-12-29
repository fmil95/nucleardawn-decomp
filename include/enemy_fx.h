#ifndef ENEMY_FX_H
#define ENEMY_FX_H

/* Hits */

#include "game.h"

extern "C" {
s16 func_800787B8(HitInfo* target, s32 weapon, Vec3 pos, s32 area, s32, s32, s32);
Vec3 func_80078B7C(HitInfo* hit, s32 area, Vec3 pos, s32 owner);
}

inline void FireAt(HitInfo* target, s32 weapon, const Vec3& pos, s32 area, s32 b, s32 miss) {
    func_800787B8(target, weapon, pos, area, b, miss, 0x100);
}

inline Vec3 AimPoint(HitInfo* hit, s32 area, Vec3 pos, s32 owner) { Vec3 p = pos; return func_80078B7C(hit, area, p, owner); }

#endif /* ENEMY_FX_H */
