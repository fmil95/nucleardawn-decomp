#ifndef GL_08_ENEMY_H
#define GL_08_ENEMY_H

#include "enemy/ezako_eb.h"
#include "enemy/ezako_rp.h"
#include "enemy/ezako_sur.h"
#include "enemy/ezako_07.h"
#include "enemy/ezako.h"

/* Box fixed to a bone of the enemy */
struct BoneBox
{
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
};

extern EnemyInfo D_800E7980[];

extern "C" s32 func_800D8E10(EnemyParam* param, s32 a, s32 b); /* create an enemy */

#endif /* GL_08_ENEMY_H */
