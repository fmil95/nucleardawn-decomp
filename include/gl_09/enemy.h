#ifndef GL_09_ENEMY_H
#define GL_09_ENEMY_H

#include "enemy/ezako_geki6.h"
#include "enemy/ezako_d.h"
#include "enemy/ezako_c.h"
#include "enemy/ezako.h"
#include "enemy/ezako_a.h"

struct BoneBox
{
    u16 bone;
    s16 x;
    s16 y;
    s16 z;
};

extern EnemyInfo D_800E86B0[];

extern "C" s32 func_800D8E74(EnemyParam* param, s32 a, s32 b); /* create an enemy */

#endif /* GL_09_ENEMY_H */
